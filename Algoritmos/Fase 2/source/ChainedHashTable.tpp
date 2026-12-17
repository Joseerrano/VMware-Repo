// TODO: Hay que testear y revisar esto, por el momento solo es pseudocódigo a medias de Cormen

#include "ChainedHashTable.hpp"
#include "DoublyLinkedList.hpp"

template <typename DataType>
ChainedHashTable<DataType>::ChainedHashTable(size_t size) 
  : size(size), table(size), index_collisions_per_search(0), index_collisions_per_removal(0), 
  collisions_per_search(E), collisions_per_removal(E), succesful_search_counter(0), 
  succesful_remove_counter(0), keys_inserted(0), collissions{0, 0, 0, 0} {}

template <typename DataType>
ChainedHashTable<DataType>::~ChainedHashTable() {

}

/* NOTA: Los métodos de insert, search y remove en su último llamado contienen un llamado a funciones
   con el mismo nombre, estas son funciones de la Lista Doblemente Enlazada, el compilador si agarra
   que estos llamados son de Lista y no de Hash Table. */
template <typename DataType>
void ChainedHashTable<DataType>::insert(const DataType& value) {  
  size_t key_index = hash_function(value);

  // Revisión de duplicados (NO inserta si hay un duplicado)
  if (table[key_index].search(value) != nullptr) return;

  // Cálculo de colisiones (Si la llave se insertó en una lista NO vacía)
  if (!table[key_index].isEmpty()) { 
    double alpha = static_cast<double>(this->keys_inserted) / M;
    if (alpha <= 0.25) 
      this->collissions[0]++;
    else if (alpha <= 0.50) 
      this->collissions[1]++;
    else if (alpha <= 0.75) 
      this->collissions[2]++;
    else 
      this->collissions[3]++;
  }
  
  this->keys_inserted++;
  table[key_index].insert(value);
}

template <typename DataType>
DLListNode<DataType>* ChainedHashTable<DataType>::search(const DataType& value) const {
  // Para retornar un "-1" en un nodo en caso de que el valor no sea encontrado
  static DLListNode<DataType> not_found(static_cast<DataType>(-1));
  
  size_t key_index = hash_function(value);
  DLListNode<DataType>* node_in_search = table[key_index].search(value);

  // Para estadísticas de colisiones
  collisions_per_search[index_collisions_per_search] = table[key_index].getCollisions();
  this->index_collisions_per_search++;
  
  return (node_in_search != nullptr) ? node_in_search : &not_found;
}

template <typename DataType>
void ChainedHashTable<DataType>::remove(const DataType& value) {
  size_t key_index = hash_function(value);
  table[key_index].remove(value);

  // Para estadísticas de colisiones
  collisions_per_removal[index_collisions_per_removal] = table[key_index].getCollisions();
  this->index_collisions_per_removal++;
}

template <typename DataType>
size_t ChainedHashTable<DataType>::getSize() const {
  return this->size;
}

template <typename DataType>
size_t ChainedHashTable<DataType>::get_succesful_remove_counter() const {
  size_t total = 0;

  for (size_t i = 0; i < this->size; i++)
    total += table[i].get_succesful_remove_counter();

  return total;
}

/* NOTA: No se hace el módulo: ((key*A) % (2^W)) ya que el casting a uint64_t de esta parte
   de la fórmula hacen el mòdulo automáticamente para evitar overflow.
   No es necesario aplicar explícitamente el módulo acá. */
template <typename DataType>
size_t ChainedHashTable<DataType>::hash_function(const DataType& key) const {
  uint64_t x = static_cast<uint64_t>(key) * A;
  return x >> (W - L);
}
