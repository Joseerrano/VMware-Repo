/*
 Credits
 Based on: Prof. Arturo Camacho, Universidad de Costa Rica
 Modified by: Prof. Allan Berrocal, Universidad de Costa Rica
*/

#pragma once

#include <cstddef>

/**
 * @enum colors
 * @brief Define los dos colores posibles para los nodos de un Árbol Rojo-Negro.
 */
enum colors { RED, BLACK };

template <typename DataType>
class RBTree;

/**
 * @class RBTreeNode
 * @brief Representa un nodo individual dentro de un Árbol Rojo-Negro.
 * @tparam DataType Tipo de dato del valor o clave que almacena el nodo.
 */
template <typename DataType>
class RBTreeNode {
 public:
  friend class RBTree<DataType>;

  /**
   * @brief Constructor por defecto.
   */
  RBTreeNode() = default;

  /**
   * @brief Constructor parametrizado para inicializar un nodo con valores específicos.
   * @param value Referencia constante al valor que se asignará como clave del nodo.
   * @param parent Puntero al nodo padre (por defecto nullptr).
   * @param left Puntero al hijo izquierdo (por defecto nullptr).
   * @param right Puntero al hijo derecho (por defecto nullptr).
   * @param c Color inicial del nodo (por defecto RED).
   */
  RBTreeNode(const DataType &value, RBTreeNode<DataType> *parent = nullptr,
             RBTreeNode<DataType> *left = nullptr,
             RBTreeNode<DataType> *right = nullptr, enum colors c = RED);

  /**
   * @brief Destructor de la clase RBTreeNode.
   */
  ~RBTreeNode();

  /**
   * @brief Obtiene el valor de la clave almacenada en el nodo.
   * @return DataType valor de la clave.
   */
  DataType getKey() const;

  /**
   * @brief Obtiene un puntero al nodo padre.
   * @return RBTreeNode<DataType>* Puntero al nodo padre.
   */
  RBTreeNode<DataType> *getParent() const;

  /**
   * @brief Obtiene un puntero al hijo izquierdo.
   * @return RBTreeNode<DataType>* Puntero al hijo izquierdo.
   */
  RBTreeNode<DataType> *getLeft() const;

  /**
   * @brief Obtiene un puntero al hijo derecho.
   * @return RBTreeNode<DataType>* Puntero al hijo derecho.
   */
  RBTreeNode<DataType> *getRight() const;

  /**
   * @brief Modifica el valor de la clave almacenada en el nodo.
   * @param key Nuevo valor para la clave.
   */
  void setKey(DataType key);

  /**
   * @brief Modifica el puntero que apunta al nodo padre.
   * @param parent Puntero al nuevo nodo padre.
   */
  void setParent(RBTreeNode<DataType> *parent);

  /**
   * @brief Modifica el puntero que apunta al hijo izquierdo.
   * @param left Puntero al nuevo hijo izquierdo.
   */
  void setLeft(RBTreeNode<DataType> *left);

  /**
   * @brief Modifica el puntero que apunta al hijo derecho.
   * @param right Puntero al nuevo hijo derecho.
   */
  void setRight(RBTreeNode<DataType> *right);

  /**
   * @brief Modifica el color del nodo.
   * @param newColor Nuevo color (RED o BLACK) para el nodo.
   */
  void setColor(enum colors newColor);

 private:
  DataType key;/**< Clave o valor almacenado en el nodo. */

  RBTreeNode<DataType> *parent;/**< Puntero al nodo padre en la jerarquía. */

  RBTreeNode<DataType> *left;/**< Puntero al subárbol o hijo izquierdo. */

  RBTreeNode<DataType> *right;/**< Puntero al subárbol o hijo derecho. */

  enum colors color;/**< Color del nodo. */
};


/**
 * @class RBTree
 * @brief Implementación de estructura de datos Árbol Rojo-Negro
 * @tparam DataType Tipo de dato que manejan las claves del árbol.
 */
template <typename DataType>
class RBTree {
 public:
  /**
   * @brief Constructor por defecto.
   */
  RBTree();

  /**
   * @brief Destructor de la clase RBTree.
   */
  ~RBTree();

  /**
   * @brief Inserta un nuevo valor en el árbol y rebalancea para mantener las propiedades del Árbol Rojo-Negro.
   * @param value Referencia constante al valor que se desea insertar.
   */
  void insert(const DataType &value);

  /**
   * @brief Elimina un valor específico del árbol si este existe, aplicando rebalanceo posterior.
   * @param value Referencia constante al valor que se desea remover.
   */
  void remove(const DataType &value);

