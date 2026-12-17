/*
 Credits
 Modified by: Prof. Allan Berrocal, Universidad de Costa Rica
 */
#pragma once
#include <cstdint>
#include <cstddef>
#include <vector>
#include "Constants.hpp"


/**
 * @class OpenAddressHashTable
 * @brief Implementación de una tabla hash que aplica direccionamiento abierto.
 * Esta clase almacena datos de tipo DataType y gestiona las colisiones
 * por medio de técnicas de direccionamiento abierto.
 * @tparam DataType Tipo de datos que se almacenarán en la tabla hash.
 */
template <typename DataType>

class OpenAddressHashTable {
 public:
 /**
   * @brief Constructor que inicializa la tabla hash con un tamaño específico.
   * @param size Capacidad de la tabla hash.
   */
  OpenAddressHashTable(size_t size);

  /**
   * @brief Destructor de la tabla hash.
   */
  ~OpenAddressHashTable();

  /**
   * @brief Inserta un elemento en la tabla hash.
   * @param value Es una referencia constante al elemento que se desea insertar.
   */
  void insert(const DataType& value);

  /**
   * @brief Busca un elemento en la tabla hash.
   * @param value Referencia constante al elemento a buscar.
   * @return size_t Índice donde se encuentra el elemento, puede ser un valor de desborde si no se encuentra.
   */
  size_t search(const DataType& value) const;

  /**
   * @brief Elimina un elemento de la tabla hash.
   * @param value Referencia constante al elemento que a eliminar.
   */
  void remove(const DataType& value);

  /**
   * @brief Obtiene el tamaño total de la tabla hash.
   * @return size_t Capacidad de la tabla.
   */
  size_t getSize() const;

  /**
   * @brief Obtiene un puntero al arreglo de colisiones globales acumuladas.
   * @return size_t* Puntero al arreglo que registra colisiones.
   */
  size_t* getCollisions() const {return this->collisions;};

  /**
   * @brief Permite establecer el número de llaves insertadas.
   * @param num Cantidad de llaves a registrar.
   */
  void set_keys_inserted(const size_t num) {this->keys_inserted = num;};

  /**
   * @brief Obtiene el contador de eliminaciones exitosas realizadas.
   * @return size_t Número de remociones exitosas.
   */
  size_t get_succesful_remove_counter() {return this->succesful_remove_counter;};

  /**
   * @brief Obtiene la cantidad de colisiones ocurridas por inserción.
   * @return std::vector<size_t> Vector con el conteo de colisiones por inserción.
   */
  std::vector<size_t> get_collisions_per_insert() {return collisions_per_insert;};
  
  /**
   * @brief Obtiene la cantidad de colisiones ocurridas por búsqueda.
   * @return std::vector<size_t> Vector con el conteo de colisiones por búsqueda.
   */
  std::vector<size_t> get_collisions_per_search() {return collisions_per_search;};
 
  /**
   * @brief Obtiene la cantidad de colisiones ocurridas por eliminación.
   * @return std::vector<size_t> Vector con el conteo de colisiones por eliminación.
   */
  std::vector<size_t> get_collisions_per_removal() {return collisions_per_removal;};

  /**
   * @brief Limpia el historial del vector de colisiones por búsqueda.
   */
  void reset_collision_per_search() {this->collisions_per_search.clear();};

  /**
   * @brief Obtiene el índice actual de las colisiones por insercion.
   * @return size_t Índice de colisiones de insercion.
   */
  size_t get_index_collisions_per_insert() {return index_collisions_per_insert;};
  
  /**
   * @brief Obtiene el índice actual de las colisiones por busqueda.
   * @return size_t Índice de colisiones de busqueda.
   */
  size_t get_index_collisions_per_search() {return index_collisions_per_search;};

  /**
   * @brief Obtiene el índice actual de las colisiones por eliminacion.
   * @return size_t Índice de colisiones de eliminacion
   */
  size_t get_index_collisions_per_removal() {return index_collisions_per_removal;};

  /**
   * @brief Establece el índice de colisiones por inserción.
   * @param value Nuevo valor del índice.
   */
  void set_index_collisions_per_insert(size_t value) {index_collisions_per_insert = value;};
  
  
  /**
   * @brief Establece el índice de colisiones por búsqueda.
   * @param value Nuevo valor del índice.
   */
  void set_index_collisions_per_search(size_t value) {index_collisions_per_search = value;};
  
  /**
   * @brief Establece el índice de colisiones por eliminación.
   * @param value Nuevo valor del índice.
   */
  void set_index_collisions_per_removal(size_t value) {index_collisions_per_removal = value;};

  /**
   * @brief Le asigna el valor 0 al índice de colisiones por inserción.
   */
  void reset_index_collisions_per_insert() {index_collisions_per_insert = 0;};
  
   /**
   * @brief Le asigna el valor 0 al índice de colisiones por búsqueda.
   */
  void reset_index_collisions_per_search() {index_collisions_per_search = 0;};
  
  /**
   * @brief Le asigna el valor 0 al índice de colisiones por eliminacion.
   */
  void reset_index_collisions_per_removal() {index_collisions_per_removal = 0;};

 private:
  size_t size;                          /**< Tamaño máxima de la tabla hash. */
  mutable size_t collisions[4];         /**<Arreglo para registrar colisiones. */
  size_t keys_inserted;                 /**<Cantidad actual de elementos insertados*/
  mutable size_t succesful_remove_counter; /**<Contador de operaciones de borrado exitosas. */
  std::vector<DataType> table;          /**<Vector interno de la tabla hash */

  mutable size_t index_collisions_per_insert;  /**<Índice de control para colisiones por inserción. */
  mutable size_t index_collisions_per_search;  /**< Índice de control para colisiones por búsqueda.*/
  mutable size_t index_collisions_per_removal; /**< Índice de control para colisiones por eliminación*/
  mutable std::vector<size_t> collisions_per_insert;  /**<Historial estructurado de colisiones en inserciones*/
  mutable std::vector<size_t> collisions_per_search;  /**<Historial estructurado de colisiones en búsquedas */
  mutable std::vector<size_t> collisions_per_removal; /**< Historial estructurado de colisiones en eliminaciones*/

  /**
   * @brief Función de dispersión
   * @param k Llave a procesar.
   * @return uint64_t Valor hash resultante
   */
  uint64_t dispersion(uint64_t k) const;

  /**
   * @brief Primera función hash para direccionamiento abierto.
   * @param k Llave numérica
   * @return uint64_t Valor hash calculado.
   */
  uint64_t h1(uint64_t k) const;

  /**
   * @brief Segunda función hash auxiliar para direccionamiento abierto
   * @param k Llave numérica
   * @return uint64_t Valor hash.
   */
  uint64_t h2(uint64_t k) const;

/**
   * @brief Aplica el algoritmo de Doble Hashing para resolver colisiones.
   * @param k Llave numérica.
   * @param i Número de intento o iteración de colisión.
   * @return uint64_t Índice libre calculado en la tabla hash.
   */  
  uint64_t dobleHashing(uint64_t k, uint64_t i) const;
};

#include "OpenAddressHashTable.tpp"