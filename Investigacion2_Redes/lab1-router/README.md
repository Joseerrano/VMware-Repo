# Lab 1: Router IPv4 estático en P4

Router IPv4 programado en P4 (`v1model`) que se ejecuta en BMv2 (`simple_switch`).
Se prueba en una red de Mininet con tres routers y cuatro hosts.

## Qué hace el router

- Lee las cabeceras Ethernet e IPv4 (parser).
- Busca la IP de destino en una tabla de rutas con LPM (prefijo más largo).
  Las rutas se cargan desde el control plane con `simple_switch_CLI`.
- Resta 1 al TTL en cada salto y recalcula el checksum de IPv4.
- Reescribe la MAC de destino (siguiente salto) y la MAC de origen.
- Cuando el TTL se agota, responde al origen con un ICMP Time Exceeded (tipo 11), con su checksum
  (funcionalidad opcional).
- Descarta los paquetes sin ruta (`default_action = descartar()`) y los que no son IPv4.


## Estructura

```
lab1-router/
├── p4/router.p4            Programa P4 del router
├── commands/               Control plane: entradas de las tablas de cada router
│   ├── s1-commands.txt
│   ├── s2-commands.txt
│   └── s3-commands.txt
├── topology.py             Red de Mininet (3 routers, 4 hosts)
├── tests/pruebas_ttl.py    Prueba del TTL con Scapy
├── build/                  Se genera al compilar
└── logs/                   Se genera al ejecutar
```

## Requisitos

- Linux con `p4c` (`p4c-bm2-ss`) y BMv2 (`simple_switch`, `simple_switch_CLI`).
- Mininet y Scapy.
- `traceroute` opcional, es solo para una de las pruebas.

En Ubuntu, `p4lang-p4c` y `p4lang-bmv2` salen del repositorio de p4lang
(ver https://p4lang.github.io/p4c/getting_started.html) y el resto con:

```bash
sudo apt install mininet python3-scapy traceroute
```

## Cómo compilar

Desde `lab1-router/`:

```bash
mkdir -p build
p4c-bm2-ss --std p4-16 -o build/router.json p4/router.p4
```

## Cómo ejecutar

```bash
sudo mn -c  #limpia restos de ejecuciones anteriores
sudo python3 topology.py
```

El script arranca los tres routers, carga las tablas desde `commands/` y deja el
prompt `mininet>`. Para salir, escriba `exit`.

## Pruebas

Dentro de `mininet>`, un comando a la vez.

**1. Conectividad entre todos los hosts**

```
pingall
```

Resultado esperado: `0% dropped (12/12 received)`.

**2. Descarte de paquetes sin ruta**

```
h1 ping -c 3 10.0.9.9
```

Resultado esperado: `100% packet loss`. La red `10.0.9.0/24` no está en ninguna tabla.

**3. TTL**

```
h1 ping -c 1 h2
h1 ping -c 1 h4
```

El ping responde con TTL 63 (un router en el camino) y TTL 62 (dos routers).

Prueba con Scapy, que envía un ICMP con el TTL indicado y muestra la respuesta:

```
h1 python3 tests/pruebas_ttl.py 10.0.4.4 64
h1 python3 tests/pruebas_ttl.py 10.0.4.4 3
h1 python3 tests/pruebas_ttl.py 10.0.4.4 2
h1 python3 tests/pruebas_ttl.py 10.0.4.4 1
```

| TTL enviado | Resultado esperado |
| 64 | Respuesta de 10.0.4.4 con TTL 62 |
| 3 | Respuesta de 10.0.4.4 con TTL 62 |
| 2 | Respuesta de 10.0.13.2 con TTL 63 (ICMP Time Exceeded de s3) |
| 1 | Respuesta de 10.0.1.254 con TTL 64 (ICMP Time Exceeded de s1) |

Con TTL 3 el paquete atraviesa los dos routers y llega a h4. Con TTL 2 o menos se agota en el
camino, y el router donde se agota responde con un ICMP Time Exceeded.
El aviso `Mac address to reach destination not found. Using broadcast` lo imprime
Scapy porque el router no responde ARP. No afecta a la prueba.

**4. ICMP Time Exceeded con traceroute**

```
h1 traceroute -n 10.0.4.4
```

Resultado esperado: tres saltos, `10.0.1.254` (s1), `10.0.13.2` (s3) y `10.0.4.4` (h4).
`traceroute` envía paquetes con TTL creciente, así que usa justamente los ICMP que genera el router.

## Cómo está hecho el programa P4

El paquete pasa por seis etapas, en el orden que exige `v1model`:

1. `analizador_paquete`: parser de Ethernet e IPv4. Si el TTL está agotado, guarda también
   los primeros 8 bytes del contenido para el ICMP.
2. `verificar_checksum`: vacío (no se verifica el checksum de entrada).
3. `ingreso_router`: tabla `tabla_rutas` (LPM), acciones `reenviar` y `descartar`.
   Si el TTL se agota, usa la tabla `tabla_ip_router` y la acción `generar_tiempo_excedido`,
   que convierte el paquete en un ICMP Time Exceeded y lo devuelve por el puerto de entrada.
4. `salida_router`: tabla `tabla_mac_origen`, acción `poner_mac_origen`.
5. `calcular_checksum`: recalcula el checksum de IPv4 y el de ICMP.
6. `deparser`: arma el paquete de salida.

El mensaje ICMP lleva: Ethernet, IPv4 nuevo (del router al origen), ICMP tipo 11,
la cabecera IPv4 original y los primeros 8 bytes del contenido original.

Las entradas de las tablas se escriben en `commands/sN-commands.txt`. Cada línea tiene la forma:

```
table_add <control>.<tabla> <acción> <qué buscar> => <datos de la acción>
```

Además de las rutas y las MAC, cada router tiene su IP por puerto (`tabla_ip_router`),
que se usa como IP de origen del ICMP.

## Solución de problemas

- Si Mininet queda colgado o falla al arrancar, ejecuta `sudo mn -c` y vuelve a intentar.
- Si un router no arranca, revisa `logs/sN.log`.
- Si falta `build/router.json`, compila el programa P4 (ver "Cómo compilar").
- Si `traceroute` no se encuentra, instálalo con `sudo apt install traceroute`.

## Créditos

La firma del parser (parámetros y su orden) viene del esqueleto
`exercises/basic/basic.p4` de https://github.com/p4lang/tutorials.
Los estados, las tablas, las acciones y el resto del programa son propios.