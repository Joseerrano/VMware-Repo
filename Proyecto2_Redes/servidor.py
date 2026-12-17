"""
Servidor (bóveda) - Protocolo "La Ratonera", Casa 5

Requisitos:    pip install cryptography
               python -m pip install cryptography          (alternativa)
Instrucciones de ejecución:
    Crear usuario: python servidor.py adduser <usuario> <jefe|integrante>
    Ejecutar:      python servidor.py run --host 0.0.0.0 --port 5000
"""

# ============================== DEPENDENCIAS ==============================

import argparse
import base64
import getpass
import hashlib
import hmac
import json
import logging
import os
import socket
import threading
import time

from core import framing, handshake, derivacion, cifrado, integridad, secuencia
from core import constantes as tipos

# ============================== CONSTANTES ==============================

MAX_DATA_LEN    = 1024          # tamaño máximo de un secreto
IDLE_TIMEOUT    = 60            # segundos sin actividad
MAX_LOGIN_FAILS = 3
MAX_VIOLACIONES = 3             # mensajes no permitidos antes de cortar
TOKEN_TTL       = 15 * 60       # vida del token (segundos)
PBKDF2_ITERS    = 200_000

DATA_DIR = "boveda_data"
USERS_FILE = os.path.join(DATA_DIR, "usuarios.txt")
SECRETS_FILE = os.path.join(DATA_DIR, "secretos.txt")

COMANDOS = {
    tipos.TIPO_CMD_ASK, tipos.TIPO_CMD_ADD,
    tipos.TIPO_CMD_DEL, tipos.TIPO_CMD_END,
}

# Perfiles. "hacinado" = conectado sin login: no puede hacer nada.
PERMISOS = {
    "hacinado": set(),
    "integrante": {tipos.TIPO_CMD_ASK, tipos.TIPO_CMD_ADD},
    "jefe": {tipos.TIPO_CMD_ASK, tipos.TIPO_CMD_ADD,
             tipos.TIPO_CMD_DEL, tipos.TIPO_CMD_END},
}

log = logging.getLogger("boveda")


class ErrorProtocolo(Exception):
    """Violación del protocolo / integridad: se corta la conexión."""

# ============================== CANAL SEGURO ==============================
# ============ Confidencialidad + Integridad + Anti-repetición =============

class Canal:
    # Entidad encargada de administrar la comunicación por un socket
    def __init__(self, sock, enc_rx, enc_tx, mac_rx, mac_tx):
        self.sock = sock                              # Socket de comunicación
        self.enc_rx, self.enc_tx = enc_rx, enc_tx     # Clave (rx = descifrar / tx = cifrar)
        self.mac_rx, self.mac_tx = mac_rx, mac_tx     # Clave (rx = verificar / tx = autenticar)
        self.seq_rx = 0                               # Contador de mensajes recibidos
        self.seq_tx = 0                               # Contador de mensajes enviados
        self._control_rx = secuencia.ControlSecuencia()

    def enviar(self, tipo, datos):
        """ Cifra y envía mensajes """

        datos = dict(datos)
        datos["seq"] = self.seq_tx
        self.seq_tx += 1

        # 1. Datos a bytes (diccionario de datos -> JSON -> Codificación UTF-8)
        texto_plano = json.dumps(datos).encode("utf-8")
        iv, texto_cifrado = cifrado.cifrar(self.enc_tx, texto_plano)

        # 2. Generación HMAC (firma de autenticación)
        mac = integridad.calcular_hmac(self.mac_tx, tipo, iv, texto_cifrado)

        # 3. Envío por el socket, incrementa el contador de transmisión
        framing.enviar_mensaje(self.sock, tipo, iv + texto_cifrado + mac)

    def recibir(self):
        tipo, payload = framing.recibir_mensaje(self.sock)
        if len(payload) < 16 + 32:
            raise ErrorProtocolo("mensaje demasiado corto")

        iv, mac = payload[:16], payload[-32:]
        texto_cifrado = payload[16:-32]

        # 1. Verificar integridad ANTES de tocar el texto cifrado
        if not integridad.verificar_hmac(self.mac_rx, tipo, iv, texto_cifrado, mac):
            raise ErrorProtocolo("HMAC inválido")

        # 2. Descifrar
        if len(texto_cifrado) == 0 or len(texto_cifrado) % 16:
            raise ErrorProtocolo("texto cifrado con formato incorrecto")
        try:
            texto_plano = cifrado.descifrar(self.enc_rx, iv, texto_cifrado)
            datos = json.loads(texto_plano.decode("utf-8"))
        except (ValueError, UnicodeDecodeError):
            raise ErrorProtocolo("payload inválido")
        if not isinstance(datos, dict):
            raise ErrorProtocolo("payload no es un objeto")

        # 3. Anti-repetición: el seq debe ser mayor al último aceptado
        seq = datos.get("seq")
        if not isinstance(seq, int) or isinstance(seq, bool) or not self._control_rx.validar(seq):
            raise ErrorProtocolo(f"seq inválido o repetido: {seq!r}")

        return tipo, datos

    def error(self, tipo_err, mensaje):
        # "motivo" y "mensaje" porque cliente.py usa una u otra clave
        # según el contexto (login vs. comando).
        self.enviar(tipo_err, {"ok": False, "mensaje": mensaje, "motivo": mensaje})


