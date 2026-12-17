#ifndef DIJKSTRA_H
#define DIJKSTRA_H

#include <queue>
#include <algorithm>
#include <limits>
#include <cmath>

#include "../grafo/Grafo.hpp"
#include "../grafo/Vertice.hpp"
#include "../grafo/Ruta.hpp"

/**
 * @class Dijkstra
 * @brief Clase encargada de implementar el algoritmo de Dijkstra, encueontra la ruta más corta en un grafo.
 */
class Dijkstra {
  public:
    /**
     * @brief Calcula la ruta más corta entre dos vértices en un grafo.
     * @param grafo Referencia al objeto Grafo sobre el cual se realizará la búsqueda.
     * @param idVerticeInicio ID del vértice de origen.
     * @param idVerticeDestino ID del vértice de destino.
     * @return Ruta Objeto que contiene la secuencia de vértices y la información del trayecto.
     */
    Ruta dijkstra(const Grafo& grafo, int idVerticeInicio, int idVerticeDestino);

  private:
    /**
     * @brief Realiza la operación de relajación (Relax) de las aristas para el algoritmo de Dijkstra.
     * @param grafo Referencia al grafo.
     * @param cola Cola de prioridad utilizada para explorar los vértices con menor distancia acumulada.
     * @param distanciaRecorrida Vector con la distancia mínima conocida desde el origen hasta cada vértice.
     * @param predecesor Vector que almacena el camino previo para reconstruir la ruta final.
     * @param verticeActual El ID del vértice que está siendo procesado actualmente.
     * @param reutilizaciones Referencia al contador de veces que el algoritmo NO tuvo que calcular algo de nuevo.
     */
    void Relax(const Grafo& grafo, std::priority_queue<std::pair<double,int>,std::vector<std::pair<double,int>>,std::greater<std::pair<double,int>>>& cola,std::vector<double>& distanciaRecorrida, std::vector<int>& predecesor, int verticeActual, size_t& reutilizaciones) const;
    
    /**
     * @brief Construye un objeto Ruta a partir de una secuencia de IDs de vértices.
     * @param grafo Referencia al grafo.
     * @param caminoVertices Vector que contiene los IDs de los vértices en orden desde el origen al destino.
     * @return Ruta El objeto Ruta construido.
     */
    Ruta prepararRuta(const Grafo& grafo, const std::vector<int>& caminoVertices)const;

    /**
     * @brief Calcula la distancia euclidiana (o métrica definida) entre dos vértices.
     * * @param vertice1 Primer vértice.
     * @param vertice2 Segundo vértice.
     * @return double Distancia calculada entre los dos puntos.
     */
    double calcularDistancia(const Vertice& vertice1, const Vertice& vertice2) const;
};

#endif