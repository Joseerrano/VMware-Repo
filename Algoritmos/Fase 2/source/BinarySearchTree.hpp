/*
 Credits
 Based on: Prof. Arturo Camacho, Universidad de Costa Rica
 Modified by: Prof. Allan Berrocal, Universidad de Costa Rica
 */

#pragma once
#include <cstddef>
#include <vector>
#include <stack>
#include "Constants.hpp"

template <typename DataType>
class BSTree;

/**
 * @class BSTreeNode
 * @brief Representa un nodo individual dentro de un Árbol Binario de Búsqueda.
 * Cada nodo almacena una clave genérica junto con punteros a su 
 * nodo padre, hijo izquierdo e hijo derecho.
 * @tparam DataType Tipo de dato del valor o clave que almacena el nodo.
 */
template <typename DataType>
class BSTreeNode {
 public:
  friend class BSTree<DataType>;

  /**
   * @brief Constructor por defecto. Inicializa los punteros a nullptr.
   */
  BSTreeNode();

  /**
   * @brief Constructor con parametros que inicializa un nodo con valores específicos.
   * @param value Referencia constante al valor que se asignará como clave del nodo.
   * @param parent Puntero al nodo padre (por defecto nullptr).
   * @param left Puntero al hijo izquierdo (por defecto nullptr).
   * @param right Puntero al hijo derecho (por defecto nullptr).
   */
  BSTreeNode(const DataType &value, BSTreeNode<DataType> *parent = nullptr,
             BSTreeNode<DataType> *left = nullptr,
             BSTreeNode<DataType> *right = nullptr);

   /**
   * @brief Destructor de la clase BSTreeNode.
   */
  ~BSTreeNode();

  /**
   * @brief Obtiene el valor de la clave almacenada en el nodo.
   * @return DataType el valor de la clave.
   */
  DataType getKey() const;

  /**
   * @brief Obtiene un puntero al nodo padre.
   * @return BSTreeNode<DataType>* Puntero al nodo padre o nullptr si es la raíz.
   */
  BSTreeNode<DataType> *getParent() const;

  /**
   * @brief Obtiene un puntero al hijo izquierdo.
   * @return BSTreeNode<DataType>* Puntero al hijo izquierdo o nullptr si no tiene.
   */
  BSTreeNode<DataType> *getLeft() const;

  /**
   * @brief Obtiene un puntero al hijo derecho.
   * @return BSTreeNode<DataType>* Puntero al hijo derecho o nullptr si no tiene.
   */
  BSTreeNode<DataType> *getRight() const;

  /**
   * @brief Modifica el puntero que apunta al nodo padre.
   * @param parent Puntero al nuevo nodo padre.
   */
  void setParent(BSTreeNode<DataType> *parent);

  /**
   * @brief Modifica el puntero que apunta al hijo izquierdo.
   * @param left Puntero al nuevo hijo izquierdo.
   */
  void setLeft(BSTreeNode<DataType> *left);

  /**
   * @brief Modifica el puntero que apunta al hijo derecho.
   * @param right Puntero al nuevo hijo derecho.
   */
  void setRight(BSTreeNode<DataType> *right);

 private:
   DataType key;                        /**< clave o valor almacenado en el nodo. */
  
   BSTreeNode<DataType> *parent = nullptr; /**<puntero al nodo padre. */
  
  BSTreeNode<DataType> *left = nullptr;   /**< puntero al hijo izquierdo. */
  
  BSTreeNode<DataType> *right = nullptr;  /**< puntero al hijo derecho. */
};

/**
 * @class BSTree
 * @brief Implementación de Árbol Binario de Búsqueda (BST).
 * Operaciones de inserción, eliminación, búsquedas y recorridos.
 * Posee contadores estadísticos de rendimiento.
 * @tparam DataType Tipo de dato que manejan las claves del árbol.
 */
template <typename DataType>
class BSTree {
 public:
 /**
   * @brief Constructor por defecto.
   */
  BSTree();

  /**
   * @brief Destructor de la clase BSTree.
   */
  ~BSTree();

