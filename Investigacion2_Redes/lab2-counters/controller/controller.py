#!/usr/bin/env python3
"""Controlador del Lab 2: instala los flujos y lee las estadísticas del switch.

Habla con el switch BMv2 por Thrift usando simple_switch_CLI. Hace dos cosas:
  1. Instala una entrada en flow_stats por cada flujo (IP origen, IP destino) y
     escribe el umbral de elefantes en el registro elefante_umbral.
  2. Cada N segundos (5 por defecto) lee contadores y registros y los imprime,
     junto con lo que cambió desde la lectura anterior.

Uso (con Mininet ya levantado):
    python3 controller/controller.py
    python3 controller/controller.py --umbral 50000
    python3 controller/controller.py --una-vez
    python3 controller/controller.py --depurar
"""
import argparse
import os
import re
import subprocess
import sys
import time
from collections import namedtuple
from datetime import datetime

AQUI = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(AQUI, '..', 'topology'))
import topo as T  # noqa: E402

BIN_CLI = os.environ.get('BMV2_CLI', 'simple_switch_CLI')

PROTOS = ('TCP', 'UDP', 'ICMP', 'Otros')
RANGOS = ('<=128 B', '129-512 B', '513-1024 B', '>1024 B')

# Lo que imprime simple_switch_CLI:
#   counter_read  -> "...[i]= (1420 bytes, 10 packets)"
#   register_read -> "...[i]= 5"
#   table_add     -> "Entry has been added with handle 3"
RE_CONTADOR = re.compile(r'\(\s*(\d+)\s*bytes\s*,\s*(\d+)\s*packets\s*\)')
RE_CONTADOR_VIEJO = re.compile(r'BmCounterValue\(([^)]*)\)')
RE_PAQUETES = re.compile(r'packets\s*=\s*(\d+)')
RE_BYTES = re.compile(r'bytes\s*=\s*(\d+)')
RE_REGISTRO = re.compile(r'\]\s*=\s*(\d+)\s*$', re.M)
RE_HANDLE = re.compile(r'handle\s+(\d+)')

# contadores y marcados son pares (paquetes, bytes)
Captura = namedtuple('Captura',
                     'hora flujos protos marcados hist max_tamanio ult_tamanio flags')


def todos_los_flujos():
    # 4 hosts -> 12 flujos (origen, destino)
    nombres = sorted(T.HOSTS)
    return [(s, d) for s in nombres for d in nombres if s != d]


def leer_contadores(salida):
    # Lista de (paquetes, bytes). Acepta "(10 bytes, 2 packets)" y "BmCounterValue(bytes=.., packets=..)"
    pares = [(int(p), int(b)) for b, p in RE_CONTADOR.findall(salida)]
    if pares:
        return pares
    for campos in RE_CONTADOR_VIEJO.findall(salida):
        paquetes = RE_PAQUETES.search(campos)
        bytes_ = RE_BYTES.search(campos)
        if paquetes and bytes_:
            pares.append((int(paquetes.group(1)), int(bytes_.group(1))))
    return pares


def restar(par, previo):
    if previo is None:
        return par
    return par[0] - previo[0], par[1] - previo[1]


class ClienteSwitch:
    def __init__(self, puerto_thrift, depurar=False):
        self.puerto_thrift = puerto_thrift
        self.depurar = depurar

    def ejecutar(self, comandos):
        proc = subprocess.run([BIN_CLI, '--thrift-port', str(self.puerto_thrift)],
                              input='\n'.join(comandos) + '\n',
                              stdout=subprocess.PIPE, stderr=subprocess.STDOUT,
                              universal_newlines=True)
        if self.depurar:
            print('----- salida cruda de simple_switch_CLI -----')
            print(proc.stdout)
            print('----------------------------------------------')
        return proc.stdout


