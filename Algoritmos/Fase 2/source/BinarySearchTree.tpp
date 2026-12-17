#include "BinarySearchTree.hpp"

//* ============== FUNCIONES DE NODOS ==============

template <typename DataType>
BSTreeNode<DataType>::BSTreeNode(
  const DataType &value, BSTreeNode<DataType> *parent,
  BSTreeNode<DataType> *left, BSTreeNode<DataType> *right) 
  : key(value), parent(parent), left(left), right(right) {

}

template <typename DataType>
BSTreeNode<DataType>::~BSTreeNode() {

}

template <typename DataType>
DataType BSTreeNode<DataType>::getKey() const {
  return this->key;
}

template <typename DataType>
BSTreeNode<DataType>* BSTreeNode<DataType>::getParent() const {
  return this->parent;
}

template <typename DataType>
BSTreeNode<DataType>* BSTreeNode<DataType>::getLeft() const {
  return this->left;
}

template <typename DataType>
BSTreeNode<DataType>* BSTreeNode<DataType>::getRight() const {
  return this->right;
}

template <typename DataType>
void BSTreeNode<DataType>::setParent(BSTreeNode<DataType> *parent) {
  this->parent = parent;
}

template <typename DataType>
void BSTreeNode<DataType>::setLeft(BSTreeNode<DataType> *left) {
  this->left = left;
}

template <typename DataType>
void BSTreeNode<DataType>::setRight(BSTreeNode<DataType> *right) {
  this->right = right;
}

//* ============== FUNCIONES DEL ÁRBOL ==============

template <typename DataType>
BSTree<DataType>::BSTree() : root(nullptr), tail(nullptr), succesful_remove_counter(0) {

}

template <typename DataType>
BSTree<DataType>::~BSTree() {
  destroy(this->root);
  this->root = nullptr;
  this->tail = nullptr;
}

template <typename DataType>
void BSTree<DataType>::insert(const DataType &value) {
  BSTreeNode<DataType> *current = this->root;
  BSTreeNode<DataType> *parent = nullptr;
  BSTreeNode<DataType> *new_node = new BSTreeNode<DataType>(value);

  while (current != nullptr) {
    parent = current;
    // NO se aceptan duplicados
    if (value == current->getKey()) {
      delete new_node;
      return;
    }

    if (value < current->getKey())
      current = current->getLeft();
    else 
      current = current->getRight();
  }

  new_node->setParent(parent);

  if (parent == nullptr)
    this->root = new_node;
  else if (value < parent->getKey()) 
    parent->setLeft(new_node);
  else
    parent->setRight(new_node);
}

template <typename DataType>
void BSTree<DataType>::remove(const DataType &value) {
  BSTreeNode<DataType>* node_to_delete = search(this->root, value);
  if (node_to_delete == nullptr) return;

  if (node_to_delete->getLeft() == nullptr)
    Transplant(node_to_delete, node_to_delete->getRight());
  else if (node_to_delete->getRight() == nullptr)
    Transplant(node_to_delete, node_to_delete->getLeft());
  else {
    BSTreeNode<DataType>* successor = getMinimum(node_to_delete->getRight());
    if (successor != node_to_delete->getRight()) {
      Transplant(successor, successor->getRight());
      successor->setRight(node_to_delete->getRight());
      successor->getRight()->setParent(successor);
    }
    Transplant(node_to_delete, successor);
    successor->setLeft(node_to_delete->getLeft());
    successor->getLeft()->setParent(successor);
  }

  this->succesful_remove_counter++;
  delete node_to_delete;
}

template <typename DataType>
void BSTree<DataType>::inorderWalk(BSTreeNode<DataType> *rootOfSubtree) const {
  if (rootOfSubtree == nullptr) return;
  
  std::stack<BSTreeNode<DataType>*> stack;
  BSTreeNode<DataType>* current = rootOfSubtree;
  
  while (current != nullptr || !stack.empty()) {
    while (current != nullptr) {
      stack.push(current);
      current = current->getLeft();
    }

    current = stack.top();
    stack.pop();
    print(current->getKey());
    current = current->getRight();
  }
}

template <typename DataType>
void BSTree<DataType>::preorderWalk(BSTreeNode<DataType> *rootOfSubtree) const {
  if (rootOfSubtree == nullptr) return;

  std::stack<BSTreeNode<DataType>*> stack;
  stack.push(rootOfSubtree);
  
  while (!stack.empty()) {
    BSTreeNode<DataType>* current = stack.top();
    stack.pop();
    print(current->getKey());
    
    if (current->getRight() != nullptr)
      stack.push(current->getRight());

    if (current->getLeft() != nullptr)
      stack.push(current->getLeft());
  }
}