def handshake_servidor(sock) -> Canal:
    k = handshake.hacer_handshake_servidor(sock)
    k_enc_cs, k_enc_sc, k_mac_cs, k_mac_sc = derivacion.derivar_claves(k)
    return Canal(sock, enc_rx=k_enc_cs, enc_tx=k_enc_sc, mac_rx=k_mac_cs, mac_tx=k_mac_sc)


# =========================== ALMACENAMIENTO .TXT ==========================

def hash_password(password, salt):
    return hashlib.pbkdf2_hmac("sha256", password.encode("utf-8"), salt, PBKDF2_ITERS)


class Almacenamiento:
    """ usuarios.txt -> una línea por usuario:  usuario:salt_b64:hash_b64:perfil """

    def __init__(self, ruta):
        self.ruta = ruta
        self.lock = threading.Lock()
        self._salt_falso = os.urandom(16)    # Hash "señuelo" para igualar tiempos cuando el usuario no existe

    def _leer(self):
        usuarios = {}
        if not os.path.exists(self.ruta):
            return usuarios
        with open(self.ruta, "r", encoding="utf-8") as f:
            for linea in f:
                linea = linea.strip()
                if not linea or linea.startswith("#"):
                    continue
                try:
                    u, salt, h, perfil = linea.split(":")
                    if perfil not in ("jefe", "integrante", "hacinado"):
                        continue
                    usuarios[u] = (base64.b64decode(salt), base64.b64decode(h), perfil)
                except ValueError:
                    log.warning("línea inválida en usuarios.txt ignorada")
        return usuarios

    def agregar(self, usuario, password, perfil):
        if perfil not in ("jefe", "integrante", "hacinado"):
            raise ValueError("perfil debe ser 'jefe' o 'integrante'")
        if not usuario or ":" in usuario or "\n" in usuario:
            raise ValueError("nombre de usuario inválido")
        with self.lock:
            if usuario in self._leer():
                raise ValueError("el usuario ya existe")
            salt = os.urandom(16)
            h = hash_password(password, salt)
            with open(self.ruta, "a", encoding="utf-8") as f:
                f.write(f"{usuario}:{base64.b64encode(salt).decode()}:"
                        f"{base64.b64encode(h).decode()}:{perfil}\n")

    def verificar(self, usuario, password):
        """Devuelve el perfil si las credenciales son válidas, si no None."""
        with self.lock:
            registro = self._leer().get(usuario)
        if registro is None:
            hash_password(password, self._salt_falso)  # igualar tiempo de respuesta
            return None
        salt, h_guardado, perfil = registro
        if hmac.compare_digest(hash_password(password, salt), h_guardado):
            return perfil
        return None


