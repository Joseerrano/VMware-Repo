# Lab 2: Contadores y estadísticas de tráfico en P4

Switch IPv4 programado en P4 (`v1model`) que se ejecuta en BMv2 (`simple_switch`) y mide el tráfico
que pasa por él. Un controlador en Python lee las mediciones por Thrift y las imprime cada 5 segundos.
Se prueba en una red de Mininet con un switch y cuatro hosts.

## Qué hace el switch

- Lee las cabeceras Ethernet e IPv4 (parser).
- Reenvía con una tabla de rutas LPM (prefijo más largo), resta 1 al TTL, reescribe las MAC y
  recalcula el checksum de IPv4.
- Cuenta paquetes y bytes por flujo (IP origen + IP destino) con contadores directos.
- Cuenta paquetes y bytes por protocolo (TCP, UDP, ICMP y otros) con un contador global.
- Guarda el tamaño de los paquetes en registros: histograma por rangos, el mayor y el último.
- Detecta flujos elefante: acumula los bytes de cada flujo y, cuando pasan un umbral configurable
  (100 000 bytes por defecto), anota el flujo y marca sus paquetes con DSCP = 8.
- Descarta los paquetes que no son IPv4, los que traen el checksum mal, los que llegan con TTL 1 o
  menos y los que no tienen ruta (`default_action = drop()`).

## Estructura

```
lab2-counters/
├── p4/counters.p4              Programa P4 del switch
├── commands/s1-commands.txt    Control plane: rutas y MAC de s1
├── controller/controller.py    Instala los flujos y lee las estadísticas cada 5 s
├── topology/
│   ├── topo.py                 Datos de la topología (1 switch, 4 hosts)
│   └── network.py              Red de Mininet con BMv2
├── tests/
│   ├── traffic.py              Generador de tráfico con Scapy
│   └── run_tests.py            Prueba automática
├── Makefile                    build / run / controller / test / clean
├── build/                      Se genera al compilar
├── logs/                       Se genera al ejecutar
└── results/                    Resultado de la prueba automática
```

## Requisitos

- Linux con `p4c` (`p4c-bm2-ss`) y BMv2 (`simple_switch`, `simple_switch_CLI`).
- Mininet, Scapy e `iptables`.
- `iperf` opcional, es solo para una de las pruebas.

