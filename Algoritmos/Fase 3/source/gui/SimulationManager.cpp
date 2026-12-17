#include "SimulationManager.hpp"
#include "../lector/Lector.hpp"
#include "../lector/Perturbar.hpp"
#include <iostream>
#include <sstream>
#include <iomanip>
#include <algorithm>
#include <chrono>

static Caminos_Y_Predecesores construirMatrizTiempoFW(const Grafo& grafo) {
    int n = (int)grafo.getVertices().size();
    std::vector<std::vector<double>> caminos(n, std::vector<double>(n, -1));
    std::vector<std::vector<int>> predecesores(n, std::vector<int>(n, -1));

    for (int i = 0; i < n; i++) {
        int idOrigen = grafo.getVertices()[i].getId();
        for (const Arista& arista : grafo.getAristasDeVertice(idOrigen)) {
            int j = grafo.getIndexVert(arista.getIdNodoDestino());
            double peso = arista.getDistMetros() / arista.getVelocidadPermitida();
            if (caminos[i][j] == -1 || caminos[i][j] > peso) {
                caminos[i][j] = peso;
                predecesores[i][j] = i;
            }
        }
    }
    return {caminos, predecesores};
}

static void relajarMatrizFW(Caminos_Y_Predecesores& matriz, int n) {
    auto& caminos = matriz.first;
    auto& predecesores = matriz.second;
    for (int k = 0; k < n; k++) {
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                if (caminos[i][k] != -1 && caminos[k][j] != -1) {
                    double nuevaDist = caminos[i][k] + caminos[k][j];
                    if (caminos[i][j] == -1 || caminos[i][j] > nuevaDist) {
                        caminos[i][j] = nuevaDist;
                        predecesores[i][j] = predecesores[k][j];
                    }
                }
            }
        }
    }
}

static Ruta reconstruirRutaFW(const Grafo& grafo, const Caminos_Y_Predecesores& matriz, int idOrigen, int idDestino) {
    const auto& caminos = matriz.first;
    const auto& predecesores = matriz.second;
    int orig = grafo.getIndexVert(idOrigen);
    int dest = grafo.getIndexVert(idDestino);

    std::vector<int> caminoVertices;
    if (caminos[orig][dest] != -1) {
        int actual = dest;
        while (actual != -1) {
            caminoVertices.push_back(grafo.getVertices()[actual].getId());
            if (actual == orig) break;
            actual = predecesores[orig][actual];
        }
        std::reverse(caminoVertices.begin(), caminoVertices.end());
    }

    Ruta ruta;
    for (size_t i = 0; i + 1 < caminoVertices.size(); i++) {
        ruta.agregarArista(grafo.getArista(caminoVertices[i], caminoVertices[i + 1]));
    }
    ruta.setTiempoEstimadoViaje(caminos[orig][dest] == -1 ? 0.0 : caminos[orig][dest]);
    ruta.setTiempoTeoricoViaje(ruta.calcularTiempoTeorico(ruta.getRutaSeguida()));
    return ruta;
}

SimulationManager::SimulationManager()
    : currentState(SimulationState::MENU), currentAlgorithm(0), simulationCycle(0),
      statusMessageTimer(0.0f) {
    resultados.resize(3);
    resultados[0].nombre = "Dijkstra";
    resultados[1].nombre = "A*";
    resultados[2].nombre = "Floyd-Warshall";
}

SimulationManager::~SimulationManager() {
    if (currentState != SimulationState::SHUTDOWN) {
        shutdown();
    }
}

void SimulationManager::run() {
    if (!uiManager.initialize()) {
        std::cerr << "Error: No se pudo inicializar UIManager" << std::endl;
        return;
    }

    while (!uiManager.shouldClose() && currentState != SimulationState::SHUTDOWN) {
        switch (currentState) {
            case SimulationState::MENU:
                uiManager.beginFrame();
                drawMenu();
                drawUIElements();
                uiManager.endFrame();
                break;

            case SimulationState::READY:
                drawSimulationScreen();
                drawUIElements();
                break;

            case SimulationState::RESULTS:
                drawResultsScreen();
                drawUIElements();
                break;

            case SimulationState::SHUTDOWN:
                break;
        }
    }

    uiManager.shutdown();
}

