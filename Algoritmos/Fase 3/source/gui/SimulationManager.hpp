#ifndef SIMULATION_MANAGER_HPP
#define SIMULATION_MANAGER_HPP

#include <raylib.h>
#include <string>
#include <vector>
#include <unordered_map>
#include <functional>
#include "../grafo/Grafo.hpp"
#include "../grafo/Ruta.hpp"
#include "../usuarios/Usuario.hpp"
#include "../usuarios/Solicitud.hpp"
#include "../algoritmos/Asterisco.hpp"
#include "../algoritmos/Dijkstra.hpp"
#include "../algoritmos/FloydWarshall.hpp"
#include "UIManager.hpp"

/**
 * @enum SimulationState
 * @brief Estados posibles de la simulación
 */
enum class SimulationState {
    MENU,       // Pantalla de inicio
    READY,      // Datos cargados, listo para simular
    RESULTS,    // Mostrando resultados de un ciclo
    SHUTDOWN    // Terminando
};

/**
 * @struct AlgorithmResults
 * @brief Resultados de un algoritmo en un ciclo: guarda la ruta que dio el
 * menor TEV (u_min -> v_min) y la que dio el mayor TEV (u_max -> v_max),
 * junto con sus vértices extremos y distancias totales (requerido por la
 * rúbrica para colorear el mapa).
 */
struct AlgorithmResults {
    std::string nombre;
    bool tieneResultados = false;

    double minTEV = 0;
    double maxTEV = 0;
    double avgTEV = 0;
    double minTTV = 0;   // TTV asociado a la ruta de menor TEV
    double maxTTV = 0;   // TTV asociado a la ruta de mayor TEV
    double avgTTV = 0;
    double executionTime = 0;
    size_t routeCount = 0;

    Ruta rutaMin;
    Ruta rutaMax;
    int origenMin = -1;
    int destinoMin = -1;
    int origenMax = -1;
    int destinoMax = -1;
    double distTotalMin = 0.0;   // DT(u_min, v_min) en metros
    double distTotalMax = 0.0;   // DT(u_max, v_max) en metros
};

struct DatasetCiudad {
    const char* nombre;
    const char* verticesFile;
    int vertexCount;
    const char* edgesFile;
    int edgeCount;
    const char* usersFile;
    int userCount;
    const char* requestsFile;
    int maxRequests;
};

/**
 * @class SimulationManager
 * @brief Gestiona la lógica de la simulación y la coordinación UI-Backend
 */
class SimulationManager {
public:
    SimulationManager();
    ~SimulationManager();

    // Ciclo principal
    void run();

    // Carga de datos
    bool loadGraphData(const std::string& verticesFile, int vertexCount,
                      const std::string& edgesFile, int edgeCount,
                      const std::string& usersFile, int userCount,
                      const std::string& requestsFile, int maxRequests);

private:
    SimulationState currentState;
    Grafo grafo;
    UIManager uiManager;
    std::unordered_map<int, Usuario> usuarios;
    std::vector<Solicitud> solicitudes;

    // Respaldo de las prioridades originales de los usuarios, para poder
    // restaurarlas antes de aplicar una nueva perturbación en cada ciclo.
    std::unordered_map<int, int> prioridadesOriginales;

    std::vector<AlgorithmResults> resultados;
    int currentAlgorithm;   // 0: Dijkstra, 1: A*, 2: Floyd-Warshall (mostrado en pantalla)
    int simulationCycle;

    std::string statusMessage;
    float statusMessageTimer;

    // Cantidad de solicitudes que se procesan en cada ciclo de simulación.
    static constexpr size_t SOLICITUDES_POR_CICLO = 25;
    // Por encima de esta cantidad de vértices, Floyd-Warshall se omite en
    // el ciclo para no congelar la interfaz (ver nota en el .cpp).
    static constexpr int FW_MAX_VERTICES = 2200;

    // Interfaz gráfica
    void drawMenu();
    void drawSimulationScreen();   // Pantalla READY: preview del mapa + iniciar ciclo
    void drawResultsScreen();      // Pantalla de resultados (fase 3)
    void drawUIElements();         // Mensaje de estado superpuesto

    // Utilidades
    void displayStatusMessage(const std::string& message, float duration = 3.0f);
    void limpiarResultados();      // Reinicia resultados[] conservando los nombres
    void startSimulation();        // Corre un ciclo completo (perturbación + 3 algoritmos)

    void procesarLote(const std::vector<Solicitud>& lote, AlgorithmResults& resultado,
                       const std::function<Ruta(int, int)>& calcularRuta);
    double distanciaTotal(const Ruta& ruta) const;

    void shutdown();
};

#endif