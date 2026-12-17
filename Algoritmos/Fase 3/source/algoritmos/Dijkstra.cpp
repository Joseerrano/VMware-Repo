#include "Dijkstra.hpp"

Ruta Dijkstra::dijkstra(const Grafo& grafo, int idVerticeInicio, int idVerticeDestino){

    int n = grafo.getVertices().size();
    
    std::vector<int> predecesor(n, -1);
    std::vector<bool> verticesVisitados(n, false);
    std::vector<double> distanciaRecorrida(n, std::numeric_limits<double>::infinity());

    size_t orig = grafo.getIndexVert(idVerticeInicio);
    size_t dest = grafo.getIndexVert(idVerticeDestino);

    distanciaRecorrida[orig] = 0.0;
    
    std::priority_queue<
        std::pair<double,int>,
        std::vector<std::pair<double,int>>,
        std::greater<std::pair<double,int>>
    > cola;
    
    cola.push({0.0, orig});
    
    // Registro de las veces que el algoritmo NO tuvo que calcular algo de nuevo
    size_t reutilizaciones = 0;

    while (!cola.empty()) {
        auto [distActual, v] = cola.top();
        cola.pop();
        
        if (!verticesVisitados[v]) {
            verticesVisitados[v] = true;
            Relax(grafo, cola, distanciaRecorrida, predecesor, v, reutilizaciones);
        }
    }   
    
    std::vector<int> caminoVertices;
    int actual = dest;

    while (actual != -1) {
        caminoVertices.push_back(grafo.getVertices()[actual].getId());
        actual = predecesor[actual];
    }

    grafo.sumReutilizaciones(reutilizaciones);

    std::reverse(caminoVertices.begin(), caminoVertices.end());
    
    Ruta ruta = prepararRuta(grafo, caminoVertices);

    size_t index_dest = grafo.getIndexVert(idVerticeDestino);
    (distanciaRecorrida[index_dest] == std::numeric_limits<double>::infinity())
        ? ruta.setTiempoEstimadoViaje(0.0)
        : ruta.setTiempoEstimadoViaje(distanciaRecorrida[index_dest]);
    ruta.setTiempoTeoricoViaje(ruta.calcularTiempoTeorico(ruta.getRutaSeguida()));

    return ruta;
}

void Dijkstra::Relax(const Grafo& grafo, std::priority_queue<std::pair<double,int>,std::vector<std::pair<double,int>>,std::greater<std::pair<double,int>>>& cola,std::vector<double>& distanciaRecorrida, std::vector<int>& predecesor, int verticeActual, size_t& reutilizaciones) const {
    int id_vert = grafo.getVertices()[verticeActual].getId();
    size_t index_vert = grafo.getIndexVert(id_vert);

    const std::vector<Arista>& aristas = grafo.getAristasDeVertice(id_vert);
    for (size_t i = 0; i <  aristas.size(); i++) {
        const Arista& actual = aristas[i];
        int id_dest = actual.getIdNodoDestino();
        size_t w = grafo.getIndexVert(id_dest);
        double peso = actual.getDistMetros() / actual.getVelocidadReal();

        if (distanciaRecorrida[w] > distanciaRecorrida[index_vert] + peso) {
            distanciaRecorrida[w] = distanciaRecorrida[index_vert] + peso;
            predecesor[w] = index_vert;
            cola.push({distanciaRecorrida[w], w});
            reutilizaciones++;
        }
    }
}

Ruta Dijkstra::prepararRuta(const Grafo& grafo, const std::vector<int>& caminoVertices)const{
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
