#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <chrono>
#include <random>
#include <queue>
#include <cctype>
#include <unordered_map>
#include <iomanip>

#include "lector/Lector.hpp"
#include "grafo/Grafo.hpp"
#include "usuarios/Usuario.hpp"
#include "usuarios/Solicitud.hpp"
#include "algoritmos/Asterisco.hpp"
#include "algoritmos/Dijkstra.hpp"
#include "algoritmos/FloydWarshall.hpp"
#include "lector/Perturbar.hpp"

/**
   Ejemplo de ejecución con Perez Zeledón (Pz):
   make clean
   make
   ./main datasets/vertices_aristas/Pz_vertices.csv 1879 \
        datasets/vertices_aristas/Pz_edges.csv 2297 \
        datasets/usuarios_solicitudes/Pz_users.csv 50 \
        datasets/usuarios_solicitudes/Pz_requests.csv 50

    Ejemplo de ejecución con Grecia (Gr):
    make clean
    make
    ./main datasets/vertices_aristas/Gr_vertices.csv 291 \
        datasets/vertices_aristas/Gr_edges.csv 371 \
        datasets/usuarios_solicitudes/Gr_users.csv 10 \
        datasets/usuarios_solicitudes/Gr_requests.csv 8

   Ejemplo de ejecución con Heredia (He):
   make clean
   make
   ./main datasets/vertices_aristas/He_vertices.csv 6086 \
        datasets/vertices_aristas/He_edges.csv 7425 \
        datasets/usuarios_solicitudes/He_users.csv 300 \
        datasets/usuarios_solicitudes/He_requests.csv 250
    
   Ejemplo con San José (Sj):
   make clean
   make
   ./main datasets/vertices_aristas/Sj_vertices.csv 14831 \
        datasets/vertices_aristas/Sj_edges.csv 18875 \
        datasets/usuarios_solicitudes/Sj_users.csv 400 \
        datasets/usuarios_solicitudes/Sj_requests.csv 400
*/

/** Mini objeto que compara el nivel de prioridad entre dos solicitudes.
 * Implementado debido a que la priority_queue ocupa un objeto que sirva de Comparador. 
 * 
 * @param a Primera solicitud.
 * @param b Segunda solicitud.
 * @return a.prioridad < b.prioridad (False: a >= b, True: a < b)
*/
struct Comparador {
    bool operator() (const Solicitud& a, const Solicitud& b) const {
        return a.getNivelPrioridad() < b.getNivelPrioridad();
    }
};

/** Conjunto de estadísticas para reportar resultados. */
struct Estadísticas {
    double minTEV;                //  Menor TEV (Tiempo Estimado de Viaje) encontrado
    double maxTEV;                //  Mayor TEV (Tiempo Estimado de Viaje) encontrado
    double minTTV;                //  Menor TTV (Tiempo Teórico de Viaje) encontrado
    double maxTTV;                //  Mayor TTV (Tiempo Teórico de Viaje) encontrado
    std::vector<double> TEVs;     //  Contenedor de los TEV generados
    std::vector<double> TTVs;     //  Contenedor de los TTV generados
    double promTEV;               //  Promedio de los TEV generados
    double promTTV;               //  Promedio de los TTV generados
    double maxDif_TEV_TTV;        //  Mayor diferencia TEV - TTV encontrada
    double min_tiempo;            //  Tiempo mínimo que tardó el algoritmo en calcular una ruta
    double max_tiempo;            //  Tiempo máximo que tardó el algoritmo en calcular una ruta
    std::vector<double> tiempos;  //  Tiempo promedio del algoritmo en calcular todas las rutas 
    int min_trayectos;            //  Mínimo de aristas encontradas en una ruta
    int max_trayectos;            //  Máximo de aristas encontradas en una ruta
    double tiempoP1;              //  Tiempo que tardó el algoritmo en atender todas las solicitudes Prioridad 1
    double tiempoP2;              //  Tiempo que tardó el algoritmo en atender todas las solicitudes Prioridad 2
    double tiempoP3;              //  Tiempo que tardó el algoritmo en atender todas las solicitudes Prioridad 3
};

/** Resetear las estadísticas */
void reset_estadisticas(Estadísticas& estats) {
    estats.minTEV = -1;
    estats.maxTEV = -1.0;
    estats.minTTV = -1;
    estats.maxTTV = -1.0;
    estats.TEVs.clear();
    estats.TTVs.clear();
    estats.promTEV = 0.0;
    estats.promTTV = 0.0;
    estats.maxDif_TEV_TTV = -1.0;
    estats.min_tiempo = -1.0;
    estats.max_tiempo = -1.0;
    estats.tiempos.clear();
    estats.min_trayectos = -1;
    estats.max_trayectos = -1;
    estats.tiempoP1 = 0.0;
    estats.tiempoP2 = 0.0;
    estats.tiempoP3 = 0.0;
}

