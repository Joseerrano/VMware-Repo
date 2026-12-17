"""
Prueba del TTL con Scapy: envía un paquete ICMP con el TTL indicado y
muestra qué respuesta recibe.

Dentro de Mininet:
    h1 python3 tests/pruebas_ttl.py 10.0.4.4 64
"""
import sys
import logging
from scapy.all import ICMP, IP, sr1

#scapy avisa que no encontró la MAC del destino porque el router no responde ARP.
#se oculta el aviso porque no afecta a la prueba.
logging.getLogger("scapy.runtime").setLevel(logging.ERROR)
destino = sys.argv[1]
ttl = int(sys.argv[2])

print(f"Enviando a {destino} con TTL {ttl}")
respuesta = sr1(IP(dst=destino, ttl=ttl) / ICMP(), timeout=3, verbose=False)

if respuesta is None:
    print("Sin respuesta: el paquete fue descartado en el camino")
else:
    print(f"Respuesta de {respuesta[IP].src} con TTL {respuesta[IP].ttl}")