class AlmacenSecretos:
    """secretos.txt -> una línea por secreto:  id|autor|datos_b64"""

    def __init__(self, ruta):
        self.ruta = ruta
        self.lock = threading.Lock()

    def _leer(self):
        items = []
        if not os.path.exists(self.ruta):
            return items
        with open(self.ruta, "r", encoding="utf-8") as f:
            for linea in f:
                linea = linea.rstrip("\n")
                if not linea:
                    continue
                try:
                    i, autor, b64 = linea.split("|")
                    items.append((int(i), autor, base64.b64decode(b64).decode("utf-8")))
                except (ValueError, UnicodeDecodeError):
                    continue
        return items

    def _escribir(self, items):
        tmp = self.ruta + ".tmp"
        with open(tmp, "w", encoding="utf-8") as f:
            for i, autor, texto in items:
                f.write(f"{i}|{autor}|{base64.b64encode(texto.encode()).decode()}\n")
        os.replace(tmp, self.ruta)

    def listar(self):
        with self.lock:
            return [{"id": i, "autor": a, "dato": t} for i, a, t in self._leer()]

    def agregar(self, autor, texto):
        with self.lock:
            items = self._leer()
            nuevo = (max((i for i, _, _ in items), default=0) + 1, autor, texto)
            items.append(nuevo)
            self._escribir(items)
            return nuevo[0]

    def borrar(self, id_):
        with self.lock:
            items = self._leer()
            restantes = [x for x in items if x[0] != id_]
            if len(restantes) == len(items):
                return False
            self._escribir(restantes)
            return True


def destruir_archivo(ruta):
    """Sobrescribe con ceros y elimina (parte del cierre de emergencia)."""
    try:
        if os.path.exists(ruta):
            tam = os.path.getsize(ruta)
            with open(ruta, "r+b") as f:
                f.write(b"\x00" * tam)
                f.flush()
                os.fsync(f.fileno())
            os.remove(ruta)
    except OSError as e:
        log.error("no se pudo destruir %s: %s", ruta, e)

# ================================= SERVIDOR ====================================