/** Actualizar estadísticas */
using Reloj = std::chrono::time_point<std::chrono::steady_clock>;
void act_estadisticas(Estadísticas& estats, Ruta ruta, double tiempo, double TEV, double TTV, int prior) {
    // No hubo ruta, no actualizar estadísticas
    if (ruta.getRutaSeguida().empty()) return;
    
    // Si son los primeros datos en ingresar, se suplantan por las inicializaciones (-1)
    if (estats.minTEV == -1.0) {
        estats.minTEV = estats.maxTEV = TEV;
        estats.minTTV = estats.maxTTV = TTV;
        estats.min_tiempo = estats.max_tiempo = tiempo;
        estats.min_trayectos = estats.max_trayectos = (int)ruta.getRutaSeguida().size();
    }

    if (TEV < estats.minTEV) {
        estats.minTEV = TEV;
        estats.minTTV = TTV;
    }

    if (TEV > estats.maxTEV) {
        estats.maxTEV = TEV;
        estats.maxTTV = TTV;
    }

    estats.TEVs.push_back(TEV);
    estats.TTVs.push_back(TTV);

    estats.min_tiempo = std::min(estats.min_tiempo, tiempo);
    estats.max_tiempo = std::max(estats.max_tiempo, tiempo);
    estats.tiempos.push_back(tiempo);
    
    estats.min_trayectos = std::min(estats.min_trayectos, (int)ruta.getRutaSeguida().size());
    estats.max_trayectos = std::max(estats.max_trayectos, (int)ruta.getRutaSeguida().size());

    switch (prior) {
        case 1:
            estats.tiempoP1 += tiempo;
            estats.tiempoP2 += tiempo;
            estats.tiempoP3 += tiempo;
            break;
        case 2:
            estats.tiempoP2 += tiempo;
            estats.tiempoP3 += tiempo;
            break;
        case 3:
            estats.tiempoP3 += tiempo;
            break;
    }
}

using Caminos_Y_Predecesores = std::pair<std::vector<std::vector<double>>, std::vector<std::vector<int>>>;

bool bienvenida_programa(int& simulaciones) {
    std::cout << "===================== BIENVENIDO AL PROGRAMA ===========================" << std::endl;
    char respuesta;

    std::cout << "¿Quieres realizar una simulación? (Y/N): ";
    std::cin >> respuesta;

    if (std::tolower(respuesta) != 'y') return false;

    std::cout << "¿Cuántas veces quieres ejecutar la simulación? ";
    std::cin >> simulaciones;

    return true;
}

bool activar_o_no_programa(int& simulaciones) {
    char respuesta;

    std::cout << "¿Quieres realizar la simulación de nuevo? (Y/N): ";
    std::cin >> respuesta;

    if (std::tolower(respuesta) != 'y') return false;

    std::cout << "¿Cuántas veces quieres ejecutar la simulación? ";
    std::cin >> simulaciones;

    return true;
}

