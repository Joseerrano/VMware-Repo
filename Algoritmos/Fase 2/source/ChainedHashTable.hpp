/*
 Credits
 Based on: Prof. Arturo Camacho, Universidad de Costa Rica
 Modified by: Prof. Allan Berrocal, Universidad de Costa Rica
 */

#pragma once
#include <cstdint>
#include <vector>
#include <cmath>
#include <cstddef>
#include <iostream>
#include "DoublyLinkedList.hpp"
#include "Constants.hpp"

/**
 * @class ChainedHashTable
 * @brief Implementación de una tabla hash genérica utilizando encadenamiento.
 * Esta estructura resuelve las colisiones mediante el almacenamiento de listas doblemente 
 * enlazadas en cada una de sus posiciones.
 * * @tparam DataType Tipo de datos de los elementos que se van a almacenar en la tabla hash.
 */
template <typename DataType>

class ChainedHashTable {
 public:
  /**
   * @brief Constructor que inicializa la tabla hash con tamaño específico.
   * @param size Capacidad inicial de la tabla hash.
   */
  ChainedHashTable(size_t size);

  /**
   * @brief Destructor de la clase.
   */
  ~ChainedHashTable();

  /**
   * @brief Inserta un nuevo elemento dentro de la tabla hash.
   * @param value Referencia constante al elemento que se desea insertar.
   */
  void insert(const DataType& value);

  /**
   * @brief Busca un elemento dentro de la tabla hash.
   * @param value Referencia constante al elemento que se desea buscar.
   * @return DLListNode<DataType>* Puntero al nodo encontrado.
   */
  DLListNode<DataType>* search(const DataType& value) const;

  /**
   * @brief Elimina un elemento de la tabla hash si este existe.
   * @param value Referencia constante al elemento que se desea remover.
   */
  void remove(const DataType& value);

  /**
   * @brief Obtiene el tamaño o capacidad máxima de la tabla hash.
   * @return size_t Cantidad de posiciones disponibles de la tabla.
   */
  size_t getSize() const;

  // Getters y setters para estadísticas
  /**
   * @brief Devuelve el contador total de eliminaciones exitosas.
   * @return size_t Número de remociones con éxito.
   */
  size_t get_succesful_remove_counter() const;

  /**
   * @brief Establece la cantidad de llaves insertadas.
   * @param num Número de llaves a registrar.
   */
  void set_keys_inserted(const size_t num) {this->keys_inserted = num;};

  /**
   * @brief Obtiene la cantidad total de llaves insertadas.
   * @return size_t Número de llaves registradas.
   */
  size_t get_keys_inserted() const {return this->keys_inserted;};

  /**
   * @brief Obtiene un puntero al arreglo que registra las colisiones.
   * @return size_t* Puntero al arreglo estático de colisiones.
   */
  size_t* get_collisions() const {return this->collissions;};
  
  /**
   * @brief Obtiene el vector con el conteo de colisiones por búsqueda realizada.
   * @return std::vector<size_t> Historial de colisiones por búsqueda.
   */
  std::vector<size_t> get_collisions_per_search() {return collisions_per_search;};

  /**
   * @brief Obtiene el vector con el conteo histórico de colisiones por cada eliminación realizada.
   * @return std::vector<size_t> Historial de colisiones por eliminación.
   */
  std::vector<size_t> get_collisions_per_removal() {return collisions_per_removal;};

  /**
   * @brief Obtiene el índice de control para el rastreo de colisiones por búsqueda.
   * @return size_t Índice de control de búsquedas.
   */
  size_t get_index_collisions_per_search() {return index_collisions_per_search;};

  /**
   * @brief Obtiene el índice de control para el rastreo de colisiones por eliminación.
   * @return size_t Índice de control de eliminaciones.
   */
  size_t get_index_collisions_per_removal() {return index_collisions_per_removal;};

  /**
   * @brief Establece el índice de control de colisiones por búsqueda.
   * @param value Nuevo valor para el índice.
   */
  void set_index_collisions_per_search(size_t value) {index_collisions_per_search = value;};

  /**
   * @brief Establece el índice de control de colisiones por eliminación.
   * @param value Nuevo valor para el índice.
   */
  void set_index_collisions_per_removal(size_t value) {index_collisions_per_removal = value;};

  /**
   * @brief Coloca en 0 el índice de control de colisiones por búsqueda.
   */
  void reset_index_collisions_per_search() {index_collisions_per_search = 0;};

  /**
   * @brief Coloca en 0 el índice de control de colisiones por eliminación.
   */
  void reset_index_collisions_per_removal() {index_collisions_per_removal = 0;};

 private:
  size_t size; /**< cantidad total de espacios de la tabla hash.*/

  std::vector<DLList<DataType>> table;  /**< Contenedor interno estructurado como un vector de listas doblemente enlazadas. */

  // Funciones adicionales agregadas
  
  /**
   * @brief Función de dispersión matemática encargada de mapear llaves a índices válidos de la tabla.
   * @param key Referencia constante a la clave de entrada a evaluar.
   * @return size_t Índice resultante dentro del rango establecido por el tamaño de la tabla.
   */
  size_t hash_function(const DataType& key) const;

  // Getters para estadísticas
  mutable size_t index_collisions_per_search; /**< Índice para el control de colisiones en búsquedas. */
  mutable size_t index_collisions_per_removal;/**< Índice para el control de colisiones en eliminaciones. */
  mutable std::vector<size_t> collisions_per_search;/**<Historial de colisiones individuales en búsquedas. */
  mutable std::vector<size_t> collisions_per_removal;/**<Historial de colisiones individuales en eliminaciones. */
  mutable size_t succesful_search_counter;/**< Contador de operaciones de búsqueda exitosas. */
  mutable size_t succesful_remove_counter;/**< Contador de operaciones de eliminación exitosas. */
  mutable size_t keys_inserted; /**< Registro del número total de elementos insertados. */
  mutable size_t collissions[4];/**< Arreglo clasificar almacenar colisiones. */
};

#include "ChainedHashTable.tpp"