bool SimulationManager::loadGraphData(const std::string& verticesFile, int vertexCount, const std::string& edgesFile, int edgeCount, const std::string& usersFile, int userCount, const std::string& requestsFile, int maxRequests) {
    displayStatusMessage("Cargando datos...");

    try {
        Lector lector;

        grafo = Grafo(); 

        // Cargar vértices
        auto vertices = lector.leerArchivo(verticesFile, "vertices");
        for (int i = 0; i < std::min(vertexCount, (int)vertices["id"].size()); i++) {
            int id = static_cast<int>(vertices["id"][i]);
            double coordX = vertices["longitude"][i];
            double coordY = vertices["latitude"][i];
            grafo.agregarVertice(Vertice(id, coordX, coordY));
        }

        // Cargar aristas
        auto aristas = lector.leerArchivo(edgesFile, "aristas");
        for (int i = 0; i < std::min(edgeCount, (int)aristas["id_origin"].size()); i++) {
            int idOrigen = static_cast<int>(aristas["id_origin"][i]);
            int idDestino = static_cast<int>(aristas["id_destination"][i]);
            double distancia = aristas["distance"][i];
            int limVelocidad = static_cast<int>(aristas["speed_limit"][i]);
            int direccion = static_cast<int>(aristas["traffic_way"][i]);
  
            grafo.agregarArista(Arista(idOrigen, idDestino, distancia, limVelocidad, limVelocidad, direccion));
        }

        // Cargar usuarios
        usuarios.clear();
        auto usuariosData = lector.leerArchivo(usersFile, "usuarios");
        for (int i = 0; i < std::min(userCount, (int)usuariosData["user_id"].size()); i++) {
            int id = static_cast<int>(usuariosData["user_id"][i]);
            int prioridad = static_cast<int>(usuariosData["priority"][i]);
            std::string nombre = "Usuario_" + std::to_string(id);
            usuarios[id] = Usuario(id, nombre, prioridad);
        }
        prioridadesOriginales = guardarPrioridadesOg(usuarios);

        // Cargar solicitudes
        solicitudes.clear();
        auto solicitudesData = lector.leerArchivo(requestsFile, "solicitudes");
        for (int i = 0; i < std::min(maxRequests, (int)solicitudesData["user_id"].size()); i++) {
            int userId = static_cast<int>(solicitudesData["user_id"][i]);
            int origen = static_cast<int>(solicitudesData["origin_id"][i]);
            int destino = static_cast<int>(solicitudesData["target_id"][i]);

            int prioridad = 0;
            if (usuarios.find(userId) != usuarios.end()) {
                prioridad = usuarios[userId].getNivelPrioridad();
            }
            solicitudes.push_back(Solicitud(userId, origen, destino, prioridad));
        }

        simulationCycle = 0;
        limpiarResultados();

        displayStatusMessage("Datos cargados: " + std::to_string(grafo.getVertices().size()) + " vertices, " + std::to_string(solicitudes.size()) + " solicitudes.");
        currentState = SimulationState::READY;
        return true;
    } catch (const std::exception& e) {
        displayStatusMessage(std::string("Error al cargar datos: ") + e.what());
        currentState = SimulationState::MENU;
        return false;
    }
}

void SimulationManager::displayStatusMessage(const std::string& message, float duration) {
    statusMessage = message;
    statusMessageTimer = duration;
}

void SimulationManager::limpiarResultados() {
    resultados.assign(3, AlgorithmResults());
    resultados[0].nombre = "Dijkstra";
    resultados[1].nombre = "A*";
    resultados[2].nombre = "Floyd-Warshall";
}

double SimulationManager::distanciaTotal(const Ruta& ruta) const {
    double total = 0.0;
    for (const auto& arista : ruta.getRutaSeguida()) total += arista.getDistMetros();
    return total;
}

void SimulationManager::procesarLote(const std::vector<Solicitud>& lote, AlgorithmResults& r, const std::function<Ruta(int, int)>& calcularRuta) {
    double sumaTEV = 0.0;
    double sumaTTV = 0.0;
    bool primera = true;

    for (const auto& sol : lote) {
        int origen = sol.getIdVerticeOrigen();
        int destino = sol.getIdVerticeDestino();

        bool solicitudValida = (origen != destino);
        Ruta ruta;

        if (solicitudValida) {
            try {
                ruta = calcularRuta(origen, destino);
            } catch (const std::exception&) {
                solicitudValida = false;
            }
        }

        if (solicitudValida && ruta.getRutaSeguida().empty()) {
            solicitudValida = false; //si no hay camino
        }

        if (solicitudValida) {
            double tev = ruta.getTiempoEstimadoViaje();
            double ttv = ruta.getTiempoTeoricoViaje();

            r.routeCount++;
            sumaTEV += tev;
            sumaTTV += ttv;

            if (primera || tev < r.minTEV) {
                r.minTEV = tev; r.minTTV = ttv; r.rutaMin = ruta;
                r.origenMin = origen; r.destinoMin = destino;
                r.distTotalMin = distanciaTotal(ruta);
            }
            if (primera || tev > r.maxTEV) {
                r.maxTEV = tev; r.maxTTV = ttv; r.rutaMax = ruta;
                r.origenMax = origen; r.destinoMax = destino;
                r.distTotalMax = distanciaTotal(ruta);
            }
            primera = false;
        }
    }

    if (r.routeCount > 0) {
        r.avgTEV = sumaTEV / (double)r.routeCount;
        r.avgTTV = sumaTTV / (double)r.routeCount;
        r.tieneResultados = true;
    }
}

