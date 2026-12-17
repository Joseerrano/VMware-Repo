#include "OpenAddressHashTable.hpp"

template <typename DataType>
OpenAddressHashTable<DataType>::OpenAddressHashTable(size_t size)
    : size(size), keys_inserted(0), succesful_remove_counter(0), table(size, static_cast<DataType>(0)) {
    for (size_t i = 0; i < 4; i++) 
        collisions[i] = 0;
}

template <typename DataType>
OpenAddressHashTable<DataType>::~OpenAddressHashTable(){}

template <typename DataType>
void OpenAddressHashTable<DataType>::insert(const DataType& value){
    uint64_t i = 0;
    uint64_t k = static_cast<uint64_t>(value);

    while (i < size) {
        uint64_t indice = dobleHashing(k, i);
        // No se permiten duplicados
        if (table[indice] == value) return;

        if(table[indice] == static_cast<DataType>(0) || table[indice] == static_cast<DataType>(1)){
            table[indice] = value;
            this->keys_inserted++;
            collisions_per_insert.push_back(i);
            return;
        }

        double alpha = static_cast<double>(this->keys_inserted) / M;
        if (alpha <= 0.25) 
            this->collisions[0]++;
        else if (alpha <= 0.50) 
            this->collisions[1]++;
        else if (alpha <= 0.75) 
            this->collisions[2]++;
        else 
            this->collisions[3]++;
        i++;
    }
    collisions_per_insert.push_back(i);
}

template <typename DataType>
uint64_t OpenAddressHashTable<DataType>::dispersion(uint64_t k)const{
    const uint64_t sw = 0xB5AD4ECEDA1CE2A9;
    uint64_t resultado = (k * k) + sw;
    resultado = resultado >> 20;
    return resultado & 0xFFFFF;
}

template <typename DataType>
uint64_t OpenAddressHashTable<DataType>::h1(uint64_t k)const{
    return dispersion(k) % size;
}

template <typename DataType>
uint64_t OpenAddressHashTable<DataType>::h2(uint64_t k)const{
    return ((1 + (dispersion(k) % (size - 1))) | 1); //siempre es impar por el | 1 
}

template <typename DataType>
uint64_t OpenAddressHashTable<DataType>::dobleHashing(uint64_t k, uint64_t i)const{
    return (h1(k) + (i * h2(k))) % size;
}

template <typename DataType>
size_t OpenAddressHashTable<DataType>::search(const DataType& value) const{
    uint64_t k = static_cast<uint64_t>(value);
    uint64_t i = 0;
    size_t position = static_cast<size_t>(-1);

    while (i < size) {
        uint64_t indice = dobleHashing(k, i);
        
        if (table[indice] == static_cast<DataType>(0))
            break;

        if (table[indice] == value) {
            position = static_cast<size_t>(indice);
            break;
        }
        i++;
    }

    collisions_per_search.push_back(i);
    return position;
}

template <typename DataType>
void OpenAddressHashTable<DataType>::remove(const DataType& value) {
    size_t indice = search(value);
    if (indice != static_cast<size_t>(-1)) {
        table[indice] = static_cast<DataType>(1);
        this->succesful_remove_counter++;
    }
}

template <typename DataType>
size_t OpenAddressHashTable<DataType>::getSize() const{
  return size;
}
