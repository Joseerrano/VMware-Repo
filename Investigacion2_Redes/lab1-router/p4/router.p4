/* Router IPv4 Estático

  La implementación de un router IPv4 funcional en IPv4, la parte de IPv6 es opcional según el enunciado y no se implementó.
    Funcionalidades que hay que aplicar segun el enunciado:
  -Parsing correcto de Ethernet, IPv4 y opcionalmente IPv6.  -Tabla de enrutamiento (LPM — Longest Prefix Match) configurada estáticamente desde el control plane.
  -Decremento del campo TTL en cada hop; descartar paquetes con TTL = 0.
  -Reescritura de direcciones MAC de origen y destino al reenviar.
  -Respuesta ICMP Time Exceeded al descartar por TTL agotado (opcional +10%).
  -Descarte de paquetes sin ruta (default drop).

 */

#include <core.p4>
#include <v1model.p4>

const bit<16> PAQUETE_IPV4 = 0x0800; //Sigue un paquete IPv4
const bit<8>  PROTOCOLO_ICMP = 1;
const bit<8>  ICMP_TIEMPO_EXCEDIDO = 11;  //tipo de mensaje "Time Exceeded"
const bit<8>  TTL_INICIAL = 64;           //TTL del paquete que genera el router
const bit<16> LARGO_RESPUESTA_ICMP = 56;  //20 (IPv4) + 8 (ICMP) + 20 (IPv4 original) + 8 (datos)

typedef bit<9> puerto_salida_t; //numero de puerto de salida, en BMv2 se usa de 9 bits
typedef bit<48> direccion_MAC_t; //direccion de 48 bits
typedef bit<32> direccion_ip4_t;

header ethernet_t {//van en el orden en el que aparecen en el paquete
    direccion_MAC_t direccion_MAC_destino;
    direccion_MAC_t direccion_MAC_origen;
    bit<16> tipo_protocolo;
}

header ipv4_t{//cabecera IPv4, mide 20 bytes, el orden es este:
    bit<4> version_actual;
    bit<4> largo_cabecera;
    bit<8> prioridad_paquete;
    bit<16> tamanio_total;
    bit<16> identificacion;
    bit<3> flags;
    bit<13> fragOffset; //si el paquete se dividió, dice en qué lugar colocarlo
    bit<8> ttl;
    bit<8> protocolo;
    bit<16> suma_verificacion;
    direccion_ip4_t ip_origen;
    direccion_ip4_t ip_destino;
}

//mensaje ICMP Time Exceeded es de 8 bytes
header icmp_t{
    bit<8> tipo;
    bit<8> codigo;
    bit<16> suma_verificacion;
    bit<32> sin_usar;
}

//primeros 8 bytes del contenido del paquete original
header datos_originales_t {
    bit<64> primeros_8_bytes;
}

struct headers{ //aca el programa guarda las cabeceras del paquete que está siendo procesado
    ethernet_t ethernet; //a quien se le entrega en el proximo salto
    ipv4_t ipv4; //a quien va dirigido de extremo a extremo
    icmp_t icmp;
    ipv4_t ipv4_original; //copia de la cabecera IPv4 del paquete que murió
    datos_originales_t datos_originales;
}

struct metadata{ //datos propios que el programa guarda mientras procesa un paquete
}

/*
    La firma del parser (parámetros y su orden) viene del esqueleto proveniente del tutorial de P4, incluido en los recursos que vienen en el enunciado: exercises/basic/basic.p4 de p4lang/tutorials.
    La funcion del parser es leer el paquete crudo, lo separa en cabeceras el cual este programa logra procesar.
    Cuando termina llena los headers con las cabeceras encontradas

    Parámetros:
     -paquete_entrante: es el paquete que acaba de recibir sin haber procesado. 
     -cabeceras: donde el parser va a guardar las cabeceras ya leidas, el out es porque el parser lo llena y despues lo devuelve.
     -datos_propios: metadata, datos propios del programa que se guardan mientras se procesa el paquete. Está vacía por ahora. Es inout porque entra y sale.
     -datos_switch: información que da el switch sobre el paquete, como el puerto por el que llegó. Es inout porque entra y sale tambien.
*/
parser analizador_paquete(packet_in paquete_entrante, out headers cabeceras, inout metadata datos_propios, inout standard_metadata_t datos_switch){
    state start{
        transition leer_ethernet;
    }

    state leer_ethernet{
        paquete_entrante.extract(cabeceras.ethernet);
        transition select(cabeceras.ethernet.tipo_protocolo){ //aqui depende del tipo de protocolo
            PAQUETE_IPV4: leer_ipv4;
            default: accept;
        }
    }

    state leer_ipv4 {
        paquete_entrante.extract(cabeceras.ipv4);
        //Si el TTL está agotado, hay que guardar los primeros 8 bytes para el ICMP
        transition select(cabeceras.ipv4.ttl){
            0: leer_datos_originales;
            1: leer_datos_originales;
            default: accept;
        }
    }

    state leer_datos_originales {
        paquete_entrante.extract(cabeceras.datos_originales);
        transition accept;
    }

}