template <typename DataType>
void BSTree<DataType>::postorderWalk(BSTreeNode<DataType> *rootOfSubtree) const {
  if (rootOfSubtree == nullptr) return;

  std::stack<BSTreeNode<DataType>*> stack1;
  std::stack<BSTreeNode<DataType>*> stack2;

  stack1.push(rootOfSubtree);

  while (!stack1.empty()) {
    BSTreeNode<DataType>* current = stack1.top();
    stack1.pop();
    stack2.push(current);

    if (current->getLeft() != nullptr)
      stack1.push(current->getLeft());
    if (current->getRight() != nullptr)
      stack1.push(current->getRight());
  }

  while (!stack2.empty()) {
    print(stack2.top()->getKey());
    stack2.pop();
  }
}

template <typename DataType>
BSTreeNode<DataType>* BSTree<DataType>::search(const BSTreeNode<DataType> *rootOfSubtree, const DataType &value) const {
  const BSTreeNode<DataType> *actual = rootOfSubtree;
  while (actual != nullptr && value != actual->getKey()) {        
    if (value < actual->getKey()) {
      actual = actual->getLeft();
    } else {
      actual = actual->getRight();
    }
  }
  return const_cast<BSTreeNode<DataType>*>(actual); 
}

template <typename DataType>
BSTreeNode<DataType>* BSTree<DataType>::getMinimum(const BSTreeNode<DataType> *rootOfSubtree) const {
  const BSTreeNode<DataType> *current = rootOfSubtree;

  if (current != nullptr) {
    while (current->getLeft() != nullptr)
      current = current->getLeft();
  }

  return const_cast<BSTreeNode<DataType>*>(current);
}

template <typename DataType>
BSTreeNode<DataType>* BSTree<DataType>::getMaximum(const BSTreeNode<DataType> *rootOfSubtree) const {
  const BSTreeNode<DataType> *current = rootOfSubtree;

  if (current != nullptr) {
    while (current->getRight() != nullptr)
      current = current->getRight();
  }

  return const_cast<BSTreeNode<DataType>*>(current);
}

template <typename DataType>
BSTreeNode<DataType>* BSTree<DataType>::getSuccessor(const BSTreeNode<DataType> *node) const {
  if (node == nullptr) return nullptr;

  if (node->getRight() != nullptr)
    return getMinimum(node->getRight());
  else {
    const BSTreeNode<DataType>* current = node;
    const BSTreeNode<DataType>* parent = node->getParent();
    while (parent != nullptr && current == parent->getRight()) {
      current = parent;
      parent = parent->getParent();
    }
    return const_cast<BSTreeNode<DataType>*>(parent);
  }
}

template <typename DataType>
BSTreeNode<DataType>* BSTree<DataType>::getRoot() const {
  return this->root;
}

/* Método de reflexión dado por el profesor para encontrar una solución más óptima cuando el A.B.B. 
   debe de insert "n" llaves que están estrictamente ordenadas ascendentemente, o sea, se hace una lista
   de hijos derechos con un árbol de altura "n-1" y llaves en el rango de [0, n-1] */
template <typename DataType>
void BSTree<DataType>::fastInsert(size_t n) {
  BSTreeNode<DataType> *new_node = new BSTreeNode<DataType>(n);
  // Caso #1: Árbol vacío
  if (this->root == nullptr) {
    this->root = new_node;
    this->tail = new_node;
    return;
  }
  // Revisión de duplicados
  if (this->tail->getKey() == n) {
    delete new_node;
    return; // NO se aceptan duplicados
  }
  // Añadimos en la raíz o en la hoja más a la derecha posible (tail)
  this->tail->setRight(new_node);
  new_node->setParent(this->tail);
  this->tail = new_node;
}

template <typename DataType>
void BSTree<DataType>::Transplant(BSTreeNode<DataType> *node_to_replace, BSTreeNode<DataType> *node_to_transplant) {
  if (node_to_replace->getParent() == nullptr)
    this->root = node_to_transplant;

  else if (node_to_replace == node_to_replace->getParent()->getLeft())
    node_to_replace->getParent()->setLeft(node_to_transplant);

  else
    node_to_replace->getParent()->setRight(node_to_transplant);

  if (node_to_transplant != nullptr)
    node_to_transplant->setParent(node_to_replace->getParent());
}

template <typename DataType>
void BSTree<DataType>::destroy(BSTreeNode<DataType>* node) {
  if (node == nullptr) return;

  std::stack<BSTreeNode<DataType>*> stack;
  stack.push(node);

  while (!stack.empty()) {
    BSTreeNode<DataType>* current = stack.top();
    stack.pop();

    if (current->getLeft() != nullptr)
      stack.push(current->getLeft());
    if (current->getRight() != nullptr)
      stack.push(current->getRight());
    
    delete current;
  }
}
