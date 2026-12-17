/* Tarea Programada #1: Análisis de Algoritmos y Estructuras de Datos 
   Estudiantes: José Serrano (C4J967), Daniel Rodríguez (C4J199) */

#include "Ordenador.hpp"

#include <cstdlib>
#include <vector>
#include <cmath>
#include <iostream>

//*************** ALGORITMO DE ORDENAMIENTO POR SELECCIÓN (SELECTION SORT) ***************/
/** @brief Algoritmo de Ordenamiento por Selección. (Selection Sort) */
void Ordenador::ordenamientoPorSeleccion(std::uint64_t *A, std::uint64_t n) const {
    for(int64_t i = 0; i < n - 1; i++){
        int64_t min = i;
        for (int64_t j = i + 1; j < n; j++) {
            if (A[j] < A[min])
            min = j;
        }
        swap(A[i], A[min]);
    }
}

//*************** ALGORITMO DE ORDENAMIENTO POR INSERCIÓN (INSERTION SORT) ***************/
/** @brief Algoritmo de Ordenamiento por Inserción. (Insertion Sort) */
void Ordenador::ordenamientoPorInserccion(std::uint64_t *A, std::uint64_t n) const {
    for (int64_t i = 1; i < n; i++) {
        std::uint64_t key = A[i];
        int64_t j = i - 1;
        while (j > 0 && A[j] > key) {
            A[j + 1] = A[j];
            j = j - 1;
        }
        A[j + 1] = key;
    }
}

//*************** ALGORITMO DE ORDENAMIENTO POR MEZCLA (MERGE SORT) ***************/
/* @brief Algoritmo de Ordenamiento por Mezcla. (Merge Sort) */
void Ordenador::ordenamientoPorMezcla(std::uint64_t *A, std::uint64_t n) const {
    if (n > 1)
    ordenamientoPorMezclaAuxiliar(A, 0, n - 1);
}

/* @brief Llamados recursivos de Merge Sort en los que se va diviendo y luego mezclando el arreglo. */
void Ordenador::ordenamientoPorMezclaAuxiliar(std::uint64_t *A, int64_t inicio, int64_t fin) const {
    if (inicio >= fin) return;
    int64_t medio = (inicio + fin) / 2;
    ordenamientoPorMezclaAuxiliar(A, inicio, medio);
    ordenamientoPorMezclaAuxiliar(A, medio+1, fin);
    merge(A, inicio, medio, fin);
}

/* @brief Ordena y fusiona dos sub-arreglos de un arreglo. */
void Ordenador::merge(std::uint64_t *A, int64_t inicio, int64_t medio, int64_t fin) const {
    int64_t largo_L = medio - inicio + 1; 
    int64_t largo_R = fin - medio;
    std::vector<std::uint64_t> L(largo_L);
    std::vector<std::uint64_t> R(largo_R);

    for (int64_t i = 0; i < largo_L; i++) // Llenado de sub-arreglo IZQ (L)
        L[i] = A[inicio+i];
    for (int64_t i = 0; i < largo_R; i++) // Llenado de sub-arreglo DER (R)
        R[i] = A[medio+i+1];

    int64_t indexL = 0; int64_t indexR = 0; int64_t inicio_copy = inicio;

    // Mientras L y R tengan elementos no revisados, copie a A
    while ((indexL < largo_L) && (indexR < largo_R)) {
        if (L[indexL] <= R[indexR]) {
            A[inicio_copy++] = L[indexL++];
        } else {
            A[inicio_copy++] = R[indexR++];
        }
    }
    
    // L y R revisados en conjunto, copie el resto (si es que hubo) a A
    while (indexL < largo_L)  A[inicio_copy++] = L[indexL++];
    while (indexR < largo_R)  A[inicio_copy++] = R[indexR++];
}

