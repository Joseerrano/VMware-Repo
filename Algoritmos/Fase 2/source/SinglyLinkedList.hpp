/*
 Credits
 Based on: Prof. Arturo Camacho, Universidad de Costa Rica
 Modified by: Prof. Allan Berrocal, Universidad de Costa Rica
*/

#pragma once
#include <cstddef>

template <typename DataType>
class SLList;

/**
 * @class SLListNode
 * @brief Representa un nodo individual dentro de una Lista Simplemente Enlazada.
 * @tparam DataType Tipo de dato que almacena el nodo.
 */
template <typename DataType>
class SLListNode {
 public:
  friend class SLList<DataType>;

  /**
   * @brief Constructor por defecto de la clase SLListNode.
   */
  SLListNode();

  /**
   * @brief Constructor por parametros.
   * @param value Referencia constante al valor que se asignará como clave del nodo.
   * @param next Puntero al siguiente nodo en la lista (por defecto nullptr).
   */
  SLListNode(const DataType& value, SLListNode<DataType>* next = nullptr);

  /**
   * @brief Destructor de la clase SLListNode.
   */
  ~SLListNode();

  /**
   * @brief Obtiene el valor de la clave almacenada en el nodo.
   * @return DataType Copia del valor de la clave.
   */
  DataType getKey() const;

  /**
   * @brief Obtiene un puntero al siguiente nodo de la lista.
   * @return SLListNode<DataType>* Puntero al siguiente nodo.
   */
  SLListNode<DataType>* getNext() const;

  /**
   * @brief Modifica el valor de la clave almacenada en el nodo.
   * @param key Nuevo valor para la clave.
   */
  void setKey(DataType key);

  /**
   * @brief Modifica el puntero que apunta al siguiente nodo de la lista.
   * @param newNode Puntero al nuevo nodo siguiente.
   */
  void setNext(SLListNode<DataType>* newNode);

 private:
  DataType key; /**<valor almacenado en el nodo. */

  SLListNode<DataType>* next; /**< Puntero al siguiente elemento de la lista. */
};

/**
 * @class SLList
 * @brief Implementación de la Lista Simplemente Enlazada.
 * * Esta estructura utiliza un nodo centinela (nil) para optimizar y simplificar las operaciones
 * de inserción, búsqueda y eliminación de elementos.
 * @tparam DataType Tipo de dato que manejan los elementos de la lista.
 */
template <typename DataType>
class SLList {
 public:
  /**
   * @brief Constructor por defecto.
   */
  SLList();

  /**
   * @brief Destructor de la clase SLList.
   */
  ~SLList();

  /**
   * @brief Inserta un nuevo valor al inicio o en la posición correspondiente de la lista.
   * @param value Referencia constante al valor que se desea insertar.
   */
  void insert(const DataType& value);

  /**
   * @brief Busca un nodo que contenga un valor específico en la lista.
   * @param value Valor exacto de la clave que se está buscando.
   * @return SLListNode<DataType>* Puntero al nodo encontrado, o el nodo nil si no existe en la lista.
   */
  SLListNode<DataType>* search(const DataType& value) const;

  /**
   * @brief Elimina un valor específico en la lista si este existe.
   * @param value Referencia constante al valor que se desea remover.
   */
  void remove(const DataType& value);

  /**
   * @brief Obtiene el nodo centinela utilizado para representar el final de la lista y la ausencia de datos.
   * @return SLListNode<DataType>* Puntero al nodo centinela nil.
   */
  SLListNode<DataType>* getNil() const;
  
  /**
   * @brief Obtiene el contador actual de eliminaciones que resultaron exitosas.
   * @return size_t Cantidad de operaciones de borrado exitosas.
   */
  size_t get_succesful_remove_counter() {return this->succesful_remove_counter;};

 private:
  SLListNode<DataType>* nil; /**< Puntero al nodo centinela de la lista. */

  // Getters para estadísticas
  mutable size_t succesful_remove_counter = 0; /**< Registro estadístico eliminaciones con éxito. */
};

#include "SinglyLinkedList.tpp"