void SimulationManager::startSimulation() {
    if (solicitudes.empty()) {
        displayStatusMessage("No hay solicitudes cargadas para simular");
        return;
    }

    displayStatusMessage("Calculando ciclo de simulacion...");
    limpiarResultados();

    restaurarAristas(grafo);
    restaurarUsuarios(usuarios, prioridadesOriginales);
    perturbarAristas(grafo, 0.10);
    perturbarUsuarios(usuarios, 0.10);

    size_t tam = std::min(solicitudes.size(), SOLICITUDES_POR_CICLO);
    std::vector<Solicitud> lote(solicitudes.begin(), solicitudes.begin() + tam);

    {
        auto t0 = std::chrono::high_resolution_clock::now();
        Dijkstra dijkstra;
        procesarLote(lote, resultados[0], [&](int o, int d) { return dijkstra.dijkstra(grafo, o, d); });
        auto t1 = std::chrono::high_resolution_clock::now();
        resultados[0].executionTime = std::chrono::duration<double, std::milli>(t1 - t0).count();
    }

    {
        auto t0 = std::chrono::high_resolution_clock::now();
        AAsterisco asterisco;
        procesarLote(lote, resultados[1], [&](int o, int d) { return asterisco.Asterisco(grafo, o, d); });
        auto t1 = std::chrono::high_resolution_clock::now();
        resultados[1].executionTime = std::chrono::duration<double, std::milli>(t1 - t0).count();
    }

    {
        int n = (int)grafo.getVertices().size();
        if (n <= FW_MAX_VERTICES) {
            auto t0 = std::chrono::high_resolution_clock::now();
            Caminos_Y_Predecesores matriz = construirMatrizTiempoFW(grafo);
            relajarMatrizFW(matriz, n);
            procesarLote(lote, resultados[2], [&](int o, int d) { return reconstruirRutaFW(grafo, matriz, o, d); });
            auto t1 = std::chrono::high_resolution_clock::now();
            resultados[2].executionTime = std::chrono::duration<double, std::milli>(t1 - t0).count();
        } else {
            displayStatusMessage("Floyd-Warshall omitido: grafo con " + std::to_string(n) + " vertices supera el limite de " + std::to_string(FW_MAX_VERTICES));
        }
    }

    simulationCycle++;
    currentAlgorithm = 0;
    uiManager.resetView();
    currentState = SimulationState::RESULTS;

    if (statusMessageTimer <= 0 || resultados[2].tieneResultados || (int)grafo.getVertices().size() <= FW_MAX_VERTICES) {
        displayStatusMessage("Ciclo " + std::to_string(simulationCycle) + " completado (" + std::to_string(lote.size()) + " solicitudes procesadas)");
    }
}


static const DatasetCiudad CIUDADES[5] = { { "Alajuela", "datasets/vertices_aristas/Al_vertices.csv", 3157,
                         "datasets/vertices_aristas/Al_edges.csv", 3926,
                         "datasets/usuarios_solicitudes/Al_users.csv",250,
                         "datasets/usuarios_solicitudes/Al_requests.csv",12453 },

                         { "Grecia","datasets/vertices_aristas/Gr_vertices.csv",291,
                         "datasets/vertices_aristas/Gr_edges.csv", 371,
                         "datasets/usuarios_solicitudes/Gr_users.csv", 10,
                         "datasets/usuarios_solicitudes/Gr_requests.csv",57},

                        { "Heredia","datasets/vertices_aristas/He_vertices.csv",6086,
                         "datasets/vertices_aristas/He_edges.csv",7425,
                         "datasets/usuarios_solicitudes/He_users.csv",300,
                         "datasets/usuarios_solicitudes/He_requests.csv",38105},
                        
                         { "Perez Zeledon","datasets/vertices_aristas/Pz_vertices.csv",1879,
                         "datasets/vertices_aristas/Pz_edges.csv",2297,
                         "datasets/usuarios_solicitudes/Pz_users.csv",50,
                         "datasets/usuarios_solicitudes/Pz_requests.csv",1126},
   
                         { "San Jose", "datasets/vertices_aristas/Sj_vertices.csv",14831,
                         "datasets/vertices_aristas/Sj_edges.csv",18875,
                         "datasets/usuarios_solicitudes/Sj_users.csv",400,
                         "datasets/usuarios_solicitudes/Sj_requests.csv",82719 },
};

