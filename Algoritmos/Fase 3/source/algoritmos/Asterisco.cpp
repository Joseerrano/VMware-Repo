#include "Asterisco.hpp"

Ruta AAsterisco::prepararRuta(const Grafo& grafo, const std::vector<int>& caminoVertices)const{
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

double AAsterisco::heuristica(const Vertice& vertice1, const Vertice& vertice2, double velocidadMaximaMetrosXSegundo) const{
    const double R = 6367000.0;                //  Radio de la tierra en metros
    const double factorCos = 0.9848;           //  Factor cos(10) para Costa Rica
    const double PI = 3.14159265358979323846;  //  Valor apróximado de PI
    const double pasarRadianes = PI / 180.0;   //  Transformación de PI a radianes

    double dLon = (vertice2.getX_longitud() - vertice1.getX_longitud()) * pasarRadianes;
    double dLat = (vertice2.getY_latitud() - vertice1.getY_latitud()) * pasarRadianes;

    double x = dLat * factorCos;
    double y = dLon;

    double distanciaMetros = R * std::sqrt(x * x + y * y);

    //Tiempo en segundos
    return distanciaMetros / velocidadMaximaMetrosXSegundo;
}

void AAsterisco::RelaxModificado(const Grafo& grafo, std::priority_queue<std::pair<double,int>, std::vector<std::pair<double,int>>, std::greater<std::pair<double,int>>>& cola, std::vector<double>& distanciaRecorrida, std::vector<double>& costoEstimado, std::vector<int>& predecesor, int verticeActual, int idDestino, double velocidadMaxima, size_t& reutilizaciones) const {
    size_t index_vert = verticeActual;
    int id_vert = grafo.getVertices()[index_vert].getId();
    std::vector<Arista> aristas = grafo.getAristasDeVertice(id_vert);
    
    for (size_t i = 0; i < aristas.size(); i++) {
        Arista aristaActual = aristas[i];        
        int id_dest_actual = aristaActual.getIdNodoDestino();
        int v = static_cast<int>(grafo.getIndexVert(id_dest_actual));

        double peso = aristaActual.getDistMetros() / aristaActual.getVelocidadReal();
        
        if (distanciaRecorrida[v] > distanciaRecorrida[index_vert] + peso) {
            distanciaRecorrida[v] = distanciaRecorrida[index_vert] + peso;
            reutilizaciones++;
            
            double h = heuristica(grafo.getVertice(id_dest_actual), grafo.getVertice(idDestino), velocidadMaxima);
            costoEstimado[v] = distanciaRecorrida[v] + h;
            
            predecesor[v] = id_vert;
            cola.push({costoEstimado[v], v});
        }
    }
}

Ruta AAsterisco::Asterisco(const Grafo& grafo, int idVerticeInicio, int idVerticeDestino) const {
    int n = grafo.getVertices().size();
    double velocidadMaxima = grafo.velocidadMaximaPermitida();

    std::vector<int> predecesor(n, -1);
    std::vector<bool> verticesVisitados(n, false);
    std::vector<double> distanciaRecorrida(n, std::numeric_limits<double>::infinity());

    std::vector<double> costoEstimado(n, std::numeric_limits<double>::infinity());

    size_t index_orig = grafo.getIndexVert(idVerticeInicio);
    size_t index_dest = grafo.getIndexVert(idVerticeDestino);

    distanciaRecorrida[index_orig] = 0.0;
    costoEstimado[index_orig] = heuristica(grafo.getVertice(idVerticeInicio), grafo.getVertice(idVerticeDestino), velocidadMaxima);

    std::priority_queue<
        std::pair<double,int>,
        std::vector<std::pair<double,int>>,
        std::greater<std::pair<double,int>>
    > cola;
    
    cola.push({costoEstimado[index_orig], index_orig});    
    
    // Registro de las veces que el algoritmo NO tuvo que calcular algo de nuevo
    size_t reutilizaciones = 0;  

    bool salir = false;
    while (!cola.empty() && !salir) {
        auto [nodoPrioridad, v] = cola.top();
        cola.pop();
        
        if (nodoPrioridad <= costoEstimado[v]) {
            if (v == static_cast<int>(index_dest)) 
                salir = true;
            else 
                RelaxModificado(grafo, cola, distanciaRecorrida, costoEstimado, predecesor, v, idVerticeDestino, velocidadMaxima, reutilizaciones);
        } else {
            reutilizaciones++;
        }
    }

    std::vector<int> caminoVertices;
    if (distanciaRecorrida[index_dest] != std::numeric_limits<double>::infinity()) {
        int actualID = idVerticeDestino;
        while (actualID != -1) {
            caminoVertices.push_back(actualID);
            actualID = predecesor[grafo.getIndexVert(actualID)];
        }
        std::reverse(caminoVertices.begin(), caminoVertices.end());
    }
    
    grafo.sumReutilizaciones(reutilizaciones);
    
    Ruta ruta = prepararRuta(grafo, caminoVertices);

    (distanciaRecorrida[index_dest] == std::numeric_limits<double>::infinity())
        ? ruta.setTiempoEstimadoViaje(0.0)
        : ruta.setTiempoEstimadoViaje(distanciaRecorrida[index_dest]);
        
    ruta.setTiempoTeoricoViaje(ruta.calcularTiempoTeorico(ruta.getRutaSeguida()));

    return ruta;
}