/*
    En el ingreso del router se decide por dónde sale cada paquete.
    La tabla de rutas busca la IP de destino con LPM. Las entradas se configuran desde el control plane.
*/
control ingreso_router(inout headers cabeceras, inout metadata datos_propios, inout standard_metadata_t datos_switch){
    // Descarta el paquete
    action descartar(){
        mark_to_drop(datos_switch);
    }

    // Reenvía el paquete: elige el puerto de salida y pone la MAC de destino
    // del siguiente salto (el router o host al que se lo entrega)
    action reenviar(direccion_MAC_t mac_siguiente_salto, puerto_salida_t puerto){
        datos_switch.egress_spec = puerto;
        cabeceras.ethernet.direccion_MAC_destino = mac_siguiente_salto;
        cabeceras.ipv4.ttl = cabeceras.ipv4.ttl - 1; // cada router le resta 1 al TTL
    }

    // Convierte el paquete en un ICMP "Time Exceeded" y lo devuelve a quien lo envió
    action generar_tiempo_excedido(direccion_ip4_t ip_router){
        // El mensaje lleva adentro la cabecera IPv4 del paquete original
        cabeceras.ipv4_original = cabeceras.ipv4;

        // Cabecera ICMP (su checksum se calcula en calcular_checksum)
        cabeceras.icmp.setValid();
        cabeceras.icmp.tipo = ICMP_TIEMPO_EXCEDIDO;
        cabeceras.icmp.codigo = 0;
        cabeceras.icmp.suma_verificacion = 0;
        cabeceras.icmp.sin_usar = 0;

        // Nueva cabecera IPv4: de este router hacia quien envió el paquete original
        cabeceras.ipv4.largo_cabecera = 5;
        cabeceras.ipv4.prioridad_paquete = 0;
        cabeceras.ipv4.tamanio_total = LARGO_RESPUESTA_ICMP;
        cabeceras.ipv4.flags = 0;
        cabeceras.ipv4.fragOffset = 0;
        cabeceras.ipv4.ttl = TTL_INICIAL;
        cabeceras.ipv4.protocolo = PROTOCOLO_ICMP;
        cabeceras.ipv4.ip_destino = cabeceras.ipv4_original.ip_origen;
        cabeceras.ipv4.ip_origen = ip_router;

        // Ethernet: se devuelve a quien lo envió (la MAC de origen la pone salida_router)
        cabeceras.ethernet.direccion_MAC_destino = cabeceras.ethernet.direccion_MAC_origen;

        // Sale por el mismo puerto por el que entró
        datos_switch.egress_spec = datos_switch.ingress_port;
    }
    

    //en la tabla de rutas se busca la IP de destino por prefijo más largo (LPM).
    // Si no hay ruta, se descarta, default drop.
    table tabla_rutas{
        key = {
            cabeceras.ipv4.ip_destino: lpm;
        }
        actions = {
            reenviar;
            
            
            descartar;
        }
        size = 1024;
        default_action = descartar();
    }

    // IP del router en cada puerto, para usarla como origen del ICMP
    table tabla_ip_router{
        key = {
            datos_switch.ingress_port: exact;
        }
        actions = {
            generar_tiempo_excedido;
            descartar;
        }
        size = 64;
        default_action = descartar();
    }

    apply{
        if (cabeceras.ipv4.isValid()){
            // Si el TTL es 1 o menos, al restarle 1 llegaría a 0: se responde con ICMP
            if (cabeceras.ipv4.ttl > 1){
                tabla_rutas.apply();
            } else{
                tabla_ip_router.apply(); // TTL agotado: responde con ICMP Time Exceeded
            }
        } else{
            descartar(); // no es IPv4 (IPv6 no se implementó)
        }
    }
}