void SimulationManager::drawMenu() {
    uiManager.drawTopBar("SEpuEDEuSAR - Menu Principal");

    int centerX = UIManager::SCREEN_WIDTH / 2;
    int centerY = UIManager::SCREEN_HEIGHT / 2;

    const char* title = "Sistema de Asignacion de Rutas";
    int titleWidth = MeasureText(title, 40);
    DrawText(title, centerX - titleWidth / 2, centerY - 220, 40, WHITE);

    const char* subtitle = "Seleccione la ciudad a simular";
    int subtitleWidth = MeasureText(subtitle, 20);
    DrawText(subtitle, centerX - subtitleWidth / 2, centerY - 160, 20, LIGHTGRAY);

    Rectangle botonesCiudad[5];
    for (int i = 0; i < 5; i++) {
        botonesCiudad[i] = { (float)(centerX - 110), (float)(centerY - 110 + i * 60), 220, 45 };
        uiManager.drawButton(botonesCiudad[i], CIUDADES[i].nombre, BLUE);

        if (uiManager.isButtonClicked(botonesCiudad[i])) {
            const DatasetCiudad& c = CIUDADES[i];
            displayStatusMessage(std::string("Cargando ") + c.nombre + "...");
            loadGraphData(c.verticesFile, c.vertexCount, c.edgesFile, c.edgeCount, c.usersFile, c.userCount, c.requestsFile, c.maxRequests);
        }
    }

    Rectangle btnExit = { (float)(centerX - 100), (float)(centerY + 190), 200, 45 };
    uiManager.drawButton(btnExit, "Salir", RED);
    if (uiManager.isButtonClicked(btnExit)) {
        currentState = SimulationState::SHUTDOWN;
    }
}

void SimulationManager::drawSimulationScreen() {
    uiManager.beginFrame();
    uiManager.drawTopBar("SEpuEDEuSAR - Datos Cargados");

    uiManager.drawGraph(grafo, false);

    std::ostringstream info;
    info << "Vertices: " << grafo.getVertices().size() << "\n";
    info << "Usuarios: " << usuarios.size() << "\n";
    info << "Solicitudes cargadas: " << solicitudes.size() << "\n";
    info << "Solicitudes por ciclo: " << std::min(solicitudes.size(), SOLICITUDES_POR_CICLO) << "\n";
    info << "Ciclos completados: " << simulationCycle;

    DrawRectangle(10, 50, 300, 130, {0, 0, 0, 200});
    uiManager.drawStats(info.str(), 20, 60);

    Rectangle btnIniciar = { (float)(UIManager::SCREEN_WIDTH / 2 - 130), (float)(UIManager::SCREEN_HEIGHT - 70), 260, 45 };
    Rectangle btnExit = { (float)(UIManager::SCREEN_WIDTH - 160), (float)(UIManager::SCREEN_HEIGHT - 50), 150, 40 };

    uiManager.drawButton(btnIniciar, "Iniciar Ciclo de Simulacion", GREEN);
    uiManager.drawButton(btnExit, "Salir", RED);

    if(uiManager.isButtonClicked(btnIniciar)){
        startSimulation();
    }

    if(uiManager.isButtonClicked(btnExit)){ 
        currentState = SimulationState::SHUTDOWN;
    }

    DrawText("Rueda=Zoom | Arrastrar=Mover el mapa", 10, UIManager::SCREEN_HEIGHT - 90, 12, YELLOW);

    uiManager.endFrame();
}