class Controlador:
    def __init__(self, cliente, umbral):
        self.cliente = cliente
        self.umbral = umbral
        self.flujos = todos_los_flujos()    # el flow_id es la posición en esta lista
        self.handles = {}                   # flow_id -> handle de la entrada

    # Instalación =======================================

    def instalar(self):
        comandos = [
            f'table_add ingreso.flow_stats ingreso.track_flow '
            f'{T.HOSTS[s]["ip"]} {T.HOSTS[d]["ip"]} => {fid}'
            for fid, (s, d) in enumerate(self.flujos)
        ]
        salida = self.cliente.ejecutar(comandos)
        handles = [int(h) for h in RE_HANDLE.findall(salida)]
        n = len(self.flujos)
        if len(handles) == n:
            self.handles = dict(enumerate(handles))
        else:
            if salida.count('DUPLICATE_ENTRY') == n:
                print('Los flujos ya estaban instalados en el switch, se reutilizan.')
            else:
                print(f'AVISO: no se pudieron leer los handles. Asumo handles 0..{n - 1} en orden.')
            self.handles = {fid: fid for fid in range(n)}
        self.escribir_umbral(self.umbral)

    def escribir_umbral(self, valor):
        self.umbral = valor
        self.cliente.ejecutar([f'register_write ingreso.elefante_umbral 0 {valor}'])

    # Lectura =======================================

    def comandos_lectura(self):
        n = len(self.flujos)
        comandos = [f'counter_read ingreso.flow_counter {self.handles[fid]}' for fid in range(n)]
        comandos += [f'counter_read ingreso.proto_counter {i}' for i in range(4)]
        comandos.append('counter_read ingreso.elefante_marcado 0')
        comandos += [f'register_read ingreso.histograma {i}' for i in range(4)]
        comandos.append('register_read ingreso.max_tamanio 0')
        comandos.append('register_read ingreso.ult_tamanio 0')
        comandos += [f'register_read ingreso.elefante_flag {fid}' for fid in range(n)]
        return comandos

    def capturar(self):
        n = len(self.flujos)
        salida = self.cliente.ejecutar(self.comandos_lectura())
        contadores = leer_contadores(salida)
        registros = [int(v) for v in RE_REGISTRO.findall(salida)]
        if not contadores and not registros:
            raise RuntimeError('No hay respuesta del switch. ¿Sigue levantado Mininet? '
                               'Si lo reiniciaste, reinicia también el controlador.')
        if len(contadores) != n + 5 or len(registros) != n + 6:
            raise RuntimeError(
                f'No pude interpretar la salida del switch (contadores {len(contadores)}/{n + 5}, '
                f'registros {len(registros)}/{n + 6}). Ejecuta con --depurar para ver la salida '
                f'cruda y ajusta RE_CONTADOR/RE_REGISTRO.')
        return Captura(
            hora=datetime.now(),
            flujos=contadores[:n],
            protos=contadores[n:n + 4],
            marcados=contadores[n + 4],
            hist=registros[0:4],
            max_tamanio=registros[4],
            ult_tamanio=registros[5],
            flags=registros[6:],
        )

    # Mostrar =======================================

    def bloque_protocolos(self, cap, previo):
        filas = [f' {"Proto":<8} {"Paquetes":>10} {"Bytes":>12}   {"Δ paquetes":>10} {"Δ bytes":>12}']
        for i, nombre in enumerate(PROTOS):
            p, b = cap.protos[i]
            dp, db = restar(cap.protos[i], previo.protos[i] if previo else None)
            filas.append(f' {nombre:<8} {p:>10} {b:>12}   {dp:>10} {db:>12}')
        return ['', ' Tráfico por protocolo (contador global)'] + filas

    def bloque_flujos(self, cap, previo):
        filas = [f' {"Flujo origen -> destino":<22} {"Paquetes":>10} {"Bytes":>12}   '
                 f'{"Δ paquetes":>10} {"Δ bytes":>12}  Estado']
        for fid, (s, d) in enumerate(self.flujos):
            p, b = cap.flujos[fid]
            if p == 0 and not cap.flags[fid]:
                continue
            dp, db = restar(cap.flujos[fid], previo.flujos[fid] if previo else None)
            estado = 'ELEFANTE' if cap.flags[fid] else ''
            nombre = f'{T.HOSTS[s]["ip"]} -> {T.HOSTS[d]["ip"]}'
            filas.append(f' {nombre:<22} {p:>10} {b:>12}   {dp:>10} {db:>12}  {estado}')
        if all(p == 0 for p, _ in cap.flujos):
            filas.append(' (todavía no hay tráfico)')
        return ['', ' Tráfico por flujo (contador directo)'] + filas

    def bloque_tamanios(self, cap):
        histograma = '   '.join(f'{rango}: {n}' for rango, n in zip(RANGOS, cap.hist))
        return ['', ' Tamaño de paquetes (registros)',
                f' {histograma}',
                f' Mayor: {cap.max_tamanio} B   Último: {cap.ult_tamanio} B']

    def bloque_elefantes(self, cap):
        paquetes, bytes_ = cap.marcados
        umbral = f'{self.umbral} bytes' if self.umbral else 'desactivado'
        return ['', f' Detección de elefantes (umbral: {umbral})',
                f' Paquetes marcados (DSCP=8): {paquetes} ({bytes_} bytes)', '']

    def formatear(self, cap, previo=None):
        titulo = [
            '=' * 78,
            f' ESTADÍSTICAS DEL SWITCH s1   {cap.hora:%H:%M:%S}',
            '=' * 78,
        ]
        lineas = (titulo
                  + self.bloque_protocolos(cap, previo)
                  + self.bloque_flujos(cap, previo)
                  + self.bloque_tamanios(cap)
                  + self.bloque_elefantes(cap))
        return '\n'.join(lineas)


def leer_argumentos():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawTextHelpFormatter)
    ap.add_argument('--puerto-thrift', type=int, default=T.SWITCHES['s1']['puerto_thrift'])
    ap.add_argument('--intervalo', type=float, default=5.0, help='segundos entre lecturas')
    ap.add_argument('--umbral', type=int, default=100000, help='umbral de elefante en bytes')
    ap.add_argument('--una-vez', action='store_true', help='una sola lectura y salir')
    ap.add_argument('--depurar', action='store_true', help='mostrar salida cruda de simple_switch_CLI')
    return ap.parse_args()


def main():
    args = leer_argumentos()
    ctl = Controlador(ClienteSwitch(args.puerto_thrift, args.depurar), args.umbral)
    ctl.instalar()
    print(f'Flujos instalados: {len(ctl.flujos)}. Umbral de elefante: {args.umbral} bytes. '
          f'Leyendo cada {args.intervalo:.0f} s (Ctrl+C para salir)\n')

    previo = None
    try:
        while True:
            cap = ctl.capturar()
            print(ctl.formatear(cap, previo), flush=True)
            previo = cap
            if args.una_vez:
                break
            time.sleep(args.intervalo)
    except KeyboardInterrupt:
        print('\nSaliendo.')
    except RuntimeError as e:
        sys.exit(f'\nERROR: {e}')


if __name__ == '__main__':
    main()
