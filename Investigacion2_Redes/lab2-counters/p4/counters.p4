/*
 * Implementación 2: Contadores y estadísticas de tráfico en P4_16
 *
 * El switch reenvía paquetes IPv4 y mide el tráfico que pasa por él:
 *   1. Contadores directos por flujo (IP origen + IP destino) -> flow_counter
 *   2. Contadores globales por protocolo (TCP/UDP/ICMP/otros) -> proto_counter
 *   3. Registros con el tamaño de los paquetes                 -> histograma, max_tamanio, ult_tamanio
 *   4. Detección de flujos elefante por umbral de bytes        -> accum_bytes, elefante_*
 *
 * Todo esto se hace en el plano de datos. El controlador (controller.py) solo
 * lee e imprime los resultados cada 5 segundos.
 */

#include <core.p4>
#include <v1model.p4>

const bit<16> TYPE_IPV4 = 0x0800;

// Máximo de flujos que seguimos para detectar elefantes
const bit<32> MAX_FLOWS = 64;

// Los paquetes de flujos elefante se marcan con DSCP = 8 (0b001000).
// El campo tiene 8 bits (DSCP de 6 + ECN de 2), entonces 8 << 2 = 0x20
const bit<8> ELEPHANT_DIFFSERV = 0x20;

/* =============================== HEADERS  =============================== */

header ethernet_t {
    bit<48> direccion_MAC_destino;
    bit<48> direccion_MAC_origen;
    bit<16> tipo_protocolo;
}

header ipv4_t {
    bit<4>  version_actual;
    bit<4>  largo_cabecera;
    bit<8>  prioridad_paquete;
    bit<16> tamanio_total;
    bit<16> identificacion;
    bit<3>  flags;
    bit<13> fragOffset;
    bit<8>  ttl;
    bit<8>  protocolo;
    bit<16> suma_verificacion;
    bit<32> ip_origen;
    bit<32> ip_destino;
}

// Variables que viajan con el paquete dentro del switch
struct metadata {
    bit<1> tracked;    // 1 si el flujo está en la tabla flow_stats
    bit<32> flow_id;    // número del flujo, lo asigna el controlador
    bit<64> acumulado;  // bytes acumulados del flujo hasta este paquete
}

struct headers {
    ethernet_t ethernet;
    ipv4_t     ipv4;
}

/* =============================== PARSER  ================================ */

parser parsear(packet_in paquete,
               out headers hdr,
               inout metadata meta,
               inout standard_metadata_t standard_metadata) {

    // P4 exige que el estado inicial se llame "start"
    state start {
        transition parsear_ethernet;
    }

    state parsear_ethernet {
        paquete.extract(hdr.ethernet);
        transition select(hdr.ethernet.tipo_protocolo) {
            TYPE_IPV4: parsear_ipv4;
            default:   accept;
        }
    }

    state parsear_ipv4 {
        paquete.extract(hdr.ipv4);
        transition accept;
    }
}

/* ===================== CHECKSUM VERIFICATION  ====================== */

control verificar_checksum(inout headers hdr, inout metadata meta) {
    apply {
        verify_checksum(
            hdr.ipv4.isValid() && hdr.ipv4.largo_cabecera == 5,
            { hdr.ipv4.version_actual, hdr.ipv4.largo_cabecera, hdr.ipv4.prioridad_paquete,
              hdr.ipv4.tamanio_total, hdr.ipv4.identificacion, hdr.ipv4.flags,
              hdr.ipv4.fragOffset, hdr.ipv4.ttl, hdr.ipv4.protocolo,
              hdr.ipv4.ip_origen, hdr.ipv4.ip_destino },
            hdr.ipv4.suma_verificacion,
            HashAlgorithm.csum16);
    }
}

/* ===================== INGRESS PROCESSING  ====================== */

