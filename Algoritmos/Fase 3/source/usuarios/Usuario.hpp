#ifndef USUARIO_H
#define USUARIO_H
#include <string>

/**
   @class Usuario
   @brief Usuario del sistema con un nivel de prioridad asociado.
   Esta clase contiene: ID, nombre y nivel de prioridad [1, 2, 3], (3 es el nivel mas alto de prioridad).
*/

class Usuario {
  private:
    /** @brief Identificador del usuario. */
    int id;

    /** @brief Nombre del usuario. */
    std::string nombre;

    /** @brief Nivel de prioridad (baja = 1, media = 2, alta = 3) */
    int nivelPrioridad;

  public:
    /**
     * @brief Constructor de un Usuario.
     * @param id Identificador numérico.
     * @param nombre Nombre del usuario.
     * @param nivelPrioridad Nivel de prioridad [0, 1, 2].
     */
    Usuario(int id, const std::string& nombre, int nivelPrioridad);

    /**
     * @brief Constructor de un Usuario por defecto.
     */
    Usuario();

    /** 
    * @brief Obtiene el ID del usuario.
    * @return ID.
    */
    int getId() const;

    /** 
    * @brief Obtiene el nombre del usuario.
    * @return Nombre.
    */
    const std::string& getNombre() const;

    /** 
    * @brief Obtiene el nivel de prioridad.
    * @return Nivel de prioridad [0, 1, 2].
    */
    int getNivelPrioridad() const;

    /** 
    * @brief Modifica el identificador del usuario.
    * @param nuevoId Nuevo ID para asignar al usuario.
    */
    void setId(int nuevoId);

    /** 
    * @brief Modifica el nombre del usuario.
    * @param nuevoNombre Nuevo nombre para asignar al usuario.
    */
    void setNombre(const std::string& nuevoNombre);

    /** 
    * @brief Modifica el nivel de prioridad.
    * @param nuevoNivel Nuevo nivel [0, 1, 2].
    */
    void setNivelPrioridad(int nuevoNivel);
};

#endif