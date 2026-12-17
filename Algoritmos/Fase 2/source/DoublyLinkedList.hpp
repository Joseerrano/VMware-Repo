/*
 Credits
 Based on: Prof. Arturo Camacho, Universidad de Costa Rica
 Modified by: Prof. Allan Berrocal, Universidad de Costa Rica
 */

#pragma once
#include <cstddef>

template <typename DataType>
class DLList;

/**
 * @class DLListNode
 * @brief Representa un nodo dentro de una Lista Doblemente Enlazada.
 * @tparam DataType Tipo de dato que almacena el nodo.
 */
template <typename DataType>
class DLListNode {
 public:
  friend class DLList<DataType>;

  /**
   * @brief Constructor por defecto.
   */
  DLListNode();

  /**
   * @brief Constructor por parametros para inicializar un nodo con valores específicos.
   * @param value Referencia constante al valor que se asignará como clave del nodo.
   * @param next Puntero al siguiente nodo en la lista, por defecto es nulo.
   * @param prev Puntero al nodo anterior en la lista, por defecto nulo.
   */
  DLListNode(const DataType& value, DLListNode<DataType>* next = nullptr,
             DLListNode<DataType>* prev = nullptr);

  /**
   * @brief Destructor de la clase.
   */
  ~DLListNode();

  /**
   * @brief Obtiene el valor de la clave almacenada en el nodo.
   * @return DataType Valor de la clave.
   */
  DataType getKey() const;

  /**
   * @brief Obtiene un puntero al nodo anterior de la lista.
   * @return DLListNode<DataType>* Puntero al nodo anterior.
   */
  DLListNode<DataType>* getPrev() const;

  /**
   * @brief Obtiene un puntero al siguiente nodo de la lista.
   * @return DLListNode<DataType>* Puntero al siguiente nodo.
   */
  DLListNode<DataType>* getNext() const;

  /**
   * @brief Modifica el valor almacenado en el nodo.
   * @param key Nuevo valor.
   */
  void setKey(DataType key);

  /**
   * @brief Modifica el puntero al nodo anterior de la lista.
   * @param prev Puntero al nuevo nodo anterior.
   */
  void setPrev(DLListNode<DataType>* prev);

  /**
   * @brief Modifica el puntero al siguiente nodo de la lista.
   * @param next Puntero al nuevo nodo siguiente.
   */
  void setNext(DLListNode<DataType>* next);

 private:
  DataType key; /**<valor almacenado en el nodo.*/

  DLListNode<DataType>* next; /**< puntero al siguiente elemento de la lista. */

  DLListNode<DataType>* prev; /**< Puntero al elemento anterior de la lista. */
};

/**
 * @class DoublyLinkedList
 * @brief Implementación de la lista Doblemente Enlazada.
 * Utiliza un nodo centinela circular (nil) para simplificar las operaciones de inserción, 
 * búsqueda y eliminación.
 * * @tparam DataType Tipo de dato que manejan los elementos de la lista.
 */
template <typename DataType>
class DLList {
 public:
  /**
   * @brief Constructor por defecto.
   */
  DLList();

  /**
   * @brief Destructor de la clase.
   */
  ~DLList();

  /**
   * @brief Inserta un nuevo valor en la lista.
   * @param value Referencia constante al valor que se desea insertar.
   */
  void insert(const DataType& value);

  /**
   * @brief Busca un nodo que contenga un valor específico en la lista.
   * @param value Valor exacto de la clave que se está buscando.
   * @return DLListNode<DataType>* Puntero al nodo encontrado, o nil si no existe.
   */
  DLListNode<DataType>* search(const DataType& value) const;

  /**
   * @brief Busca y elimina un valor específico en la lista si este existe.
   * @param value Referencia constante al valor que se desea remover.
   */
  void remove(const DataType& value);

  /**
   * @brief Elimina directamente un nodo específico de la lista.
   * @param node Puntero directo al nodo que se desea remover de la estructura.
   */
  void remove(DLListNode<DataType>* node);

  /**
   * @brief Obtiene el nodo centinela.
   * @return DLListNode<DataType>* Puntero al nodo centinela nil.
   */
  DLListNode<DataType>* getNil() const;

  // Getters para estadísticas
  
  /**
   * @brief Obtiene el contador actual de eliminaciones exitosas.
   * @return size_t Cantidad de operaciones de borrado exitosas.
   */
  size_t get_succesful_remove_counter() const {return this->succesful_remove_counter;};
  
  /**
   * @brief Obtiene el número total de colisiones durante las búsquedas.
   * @return size_t Conteo de colisiones en búsquedas.
   */
  size_t getCollisions() const {return this->search_collisions;};

  // Necesario para revisar colisiones en ChainedHashTable
  
  /**
   * @brief Verifica si la lista se encuentra vacía.
   * @return true Si la lista no tiene elementos de datos.
   * @return false Si la lista contiene al menos un elemento insertado.
   */
  bool isEmpty() const {return this->empty;};

 private:
  DLListNode<DataType>* nil;/**<Puntero al nodo centinela de la lista.*/

  // Getters para estadísticas
  mutable size_t succesful_remove_counter = 0; /**< Registro de eliminaciones exitosas.*/
  // Variable para estadísticas
  bool empty; /**<bandera, indica el estado de vaciado de la lista.*/
  mutable size_t search_collisions;/**< Registro de colisiones en búsquedas.*/
};

#include "DoublyLinkedList.tpp"