  /**
   * @brief Inserta un nuevo valor en el árbol.
   * @param value Referencia constante al valor que se desea insertar.
   */
  void insert(const DataType &value);
 /**
   * @brief Elimina un valor específico del árbol si este existe.
   * @param value Referencia constante al valor que se desea remover.
   */
  void remove(const DataType &value);

  /**
   * @brief Realiza un recorrido en orden (Inorder Walk).
   * @param rootOfSubtree Puntero a la raíz del subárbol desde donde inicia el recorrido.
   */
  void inorderWalk(BSTreeNode<DataType> *rootOfSubtree) const;

  /**
   * @brief Realiza un recorrido en preorden (Preorder Walk).
   * @param rootOfSubtree Puntero a la raíz del subárbol desde donde inicia el recorrido.
   */
  void preorderWalk(BSTreeNode<DataType> *rootOfSubtree) const;

  /**
   * @brief Realiza un recorrido en postorden (Postorder Walk).
   * @param rootOfSubtree Puntero a la raíz del subárbol desde donde inicia el recorrido.
   */
  void postorderWalk(BSTreeNode<DataType> *rootOfSubtree) const;

  /**
   * @brief Busca un nodo con un valor específico a partir de un subárbol.
   * @param rootOfSubtree Raíz del subárbol en el cual realizar la búsqueda.
   * @param value Valor exacto de la clave que se está buscando.
   * @return BSTreeNode<DataType>* Puntero al nodo encontrado, o nullptr si no existe en el subárbol.
   */
  BSTreeNode<DataType> *search(const BSTreeNode<DataType> *rootOfSubtree,
                               const DataType &value) const;

  /**
   * @brief Encuentra el nodo que contiene el valor mínimo en el subárbol provisto.
   * @param rootOfSubtree Raíz del subárbol a evaluar.
   * @return BSTreeNode<DataType>* Puntero al nodo con el valor mínimo.
   */
  BSTreeNode<DataType> *getMinimum(
      const BSTreeNode<DataType> *rootOfSubtree) const;

  /**
   * @brief Encuentra el nodo que contiene el valor máximo en el subárbol provisto.
   * @param rootOfSubtree Raíz del subárbol a evaluar.
   * @return BSTreeNode<DataType>* Puntero al nodo con el valor máximo.
   */
  BSTreeNode<DataType> *getMaximum(
      const BSTreeNode<DataType> *rootOfSubtree) const;

  /**
   * @brief Obtiene el sucesor de un nodo determinado en el orden del BST.
   * @param node Puntero al nodo del cual se requiere el sucesor.
   * @return BSTreeNode<DataType>* Puntero al nodo sucesor, o nullptr si no tiene.
   */
  BSTreeNode<DataType> *getSuccessor(const BSTreeNode<DataType> *node) const;

  /**
   * @brief Obtiene el nodo raíz del árbol binario.
   * @return BSTreeNode<DataType>* Puntero al nodo raíz principal.
   */
  BSTreeNode<DataType> *getRoot() const;

  /**
   * @brief Realiza una inserción optimizada.
   */
  void fastInsert(size_t n);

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
  BSTreeNode<DataType> *root; /**<Puntero a la raíz del Árbol Binario de Búsqueda.*/
  BSTreeNode<DataType> *tail; /**<Puntero al último elemento insertado (optimización para fastInsert).*/

  /**
   * @brief Reemplaza un subárbol como hijo de su padre con otro subárbol.
   * @param node_to_replace Puntero al nodo que va a ser reemplazado.
   * @param node_to_transplant Puntero al nodo que tomará el lugar del anterior.
   */
  void Transplant(BSTreeNode<DataType> *node_to_replace, BSTreeNode<DataType> *node_to_transplant);

  /**
   * @brief Libera recursivamente la memoria ocupada por un nodo y todos sus descendientes.
   * @param node Puntero al nodo inicial a destruir.
   */
  void destroy(BSTreeNode<DataType>* node);

  // Getters para estadísticas
  mutable size_t succesful_remove_counter; /**<Registro estadístico de eliminaciones con éxito. */
};

#include "BinarySearchTree.tpp"