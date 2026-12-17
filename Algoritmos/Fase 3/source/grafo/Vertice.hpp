#ifndef VERTICE_H
#define VERTICE_H
#include <string>

/**
   @class Vertice
   @brief Lista de puntos de interés que utilizará como nodos o vértices del grafo.
   Esta clase contiene: ID, nombre, coordinada X (latitud), coordinada Y (longitud)
*/
class Vertice {

  private:
    /** @brief Identificador del vértice. */
    int id;

    /** @brief Coordenada en el eje X (este-oeste) del vértice. */
    double X_longitud;
    
    /** @brief Coordenada en el eje Y (norte-sur) del vértice. */
    double Y_latitud;

  public:
    /**
     * @brief Constructor de un Vertice.
     * @param id Identificador numérico.
     * @param X_longitud Coordenada de latitud.
     * @param Y_latitud Coordenada de longitud.
     */
    Vertice(int id, double X_longitud, double Y_latitud);
     
    /**
     * @brief Constructor de un Vertice por defecto.
     */
    Vertice();
     
    
    /** 
    * @brief Obtiene el identificador del vertice.
    * @return Identificador.
    */
    int getId() const;

    /** 
    * @brief Obtiene las coordenadas de latitud.
    * @return Coordenada X.
    */
    double getX_longitud() const;

    /** 
    * @brief Obtiene las coordenadas de longitud.
    * @return Coordenada Y.
    */
    double getY_latitud() const;

    /**  
    * @brief Modifica el identificador del vértice.
    * @param nuevoId Nuevo identificador para asignar al vértice.
    */
    void setId(int nuevoId);

    /**  
    * @brief Modifica la coordenada X del vértice.
    * @param nuevaX_longitud Nueva coordenada en X para asignar al vértice.
    */
    void setX_longitud(double nuevaX_longitud);

    
    /**  
    * @brief Modifica la coordenada Y del vértice.
    * @param nuevaY_latitud Nueva coordenada en Y para asignar al vértice.
    */
    void setY_latitud(double nuevaY_latitud);
};

#endif