//*************** ALGORITMO DE ORDENAMIENTO POR MONTÍCULOS (HEAP SORT) ***************/
/* @brief Algoritmo de Ordenamiento por Montículos. (Heap Sort) */
void Ordenador::ordenamientoPorMonticulos(std::uint64_t *A, std::uint64_t heapSize) const{
    buildMaxHeap(A, heapSize);
    for(int64_t i = heapSize - 1; i > 0; i--){
        swap(A[0], A[i]);
        maxHeapify(A, 0, i);
    }
}
/** @brief Permite mantener la propiedad de max heap dentro del montículo. */
void Ordenador::maxHeapify(uint64_t *A, uint64_t padre, uint64_t heapSize)const{
    uint64_t izq = left(padre);
    uint64_t der = right(padre);
    
    uint64_t mayor = 0;
    
    if(izq < heapSize && A[izq] > A[padre]){
        mayor = izq;
    }
    else{
        mayor = padre;
    }
    
    if(der < heapSize && A[der] > A[mayor]){
        mayor = der;
    }
    if (mayor != padre){
        swap(A[padre], A[mayor]);
        maxHeapify(A, mayor, heapSize);
    }
    
}
/** @brief Obtiene el índice del padre. */
uint64_t Ordenador::parent(uint64_t hijo)const{
    return (hijo - 1)/2;
}
/** @brief Obtiene el índice del hijo izquierdo. */
uint64_t Ordenador::left(uint64_t padre)const{
    return padre*2 + 1;
}
/** @brief Obtiene el índice del hijo derecho. */
uint64_t Ordenador::right(uint64_t padre)const{
    return padre*2 + 2;
}
/** @brief Convierte un arreglo (o mejor visto para el algoritmo: un árbol binario) en un montículo máximo. */
void Ordenador::buildMaxHeap(uint64_t *A, uint64_t heapSize)const{
    for(int64_t i = (heapSize / 2) - 1; i >= 0; i--){
        maxHeapify(A, i, heapSize);
    }
}

//*************** ALGORITMO DE ORDENAMIENTO RÁPIDO (QUICK SORT) Y RÁPIDO ESTOCÁSTICO ***************/
/** @brief Algoritmo de Ordenamiento Rápido (Quick Sort) y Algoritmo de Ordenamiento Rápido Estocástico. */
void Ordenador::ordenamientoRapido(std::uint64_t *A, std::uint64_t n) const {
    if (n > 1) {
        (!quicksort_basico_hecho)
        ? ordenamientoRapidoAuxiliar(A, 0, (int64_t)n - 1)
        : ordenamientoRapidoEstocasticoAuxiliar(A, 0, (int64_t)n - 1);
    }
}
/* @brief Función auxiliar que ejecuta a Quick Sort. */
void Ordenador::ordenamientoRapidoAuxiliar(std::uint64_t *A, int64_t inicio, int64_t fin) const{
    if(inicio < fin){
        int64_t mitad = partition(A, inicio, fin);
        ordenamientoRapidoAuxiliar(A, inicio, mitad - 1);
        ordenamientoRapidoAuxiliar(A, mitad+1, fin);
    }
}
/* @brief Particionamiento genérico de Quick Sort tomando el pivote como el último elemento del arreglo. */
int64_t Ordenador::partition(std::uint64_t *A, int64_t inicio, int64_t fin) const{
    std::uint64_t pivote = A[fin];
    int64_t i = inicio - 1;

    for(int64_t j = inicio; j < fin; j++ ){
        if(A[j] <= pivote){
            i++;
            swap(A[i], A[j]);
        }
    }
    swap(A[i+1], A[fin]);

    return i + 1;
}
/* @brief Función principal para el Algoritmo de Ordenamiento Rápido Estocástico. */
void Ordenador::ordenamientoRapidoEstocastico(std::uint64_t *A, std::uint64_t n) const{
      if (n > 1){
        ordenamientoRapidoEstocasticoAuxiliar(A, 0, (int64_t)n - 1);
    }
}
/* @brief Función auxiliar que ejecuta al Ordenamiento Rápido Estocástico. */
void Ordenador::ordenamientoRapidoEstocasticoAuxiliar(std::uint64_t *A, int64_t inicio, int64_t fin) const{
    if(inicio < fin){
        int64_t mitad = partitionEstocastico(A, inicio, fin);
        ordenamientoRapidoEstocasticoAuxiliar(A, inicio, mitad - 1);
        ordenamientoRapidoEstocasticoAuxiliar(A, mitad+1, fin);
    }
}
/* @brief Particionamiento estocástico de Quick Sort tomando el pivote como un valor aleatorio del arreglo. */
int64_t Ordenador::partitionEstocastico(std::uint64_t *A, int64_t inicio, int64_t fin) const{
    int64_t aleatorio = inicio + rand() % (fin - inicio + 1);

    swap(A[aleatorio], A[fin]);

    std::uint64_t  pivote = A[fin];
    int64_t i = inicio - 1;

    for(int64_t j = inicio; j < fin; j++ ){
        if(A[j] <= pivote){
            i++;
            swap(A[i], A[j]);
        }
    }
    swap(A[i+1], A[fin]);

    return i + 1;
}
/* @brief Alterna la variable "quicksort_basico_hecho" de true a false y viceversa. */
void Ordenador::alternar_quicksort() {
    quicksort_basico_hecho = !quicksort_basico_hecho;
}

