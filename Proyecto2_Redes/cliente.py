"""
Cliente (custodio) - Protocolo "La Ratonera", Casa 5

Instrucciones de ejecución:
    python cliente.py [host] [puerto]

    Si no se indican, usa por defecto 127.0.0.1:6005 (útil para pruebas
    locales). Para la Fase 2, indicar la IP/puerto de la Bóveda rival:
        python cliente.py 10.0.0.23 6005
"""

import json
import socket
import sys
import getpass

from core import framing, handshake, derivacion, cifrado, integridad
from core import constantes as tipos

HOST_POR_DEFECTO = "127.0.0.1"
PUERTO_POR_DEFECTO = 6005
INTENTOS_LOGIN_MAX = 3


class Sesion:
    """Guarda todo lo que el cliente necesita recordar durante la conexión."""

    def __init__(self, sock: socket.socket, enc_tx: bytes, enc_rx: bytes, mac_tx: bytes, mac_rx: bytes):
        self.sock = sock
        self.enc_rx, self.enc_tx = enc_rx, enc_tx     # Clave (rx = descifrar / tx = cifrar)
        self.mac_rx, self.mac_tx = mac_rx, mac_tx     # Clave (rx = verificar / tx = autenticar)
        self.seq = 0          # número de secuencia que YO uso para mandar
        self.token = None     # token que me entrega el servidor tras el login


def sellar_mensaje(sesion: Sesion, tipo: int, datos: dict) -> None:
    """Convierte un dict a JSON, lo cifra, calcula el HMAC y lo envía."""
    datos_con_seq = dict(datos)
    datos_con_seq["seq"] = sesion.seq
    sesion.seq += 1

    texto_plano = json.dumps(datos_con_seq).encode("utf-8")
    iv, texto_cifrado = cifrado.cifrar(sesion.enc_tx, texto_plano)
    mac = integridad.calcular_hmac(sesion.mac_tx, tipo, iv, texto_cifrado)

    payload = iv + texto_cifrado + mac
    framing.enviar_mensaje(sesion.sock, tipo, payload)


def abrir_mensaje(sesion: Sesion, tipo: int, payload: bytes) -> dict:
    """Separa IV/cifrado/HMAC, verifica integridad y descifra.

    Lanza ValueError si el HMAC no coincide, el JSON viene corrupto,
    o el payload es demasiado corto para contener IV+HMAC.
    """
    if len(payload) < 16 + 32:
        raise ValueError("Mensaje demasiado corto para contener IV y HMAC.")

    iv = payload[:16]
    mac_recibido = payload[-32:]
    texto_cifrado = payload[16:-32]

    if not integridad.verificar_hmac(sesion.mac_rx, tipo, iv, texto_cifrado, mac_recibido):
        raise ValueError("HMAC inválido: el mensaje fue alterado o la clave no coincide.")

    try:
        texto_plano = cifrado.descifrar(sesion.enc_rx, iv, texto_cifrado)
        return json.loads(texto_plano.decode("utf-8"))
    except (ValueError, UnicodeDecodeError) as e:
        raise ValueError(f"No se pudo interpretar el mensaje descifrado: {e}")

def conectar(host: str, puerto: int):
    """Intenta conectar y hacer el handshake. Devuelve None si falla, sin crashear."""
    try:
        sock = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
        sock.settimeout(10)
        sock.connect((host, puerto))

        k_bytes = handshake.hacer_handshake_cliente(sock)
        k_enc_cs, k_enc_sc, k_mac_cs, k_mac_sc = derivacion.derivar_claves(k_bytes)
        print(f"[+] Conectado a {host}:{puerto} y clave de sesión establecida.")
        return Sesion(sock, enc_tx=k_enc_cs, enc_rx=k_enc_sc, mac_tx=k_mac_cs, mac_rx=k_mac_sc)

    except (ConnectionRefusedError, socket.timeout, OSError) as e:
        print(f"[!] No se pudo conectar a {host}:{puerto} — {e}")
        return None
    except ValueError as e:
        print(f"[!] Error durante el handshake: {e}")
        return None


