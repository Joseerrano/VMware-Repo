#ifndef LECTURADEARCHIVOS_HPP
#define LECTURADEARCHIVOS_HPP

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <unordered_map>

#include "../usuarios/Usuario.hpp"

class Lector {
  private:
    /** @brief Índice para mover +1 espacio en el map nombres_usuarios */
    int index_nombres_usuarios;

    /** @brief Map contenedor de los nombres de los usuarios según el id.
        Necesario ya que los datos de los archivos se guardan todos (excepto este) un map de doubles. */
    mutable std::unordered_map<int, std::string> nombres_usuarios;

  public:
    /** 
    * @brief Constructor de la clase Lector.
    */
    Lector();

    /** 
    * @brief Obtiene un map con los nombres de usuarios (string) en base al id de estos.
    * @return Map de los nombres de usuario con sus id como índice.
    */
    std::unordered_map<int, std::string> getNombres_usuarios() const;

    /**
    * @brief Añade un nombre de usuario al map local: nombres_usuarios.
    * @param id Id del usuario para que sirve de índice en el Map.
    * @param nombre Nombre a añadir al map de nombres de usuarios.
    */
    void add_nombre(int id, std::string nombre) const;

    /**
     * @brief Lee a partir de un archivo (.csv) encabezados y datos numéricos.
     * @param ruta Ruta del archivo.
     * @param tipo Tipo de datos del archivo (vértices, aristas, usuarios o solicitudes).
     * @return Map, siendo sus llaves los encabezados del archivo y los datos contenidos en cada uno.
     */
    std::unordered_map<std::string, std::vector<double>> leerArchivo(const std::string ruta, const std::string tipo);

    /**
     * @brief Limpia el vector de encabezados.
     * @param s Variable de encabezado.
     */
    void limpiar(std::string& s);

    
};

#endif 