//*************** ALGORITMO DE ORDENAMIENTO POR RESIDUOS (RADIX SORT) ***************/
/* @brief Algoritmo de Ordenamiento por Residuos. (Radix Sort) */
void Ordenador::ordenamientoPorResiduos(std::uint64_t *A, std::uint64_t n) const{
    if(A != nullptr && n > 1){
        std::uint64_t cantidadBitsParaProcesar = r_actual;
        if (r_actual == 0) cantidadBitsParaProcesar = std::floor(log2(n));
        
        std::uint64_t cantidadLlamadasCounting = (64 + cantidadBitsParaProcesar - 1 ) / cantidadBitsParaProcesar;
        
        for(std::uint64_t posicionActual = 0; posicionActual < cantidadLlamadasCounting; posicionActual++){
            countingSortBinario(A, n, cantidadBitsParaProcesar, posicionActual);
        }
    }
}
/* @brief Ordena los elementos de un arreglo en base a la frecuencia de de aparición que estos tienen. */
void Ordenador::countingSortDecimal(uint64_t *A, uint64_t n, uint64_t k){
    std::vector<uint64_t> B(n, 0);
    std::vector<uint64_t> C(k, 0);
    
    for(int64_t i = 0; i < n; i++){
        C[A[i]] = C[A[i]] + 1;
    }
    
    for(int64_t i = 1; i < k; i++){
        C[i] = C[i] + C[i-1];
    }
    
    for(int64_t j = n - 1; j >= 0; j--){
        B[ C[A[j]] - 1] = A[j];
        C[A[j]] = C[A[j]] - 1;
    }
    
    for(int64_t i = 0; i < n; i++){
        A[i] = B[i]; 
    }
}
/* @brief Ordena (con un determinado conjunto de bits) los elementos de un arreglo en base a la frecuencia de aparición de estos. */
void Ordenador::countingSortBinario(uint64_t *A, uint64_t n, uint64_t r, uint64_t posicion) const{
    uint64_t mascara = (1ULL << r) - 1; 
    uint64_t k = 1ULL << r;  // 2^r

    std::vector<uint64_t> B(n, 0);
    std::vector<uint64_t> C(k, 0);

    for(int64_t i = 0; i < n; i++){
        // Se hace un shift right lógico para obtener el valor en esa posición
        uint64_t digito = (A[i] >> (posicion * r)) & mascara;
        C[digito] = C[digito] + 1;
    }

    for(int64_t i = 1; i < k; i++){
        C[i] = C[i] + C[i-1];
    }

    for(int64_t j = n - 1; j >= 0; j--){
        uint64_t digito = (A[j] >> (posicion * r)) & mascara;
        B[ C[digito] - 1] = A[j];
        C[digito] = C[digito] - 1;
    }

    for(int64_t i = 0; i < n; i++){
        A[i] = B[i]; 
    }
}
/* @brief Asigna un valor a la variable "r_actual". */
void Ordenador::set_r_para_radixsort(std::uint64_t eleccion) {
    this->r_actual = eleccion;
}

//*************** RECURSOS COMUNES: FUNCIONES UTILIZADAS POR MÚLTIPLES ALGORITMOS ***************/
/** @brief Intercambia los valores de dos variables de 64 bits por medio de sus referencias. */
void Ordenador::swap(std::uint64_t &i, std::uint64_t &j)const{
    std::uint64_t temp = i;
    i = j;
    j = temp;
}