class Boveda:
    def __init__(self, host, port):
        os.makedirs(DATA_DIR, exist_ok=True)
        self.host, self.port = host, port
        self.usuarios = Almacenamiento(USERS_FILE)
        self.secretos = AlmacenSecretos(SECRETS_FILE)
        self.derrumbada = threading.Event()
        self.conexiones = set()
        self.conexiones_lock = threading.Lock()
        self.listener = None
        self._lock_contador = threading.Lock()
        self._contador_sesion = 0
        self.sesiones_activas = {}
        self._lock_sesiones = threading.Lock()

    def _generar_token(self):
        with self._lock_contador:
            self._contador_sesion += 1
            valor = self._contador_sesion
        return hashlib.sha256(str(valor).encode("utf-8")).hexdigest()

    def registrar_sesion(self, token, usuario, perfil, ttl):
        with self._lock_sesiones:
            self.sesiones_activas[token] = (usuario, perfil, time.time() + ttl)

    def validar_token(self, token):
        """Devuelve (usuario, perfil) si el token es válido y no expiró, si no None."""
        with self._lock_sesiones:
            registro = self.sesiones_activas.get(token)
            if registro is None:
                return None
            usuario, perfil, expiracion = registro
            if time.time() > expiracion:
                del self.sesiones_activas[token]
                return None
            return usuario, perfil
        
    # CICLO PRINCIPAL ===========================================================
    def servir(self):
        self.listener = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
        self.listener.setsockopt(socket.SOL_SOCKET, socket.SO_REUSEADDR, 1)
        self.listener.bind((self.host, self.port))
        self.listener.listen(32)
        self.listener.settimeout(1.0)
        log.info("Bóveda escuchando en %s:%d (el asilo)", self.host, self.port)

        while not self.derrumbada.is_set():
            try:
                conn, addr = self.listener.accept()
            except socket.timeout:
                continue
            except OSError:
                break
            with self.conexiones_lock:
                self.conexiones.add(conn)
            threading.Thread(target=self.atender, args=(conn, addr), daemon=True).start()
        log.info("Bóveda cerrada.")

    def atender(self, conn, addr):
        log.info("conexión desde %s:%d", *addr)
        conn.settimeout(IDLE_TIMEOUT)
        try:
            canal = handshake_servidor(conn)
            self.sesion(canal, addr)
        except (ErrorProtocolo, ConnectionError, socket.timeout, OSError) as e:
            log.warning("%s:%d cortado: %s", addr[0], addr[1], e)
        except Exception:
            log.exception("error interno con %s:%d", *addr)
        finally:
            with self.conexiones_lock:
                self.conexiones.discard(conn)
            try:
                conn.close()
            except OSError:
                pass

    def sesion(self, canal, addr):
        usuario, perfil, token = None, "hacinado", None
        fallos = 0
        violaciones = 0

        while not self.derrumbada.is_set():
            tipo, msg = canal.recibir()

            # Fase sin autenticar: perfil "hacinado"
            if usuario is None:
                if tipo != tipos.TIPO_LOGIN:
                    violaciones += 1
                    canal.error(tipos.TIPO_ERR_SESION, "[0xF3: ERROR] Debes iniciar sesión primero")
                    if violaciones >= MAX_VIOLACIONES:
                        raise ErrorProtocolo("demasiados intentos sin login")
                    continue
                u, p = msg.get("usuario"), msg.get("contrasena")
                if not (isinstance(u, str) and isinstance(p, str)
                        and 0 < len(u) <= 64 and 0 < len(p) <= 128):
                    raise ErrorProtocolo("login mal formado")
                perfil_ok = self.usuarios.verificar(u, p)
                if perfil_ok is None:
                    fallos += 1
                    log.warning("login fallido de %s para '%s'", addr[0], u)
                    canal.error(tipos.TIPO_ERR_SESION, "[0x12: LOGIN ERROR] Credenciales inválidas")
                    if fallos >= MAX_LOGIN_FAILS:
                        raise ErrorProtocolo("demasiados logins fallidos")
                    time.sleep(0.5)
                    continue
                usuario, perfil = u, perfil_ok
                token = self._generar_token()
                # --- registrar la sesión en la tabla compartida ---
                self.registrar_sesion(token, usuario, perfil, TOKEN_TTL)
                log.info("login OK: %s (%s)", usuario, perfil)
                canal.enviar(tipos.TIPO_LOGIN_OK, {"ok": True, "token": token, "perfil": perfil})
                continue

            # FASE AUTENTICADA
            tk = msg.get("token")
            # --- validar contra el registro compartido, no contra la variable local ---
            if not isinstance(tk, str):
                canal.error(tipos.TIPO_ERR_SESION, "[0xF3: ERROR] Token inválido o expirado")
                raise ErrorProtocolo("token inválido")
            resultado = self.validar_token(tk)
            if resultado is None:
                canal.error("token inválido o expirado")
                raise ErrorProtocolo("token inválido")
            usuario, perfil = resultado   # el perfil/usuario los da el registro, no la sesión local

            # Errores y excepciones en la recepción de comandos del cliente
            if tipo not in COMANDOS:
                canal.error(tipos.TIPO_ERR_TYPE, "[0xF0: ERROR] Comando desconocido")
                continue
            if tipo not in PERMISOS[perfil]:
                log.warning("%s (%s) intentó comando 0x%02x sin permiso", usuario, perfil, tipo)
                canal.error(tipos.TIPO_ERR_ALLOW, "[0xF4: ERROR] El perfil no tiene permisos para ejecutar esta instrucción")
                continue

            # Tipos de comandos que un cliente puede ejecutar
            match tipo:
            
                case tipos.TIPO_CMD_ASK:
                    datos_completos = self.secretos.listar()
                    pagina = msg.get("pagina", 0)
                    if not isinstance(pagina, int) or isinstance(pagina, bool) or pagina < 0:
                        canal.error("'pagina' debe ser un entero no negativo")
                        continue

                    TAMANO_PAGINA = 20
                    inicio = pagina * TAMANO_PAGINA
                    pagina_datos = datos_completos[inicio:inicio + TAMANO_PAGINA]
                    total_paginas = max(1, (len(datos_completos) + TAMANO_PAGINA - 1) // TAMANO_PAGINA)

                    canal.enviar(tipos.TIPO_RET_OK, {"ok": True, "datos": pagina_datos,
                        "pagina": pagina, "total_paginas": total_paginas,})

                case tipos.TIPO_CMD_ADD:
                    dato = msg.get("dato")
                    if not isinstance(dato, str) or not (0 < len(dato) <= MAX_DATA_LEN):
                        canal.error(f"'dato' debe ser texto de 1..{MAX_DATA_LEN} chars")
                        continue
                    nuevo_id = self.secretos.agregar(usuario, dato)
                    canal.enviar(tipos.TIPO_RET_OK, {"ok": True, "id": nuevo_id})

                case tipos.TIPO_CMD_DEL:
                    try:
                        id_ = int(msg.get("id_dato"))
                    except (TypeError, ValueError):
                        canal.error("'id_dato' debe ser un entero")
                        continue
                    if self.secretos.borrar(id_):
                        canal.enviar(tipos.TIPO_RET_OK, {"ok": True})
                    else:
                        canal.error(tipos.TIPO_RET_UNKN, "no existe ese id")

                case tipos.TIPO_CMD_END:
                    log.critical("CIERRE DE EMERGENCIA activado por %s", usuario)
                    try:
                        canal.enviar(tipos.TIPO_RET_OK, {"ok": True, "mensaje": "la Bóveda se derrumba"})
                    except OSError:
                        pass
                    self.derrumbar()
                    return
            
    # CIERRE DE EMERGENCIA ======================================================
    def derrumbar(self):
        """ Irreversible: destruye datos y usuarios, desactiva al servidor. """
        destruir_archivo(SECRETS_FILE)
        destruir_archivo(USERS_FILE)

        with self.conexiones_lock:
            for c in list(self.conexiones):
                try:
                    c.shutdown(socket.SHUT_RDWR)
                    c.close()
                except OSError:
                    pass
            self.conexiones.clear()

        try:
            self.listener.close()
        except OSError:
            pass

        self.derrumbada.set()  

def main():
    ap = argparse.ArgumentParser(description="Bóveda - servidor (La Ratonera)")
    sub = ap.add_subparsers(dest="accion", required=True)

    run = sub.add_parser("run", help="arrancar el servidor")
    run.add_argument("--host", default="0.0.0.0")
    run.add_argument("--port", type=int, default=6005)

    add = sub.add_parser("adduser", help="crear un usuario")
    add.add_argument("usuario")
    add.add_argument("perfil", choices=["jefe", "integrante", "hacinado"])

    args = ap.parse_args()
    logging.basicConfig(level=logging.INFO,
                        format="%(asctime)s [%(levelname)s] %(message)s")

    if args.accion == "adduser":
        os.makedirs(DATA_DIR, exist_ok=True)
        pw = getpass.getpass("Contraseña: ")
        if getpass.getpass("Repite la contraseña: ") != pw:
            raise SystemExit("las contraseñas no coinciden")
        Almacenamiento(USERS_FILE).agregar(args.usuario, pw, args.perfil)
        print(f"Usuario '{args.usuario}' ({args.perfil}) creado.")
    else:
        Boveda(args.host, args.port).servir()


if __name__ == "__main__":
    main()