  /**
   * @brief Busca un nodo con un valor específico a partir de un subárbol determinado.
   * @param rootOfSubtree Raíz del subárbol en el cual realizar la búsqueda.
   * @param value Valor exacto de la clave que se está buscando.
   * @return RBTreeNode<DataType>* Puntero al nodo encontrado, o el nodo nil si no existe.
   */
  RBTreeNode<DataType> *search(const RBTreeNode<DataType> *rootOfSubtree,
                               const DataType &value) const;

  /**
   * @brief Encuentra el nodo que contiene el valor mínimo en el subárbol provisto.
   * @param rootOfSubtree Raíz del subárbol a evaluar.
   * @return RBTreeNode<DataType>* Puntero al nodo con el valor mínimo.
   */
  RBTreeNode<DataType> *getMinimum(
      const RBTreeNode<DataType> *rootOfSubtree) const;

  /**
   * @brief Encuentra el nodo que contiene el valor máximo en el subárbol provisto.
   * @param rootOfSubtree Raíz del subárbol a evaluar.
   * @return RBTreeNode<DataType>* Puntero al nodo con el valor máximo.
   */
  RBTreeNode<DataType> *getMaximum(
      const RBTreeNode<DataType> *rootOfSubtree) const;

  /**
   * @brief Obtiene el sucesor de un nodo determinado en el orden del árbol.
   * @param node Puntero al nodo del cual se requiere el sucesor.
   * @return RBTreeNode<DataType>* Puntero al nodo sucesor, o el nodo nil si no tiene.
   */
  RBTreeNode<DataType> *getSuccessor(const RBTreeNode<DataType> *node) const;

  /**
   * @brief Obtiene el nodo raíz del árbol.
   * @return RBTreeNode<DataType>* Puntero al nodo raíz principal.
   */
  RBTreeNode<DataType> *getRoot() const;

  /**
   * @brief Obtiene el nodo centinela utilizado para representar las hojas y la ausencia de datos.
   * @return RBTreeNode<DataType>* Puntero al nodo centinela nil.
   */
  RBTreeNode<DataType> *getNil() const;

  /**
   * @brief Obtiene el contador actual de búsquedas que resultaron exitosas.
   * @return size_t Cantidad de búsquedas exitosas.
   */
  size_t get_succesful_search_counter() {return this->succesful_search_counter;};

  /**
   * @brief Obtiene el contador actual de eliminaciones que resultaron exitosas.
   * @return size_t Cantidad de eliminaciones exitosas.
   */
  size_t get_succesful_remove_counter() {return this->succesful_remove_counter;};

 private:
  RBTreeNode<DataType> *root;/**< Puntero a la raíz del Árbol Rojo-Negro. */
  RBTreeNode<DataType> *nil;/**< Puntero al nodo centinela que representa las hojas (externos). */

  /**
   * @brief Restaura las propiedades y el balance del Árbol Rojo-Negro después de una inserción.
   * @param nodo Puntero al nodo recién insertado que causó la posible violación.
   */
  void insertFixUp(RBTreeNode<DataType> *nodo);

  /**
   * @brief Realiza una rotación hacia la izquierda sobre un nodo dado de manera local.
   * @param nodo Puntero al nodo sobre el cual se realiza la rotación izquierda.
   */
  void leftRotate(RBTreeNode<DataType> *nodo);

  /**
   * @brief Realiza una rotación hacia la derecha sobre un nodo dado de manera local.
   * @param nodo Puntero al nodo sobre el cual se realiza la rotación derecha.
   */
  void rightRotate(RBTreeNode<DataType> *nodo);

  /**
   * @brief Reemplaza un subárbol en un nodo con otro subárbol.
   * @param nodo Puntero al nodo que va a ser reemplazado.
   * @param nodoV Puntero al nodo que tomará el lugar del anterior.
   */
  void transplant(RBTreeNode<DataType> *nodo, RBTreeNode<DataType> *nodoV);

  /**
   * @brief Restaura las propiedades y el balance del Árbol Rojo-Negro después de una eliminación.
   * @param nodo Puntero al nodo que heredó las propiedades extras o causó el desbalance.
   */
  void deleteFixUp(RBTreeNode<DataType> *nodo);

  /**
   * @brief Libera recursivamente la memoria de un nodo y sus descendientes.
   * @param nodo Puntero al nodo inicial a destruir.
   */
  void destroy(RBTreeNode<DataType> *nodo);

  // Getters para estadísticas
  mutable size_t succesful_remove_counter; /**< Registro estadístico de remociones con éxito. */
};

#include "RedBlackTree.tpp"