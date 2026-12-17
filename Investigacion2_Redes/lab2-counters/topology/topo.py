r"""Topología del Lab 2: un switch P4 (s1) y 4 hosts.

Cada host está en su propia subred (10.0.N.0/24) y el switch hace de router IPv4
"""

SWITCHES = {
    's1': {'puerto_thrift': 9091, 'id_dispositivo': 1},
}

HOSTS = {
    'h1': {'ip': '10.0.1.1', 'prefijo': 24, 'gw': '10.0.1.254', 'switch': 's1', 'puerto': 1},
    'h2': {'ip': '10.0.2.2', 'prefijo': 24, 'gw': '10.0.2.254', 'switch': 's1', 'puerto': 2},
    'h3': {'ip': '10.0.3.3', 'prefijo': 24, 'gw': '10.0.3.254', 'switch': 's1', 'puerto': 3},
    'h4': {'ip': '10.0.4.4', 'prefijo': 24, 'gw': '10.0.4.254', 'switch': 's1', 'puerto': 4},
}

# ((nodo, puerto), (nodo, puerto)). En los hosts el puerto es None
ENLACES = [
    (('h1', None), ('s1', 1)),
    (('h2', None), ('s1', 2)),
    (('h3', None), ('s1', 3)),
    (('h4', None), ('s1', 4)),
]


def mac_host(h):
    # h1 -> 00:00:00:00:01:01
    n = int(h[1:])
    return '00:00:00:00:%02x:%02x' % (n, n)


def mac_router(sw, puerto):
    # s1, 3 -> 00:aa:00:01:00:03
    return '00:aa:00:%02x:00:%02x' % (int(sw[1:]), puerto)


def mac_gw(h):
    # La MAC del gateway es la interfaz del switch que mira al host
    return mac_router(HOSTS[h]['switch'], HOSTS[h]['puerto'])