control ingreso(inout headers hdr,
                inout metadata meta,
                inout standard_metadata_t standard_metadata) {

    // 1. Contador directo: va pegado a la tabla flow_stats y cuenta paquetes
    //    y bytes de cada entrada cada vez que un paquete coincide con ella
    direct_counter(CounterType.packets_and_bytes) flow_counter;

    // 2. Contador global, índices: 0 = TCP, 1 = UDP, 2 = ICMP, 3 = otros
    counter(4, CounterType.packets_and_bytes) proto_counter;

    // 3. Registros de tamaño de paquetes
    //    histograma: [0] <=128 B   [1] 129-512 B   [2] 513-1024 B   [3] >1024 B
    register<bit<32>>(4) histograma;
    register<bit<32>>(1) max_tamanio;
    register<bit<32>>(1) ult_tamanio;

    // 4. Elefantes
    //    accum_bytes: bytes acumulados por flujo (un contador directo no se puede
    //                 leer desde el plano de datos, por eso se usa un registro)
    //    elefante_umbral: umbral en bytes que escribe el controlador (0 = apagado)
    //    elefante_flag: 1 si el flujo ya superó el umbral
    //    elefante_marcado: paquetes y bytes marcados como elefante
    register<bit<64>>(MAX_FLOWS) accum_bytes;
    register<bit<64>>(1)         elefante_umbral;
    register<bit<32>>(MAX_FLOWS) elefante_flag;
    counter(1, CounterType.packets_and_bytes) elefante_marcado;

    /* ---- acciones de medición ---- */

    action contar_protocolo(bit<32> indice) {
        proto_counter.count(indice);
    }

    action sumar_histograma(bit<32> posicion) {
        bit<32> actual;
        histograma.read(actual, posicion);
        histograma.write(posicion, actual + 1);
    }

    action acumular_flujo() {
        bit<64> acc;
        accum_bytes.read(acc, meta.flow_id);
        acc = acc + (bit<64>) standard_metadata.packet_length;
        accum_bytes.write(meta.flow_id, acc);
        meta.acumulado = acc;
    }

    action marcar_elefante() {
        elefante_flag.write(meta.flow_id, 1);
        hdr.ipv4.prioridad_paquete = ELEPHANT_DIFFSERV;
        elefante_marcado.count(0);
    }

    // Guarda el número del flujo en los metadatos
    action track_flow(bit<32> id) {
        meta.tracked = 1;
        meta.flow_id = id;
    }

    // La llave es (IP origen, IP destino). El controlador instala una entrada por flujo
    table flow_stats {
        key = {
            hdr.ipv4.ip_origen:  exact;
            hdr.ipv4.ip_destino: exact;
        }
        actions = { track_flow; NoAction; }
        counters = flow_counter;
        size = 64;
        default_action = NoAction();
    }

    /* ---- reenvío ---- */

    action drop() {
        mark_to_drop(standard_metadata);
    }

    action ipv4_forward(bit<48> direccion_MAC_destino, bit<9> port) {
        standard_metadata.egress_spec = port;
        hdr.ethernet.direccion_MAC_destino = direccion_MAC_destino;
        hdr.ipv4.ttl = hdr.ipv4.ttl - 1;
    }

    table ipv4_lpm {
        key = { hdr.ipv4.ip_destino: lpm; }
        actions = { ipv4_forward; drop; NoAction; }
        size = 1024;
        default_action = drop();
    }

    apply {
        meta.tracked = 0;
        meta.flow_id = 0;
        meta.acumulado = 0;

        // Se descarta si no es IPv4 o si el checksum está mal
        if (!hdr.ipv4.isValid() || standard_metadata.checksum_error == 1) {
            drop();
            return;
        }

        // Tamaño de la trama Ethernet recibida
        bit<32> len = standard_metadata.packet_length;

        // Registros de tamaño
        if (len <= 128) {
            sumar_histograma(0);
        } else if (len <= 512) {
            sumar_histograma(1);
        } else if (len <= 1024) {
            sumar_histograma(2);
        } else {
            sumar_histograma(3);
        }

        bit<32> mas_grande;
        max_tamanio.read(mas_grande, 0);
        if (len > mas_grande) {
            max_tamanio.write(0, len);
        }
        ult_tamanio.write(0, len);

        // Contador por protocolo (3 = otros)
        if (hdr.ipv4.protocolo == 1) {
            contar_protocolo(2);
        } else if (hdr.ipv4.protocolo == 6) {
            contar_protocolo(0);
        } else if (hdr.ipv4.protocolo == 17) {
            contar_protocolo(1);
        } else {
            contar_protocolo(3);
        }

        // Contador directo por flujo (se incrementa solo si hay coincidencia)
        flow_stats.apply();

        // Detección de flujo elefante
        if (meta.tracked == 1) {
            acumular_flujo();

            bit<64> threshold;
            elefante_umbral.read(threshold, 0);
            if (threshold != 0 && meta.acumulado >= threshold) {
                marcar_elefante();
            }
        }

        // Reenvío
        if (hdr.ipv4.ttl <= 1) {
            drop();
            return;
        }
        ipv4_lpm.apply();
    }
}

/* ====================== EGRESS PROCESSING  ====================== */

control egreso(inout headers hdr,
               inout metadata meta,
               inout standard_metadata_t standard_metadata) {

    action set_src_mac(bit<48> direccion_MAC_origen) {
        hdr.ethernet.direccion_MAC_origen = direccion_MAC_origen;
    }

    table src_mac {
        key = { standard_metadata.egress_port: exact; }
        actions = { set_src_mac; NoAction; }
        size = 64;
        default_action = NoAction();
    }

    apply {
        if (hdr.ipv4.isValid()) {
            src_mac.apply();
        }
    }
}

/* ====================== CHECKSUM COMPUTATION ====================== */

control recalcular_checksum(inout headers hdr, inout metadata meta) {
    // Se recalcula porque cambian el ttl y la prioridad (en elefantes)
    apply {
        update_checksum(
            hdr.ipv4.isValid() && hdr.ipv4.largo_cabecera == 5,
            { hdr.ipv4.version_actual, hdr.ipv4.largo_cabecera, hdr.ipv4.prioridad_paquete,
              hdr.ipv4.tamanio_total, hdr.ipv4.identificacion, hdr.ipv4.flags,
              hdr.ipv4.fragOffset, hdr.ipv4.ttl, hdr.ipv4.protocolo,
              hdr.ipv4.ip_origen, hdr.ipv4.ip_destino },
            hdr.ipv4.suma_verificacion,
            HashAlgorithm.csum16);
    }
}

/* ============================== DEPARSER ============================== */

control desparsear(packet_out paquete, in headers hdr) {
    apply {
        paquete.emit(hdr.ethernet);
        paquete.emit(hdr.ipv4);
    }
}

V1Switch(
    parsear(),
    verificar_checksum(),
    ingreso(),
    egreso(),
    recalcular_checksum(),
    desparsear()
) main;
