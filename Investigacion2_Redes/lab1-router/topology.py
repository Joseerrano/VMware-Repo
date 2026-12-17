#!/usr/bin/env python3
"""
Red de prueba para el router IPv4 estático en P4.
Se utilizan tres routers P4 conectados en triángulo y cuatro hosts
"""
import os
import subprocess
import time

from mininet.cli import CLI
from mininet.net import Mininet
from mininet.node import Switch


CARPETA = os.path.dirname(os.path.abspath(__file__))
PROGRAMA_P4 = f"{CARPETA}/build/router.json"   #resultado de compilar router.p4
CARPETA_LOGS = f"{CARPETA}/logs"
CARPETA_COMANDOS = f"{CARPETA}/commands"

#Puerto por el que cada router recibe sus comandos
PUERTO_THRIFT_S1 = 9090
PUERTO_THRIFT_S2 = 9091
PUERTO_THRIFT_S3 = 9092

SEGUNDOS_ARRANQUE = 5  #tiempo para que los routers terminen de arrancar

class RouterP4(Switch):
    """Un router de Mininet que ejecuta simple_switch con nuestro programa P4."""

    def __init__(self, nombre, puerto_thrift, **parametros):
        Switch.__init__(self, nombre, **parametros)
        self.puerto_thrift = puerto_thrift

    def start(self, controllers):
        #Cada router necesita un identificador distinto, se usa su puerto Thrift
        comando = f"simple_switch --device-id {self.puerto_thrift} --thrift-port {self.puerto_thrift}"
        for numero_puerto, interfaz in self.intfs.items():
            comando += f" -i {numero_puerto}@{interfaz.name}"
        comando += f" {PROGRAMA_P4} > {CARPETA_LOGS}/{self.name}.log 2>&1 &"
        self.cmd(comando)

    def stop(self, deleteIntfs=True):
        self.cmd("kill %simple_switch")
        Switch.stop(self, deleteIntfs)



def cargar_comandos(nombre_router, puerto_thrift):
    """Llena las tablas de un router con su archivo de comandos."""
    archivo_comandos = f"{CARPETA_COMANDOS}/{nombre_router}-commands.txt"
    with open(archivo_comandos) as comandos:
        subprocess.run(["simple_switch_CLI", "--thrift-port", str(puerto_thrift)], stdin=comandos)


def configurar_host(host, ip_router, mac_router):
    """
    Le dice al host por dónde salir, el router usa su MAC fija.
    El router no responde preguntas ARP, así que la MAC se guarda a mano.
    """
    interfaz = f"{host.name}-eth0"
    host.cmd(f"ip route add default via {ip_router}")
    host.cmd(f"ip neigh replace {ip_router} lladdr {mac_router} dev {interfaz} nud permanent")
    #Si no se usa esto el checksum de los paquetes que salen del host puede ser incorrecto
    host.cmd(f"ethtool --offload {interfaz} rx off tx off")



def main():
    os.makedirs(CARPETA_LOGS, exist_ok=True)
    if not os.path.exists(PROGRAMA_P4):
        raise SystemExit(f"Falta {PROGRAMA_P4}. Compila primero el programa P4.")

    red = Mininet(controller=None)

    #Routers
    s1 = red.addSwitch("s1", cls=RouterP4, puerto_thrift=PUERTO_THRIFT_S1)
    s2 = red.addSwitch("s2", cls=RouterP4, puerto_thrift=PUERTO_THRIFT_S2)
    s3 = red.addSwitch("s3", cls=RouterP4, puerto_thrift=PUERTO_THRIFT_S3)

   #Hosts
    h1 = red.addHost("h1", ip="10.0.1.1/24", mac="00:00:00:00:01:01")
    h2 = red.addHost("h2", ip="10.0.2.2/24", mac="00:00:00:00:02:02")
    h3 = red.addHost("h3", ip="10.0.3.3/24", mac="00:00:00:00:03:03")
    h4 = red.addHost("h4", ip="10.0.4.4/24", mac="00:00:00:00:04:04")

    #Enlaces, port1 y port2 son los puertos en cada extremo
    red.addLink(h1, s1, port2=1)
    red.addLink(h2, s1, port2=2)
    red.addLink(h3, s2, port2=1)
    red.addLink(h4, s3, port2=1)
    red.addLink(s1, s2, port1=3, port2=2)
    red.addLink(s1, s3, port1=4, port2=2)
    red.addLink(s2, s3, port1=3, port2=3)

    red.start()
    try:
        time.sleep(SEGUNDOS_ARRANQUE)

        cargar_comandos("s1", PUERTO_THRIFT_S1)
        cargar_comandos("s2", PUERTO_THRIFT_S2)
        cargar_comandos("s3", PUERTO_THRIFT_S3)

        #Cada host usa como gateway la IP .254 de su red la MAC es la del puerto del router al que está conectado
        configurar_host(h1, "10.0.1.254", "00:aa:00:01:00:01")
        configurar_host(h2, "10.0.2.254", "00:aa:00:01:00:02")
        configurar_host(h3, "10.0.3.254", "00:aa:00:02:00:01")
        configurar_host(h4, "10.0.4.254", "00:aa:00:03:00:01")

        CLI(red)
    finally:
        red.stop()


if __name__ == "__main__":
    main()