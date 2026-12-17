#!/usr/bin/env python3
"""Generador de tráfico de prueba con Scapy (TCP, UDP, ICMP u otro protocolo IP).

Arma la trama Ethernet completa (MAC destino = gateway) y la manda con sendp,
así que no hay conexiones reales ni respuestas: solo salen los paquetes que
enviamos y se sabe exactamente cuánto tráfico se inyectó.

Ejemplo (dentro de Mininet):
    h1 python3 tests/traffic_gen.py --interfaz h1-eth0 --origen 10.0.1.1 --destino 10.0.2.2 \
        --mac-destino 00:aa:00:01:00:01 --protocolo udp --tamanio 100 --cantidad 10
"""
import argparse

from scapy.all import ICMP, IP, TCP, UDP, Ether, Raw, conf, sendp

conf.verb = 0

CAPAS = {  # Capa IP + transporte de cada protocolo
    'udp': lambda o, d: IP(src=o, dst=d) / UDP(sport=1111, dport=5001),
    'tcp': lambda o, d: IP(src=o, dst=d) / TCP(sport=2222, dport=5001, flags='R'),
    'icmp': lambda o, d: IP(src=o, dst=d) / ICMP(type=8),
    'otro': lambda o, d: IP(src=o, dst=d, proto=47),
}

PROTOCOLOS = tuple(CAPAS)


def construir(protocolo, origen, destino, mac_destino, tamanio):
    # tamanio = bytes de payload (la trama completa es más grande)
    if protocolo not in CAPAS:
        raise ValueError(f'protocolo desconocido: {protocolo}')
    return Ether(dst=mac_destino) / CAPAS[protocolo](origen, destino) / Raw(b'x' * tamanio)


def leer_argumentos():
    ap = argparse.ArgumentParser()
    ap.add_argument('--interfaz', required=True)
    ap.add_argument('--origen', required=True)
    ap.add_argument('--destino', required=True)
    ap.add_argument('--mac-destino', required=True, help='MAC del gateway')
    ap.add_argument('--protocolo', choices=PROTOCOLOS, default='udp')
    ap.add_argument('--tamanio', type=int, default=100, help='bytes de payload')
    ap.add_argument('--cantidad', type=int, default=10)
    ap.add_argument('--intervalo', type=float, default=0.01, help='segundos entre paquetes')
    return ap.parse_args()


def main():
    a = leer_argumentos()
    pkt = construir(a.protocolo, a.origen, a.destino, a.mac_destino, a.tamanio)
    sendp(pkt, iface=a.interfaz, count=a.cantidad, inter=a.intervalo, verbose=False)
    print(f'SENT {a.cantidad} paquetes {a.protocolo.upper()} {a.origen} -> {a.destino}, '
          f'{len(pkt)} bytes por trama ({a.cantidad * len(pkt)} bytes en total)')


if __name__ == '__main__':
    main()
