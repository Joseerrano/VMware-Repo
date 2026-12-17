#!/usr/bin/env python3
"""Prueba automática del Lab 2: inyecta tráfico conocido y compara con los contadores.

    sudo python3 tests/run_tests.py

  1. Levanta Mininet e instala los flujos con el controlador.
  2. Inyecta tráfico con cantidades exactas (ver ESCENARIO).
  3. Calcula en Python cuánto deberían valer los contadores y registros.
  4. Lee el switch y compara.

El resultado queda en results/resultados.txt
"""
import math
import os
import sys
import time
from collections import namedtuple

AQUI = os.path.dirname(os.path.abspath(__file__))
RAIZ = os.path.abspath(os.path.join(AQUI, '..'))
sys.path.insert(0, os.path.join(RAIZ, 'topology'))
sys.path.insert(0, os.path.join(RAIZ, 'controller'))
sys.path.insert(0, AQUI)

import topo as T                               # noqa: E402
import traffic                                 
from controller import ClienteSwitch, Controlador  
from mininet.log import setLogLevel               
from network import armar_red                   

PY = sys.executable
GENERADOR = os.path.join(AQUI, 'traffic.py')
ARCHIVO_RESULTADOS = os.path.join(RAIZ, 'results', 'resultados.txt')
UMBRAL = 100000

Caso = namedtuple('Caso', 'descripcion origen destino protocolo tamanio cantidad')
Esperado = namedtuple('Esperado', 'flujos protos hist mayor marcados elefantes')

# (descripción, origen, destino, protocolo, bytes de payload, cantidad de paquetes)
ESCENARIO = [
    Caso('UDP  h1 -> h2', 'h1', 'h2', 'udp', 100, 10),
    Caso('TCP  h1 -> h3', 'h1', 'h3', 'tcp', 200, 5),
    Caso('ICMP h2 -> h4', 'h2', 'h4', 'icmp', 56, 8),
    Caso('Otro h3 -> h1', 'h3', 'h1', 'otro', 50, 4),
    Caso('ELEFANTE UDP h4 -> h1', 'h4', 'h1', 'udp', 1000, 200),
]
INDICE_PROTO = {'tcp': 0, 'udp': 1, 'icmp': 2, 'otro': 3}
NOMBRES_PROTO = ('TCP', 'UDP', 'ICMP', 'Otros')

LINEAS = []
FALLOS = 0


def decir(texto=''):
    print(texto, flush=True)
    LINEAS.append(texto)


def comprobar(nombre, obtenido, esperado):
    global FALLOS
    ok = obtenido == esperado
    if not ok:
        FALLOS += 1
    decir(f'[{"PASS" if ok else "FAIL"}] {nombre}: obtenido {obtenido}, esperado {esperado}')


def rango(largo):
    if largo <= 128:
        return 0
    if largo <= 512:
        return 1
    if largo <= 1024:
        return 2
    return 3


def largo_trama(caso):
    pkt = traffic.construir(caso.protocolo, T.HOSTS[caso.origen]['ip'],
                                T.HOSTS[caso.destino]['ip'], T.mac_gw(caso.origen), caso.tamanio)
    return len(pkt)

def calcular_esperado(flujos_instalados):
    # Modelo en Python de lo que debería medir el switch
    flujos = {par: [0, 0] for par in flujos_instalados}
    protos = [[0, 0] for _ in NOMBRES_PROTO]
    hist = [0] * 4
    marcados = [0, 0]
    elefantes = set()
    mayor = 0

    for caso in ESCENARIO:
        largo = largo_trama(caso)
        par = (caso.origen, caso.destino)
        for acumulado in (flujos[par], protos[INDICE_PROTO[caso.protocolo]]):
            acumulado[0] += caso.cantidad
            acumulado[1] += caso.cantidad * largo
        hist[rango(largo)] += caso.cantidad
        mayor = max(mayor, largo)

        # Se marca desde el primer paquete n tal que n * largo >= umbral
        if caso.cantidad * largo >= UMBRAL:
            n_marcados = caso.cantidad - math.ceil(UMBRAL / largo) + 1
            marcados[0] += n_marcados
            marcados[1] += n_marcados * largo
            elefantes.add(par)

    return Esperado(flujos, protos, hist, mayor, marcados, elefantes)


def silenciar_hosts(red):
    # Los hosts no deben generar tráfico propio, solo el nuestro
    for h in T.HOSTS:
        salida = red.get(h).cmd('iptables -A OUTPUT -j DROP 2>&1; echo rc=$?')
        if 'rc=0' not in salida:
            decir(f'AVISO: no se pudo silenciar {h} con iptables ({salida.strip()}). '
                  f'Los totales pueden diferir.')


def inyectar(red):
    decir('=== Inyectando tráfico ===')
    for c in ESCENARIO:
        salida = red.get(c.origen).cmd(
            f'{PY} {GENERADOR} --interfaz {c.origen}-eth0 --origen {T.HOSTS[c.origen]["ip"]} '
            f'--destino {T.HOSTS[c.destino]["ip"]} --mac-destino {T.mac_gw(c.origen)} '
            f'--protocolo {c.protocolo} --tamanio {c.tamanio} --cantidad {c.cantidad} '
            f'--intervalo 0.002')
        decir(f'{c.descripcion:<24} {salida.strip()}')
    time.sleep(1.5)  # que el switch termine de procesar


def comparar(ctl, cap):
    esp = calcular_esperado(ctl.flujos)
    decir('=== Comparación: switch vs. tráfico inyectado ===')
    for fid, (s, d) in enumerate(ctl.flujos):
        comprobar(f'flujo {T.HOSTS[s]["ip"]} -> {T.HOSTS[d]["ip"]} (paquetes, bytes)',
                  tuple(cap.flujos[fid]), tuple(esp.flujos[(s, d)]))
    for i, nombre in enumerate(NOMBRES_PROTO):
        comprobar(f'protocolo {nombre} (paquetes, bytes)',
                  tuple(cap.protos[i]), tuple(esp.protos[i]))
    comprobar('histograma de tamaños', cap.hist, esp.hist)
    comprobar('tamaño máximo', cap.max_tamanio, esp.mayor)
    comprobar('flujos elefante',
              {ctl.flujos[i] for i, f in enumerate(cap.flags) if f}, esp.elefantes)
    comprobar('paquetes marcados como elefante (paquetes, bytes)',
              tuple(cap.marcados), tuple(esp.marcados))


def guardar_resultados():
    decir('')
    decir('RESUMEN: ' + ('TODAS LAS COMPARACIONES COINCIDEN' if FALLOS == 0
                         else f'{FALLOS} diferencia(s)'))
    os.makedirs(os.path.dirname(ARCHIVO_RESULTADOS), exist_ok=True)
    with open(ARCHIVO_RESULTADOS, 'w') as f:
        f.write('\n'.join(LINEAS) + '\n')


def main():
    if os.geteuid() != 0:
        sys.exit('Ejecuta con sudo: sudo python3 tests/run_tests.py')
    setLogLevel('warning')
    red = armar_red()
    try:
        time.sleep(1)
        ctl = Controlador(ClienteSwitch(T.SWITCHES['s1']['puerto_thrift']), UMBRAL)
        ctl.instalar()
        silenciar_hosts(red)
        inyectar(red)

        cap = ctl.capturar()
        decir('')
        decir(ctl.formatear(cap))
        comparar(ctl, cap)
    finally:
        red.stop()

    guardar_resultados()
    sys.exit(0 if FALLOS == 0 else 1)


if __name__ == '__main__':
    main()