void reportar_resultados(Estadísticas& estats, int simulacion, double tiempo_total, int reutilizaciones, std::string tipo_algoritmo) {
    std::cout << "[SIMULACIÓN " << simulacion + 1 << "] REPORTE DE RESULTADOS DEL ALGORITMO " << tipo_algoritmo 
        << std::string('=', 30) << std::endl;

    std::cout << "   Ruta con menor TEV:           " << std::fixed << std::setprecision(3) << estats.minTEV 
        << " | TTV asociado: " << std::fixed << std::setprecision(3) << estats.minTTV << std::endl;
    std::cout << "   Ruta con mayor TEV:           " << std::fixed << std::setprecision(3) << estats.maxTEV 
        << " | TTV asociado: " << std::fixed << std::setprecision(3) << estats.maxTTV << std::endl;
    
    double promedioTEVs = 0.0; 
    double promedioTTVs = 0.0;
        for (size_t i = 0; i < estats.TEVs.size(); i++) {
            promedioTEVs += estats.TEVs[i];
            promedioTTVs += estats.TTVs[i];
        }
    promedioTEVs = promedioTEVs / (double)estats.TEVs.size();
    promedioTTVs = promedioTTVs / (double)estats.TTVs.size();
    std::cout << "   Promedio TEVs:                " << std::fixed << std::setprecision(3) << promedioTEVs 
        << " | TTV asociado: " << std::fixed << std::setprecision(3) << promedioTTVs << std::endl;

    double mayor_dif = 0.0;
    for (size_t i = 0; i < estats.TEVs.size(); i++)
        mayor_dif = std::max(mayor_dif, std::abs((estats.TEVs[i] - estats.TTVs[i])));
    std::cout << "   Mayor diferencia (TTV - TEV): " << std::fixed << std::setprecision(3) << mayor_dif << std::endl;

    std::cout << "   Tiempo máx en calcul. 1 ruta: " << std::fixed << std::setprecision(3) << estats.max_tiempo << std::endl;
    std::cout << "   Tiempo mín en calcul. 1 ruta: " << std::fixed << std::setprecision(3) << estats.min_tiempo << std::endl;

    double tiempo_prom = 0.0;
    for (size_t i = 0; i < estats.tiempos.size(); i++)
        tiempo_prom += estats.tiempos[i];
    tiempo_prom = tiempo_prom / (double)estats.tiempos.size();
    std::cout << "   Tiempo prom en calcul. rutas: " << std::fixed << std::setprecision(3) << tiempo_prom << " milisegundos" << std::endl;

    std::cout << "   Reutilizaciones:              " << std::fixed << std::setprecision(3) << reutilizaciones << std::endl;

    std::cout << "   Mayor trayecto (+ aristas):   " << std::fixed << std::setprecision(3) << estats.max_trayectos << std::endl;
    std::cout << "   Menor trayecto (- aristas):   " << std::fixed << std::setprecision(3) << estats.min_trayectos << std::endl;

    std::cout << "   Tiempo de ejecución total:    " << std::fixed << std::setprecision(3) << tiempo_total << " milisegundos" << std::endl;
    std::cout << "   Tiempo en solicitudes Niv P1: " << std::fixed << std::setprecision(3) << estats.tiempoP1 << " milisegundos" << std::endl;
    std::cout << "   Tiempo en solicitudes Niv P2: " << std::fixed << std::setprecision(3) << estats.tiempoP2 << " milisegundos" << std::endl;
    std::cout << "   Tiempo en solicitudes Niv P3: " << std::fixed << std::setprecision(3) << estats.tiempoP3 << " milisegundos" << std::endl;
}

/** Función que actualiza las estadísticas */
/*void actualizar_estadisticas(Estadísticas& estats) {

}*/

using datos = std::unordered_map<std::string, std::vector<double>>;

// Estructura global de datos del archivo de entrada
datos datos_vertices, datos_aristas, datos_usuarios, datos_solicitudes;