void SimulationManager::drawResultsScreen() {
    uiManager.beginFrame();
    uiManager.drawTopBar("SEpuEDEuSAR - Resultados (Ciclo " + std::to_string(simulationCycle) + ")");

    uiManager.drawGraph(grafo, true);

    if (currentAlgorithm < 0) currentAlgorithm = 0;
    if (currentAlgorithm > 2) currentAlgorithm = 2;
    const AlgorithmResults& res = resultados[currentAlgorithm];

    if (res.tieneResultados) {
        uiManager.drawRoute(res.rutaMin, grafo, UIManager::COLOR_ROUTE_MIN, 3.0f);
        uiManager.drawRoute(res.rutaMax, grafo, UIManager::COLOR_ROUTE_MAX, 2.0f);
        uiManager.drawVerticeDestacado(grafo, res.origenMin,  UIManager::COLOR_VERTEX_ORIGIN_MIN, 4.0f);
        uiManager.drawVerticeDestacado(grafo, res.destinoMin, UIManager::COLOR_VERTEX_DEST_MIN, 4.0f);
        uiManager.drawVerticeDestacado(grafo, res.origenMax,  UIManager::COLOR_VERTEX_ORIGIN_MAX, 4.0f);
        uiManager.drawVerticeDestacado(grafo, res.destinoMax, UIManager::COLOR_VERTEX_DEST_MAX, 4.0f);
    }

    // Pestañas para alternar entre los 3 algoritmos
    Rectangle btnDijkstra  = {270, 50, 130, 36};
    Rectangle btnAsterisco = {410, 50, 130, 36};
    Rectangle btnFloydW    = {550, 50, 150, 36};

    uiManager.drawButton(btnDijkstra,  "Dijkstra",       currentAlgorithm == 0 ? SKYBLUE : BLUE);
    uiManager.drawButton(btnAsterisco, "A*",             currentAlgorithm == 1 ? SKYBLUE : BLUE);
    uiManager.drawButton(btnFloydW,    "Floyd-Warshall", currentAlgorithm == 2 ? SKYBLUE : BLUE);

    if (uiManager.isButtonClicked(btnDijkstra))  currentAlgorithm = 0;
    if (uiManager.isButtonClicked(btnAsterisco)) currentAlgorithm = 1;
    if (uiManager.isButtonClicked(btnFloydW))    currentAlgorithm = 2;

    std::ostringstream stats;
    stats << std::fixed << std::setprecision(3);
    stats << "Algoritmo: " << res.nombre << "\n";
    if (!res.tieneResultados) {
        stats << "Sin resultados en este ciclo\n";
        if (currentAlgorithm == 2 && (int)grafo.getVertices().size() > FW_MAX_VERTICES) {
            stats << "(omitido: grafo demasiado grande)\n";
        }
    } else {
        stats << "Ruta menor TEV: " << res.origenMin << " -> " << res.destinoMin << "\n";
        stats << "  TEV: " << res.minTEV << " s | DT: " << std::setprecision(1) << res.distTotalMin << " m\n";
        stats << std::setprecision(3);
        stats << "Ruta mayor TEV: " << res.origenMax << " -> " << res.destinoMax << "\n";
        stats << "  TEV: " << res.maxTEV << " s | DT: " << std::setprecision(1) << res.distTotalMax << " m\n";
        stats << std::setprecision(3);
        stats << "TEV promedio: " << res.avgTEV << " s\n";
        stats << "Rutas calculadas: " << res.routeCount << "\n";
        stats << "Tiempo de calculo: " << std::setprecision(2) << res.executionTime << " ms";
    }

    DrawRectangle(10, 95, 380, 200, {0, 0, 0, 200});
    uiManager.drawStats(stats.str(), 20, 105);

    uiManager.drawLegend((float)(UIManager::SCREEN_WIDTH - 250), 95.0f);

    Rectangle btnNuevo = {10.0f, (float)(UIManager::SCREEN_HEIGHT - 50), 170, 40};
    Rectangle btnExit  = {(float)(UIManager::SCREEN_WIDTH - 160), (float)(UIManager::SCREEN_HEIGHT - 50), 150, 40};

    uiManager.drawButton(btnNuevo, "Nuevo Ciclo", GREEN);
    uiManager.drawButton(btnExit, "Salir", RED);

    if (uiManager.isButtonClicked(btnNuevo)) startSimulation();
    if (uiManager.isButtonClicked(btnExit)) currentState = SimulationState::SHUTDOWN;

    DrawText("Rueda=Zoom | Arrastrar=Mover el mapa", 10, UIManager::SCREEN_HEIGHT - 70, 12, YELLOW);

    uiManager.endFrame();
}

void SimulationManager::drawUIElements() {
    if (statusMessageTimer > 0) {
        statusMessageTimer -= GetFrameTime();
        int textWidth = MeasureText(statusMessage.c_str(), 18);
        int x = UIManager::SCREEN_WIDTH / 2 - textWidth / 2;

        DrawRectangle(x - 20, UIManager::SCREEN_HEIGHT - 35, textWidth + 40, 28, {0, 0, 0, 200});
        DrawText(statusMessage.c_str(), x, UIManager::SCREEN_HEIGHT - 30, 18, YELLOW);
    }
}

void SimulationManager::shutdown() {
    currentState = SimulationState::SHUTDOWN;
}