En Ubuntu, `p4lang-p4c` y `p4lang-bmv2` salen del repositorio de p4lang
(ver https://p4lang.github.io/p4c/getting_started.html)

```bash
source /etc/lsb-release                                 # p4c y BMv2
echo "deb http://download.opensuse.org/repositories/home:/p4lang/xUbuntu_${DISTRIB_RELEASE}/ /" | sudo tee /etc/apt/sources.list.d/home:p4lang.list
curl -fsSL https://download.opensuse.org/repositories/home:p4lang/xUbuntu_${DISTRIB_RELEASE}/Release.key | gpg --dearmor | sudo tee /etc/apt/trusted.gpg.d/home_p4lang.gpg > /dev/null
sudo apt update
sudo apt install p4lang-p4c p4lang-bmv2
```

El resto de dependencias se instalan por medio de:

```bash
sudo apt install mininet python3-scapy iptables iperf   # Otras dependencias
```

### Para comprobar si tienes los requisitos de este proyecto, ejecuta:

```bash
which p4c-bm2-ss simple_switch simple_switch_CLI
```

La terminal debería lanzar algo como:

```bash
/usr/bin/p4c-bm2-ss
/usr/bin/simple_switch
/usr/bin/simple_switch_CLI
```

## Topología

```
 h1 10.0.1.1 --1\          /3-- h3 10.0.3.3
                 +-- s1 --+
 h2 10.0.2.2 --2/          \4-- h4 10.0.4.4
```

Cada host está en su propia subred (`10.0.N.0/24`) con gateway `10.0.N.254`, y s1 hace de router.
Así todo el tráfico entre dos hosts pasa por s1 y queda medido.

## Cómo compilar

Desde `lab2-counters/`:

```bash
make build
```

Es lo mismo que:

```bash
mkdir -p build
p4c-bm2-ss --p4v 16 -o build/counters.json p4/counters.p4
```

## Cómo ejecutar

Se usan dos terminales.

```bash
# Terminal 1
sudo mn -c  # limpia restos de ejecuciones anteriores
make run
```

El script arranca s1, carga las tablas desde `commands/` y deja el prompt `mininet>`.
Para salir, escriba `exit`.

```bash
# Terminal 2, con la red de la terminal 1 ya levantada
make controller
```

El controlador instala los 12 flujos entre hosts, escribe el umbral de elefantes y imprime las
estadísticas cada 5 segundos, con la variación (Δ) desde la lectura anterior.

Opciones:

| Opción | Qué hace |
|---|---|
| `--umbral 50000` | Umbral de elefante en bytes (por defecto 100000) |
| `--intervalo 2` | Segundos entre lecturas (por defecto 5) |
| `--una-vez` | Una sola lectura y sale |
| `--depurar` | Muestra la salida cruda de `simple_switch_CLI` |
| `--puerto-thrift 9091` | Puerto Thrift del switch (por defecto 9091) |

## Pruebas

**1. Prueba automática**

```bash
make build
make test
```

Levanta la red, inyecta tráfico con cantidades exactas, calcula en Python lo que debería medir
el switch y lo compara con lo que lee el controlador. El resultado queda en `results/resultados.txt`.

| Tráfico | Paquetes | Bytes de payload |
|---|---|---|
| UDP h1 → h2 | 10 | 100 |
| TCP h1 → h3 | 5 | 200 |
| ICMP h2 → h4 | 8 | 56 |
| Otro (IP proto 47) h3 → h1 | 4 | 50 |
| UDP h4 → h1 (elefante) | 200 | 1000 |

Resultado esperado: `RESUMEN: TODAS LAS COMPARACIONES COINCIDEN`.
Se comparan los contadores por flujo, por protocolo, el histograma, el tamaño máximo, los flujos
elefante y los paquetes marcados. Para que solo cuente lo inyectado, la prueba silencia el tráfico
propio de los hosts con `iptables`.

**2. Contadores por protocolo y por flujo**

Con el controlador corriendo, dentro de `mininet>`:

```
h1 ping -c 5 10.0.3.3
```

Resultado esperado: en ICMP suben 10 paquetes (5 peticiones y 5 respuestas) y aparecen dos
flujos, `10.0.1.1 -> 10.0.3.3` y `10.0.3.3 -> 10.0.1.1`, con 5 paquetes cada uno.

**3. Tráfico controlado con Scapy**

```
h1 python3 tests/traffic_gen.py --interfaz h1-eth0 --origen 10.0.1.1 --destino 10.0.4.4 --mac-destino 00:aa:00:01:00:01 --protocolo tcp --tamanio 200 --cantidad 20
```

Resultado esperado: el flujo `10.0.1.1 -> 10.0.4.4` y el protocolo TCP suben exactamente 20 paquetes.
El generador usa `sendp`, así que no hay conexiones reales ni respuestas, y imprime cuántos
bytes mandó para comparar. Opciones de `traffic_gen.py`: `--protocolo` (`tcp`, `udp`, `icmp`, `otro`),
`--tamanio` (bytes de payload), `--cantidad` e `--intervalo`.

**4. Flujo elefante**

```
h2 iperf -s -u &
h1 iperf -c 10.0.2.2 -u -b 10M -t 10
```

Resultado esperado: con unos 12 MB enviados, el flujo `10.0.1.1 -> 10.0.2.2` pasa el umbral y
aparece como `ELEFANTE`. Sus paquetes salen con DSCP = 8 y se cuentan en "Paquetes marcados".
Con `iperf` también vuelve tráfico de respuesta, que se cuenta como otro flujo.

## Cómo está hecho el programa P4

El paquete pasa por seis etapas, en el orden que exige `v1model`:

1. `parsear`: parser de Ethernet e IPv4.
2. `verificar_checksum`: verifica el checksum de IPv4.
3. `ingreso`: mide y reenvía.
   - Si el paquete no es IPv4 o el checksum está mal, lo descarta.
   - Registra el tamaño: la acción `sumar_histograma` suma al rango que corresponde, y además se
     actualizan `max_tamanio` y `ult_tamanio`.
   - La acción `contar_protocolo` suma en `proto_counter` (0 = TCP, 1 = UDP, 2 = ICMP, 3 = otros).
   - La tabla `flow_stats` (llave: IP origen e IP destino) tiene el contador directo `flow_counter`.
     Si hay coincidencia, la acción `track_flow` guarda el número del flujo en los metadatos.
   - Si el flujo está registrado, `acumular_flujo` suma los bytes en `accum_bytes`. Al pasar el
     umbral de `elefante_umbral`, `marcar_elefante` activa `elefante_flag`, cambia
     `prioridad_paquete` a DSCP = 8 y cuenta el paquete en `elefante_marcado`.
   - Si el TTL es 1 o menos descarta; si no, la tabla `ipv4_lpm` elige el puerto con `ipv4_forward`.
4. `egreso`: tabla `src_mac`, acción `set_src_mac`.
5. `recalcular_checksum`: recalcula el checksum de IPv4, porque cambian el TTL y, en elefantes, la
   prioridad.
6. `desparsear`: arma el paquete de salida.

Se usan registros y no meters porque aquí hace falta acumular bytes y guardar tamaños, no clasificar
por velocidad. Además de `flow_counter`, los bytes se acumulan en `accum_bytes` porque un contador
directo no se puede leer desde el plano de datos.

La tabla `flow_stats` y el umbral los carga el controlador; las rutas y MAC de `ipv4_lpm` y `src_mac`
se escriben en `commands/s1-commands.txt`. Cada línea tiene la forma:

```
table_add <control>.<tabla> <acción> <qué buscar> => <datos de la acción>
```

Los bytes que se cuentan son los de la trama Ethernet recibida (con la cabecera Ethernet, sin FCS).
Se cuenta todo lo que llega como IPv4 válido, antes de descartar por TTL o por falta de ruta.
Solo se cuentan por flujo los 12 pares de hosts instalados; otras IP se cuentan por protocolo y en el
histograma, pero no por flujo.

## Solución de problemas

- Si Mininet queda colgado o falla al arrancar, ejecuta `sudo mn -c` y vuelve a intentar.
- Si el switch no arranca, revisa `logs/s1.log`; si las tablas no cargan, `logs/s1-cli.log`.
- Si falta `build/counters.json`, compila el programa P4 (ver "Cómo compilar").
- Si el controlador dice "No pude interpretar la salida del switch", ejecútalo con `--depurar`, mira
  cómo imprime tu versión de `simple_switch_CLI` y ajusta `RE_CONTADOR` y `RE_REGISTRO` en
  `controller.py`.
- Si los totales de `make test` no coinciden, revisa el aviso sobre `iptables` al inicio de la prueba:
  si los hosts generan tráfico propio, los contadores suben de más.

## Créditos

La firma del parser (parámetros y su orden) viene del esqueleto
`exercises/basic/basic.p4` de https://github.com/p4lang/tutorials.
Los estados, las tablas, las acciones y el resto del programa son propios.

