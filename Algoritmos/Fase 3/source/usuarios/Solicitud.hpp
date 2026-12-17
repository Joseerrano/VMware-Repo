#ifndef SOLICITUD_HPP
#define SOLICITUD_HPP

/**
   @class Solicitud
   @brief Esta clase contiene: ID de solicitud, ID de origen, ID de destino y prioridad [0, 1, 2].
*/

class Solicitud {
  private:
    /** @brief Identificador único de la solicitud (También es el ID del usuario). */
    int id;

    /** @brief Identificador del vértice de origen. */
    int idVerticeOrigen;

    /** @brief Identificador del vértice de destino. */
    int idVerticeDestino;

    /** @brief Nivel de prioridad [1 = baja, 2 = media, 3 = alta]. */
    int nivelPrioridad;

  public:
    /**
    * @brief Constructor de Solicitud.
    * @param id ID de la solicitud.
    * @param idVerticeOrigen ID origen.
    * @param idVerticeDestino ID destino.
    * @param nivelPrioridad Prioridad [0, 1, 2].
    */
    Solicitud(int id, int idVerticeOrigen, int idVerticeDestino, int nivelPrioridad);

    /**
    * @brief Constructor por defecto.
    */
    Solicitud();

    /** 
    * @brief Obtiene el ID de la solicitud.
    * @return ID de la solicitud.
    */
    int getId() const;

    /** 
    * @brief Obtiene el ID del usuario.
    * @return ID del usuario.
    */
    int getIdUsuario() const;

    /** 
    * @brief Obtiene el ID del vértice de origen.
    * @return ID origen.
    */
    int getIdVerticeOrigen() const;

    /** 
    * @brief Obtiene el ID del vértice de destino.
    * @return ID destino.
    */
    int getIdVerticeDestino() const;

    /** 
    * @brief Obtiene el nivel de prioridad.
    * @return Nivel de prioridad.
    */
    int getNivelPrioridad() const;

    /** 
    * @brief Modifica el ID de la solicitud.
    * @param nuevoId Nuevo ID para la solicitud.
    */
    void setId(int nuevoId);

    /** 
    * @brief Modifica el ID del usuario.
    * @param nuevoIdUsuario Nuevo ID de usuario.
    */
    void setIdUsuario(int nuevoIdUsuario);

    /** 
    * @brief Modifica el ID del vértice de origen.
    * @param nuevoIdOrigen Nuevo ID de origen.
    */
    void setIdVerticeOrigen(int nuevoIdOrigen);

    /** 
    * @brief Modifica el ID del vértice de destino.
    * @param nuevoIdDestino Nuevo ID de destino.
    */
    void setIdVerticeDestino(int nuevoIdDestino);

    /** 
    * @brief Modifica el nivel de prioridad.
    * @param nuevoNivel Nuevo nivel de prioridad.
    */
    void setNivelPrioridad(int nuevoNivel);
};

#endif