#ifndef RUTA_H
#define RUTA_H

#include "Arista.hpp"
#include <vector>

/**
 * @class Ruta
 * @brief Representa un camino especifico, esta conformado por las aristas visitadas.
 */
class Ruta {
private:
    /** 
     * @brief Tiempo estimado de viaje. 
     */
    double tiempoEstimadoViaje;

    /** 
     *@brief Tiempo teórico de viaje. 
     */
    double tiempoTeoricoViaje;

    /** 
     *@brief Colección de aristas que conforman la ruta. 
     */
    std::vector<Arista> rutaSeguida;

public:
    /**
     *@brief Constructor por defecto de la clase Ruta.
     */
    Ruta();

    /** 
     *@brief Obtiene el tiempo estimado de viaje.
     *@return Tiempo estimado.
     */
    double getTiempoEstimadoViaje() const;

    /** 
     *@brief Obtiene el tiempo teórico de viaje.
     *@return Tiempo teórico.
     */
    double getTiempoTeoricoViaje() const;

    /** 
     *@brief Obtiene la lista de aristas que componen la ruta.
     *@return Vector de objetos Arista.
     */
    const std::vector<Arista>& getRutaSeguida() const;

    /** 
     *@brief Modifica el tiempo estimado de viaje.
     *@param nuevoTiempo Nuevo valor de tiempo estimado.
     */
    void setTiempoEstimadoViaje(double nuevoTiempo);

    /** 
     *@brief Modifica el tiempo teórico de viaje.
     *@param nuevoTiempo Nuevo valor de tiempo teórico.
     */
    void setTiempoTeoricoViaje(double nuevoTiempo);

     /** 
     *@brief agrega una nueva arista al camino
     *@param nuevaArista Vector con las nuevas aristas.
     */
    void agregarArista(const Arista& nuevaArista);

    /**
     * @brief Construye un objeto Ruta a partir de una secuencia de IDs de vértices.
     * @param grafo Referencia al grafo.
     * @param caminoVertices Vector que contiene los IDs de los vértices en orden desde el origen al destino.
     * @return Ruta El objeto Ruta construido.
     */
    double calcularTiempoTeorico(const std::vector<Arista>& rutaSeguida) const;
};

#endif