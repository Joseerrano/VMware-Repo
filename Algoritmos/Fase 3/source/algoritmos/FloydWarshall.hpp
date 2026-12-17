#ifndef FLOYDWARSHALL_H
#define FLOYDWARSHALL_H

#include <vector>
#include <iostream>
#include <limits>
#include <algorithm>

#include "../grafo/Grafo.hpp"
#include "../grafo/Arista.hpp"
#include "../grafo/Vertice.hpp"
#include "../grafo/Ruta.hpp"

using Caminos_Y_Predecesores = std::pair<std::vector<std::vector<double>>, std::vector<std::vector<int>>>;

class FloydWarshall {
  public:
    /**
     * @brief Calcula la ruta más corta entre dos vértices en un grafo.
     * @param grafo Referencia al objeto Grafo sobre el cual se realizará la búsqueda.
     * @param idVerticeInicio ID del vértice de origen.
     * @param idVerticeDestino ID del vértice de destino.
     * @return Ruta Objeto que contiene la secuencia de vértices y la información del trayecto.
     */
    Ruta floydWarshall(const Grafo& grafo, int idVerticeInicio, int idVerticeDestino, Caminos_Y_Predecesores par_caminos_predecesores);

    /**
     * @brief Calcula la ruta más corta entre dos vértices en un grafo.
     * @param grafo Referencia al objeto Grafo sobre el cual se realizará la búsqueda.
     * @return Un par conformado por una matriz de caminos y una matriz de predecesores.
     */
    Caminos_Y_Predecesores init_caminos_y_predecesores(Grafo grafo, int n);

  private:
    /**
     * @brief Construye un objeto Ruta a partir de una secuencia de IDs de vértices.
     * @param grafo Referencia al grafo.
     * @param caminoVertices Vector que contiene los IDs de los vértices en orden desde el origen al destino.
     * @return Ruta El objeto Ruta construido.
     */
    Ruta prepararRuta(const Grafo& grafo, const std::vector<int>& caminoVertices)const;

    /**
     * @brief Imprime la ruta en terminal del vertice de inicio al vertice final dados.
     * @param predecesores Matriz de predecesores de cada vertice del grafo.
     * @param idVerticeInicio ID del vértice de origen.
     * @param idVerticeDestino ID del vértice de destino.
     */
    void imprimirRuta(const std::vector<std::vector<int>> predecesores, int idVerticeInicio, int idVerticeDestino) const;
};

#endif