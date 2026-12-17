#include "FloydWarshall.hpp"

Ruta FloydWarshall::floydWarshall(const Grafo& grafo, int idVerticeInicio, int idVerticeDestino, Caminos_Y_Predecesores par_caminos_predecesores) {
    int n = grafo.getVertices().size();

    std::vector<std::vector<double>> caminos   = par_caminos_predecesores.first;
    std::vector<std::vector<int>> predecesores = par_caminos_predecesores.second;

    size_t orig = grafo.getIndexVert(idVerticeInicio);
    size_t dest = grafo.getIndexVert(idVerticeDestino);

    // Registro de las veces que el algoritmo NO tuvo que actualizar nada
    size_t reutilizaciones = 0;

    // Paso N° 1: Algoritmo de Floyd-Warshall
    for (int k = 0; k < n; k++) {
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                // Ambos sub-caminos deben existir para poder combinarlos
                if (caminos[i][k] != -1 && caminos[k][j] != -1) {
                    double nuevaDist = caminos[i][k] + caminos[k][j];
                    if (caminos[i][j] == -1 || caminos[i][j] > nuevaDist) {
                        caminos[i][j] = nuevaDist;
                        predecesores[i][j] = predecesores[k][j];
                    } else {
                        reutilizaciones++;
                    }
                }
            }
        }
    }

    // Paso N° 2: Reconstrucción del camino usando la matriz predecesores
    std::vector<int> caminoVertices;
    if (caminos[orig][dest] != -1) {
        int actual = static_cast<int>(dest);
        while (actual != -1) {
            caminoVertices.push_back(grafo.getVertices()[actual].getId());
            if (actual == static_cast<int>(orig)) break;
            actual = predecesores[orig][actual];
        }
        std::reverse(caminoVertices.begin(), caminoVertices.end());
    }

    grafo.sumReutilizaciones(reutilizaciones);

    Ruta ruta = prepararRuta(grafo, caminoVertices);
    ruta.setTiempoEstimadoViaje(caminos[orig][dest] == -1 ? 0.0 : caminos[orig][dest]);
    ruta.setTiempoTeoricoViaje(ruta.calcularTiempoTeorico(ruta.getRutaSeguida()));
    return ruta;
}

std::pair<std::vector<std::vector<double>>, std::vector<std::vector<int>>> 
    FloydWarshall::init_caminos_y_predecesores(Grafo grafo, int n) {
    
    // Matriz de caminos (pesos acumulados) y predecesores de un vertice a otro
    std::vector<std::vector<double>> caminos   (n, std::vector<double>(n, -1));
    std::vector<std::vector<int>> predecesores (n, std::vector<int>(n, -1));

    for (int i = 0; i < n; i++) {
        int id_orig = grafo.getVertices()[i].getId();
        // Recorrer la lista de adyacencia del vértice
        for (const Arista& arista : grafo.getAristasDeVertice(id_orig)) {
            int j = grafo.getIndexVert(arista.getIdNodoDestino());
            if (caminos[i][j] == -1 || caminos[i][j] > arista.getDistMetros()) {
                caminos[i][j] = arista.getDistMetros();
                predecesores[i][j] = i;
            }
        }
    }
    
    return {caminos, predecesores};
}

Ruta FloydWarshall::prepararRuta(const Grafo& grafo, const std::vector<int>& caminoVertices)const{
    Ruta ruta;
    if (caminoVertices.empty()) return ruta;
    for (size_t i = 0; i < caminoVertices.size() - 1; i++) {
        int origen = caminoVertices[i];
        int destino = caminoVertices[i+1];
        Arista arista = grafo.getArista(origen, destino);
        ruta.agregarArista(arista);
    }
    return ruta;
}

// Hay que tener cuidado con esto porque al ser recursivo puede romper la pila con 
// llamados muy grandes, tengo que probarlo 
/*void FloydWarshall::imprimirRuta(const std::vector<std::vector<int>> predecesores, int idVerticeInicio, int idVerticeDestino) const {
    if (idVerticeInicio == idVerticeDestino) {
        std::cout << idVerticeInicio << " " <<  std::endl;
    } else if (predecesores[idVerticeInicio][idVerticeDestino] == -1) {
        std::cout << "No existe ruta del vertice " << idVerticeInicio << " a " << idVerticeDestino << std::endl;
    } else {
        imprimirRuta(predecesores, idVerticeInicio, predecesores[idVerticeInicio][idVerticeDestino]);
        std::cout << idVerticeDestino << " " << std::endl;
    }
}*/