#include "DoublyLinkedList.hpp"

//* ============== FUNCIONES DE NODOS ==============

template <typename DataType>
DLListNode<DataType>::DLListNode() : key(), next(nullptr), prev(nullptr) {   

}

template <typename DataType>
DLListNode<DataType>::DLListNode(const DataType& value, DLListNode<DataType>* next,
  DLListNode<DataType>* prev) : key(value), next(next), prev(prev) {   

}

template <typename DataType>
DLListNode<DataType>::~DLListNode() {
  
}

template <typename DataType>
DataType DLListNode<DataType>::getKey() const {
  return this->key;
}

template <typename DataType>
DLListNode<DataType>* DLListNode<DataType>::getPrev() const {
  return this->prev;
}

template <typename DataType>
DLListNode<DataType>* DLListNode<DataType>::getNext() const {
  return this->next;
}

template <typename DataType>
void DLListNode<DataType>::setKey(DataType key) {
  this->key = key;
}

template <typename DataType>
void DLListNode<DataType>::setPrev(DLListNode<DataType>* prev) {
  this->prev = prev;
}

template <typename DataType>
void DLListNode<DataType>::setNext(DLListNode<DataType>* next) {
  this->next = next;
}

//* ============== FUNCIONES DE LA LISTA ==============

template <typename DataType>
DLList<DataType>::DLList() {
  this->nil = new DLListNode<DataType>();
  this->nil->setNext(this->nil);
  this->nil->setPrev(this->nil);
  this->empty = true;
  this->search_collisions = 0;
}

template <typename DataType>
DLList<DataType>::~DLList() {
  DLListNode<DataType>* current = this->nil->getNext();
  
  while (current != nil) {
    DLListNode<DataType>* next = current->getNext();
    delete current;
    current = next;
  }

  delete this->nil;
}

template <typename DataType>
void DLList<DataType>::insert(const DataType& value) {  
  if (this->empty == true) this->empty = false;

  DLListNode<DataType>* node = new DLListNode<DataType>(value);
  
  node->setNext(nil->getNext());
  node->setPrev(nil);

  nil->getNext()->setPrev(node);
  nil->setNext(node);

  if (nil->getPrev() == nil)
    nil->setPrev(node);
}

template <typename DataType>
DLListNode<DataType>* DLList<DataType>::search(const DataType& value) const {
  this->search_collisions = 0;
  this->nil->setKey(value);
  DLListNode<DataType>* current = this->nil->getNext(); // At first its the list's head

  while (current->getKey() != value) {
    this->search_collisions++;  // Colisiones = Nodos en los que NO se encontró el elemento
    current = current->getNext();
  }

  return (current == this->nil) ? nullptr : current;
}

template <typename DataType>
void DLList<DataType>::remove(const DataType& value) {
  DLListNode<DataType>* node = search(value);
  if (node != nullptr)
    remove(node);
}

template <typename DataType>
void DLList<DataType>::remove(DLListNode<DataType>* node) {
  if (node == nullptr || node == this->nil) return;
  
  node->getPrev()->setNext(node->getNext());
  node->getNext()->setPrev(node->getPrev());
  this->succesful_remove_counter++;
  delete node;
}

template <typename DataType>
DLListNode<DataType>* DLList<DataType>::getNil() const {
  return this->nil;
}