def hacer_login(sesion: Sesion) -> bool:
    """Pide usuario/contraseña hasta INTENTOS_LOGIN_MAX veces o hasta tener éxito."""
    for intento in range(1, INTENTOS_LOGIN_MAX + 1):
        usuario = input("Usuario: ").strip()
        contrasena = getpass.getpass("Contraseña: ")
        
        if not usuario:
            print("[!] El usuario no puede estar vacío.")
            continue

        try:
            sellar_mensaje(sesion, tipos.TIPO_LOGIN, {"usuario": usuario, "contrasena": contrasena})
            tipo_resp, payload = framing.recibir_mensaje(sesion.sock)
            respuesta = abrir_mensaje(sesion, tipo_resp, payload)
        except (ConnectionError, ValueError) as e:
            print(f"[!] Error de comunicación durante el login: {e}")
            return False

        if tipo_resp == tipos.TIPO_LOGIN_OK:
            sesion.token = respuesta["token"]
            print(f"[+] Login exitoso. Perfil: {respuesta.get('perfil')}")
            return True

        print(f"[-] Login fallido ({intento}/{INTENTOS_LOGIN_MAX}): "
              f"{respuesta.get('motivo', 'usuario o contraseña incorrectos')}")

    print("[!] Número máximo de intentos de login alcanzado.")
    return False

def enviar_comando(sesion: Sesion, tipo: int, datos_extra: dict) -> None:
    datos = {"token": sesion.token, **datos_extra}
    sellar_mensaje(sesion, tipo, datos)

    tipo_resp, payload = framing.recibir_mensaje(sesion.sock)
    respuesta = abrir_mensaje(sesion, tipo_resp, payload)

    if tipo_resp == tipos.TIPO_RET_OK:
        print("[Bóveda]:", respuesta)
    else:
        print("[ERROR]:", respuesta.get("mensaje", respuesta))

def pedir_pagina() -> int:
    valor = input("Página (0, 1, 2...): ").strip()
    if not valor:
        return 0
    try:
        n = int(valor)
        return n if n >= 0 else 0
    except ValueError:
        print("[!] Página inválida, se usará 0.")
        return 0

def pedir_dato_no_vacio(mensaje: str) -> str:
    while True:
        valor = input(mensaje).strip()
        if valor:
            return valor
        print("[!] Este campo no puede estar vacío.")


def menu(sesion: Sesion) -> None:
    opciones = {
        "1": ("Consultar información", tipos.TIPO_CMD_ASK, 
              lambda: {"pagina": pedir_pagina()}),
        "2": ("Agregar información", tipos.TIPO_CMD_ADD,
              lambda: {"dato": pedir_dato_no_vacio("Dato a agregar: ")}),
        "3": ("Borrar información (solo jefe)", tipos.TIPO_CMD_DEL,
              lambda: {"id_dato": pedir_dato_no_vacio("ID a borrar: ")}),
        "4": ("Cierre de emergencia (solo jefe)", tipos.TIPO_CMD_END, lambda: {}),
        "5": ("Salir", None, None),
    }

    while True:
        print("\n--- La Ratonera: menú del custodio ---")
        for clave, (descripcion, _, _) in opciones.items():
            print(f"{clave}) {descripcion}")

        eleccion = input("Opción: ").strip()
        if eleccion not in opciones:
            print("Opción inválida.")
            continue

        descripcion, tipo, obtener_datos = opciones[eleccion]
        if tipo is None:
            print("Cerrando conexión del lado del cliente.")
            break

        try:
            enviar_comando(sesion, tipo, obtener_datos())
        except (ConnectionError, ValueError) as e:
            print(f"[!] Error de comunicación: {e}")
            break


def main():
    host = sys.argv[1] if len(sys.argv) > 1 else HOST_POR_DEFECTO
    try:
        puerto = int(sys.argv[2]) if len(sys.argv) > 2 else PUERTO_POR_DEFECTO
    except ValueError:
        print(f"[!] Puerto inválido: {sys.argv[2]!r}")
        return

    sesion = conectar(host, puerto)
    if sesion is None:
        return 

    try:
        if hacer_login(sesion):
            menu(sesion)
    finally:
        sesion.sock.close()
        print("[+] Conexión cerrada.")

if __name__ == "__main__":
    main()