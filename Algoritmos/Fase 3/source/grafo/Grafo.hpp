#ifndef GRAFO_H
#define GRAFO_H

#include <vector>
#include <stdexcept>
#include <unordered_map>

#include "Vertice.hpp"
#include "Arista.hpp"

class Grafo {
  private:
    /** @brief Vértices del grafo. */
    std::vector<Vertice> vertices;
    
    /** @brief Lista de adyacencia que almacena las aristas por vértice. */
    std::vector<std::vector<Arista>> listaAdyacencia;

    /** @brief Guarda el índice de los vértices en el vector vertices en base al ID. */
    std::unordered_map<int, size_t> index_ID;

    /** @brief Cantidad de veces que el algoritmo utilizó información previamente calculada. */
    mutable size_t reutilizaciones;

  public:
    /** 
    * @brief Constructor de la clase Grafo. 
    */
    Grafo();

    /** 
    * @brief Agrega un vértice al grafo. 
    * @param vert El objeto Vertice a añadir.
    */
    void agregarVertice(const Vertice& vert);

    /** 
    * @brief Agrega una arista al grafo. 
    * @param a El objeto Arista a añadir.
    */
    void agregarArista(const Arista& a);

    /**
    * @brief Obtiene una arista específica entre dos nodos. 
    * @param idNodoOrigen ID del vértice de origen.
    * @param idNodoDestino ID del vértice de destino.
    * @return Referencia constante al objeto Arista encontrado.
    */
    const Arista& getArista(int idNodoOrigen, int idNodoDestino) const;
    
    /** 
    * @brief Obtiene un vértice por su identificador. 
    * @param idVertice ID del vértice a buscar.
    * @return Referencia constante al objeto Vertice encontrado.
    */
    const Vertice& getVertice(int idVertice) const;

    /** 
    * @brief Obtiene el índice del vértice en el vector vértices.
    * @param idVertice ID del vértice a buscar.
    * @return Índice del vértice en la lista de vértices.
    */
    int getIndexVert(int idVertice) const;

    /** 
    * @brief Obtiene el conjunto de todos los vértices. 
    * @return Vector constante de objetos Vertice.
    */
    const std::vector<Vertice>& getVertices() const;

    /** 
    * @brief Obtiene la lista de adyacencia completa. 
    * @return Matriz de adyacencia representada como vector de vectores de Arista.
    */
    const std::vector<std::vector<Arista>>& getListaAdyacencia() const;

    /** 
    * @brief Obtiene la lista de adyacencia completa y modificable. 
    * @return Matriz de adyacencia representada como vector de vectores de Arista.
    */
    std::vector<std::vector<Arista>>& getListaAdyacenciaMutable();

    /** 
    * @brief Obtiene las aristas asociadas a un vértice específico. 
    * @param idVertice ID del vértice del cual se quieren obtener las aristas.
    * @return Vector de objetos Arista conectados al vértice.
    */
    std::vector<Arista> getAristasDeVertice(int idVertice) const;

    /** 
    * @brief Obtiene el total de reutilizaciones de información ya calculada que el algoritmo utilizó.
    * @return Cantidad de reutilizaciones de información durante la ejecución del algoritmo.
    */
    size_t getReutilizaciones() const;

    /**
    * @brief Configura el total de reutilizaciones de información ya calculada que el algoritmo utilizó.
    * @param reutilizaciones Cantidad de reutilizaciones de información durante la ejecución del algoritmo.
    */
    void sumReutilizaciones(size_t reutilizaciones) const;

    /**
    * @brief Configura el total de reutilizaciones de información ya calculada que el algoritmo utilizó.
    * @param reutilizaciones Cantidad de reutilizaciones de información durante la ejecución del algoritmo.
    */
    void resetReutilizaciones() const;

    /** 
    * @brief Obtiene el valor máximo de velocidad en las aristas del grafo.
    * @return El valor de la velocidad máxima encontrada como double.
    */
    double velocidadMaximaPermitida() const;
};

#endif