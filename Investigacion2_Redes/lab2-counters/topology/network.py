#!/usr/bin/env python3
"""Topología Mininet con 1 switch P4 (BMv2) y 4 hosts.

    sudo python3 topology/network.py            # levanta la red y abre la CLI de Mininet
    sudo python3 topology/network.py --sin-cli  # solo levanta y apaga

Antes hay que compilar el P4 con: make build
"""
import argparse
import os
import socket
import subprocess
import sys
import time

from mininet.cli import CLI
from mininet.log import error, info, setLogLevel
from mininet.net import Mininet
from mininet.node import Switch

AQUI = os.path.dirname(os.path.abspath(__file__))
RAIZ = os.path.abspath(os.path.join(AQUI, '..'))
sys.path.insert(0, AQUI)
import topo as T  # noqa: E402

BIN_SWITCH = os.environ.get('BMV2_SWITCH', 'simple_switch')
BIN_CLI = os.environ.get('BMV2_CLI', 'simple_switch_CLI')
RUTA_JSON = os.path.join(RAIZ, 'build', 'counters.json')
DIR_LOGS = os.path.join(RAIZ, 'logs')


def esperar_puerto(puerto, limite=20.0):
    # Espera a que el switch acepte conexiones Thrift
    inicio = time.time()
    while time.time() - inicio < limite:
        try:
            with socket.create_connection(('127.0.0.1', puerto), timeout=1):
                return True
        except OSError:
            time.sleep(0.3)
    return False


class SwitchBMv2(Switch):
    """Corre simple_switch con el JSON compilado y carga las tablas con simple_switch_CLI."""

    def __init__(self, name, ruta_json=RUTA_JSON, puerto_thrift=9090, id_dispositivo=0,
                 comandos=None, dir_logs=DIR_LOGS, **kwargs):
        Switch.__init__(self, name, **kwargs)
        self.ruta_json = ruta_json
        self.puerto_thrift = puerto_thrift
        self.id_dispositivo = id_dispositivo
        self.comandos = comandos
        self.dir_logs = dir_logs
        self.proc = None
        self.archivo_log = None

    def argumentos(self):
        args = [BIN_SWITCH, '--device-id', str(self.id_dispositivo)]
        for puerto, intf in sorted(self.intfs.items()):
            if puerto != 0 and intf.name != 'lo':
                args += ['-i', f'{puerto}@{intf.name}']
        args += ['--thrift-port', str(self.puerto_thrift),
                 '--log-console', '--log-level', 'info', self.ruta_json]
        return args

    def cargar_tablas(self):
        with open(self.comandos) as f:
            resultado = subprocess.run([BIN_CLI, '--thrift-port', str(self.puerto_thrift)],
                                       stdin=f, stdout=subprocess.PIPE,
                                       stderr=subprocess.STDOUT, universal_newlines=True)
        with open(os.path.join(self.dir_logs, f'{self.name}-cli.log'), 'w') as g:
            g.write(resultado.stdout)
        if 'Error' in resultado.stdout or 'Invalid' in resultado.stdout:
            error(f'*** {self.name}: errores al cargar las tablas (ver logs/{self.name}-cli.log)\n')

    def start(self, controllers):
        os.makedirs(self.dir_logs, exist_ok=True)
        args = self.argumentos()
        info(f'*** {self.name}: {" ".join(args)}\n')
        self.archivo_log = open(os.path.join(self.dir_logs, f'{self.name}.log'), 'w')
        self.proc = subprocess.Popen(args, stdout=self.archivo_log, stderr=subprocess.STDOUT)

        if not esperar_puerto(self.puerto_thrift):
            error(f'*** {self.name}: el switch no abrió el puerto Thrift {self.puerto_thrift} '
                  f'(ver logs/{self.name}.log)\n')
            return
        if self.comandos:
            self.cargar_tablas()

    def stop(self, deleteIntfs=True):
        if self.proc is not None and self.proc.poll() is None:
            self.proc.terminate()
            try:
                self.proc.wait(timeout=5)
            except subprocess.TimeoutExpired:
                self.proc.kill()
        if self.archivo_log is not None:
            self.archivo_log.close()
        Switch.stop(self, deleteIntfs)


def configurar_host(red, nombre):
    # Ruta por defecto al gateway, ARP estático y sin offloading ni IPv6
    h = red.get(nombre)
    gw = T.HOSTS[nombre]['gw']
    iface = h.defaultIntf().name
    for off in ('rx', 'tx', 'sg'):
        h.cmd(f'ethtool --offload {iface} {off} off')
    h.cmd('sysctl -q -w net.ipv6.conf.all.disable_ipv6=1')
    # El switch P4 no responde ARP, así que el gateway se resuelve con una entrada fija
    h.cmd(f'ip neigh replace {gw} lladdr {T.mac_gw(nombre)} dev {iface} nud permanent')
    h.cmd(f'ip route add default via {gw}')


def armar_red(ruta_json=RUTA_JSON):
    if not os.path.exists(ruta_json):
        raise SystemExit(f'No existe {ruta_json}. Compila primero con: make build')

    red = Mininet(controller=None, autoSetMacs=False, autoStaticArp=False)

    for nombre, datos in T.HOSTS.items():
        red.addHost(nombre, ip=f'{datos["ip"]}/{datos["prefijo"]}', mac=T.mac_host(nombre))

    for nombre, sw in T.SWITCHES.items():
        red.addSwitch(nombre, cls=SwitchBMv2, ruta_json=ruta_json,
                      puerto_thrift=sw['puerto_thrift'], id_dispositivo=sw['id_dispositivo'],
                      comandos=os.path.join(RAIZ, 'commands', f'{nombre}-commands.txt'))

    for (a, pa), (b, pb) in T.ENLACES:
        red.addLink(red.get(a), red.get(b), port1=pa, port2=pb)

    red.start()
    for nombre in T.HOSTS:
        configurar_host(red, nombre)
    return red


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument('--json', default=RUTA_JSON)
    parser.add_argument('--sin-cli', action='store_true')
    args = parser.parse_args()

    setLogLevel('info')
    red = armar_red(args.json)
    try:
        if not args.sin_cli:
            CLI(red)
    finally:
        red.stop()


if __name__ == '__main__':
    main()
