#ifndef ARISTA_H
#define ARISTA_H

/**
 * @class Arista
 * @brief Representa una conexión o camino entre dos vértices en el grafo.
 * Esta clase contiene: ID nodo origen, ID nodo destino, distancia en metros, 
 * velocidad permitida, dirección de la vía.
 * 
 * La dirección de la vía es un valor booleano, 
 * 1 significa que es una vía bidireccional y 0 
 * significa que la vía solo va en la dirección 
 * nodo origen hacia nodo destino.
 */
class Arista {
  private:
    /** @brief Identificador del nodo de origen. */
    int idNodoOrigen;

    /** @brief Identificador del nodo de destino. */
    int idNodoDestino;

    /** @brief Distancia en metros de la arista. */
    double distMetros;

    /** @brief Velocidad permitida en la vía. */
    double velocidadPermitida;

    /** @brief Velocidad permitida en la vía. */
    double velocidadReal;

    /** @brief Dirección (Sentido único = False, Doble sentido = True) de la vía. */
    bool direccionVia;

  public:
    /**
    *  @brief Constructor de una Arista.
     * @param idNodoOrigen ID del nodo inicial.
     * @param idNodoDestino ID del nodo final.
     * @param distMetros Distancia en metros.
     * @param velocidadPermitida Velocidad máxima permitida.
     * @param velocidadReal Velocidad real.
     * @param direccionVia Sentido de la vía.
     */
    Arista(int idNodoOrigen, int idNodoDestino, double distMetros, double velocidadPermitida, double velocidadReal, bool direccionVia);
     
    /**
    * @brief Constructor de una Arista por defecto.
     */
    Arista();
    
    /** 
    * @brief Obtiene el ID del nodo origen.
    * @return ID origen.
    */
    int getIdNodoOrigen() const;

    /** 
    * @brief Obtiene el ID del nodo destino.
    * @return ID destino.
    */
    int getIdNodoDestino() const;

    /** 
    * @brief Obtiene la distancia en metros.
    * @return Distancia.
    */
    double getDistMetros() const;

    /** 
    * @brief Obtiene la velocidad permitida.
    * @return Velocidad.
    */
    double getVelocidadPermitida() const;

    /** 
    * @brief Obtiene la velocidad real.
    * @return Velocidad.
    */
    double getVelocidadReal() const;

    /** 
    * @brief Obtiene el sentido de la vía.
    * @return true si es doble sentido, false si es sentido único.
    */
    bool getDireccionVia() const;

    /** 
    * @brief Modifica el identificador del nodo origen.
    * @param nuevoIdOrigen Nuevo ID de origen.
    */
    void setIdNodoOrigen(int nuevoIdOrigen);

    /** 
    * @brief Modifica el identificador del nodo destino.
    * @param nuevoIdDestino Nuevo ID de destino.
    */
    void setIdNodoDestino(int nuevoIdDestino);

    /** 
    * @brief Modifica la distancia de la arista.
    * @param nuevaDist Nueva distancia.
    */
    void setDistMetros(double nuevaDist);

    /** 
    * @brief Modifica la velocidad permitida.
    * @param nuevaVelocidad Nueva velocidad.
    */
    void setVelocidadPermitida(double nuevaVelocidad);

  /** 
    * @brief Modifica la velocidad real.
    * @param nuevaVelocidadReal Nueva velocidad real.
    */
    void setVelocidadReal(double nuevaVelocidadReal);

    /** 
    * @brief Modifica la dirección de la vía.
    * @param esDobleSentido Valor para definir si la vía es doble sentido.
    */
    void setDireccionVia(bool esDobleSentido);
};

#endif