/*
    En la salida del router se pone la MAC de origen del paquete. Cada puerto del router tiene su propia MAC, que se configura desde
    el control plane. La tabla la busca según el puerto de salida.
*/
control salida_router(inout headers cabeceras, inout metadata datos_propios, inout standard_metadata_t datos_switch){

    //Pone la MAC del router como MAC de origen
    action poner_mac_origen(direccion_MAC_t mac_router){
        cabeceras.ethernet.direccion_MAC_origen = mac_router;
    }

    //Busca el puerto de salida y devuelve la MAC de ese puerto.
    //si el puerto no está en la tabla, el paquete se deja como está.
    table tabla_mac_origen{
        key = {
            datos_switch.egress_port: exact;
        }
        actions = {
            poner_mac_origen;
            NoAction;
        }
        size = 64;
        default_action = NoAction();
    }

    apply{
        if (cabeceras.ipv4.isValid()){
            tabla_mac_origen.apply();
        }
    }
}

/*
    Verificación del checksum de entrada. Este router no verifica el checksum de los paquetes que le llegan, así que el bloque queda vacío.
    Es obligatorio declararlo porque el switch lo pide.
*/
control verificar_checksum(inout headers cabeceras, inout metadata datos_propios){
    apply{ }
}

/*
    Recálculo de los checksums. Al restar 1 al TTL, el checksum de la cabecera IPv4 deja de ser correcto, así que se calcula de nuevo
    con todos los campos de la cabecera, menos el checksum mismo.
    También calcula el checksum del mensaje ICMP cuando el router lo genera.
*/
control calcular_checksum(inout headers cabeceras, inout metadata datos_propios){
    apply{
        update_checksum(
            cabeceras.ipv4.isValid(),
            {
                cabeceras.ipv4.version_actual,
                cabeceras.ipv4.largo_cabecera,
                cabeceras.ipv4.prioridad_paquete,
                cabeceras.ipv4.tamanio_total,
                cabeceras.ipv4.identificacion,
                cabeceras.ipv4.flags,
                cabeceras.ipv4.fragOffset,
                cabeceras.ipv4.ttl,
                cabeceras.ipv4.protocolo,
                cabeceras.ipv4.ip_origen,
                cabeceras.ipv4.ip_destino
            },
            cabeceras.ipv4.suma_verificacion,
            HashAlgorithm.csum16
        );
         //Checksum del mensaje ICMP: cubre el ICMP, la cabecera IPv4 original y los 8 bytes de datos
        update_checksum(
            cabeceras.icmp.isValid(),
            {
                cabeceras.icmp.tipo,
                cabeceras.icmp.codigo,
                cabeceras.icmp.sin_usar,
                cabeceras.ipv4_original.version_actual,
                cabeceras.ipv4_original.largo_cabecera,
                cabeceras.ipv4_original.prioridad_paquete,
                cabeceras.ipv4_original.tamanio_total,
                cabeceras.ipv4_original.identificacion,
                cabeceras.ipv4_original.flags,
                cabeceras.ipv4_original.fragOffset,
                cabeceras.ipv4_original.ttl,
                cabeceras.ipv4_original.protocolo,
                cabeceras.ipv4_original.suma_verificacion,
                cabeceras.ipv4_original.ip_origen,
                cabeceras.ipv4_original.ip_destino,
                cabeceras.datos_originales.primeros_8_bytes
            },
            cabeceras.icmp.suma_verificacion,
            HashAlgorithm.csum16
        );
    }
}

/*
    Deparser se encarga de armar el paquete de salida con las cabeceras que quedaron en cabeceras, en el mismo orden en que aparecen en el paquete.
    Solo escribe las cabeceras válidas, el resto del paquete se copia sin cambios.
*/
control deparser(packet_out paquete_saliente, in headers cabeceras){
    apply{
        paquete_saliente.emit(cabeceras.ethernet);
        paquete_saliente.emit(cabeceras.ipv4);
        paquete_saliente.emit(cabeceras.icmp);
        paquete_saliente.emit(cabeceras.ipv4_original);
        paquete_saliente.emit(cabeceras.datos_originales);
    }
}

/*
    Programa principal: une todas las etapas en el orden que exige el switch v1model: parser, verificación, ingreso, salida, cálculo del
    checksum y deparser.
*/
V1Switch(
    analizador_paquete(),//lee el paquete y llena las cabeceras
    verificar_checksum(), //verifica el checksum de entrada (vacío)
    ingreso_router(),//busca la ruta, resta TTL, pone MAC de destino
    salida_router(),//pone la MAC de origen
    calcular_checksum(),//recalcula el checksum de IPv4
    deparser() //arma el paquete de salida
)main;