int main(int argc, char* argv[]) {
    // MÓDULO 0: Argumentos de la terminal para el mapa y rutas deseadas
    if (argc != 9) {
        std::cerr << std::string(72, '=') 
        << "\nERROR: La cantidad de argumentos ingresados [" << argc << "] para ejecutar el programa deben ser 9\n"  \
        << "Uso: ./main <Archivo de vértices> <Cantidad de vértices> <Archivo de aristas> <Cantidad de aristas> \n" \
        << "     <Archivo de usuarios> <Cantidad de usuarios> <Archivo de solicitudes> <Cantidad máxima de solicitudes>\n" \
        << "Ejemplo: ./main Gr_vertices.csv 291 Gr_edges.csv 371 Gr_users.csv 10 Gr_requests.csv 8" \
        << std::string(72, '=') << std::endl;
        return EXIT_SUCCESS;
    }

    std::string archivo_vertices = argv[1]; std::string archivo_aristas = argv[3];
    std::string archivo_usuarios = argv[5]; std::string archivo_solicitudes = argv[7];

    int cantidad_vertices = std::stoi(argv[2]); int cantidad_aristas = std::stoi(argv[4]);
    int cantidad_usuarios = std::stoi(argv[6]); int maximo_solicitudes = std::stoi(argv[8]);

    // MÓDULO 1: Lectura de archivos de entrada
    Lector lector;
    datos vertices = lector.leerArchivo(archivo_vertices, "vertices");
    datos aristas  = lector.leerArchivo(archivo_aristas, "aristas");
    datos usuarios = lector.leerArchivo(archivo_usuarios, "usuarios");
    datos solicitudes = lector.leerArchivo(archivo_solicitudes, "solicitudes");

    /*for (const auto& columna : solicitudes) {
        std::cout << "Columna: [" << columna.first 
              << "] tamaño: " << columna.second.size() << std::endl;
    }*/

    // MÓDULO 2: Construcción del grafo a partir de los datos de entrada
    Grafo grafo;
    
    // Recolección de atributos, creación y agregado de vértices
    for (int i = 0; i < cantidad_vertices; i++) {
        int id = static_cast<int> (vertices["id"][i]);
        double coordenada_X = vertices["longitude"][i];
        double coordenada_Y = vertices["latitude"][i];

        Vertice vertice(id, coordenada_X, coordenada_Y);
        grafo.agregarVertice(vertice);
    }

    // Recolección de atributos, creación y agregado de aristas
    for (int i = 0; i < cantidad_aristas; i++) {
        int id_origen  = static_cast<int> (aristas["id_origin"][i]);
        int id_destino = static_cast<int> (aristas["id_destination"][i]);
        double distancia  = aristas["distance"][i];
        int lim_velocidad = static_cast<int> (aristas["speed_limit"][i]);
        int direccion_via = static_cast<int> (aristas["traffic_way"][i]);

        Arista arista(id_origen, id_destino, distancia, lim_velocidad, 10.0, direccion_via);
        grafo.agregarArista(arista);
    }

    // Recolección de atributos, creación y agregado de usuarios
    std::unordered_map<int, Usuario> contenedor_usuarios;
    for (int i = 0; i < cantidad_usuarios; i++) {
        int id    = static_cast<int> (usuarios["user_id"][i]);
        int prior = static_cast<int> (usuarios["priority"][i]);
        
        std::unordered_map<int, std::string> nombres = lector.getNombres_usuarios();
        std::string nombre = nombres.at(id);

        Usuario usuario(id, nombre, prior);
        contenedor_usuarios[id] = usuario;
    }

    // Recolección de atributos, creación y agregado de solicitudes
    /*std::cout << "user_id: " << solicitudes["user_id"].size() << std::endl;
    std::cout << "origin_id: " << solicitudes["origin_id"].size() << std::endl;
    std::cout << "target_id: " << solicitudes["target_id"].size() << std::endl;*/

    std::unordered_map<int, Solicitud> contenedor_solis;
    for (int i = 0; i < solicitudes["user_id"].size(); i++) {
        int id    = static_cast<int> (solicitudes["user_id"][i]);
        int orig  = static_cast<int> (solicitudes["origin_id"][i]);
        int dest  = static_cast<int> (solicitudes["target_id"][i]);
        int prior = contenedor_usuarios.at(id).getNivelPrioridad();

        Solicitud solicitud(id, orig, dest, prior);
        contenedor_solis[id] = solicitud;
    }

    // priority_queue para ordenar las solicitudes por nivel de prioridad
    std::priority_queue<Solicitud, std::vector<Solicitud>, Comparador> cola_solis;
    
    // par = std::unordered_map<int, Solicitud>::iterator it = contenedor_solis.begin()
    for (const auto& par : contenedor_solis)
        cola_solis.push(par.second);

    // MÓDULO 3: Mostrar el mapa en pantalla

    // MÓDULO 4: Implementación de los algoritmos de búsqueda

    // Variables de registro y contadores de tiempo
    std::chrono::time_point<std::chrono::steady_clock> inicio, fin, inicio_algoritmo, fin_algoritmo;
    std::chrono::duration<double, std::milli> milisegundos;
    double tiempos;
    
    std::cout << "Vertices en grafo: " << grafo.getVertices().size() << std::endl;

    // =========================== Lógica principal del programa ================================
    int simulaciones = 0;
    bool activo = bienvenida_programa(simulaciones);
    
    std::unordered_map<int, int> prioridadesOriginales = guardarPrioridadesOg(contenedor_usuarios);

    int n_vertices = grafo.getVertices().size();
    while (activo) {

        for (int ejecucion = 0; ejecucion < simulaciones; ejecucion++) {
            restaurarAristas(grafo);
            restaurarUsuarios(contenedor_usuarios, prioridadesOriginales);

            perturbarAristas(grafo, 0.10);
            perturbarUsuarios(contenedor_usuarios, 0.10);

            // Cola de prioridad local para que el algoritmo haga top() y pop() seguros
            std::priority_queue<Solicitud, std::vector<Solicitud>, Comparador> cola_prior_local(cola_solis);
            Estadísticas estats;

            std::cout << "=================== ALGORITMO ASTERISCO ===================" << std::endl;
            grafo.resetReutilizaciones();
            reset_estadisticas(estats);

            inicio_algoritmo = std::chrono::steady_clock::now();
            while (!cola_prior_local.empty()) {
                inicio = std::chrono::steady_clock::now();
                    AAsterisco alg_A;
                    int orig  = cola_prior_local.top().getIdVerticeOrigen();
                    int dest  = cola_prior_local.top().getIdVerticeDestino();
                    int prior = cola_prior_local.top().getNivelPrioridad();
                    Ruta ruta = alg_A.Asterisco(grafo, orig, dest);
                    cola_prior_local.pop();
                fin = std::chrono::steady_clock::now();
                milisegundos = fin - inicio;
                double tiempo = milisegundos.count();

                // Recolección de datos de esta búsqueda de ruta
                double TEV_actual = ruta.getTiempoEstimadoViaje();
                double TTV_actual = ruta.getTiempoTeoricoViaje();
                act_estadisticas(estats, ruta, tiempo, TEV_actual, TTV_actual, prior);
            }

            fin_algoritmo = std::chrono::steady_clock::now();
            milisegundos = fin_algoritmo - inicio_algoritmo;
            double tiempo_algoritmo = milisegundos.count();

            reportar_resultados(estats, ejecucion, tiempo_algoritmo, grafo.getReutilizaciones(), "ASTERISCO");

            std::cout << "=================== ALGORITMO DIJKSTRA ===================" << std::endl;
            cola_prior_local = cola_solis;
            grafo.resetReutilizaciones();
            reset_estadisticas(estats);

            inicio_algoritmo = std::chrono::steady_clock::now();
            while (!cola_prior_local.empty()) {
                inicio = std::chrono::steady_clock::now();
                    Dijkstra alg_Dijkstra;
                    int orig  = cola_prior_local.top().getIdVerticeOrigen();
                    int dest  = cola_prior_local.top().getIdVerticeDestino();
                    int prior = cola_prior_local.top().getNivelPrioridad();
                    Ruta ruta = alg_Dijkstra.dijkstra(grafo, orig, dest);
                    cola_prior_local.pop();
                fin = std::chrono::steady_clock::now();
                milisegundos = fin - inicio;
                double tiempo = milisegundos.count();

                // Recolección de datos de esta búsqueda de ruta
                double TEV_actual = ruta.getTiempoEstimadoViaje();
                double TTV_actual = ruta.getTiempoTeoricoViaje();
                act_estadisticas(estats, ruta, tiempo, TEV_actual, TTV_actual, prior);
            }

            fin_algoritmo = std::chrono::steady_clock::now();
            milisegundos = fin_algoritmo - inicio_algoritmo;
            tiempo_algoritmo = milisegundos.count();

            reportar_resultados(estats, ejecucion, tiempo_algoritmo, grafo.getReutilizaciones(), "DIJKSTRA");

            std::cout << "=================== ALGORITMO FLOYD-WARSHALL ===================" << std::endl;
            cola_prior_local = cola_solis;
            grafo.resetReutilizaciones();
            reset_estadisticas(estats);

            Caminos_Y_Predecesores par_caminos_predecesores;

            inicio_algoritmo = std::chrono::steady_clock::now();
            while (!cola_prior_local.empty()) {
                inicio = std::chrono::steady_clock::now();
                    FloydWarshall alg_FloydWarshall;
                    int orig  = cola_prior_local.top().getIdVerticeOrigen();
                    int dest  = cola_prior_local.top().getIdVerticeDestino();
                    int prior = cola_prior_local.top().getNivelPrioridad();
                    int n_vertices = grafo.getVertices().size();
                    par_caminos_predecesores = alg_FloydWarshall.init_caminos_y_predecesores(grafo, n_vertices);
                    Ruta ruta = alg_FloydWarshall.floydWarshall(grafo, orig, dest, par_caminos_predecesores);
                    cola_prior_local.pop();
                fin = std::chrono::steady_clock::now();
                milisegundos = fin - inicio;
                double tiempo = milisegundos.count();

                // Recolección de datos de esta búsqueda de ruta
                double TEV_actual = ruta.getTiempoEstimadoViaje();
                double TTV_actual = ruta.getTiempoTeoricoViaje();
                act_estadisticas(estats, ruta, tiempo, TEV_actual, TTV_actual, prior);
            }

            fin_algoritmo = std::chrono::steady_clock::now();
            milisegundos = fin_algoritmo - inicio_algoritmo;
            tiempo_algoritmo = milisegundos.count();

            reportar_resultados(estats, ejecucion, tiempo_algoritmo, grafo.getReutilizaciones(), "FLOYD-WARSHALL");
        }
        activo = activar_o_no_programa(simulaciones);
    }
    return EXIT_SUCCESS;
}