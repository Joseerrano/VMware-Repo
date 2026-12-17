#include "SinglyLinkedList.hpp"

template <typename DataType>
SLListNode<DataType>::SLListNode() : key(), next(nullptr){   
}

template <typename DataType>
SLListNode<DataType>::SLListNode(const DataType& value, SLListNode<DataType>* next) 
    : key(value), next(next){}

template <typename DataType>
SLListNode<DataType>::~SLListNode(){}

template <typename DataType>
DataType SLListNode<DataType>::getKey()const{
  return this->key;
}

template <typename DataType>
SLListNode<DataType>* SLListNode<DataType>::getNext() const {
  return this->next;
}

template <typename DataType>
void SLListNode<DataType>::setKey(DataType key) {
  this->key = key;
}


template <typename DataType>
void SLListNode<DataType>::setNext(SLListNode<DataType>* next) {
  this->next = next;
}

template <typename DataType>
SLList<DataType>::SLList(){
  this->nil = new SLListNode<DataType>();
  this->nil->setNext(this->nil);
}

template <typename DataType>
SLList<DataType>::~SLList(){
  SLListNode<DataType>* current = this->nil->next;
  
  while (current != this->nil) {
    SLListNode<DataType>* next = current->next;
    delete current;
    current = next;
  }

  delete this->nil;
}

template <typename DataType>
void SLList<DataType>::insert(const DataType& value){
  // Revisión de duplicados (NO inserta si hay un duplicado)
  SLListNode<DataType>* current = this->nil->next;
  while (current != nil) {
    if (current->getKey() == value) return;
    current = current->next;
  }

  SLListNode<DataType>* node = new SLListNode<DataType>(value);
  node->setNext(nil->next);
  nil->setNext(node);
}

template <typename DataType>
SLListNode<DataType>* SLList<DataType>::search(const DataType& value)const{
  SLListNode<DataType>* current = this->nil->next; // At first its the list's head

  while (current != this->nil && current->key != value) 
    current = current->next;

  if (current == this->nil) {
    return nullptr; 
  } else {
    return current;
  }
}

template <typename DataType>
void SLList<DataType>::remove(const DataType& value) {
  SLListNode<DataType>* act = this->nil->next;
  SLListNode<DataType>* prev = this->nil;

  while(act != this->nil && act->key != value){
    prev = act;
    act = act->next;
  }

  if(act != this->nil){
      prev->next = act->next;
      delete act;
      this->succesful_remove_counter++;
  }
}

template <typename DataType>
SLListNode<DataType>* SLList<DataType>::getNil() const {
  return this->nil;
}
