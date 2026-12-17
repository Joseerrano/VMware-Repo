#ifndef AESTRELLA_H
#define AESTRELLA_H

#include <queue>
#include <algorithm>
#include <limits>
#include <cmath>
#include <iostream>

#include "../grafo/Grafo.hpp"
#include "../grafo/Vertice.hpp"
#include "../grafo/Ruta.hpp"

/**
 * @class Asterisco
 * @brief Implementación del algoritmo de búsqueda A* (A Asterisco).
 * * Esta clase proporciona métodos para encontrar el camino óptimo entre dos vértices
 * en un grafo utilizando una función heurística para dirigir la búsqueda y reducir
 * el espacio de exploración en comparación con Dijkstra.
 */
class AAsterisco {
  public:
    /**
     * @brief Calcula la ruta óptima entre dos vértices utilizando el algoritmo A*.
     * @param grafo Referencia al objeto Grafo.
     * @param idVerticeInicio ID del vértice de origen.
     * @param idVerticeDestino ID del vértice de destino.
     * @return Ruta El camino óptimo encontrado.
     */
    Ruta Asterisco(const Grafo& grafo, int idVerticeInicio, int idVerticeDestino) const;

  private:
    /**
     * @brief Realiza una relajación modificada que incorpora el costo heurístico.
     * @param grafo Referencia al grafo.
     * @param cola Cola de prioridad para la exploración.
     * @param distanciaRecorrida Vector con la distancia real acumulada desde el inicio.
     * @param costoEstimado Vector con la suma para cada vértice.
     * @param predecesor Vector para reconstruir el camino.
     * @param verticeActual ID del vértice procesado.
     * @param idDestino ID del destino final para calcular la heurística.
     * @param velocidadMaxima Parámetro para ajustar el costo teórico basado en velocidad.
     * @param reutilizaciones Referencia al contador de veces que el algoritmo NO tuvo que calcular algo de nuevo.
     */
    void RelaxModificado(const Grafo& grafo, std::priority_queue<std::pair<double,int>, std::vector<std::pair<double,int>>, std::greater<std::pair<double,int>>>& cola, std::vector<double>& distanciaRecorrida, std::vector<double>& costoEstimado, std::vector<int>& predecesor, int verticeActual, int idDestino, double velocidadMaxima, size_t& reutilizaciones) const;


    /**
     * @brief Construye un objeto Ruta a partir de una secuencia de vértices.
     * @param grafo Referencia al grafo.
     * @param caminoVertices Vector de IDs de vértices que forman el camino.
     * @return Ruta Objeto con la información del trayecto.
     */
    Ruta prepararRuta(const Grafo& grafo, const std::vector<int>& caminoVertices)const;

    /**
     * @brief Función heurística para estimar el costo restante hasta el destino.
     * @param verticeOrigen Vértice actual.
     * @param verticeDestino Vértice objetivo.
     * @param velocidadMaxima Velocidad máxima considerada para la estimación.
     * @return double Valor estimado del costo.
     */
    double heuristica(const Vertice& verticeOrigen, const Vertice& verticeDestino, double velocidadMaxima) const;
};
#endif