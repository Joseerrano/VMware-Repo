/* Tarea Programada #1: Análisis de Algoritmos y Estructuras de Datos 
   Estudiantes: José Serrano (C4J967), Daniel Rodríguez (C4J199) */

#include <cstdint>
#pragma once

/**
 * @file Ordenador.hpp
 * @brief Definición de la clase Ordenador para algoritmos de ordenamiento.
 * @author Prof. Arturo Camacho, ECCI-Universidad de Costa Rica
 * Modified by: Prof. Allan Berrocal, ECCI-Universidad de Costa Rica
 * @date 2026-04-29
 */

/**
 * @class Ordenador
 * @brief Métodos de ordenamiento para arreglos de 64 bits sin signo.
 * 
 * Contiene tanto métodos públicos como privados, estos últimos son fundamentales 
 * para el correcto procesamiento de los arreglos. 
 */

class Ordenador {
    private:
    bool quicksort_basico_hecho = false; /* Variable booleana que decide el Quick Sort a implementar */
    std::uint64_t r_actual = 0;          /* Variable uint64_t que guarda el valor "r" a implementar en Radix Sort */

    /** 
     * @brief Llamados recursivos en los que se va diviendo el arreglo. 
     * 
     * Este método es el encargado de la recursión como tal de Merge Sort, pues se llama a si mismo siempre 
     * reduciendo su tamaño y cuando llegue al mínimo, llama a merge() para fusionar a los sub-arreglos ordenados.
     * 
     * @param[in, out] A Puntero hacia la primer posición del arreglo.
     * @param inicio Indica el índice del comienzo del sub-arreglo de A.
     * @param fin Indica el índice del final del sub-arreglo de A.
    */
    void ordenamientoPorMezclaAuxiliar(std::uint64_t *A, int64_t inicio, int64_t fin) const;
    /** 
     * @brief Ordena y fusiona dos sub-arreglos de un arreglo.
     * 
     * Encargado de crear dos sub-arreglos a partir de la división de un arreglo principal A, una vez los dos 
     * sub-arreglos fueron creados se comienzan a comparar las posiciones exactas de los dos sub-arreglos y se
     * examina al menor de los elementos en la posición dada, en base a esto, se dicta el menor de ambos sub-arreglos
     * y se copia al arreglo A, dándose en esta función el verdadero ordenamiento de Merge Sort.
     * 
     * @param[in, out] A Puntero hacia la primer posición del arreglo.
     * @param inicio Indica el índice del comienzo del arreglo de A.
     * @param medio Indica el índice del pivote en donde se divide al arreglo A (principal) en sub-arreglos.
     * @param fin Indica el índice del final del arreglo de A.
    */
    void merge(std::uint64_t *A, int64_t inicio, int64_t medio, int64_t fin) const;
    /**
     * @brief Se encarga de ordenar el montículo de tal modo que los padres SIEMPRE sean mayores que los hijos.
     *
     * Verifica que los valores de los índices no se salgan del tamaño del arreglo, si son menores compara el hijo 
     * izquierdo con el padre, y una vez que se sabe cual de los dos nodos es mayor, se compara con el hijo derecho.
     * Se hace un intercambio en caso de que alguno de los hijos sean mayores y para mantener la propiedad de max heap se 
     * verifica si los hijos del término mayor cumplen la condición llamando a maxHeapify desde ese nodo.
     * 
     * @param[in, out] A Puntero hacia la primer posición del arreglo.
     * @param padre Indice del padre en la posición actual.
     * @param heapSize Tamaño para no salirse fuera de los límites del arreglo.
     */
    void maxHeapify(uint64_t *A, uint64_t padre, uint64_t heapSize)const;
    /**
     * @brief Calcula el índice del nodo padre en un heap binario.
     * 
     * @param hijo Índice del nodo actual.
     * @return uint64_t Índice del nodo padre.
     */
    uint64_t parent(uint64_t hijo)const;
    /**
     * @brief Calcula el índice del nodo hijo izquierdo en un heap binario.
     * 
     * @param padre Índice del nodo actual.
     * @return uint64_t Índice del nodo hijo izquierdo.
     */
    uint64_t left(uint64_t padre)const;
    /**
     * @brief Calcula el índice del nodo hijo derecho en un heap binario.
     * 
     * @param padre Índice del nodo actual.
     * @return uint64_t Índice del nodo hijo derecho.
     */
    uint64_t right(uint64_t padre)const;
    /**
     * @brief Tiene la tarea de hacer un montículo máximo (Nodos padres mayores a sus hijos) en un árbol binario.
     * 
     * Recorre el arreglo desde su mitad de forma descendente, para cada valor en ese rango lo pasa a la función 
     * maxHeapify() para asegurarse de que el nodo padre siempre sea mayor que sus nodos hijos y su descendencia.
     * 
     * @param[in, out] A Puntero hacia la primer posición del arreglo.
     * @param heapSize tamaño del arreglo para hacer llamado a maxHeapify()
     */
    void buildMaxHeap(uint64_t *A, uint64_t heapSize)const;
    /**
     * @brief Función auxiliar que ejecuta a Quick Sort.
     *
     * Primero se llama a la funcion partition() en donde se escoge un pivote en base al último elemento del arreglo 
     * y comienza el ordenamiento característico de este algoritmo. Una vez se ordenó en base al pivote actual, se 
     * hace un llamado al lado izquierdo y el derecho del pívote de forma recursiva y se hace el mismo procedimiento.
     *    
     * @param[in, out] A Puntero hacia la primer posición del arreglo.
     * @param inicio Posición del arreglo desde donde se va a hacer el llamado.
     * @param fin Posición final del arreglo.
     */
    void ordenamientoRapidoAuxiliar(std::uint64_t *A, int64_t inicio, int64_t fin) const;
    /**
     * @brief Particionamiento genérico de Quick Sort tomando el pivote como el último elemento del arreglo.
     * 
     * Aquí es donde el algoritmo de ordenamiento rápido comienza a ordenar los elementos en sus respectivos 
     * lugares (derecha o izquierda) en base al pívote elegido desde la última posición del arreglo.
     * 
     * @param[in, out] A Puntero hacia la primer posición del arreglo.
     * @param inicio Indica el índice del comienzo del arreglo a ordenar.
     * @param fin Indica el índice del final del arreglo a ordenar.
     * 
     * @return int64_t El índice del pivote ya ordenado en dónde sucedió la partición del arreglo A.
     */
    int64_t partition(std::uint64_t *A, int64_t inicio, int64_t fin) const;
    /**
     * @brief Función principal para el Algoritmo de Ordenamiento Rápido Estocástico.
     *
     * @param[in, out] A Puntero hacia la primer posición del arreglo.
     * @param n Cantidad de elementos dentro del arreglo, fundamental para hacer llamado a la función auxiliar.
     */
    void ordenamientoRapidoEstocastico(std::uint64_t *A, std::uint64_t n) const;
    /**
     * @brief Función auxiliar que ejecuta al Ordenamiento Rápido Estocástico.
     * 
     * De igual forma que la función auxiliar ordenamientoRapidoAuxiliar(), este método contiene la recursión
     * del algoritmo, con la particularidad de una elección de pívote distinto al algoritmo rápido estándar.
     * 
     * @param[in, out] A Puntero hacia la primer posición del arreglo.
     * @param inicio Desde que índice va a empezar a recorrer el arreglo.
     * @param fin Hasta que índice del arreglo va a llegar. 
     */
    /** @brief Llamados recursivos en los que se va partiendo el arreglo para la versión estocástica*/
    void ordenamientoRapidoEstocasticoAuxiliar(std::uint64_t *A, int64_t inicio, int64_t fin) const;
    /**
     * @brief Particionamiento estocástico de Quick Sort tomando el pivote como un valor aleatorio del arreglo.
     * 
     * La única diferenciación entre partition() y partitionEstocastico() es la elección del pivote, pues en 
     * este la escogencia se aleatoriza entre todos los elementos del arreglo, luego procede a ordenar el arreglo
     * dado de igual manera que partition().
     * 
     * @param[in, out] A Puntero hacia la primer posición del arreglo.
     * @param inicio Indica el índice del comienzo del arreglo a ordenar.
     * @param fin Indica el índice del final del arreglo a ordenar.
     * 
     * @return int64_t El índice del pivote ya ordenado en dónde sucedió la partición del arreglo A.
     */
    int64_t partitionEstocastico(std::uint64_t *A, int64_t inicio, int64_t fin) const;
    /**
     * @brief Ordena los elementos de un arreglo en base a la frecuencia de de aparición que estos tienen.
     * 
     ** Va a tener dos arreglos auxiliares:
     *   - Arreglo B: Se almacena el arreglo ordenado, no se empieza a ordenar desde el arreglo original A porque se pueden 
     *               perder valores en el proceso de colocación.
     *   - Arreglo C: se almacena la frecuencia acumulada de los valores del arreglo, primordial para ordenar.
     *
     ** Funcionamiento:
     *   1. El primer for se encarga de almacenar la frecuencia de los números encontrados en el arreglo A 
     *     y según su valor los almacena por posición dentro del arreglo C.
     *   2. El segundo for es donde se almacena la frecuencia acumulada de todos los valores, el resultado va a servir 
     *     para poder ordenar desde la última posición hasta la primera. 
     *   3. El tercer for es el encargado de ordenar los números según su cantidad de apariciones, si se presta atención 
     *     se está tomando el valor dentro de la posicion A[j], este nos proporciona la posición en la que se encuentra 
     *     dentro del arreglo C.
     * (Como los índices de un arreglo van de 0 hasta n - 1, es necesario restarle uno para que no se salga de los límites 
     * del arreglo. A su vez, se hace -1 en la posición exacta que acabamos de usar en C[A[j]] porque si ese número vuelve 
     * a aparecer debe estar en una posicion atrás (-1) del que acabamos de colocar en el arreglo B).
     *   4. El último for es el que actualiza el arreglo original con los elementos ordenados.
     *   
     * @param[in, out] A Puntero hacia la primera posición del arreglo.
     * @param n Tamaño del arreglo original.
     * @param k Rango de valores que van a aparecer.
     */
    void countingSortDecimal(uint64_t *A, uint64_t n, uint64_t k);
    /**
     * @brief Ordena (con un determinado conjunto de bits) los elementos de un arreglo en base a la frecuencia de aparición de estos.
     * 
     ** Aclaraciones del funcionamiento a nivel de bits:
     *  1ULL corresponde a 1 unsigned long long, o sea, un valor de 64 bits sin signo.
     *  Se aplica un shift left lógico moviéndose "r" veces (esto es equivalente a elevar 2^r veces).
     *  Se resta uno para que se conviertan los valores hacia la derecha del bit en la posicion 2^r en 1, 
     *  generando así una máscara para poder sacar dígitos.
     * 
     *  Ejemplo: A[i] = 1011 1001, posicion = 1, r = 4, mascara 0000 1111
     *  [1011 1001 >> (1 * 4) ] AND 0000 1111
     *    -> 0000 1011
     *    -> 1001 1001 AND 0000 1111 
     *    -> Resultado: 0000 1001
     * 
     ** Va a tener dos arreglos auxiliares:
     *  - Arreglo B: Se almacena el arreglo ordenado, no se empieza a ordenar desde el arreglo original A porque se pueden 
     *               perder valores en el proceso de colocación.
     *  - Arreglo C: se almacena la frecuencia acumulada de los valores del arreglo, primordial para ordenar.
     *
     ** Características de Counting Sort Binario:
     *  - La variable k calcula el rango hasta donde llegará el arreglo de frecuencias.
     *  - Para sacar cada dígito de bits, se calcula mediante la posición en la que se encuentra el grupo de bits.
     *  - Se realiza un AND para solo conservar esos valores en la variable dígito.
     * 
     * El funcionamiento de ordenar los elementos es igual al Counting Sort Decimal explicado previamente.
     * 
     * @param[in, out] A Puntero hacia la primera posición del arreglo.
     * @param n Tamaño del arreglo original.
     * @param r Exponente al que se elevará 2.
     * @param posicion El dígito actual de los valores númericos del arreglo.
     */
    void countingSortBinario(uint64_t *A, uint64_t n, uint64_t r, uint64_t posicion) const;

    /**
     * @brief Intercambio de dos variables.
     * 
     * Sirve para todos los metodos donde se tenga que intercambiar valores. 
     * 
     * @param i Referencia a la primera variable a intercambiar.
     * @param j Referencia a la segunda variable a intercambiar.
     */
    void swap(std::uint64_t &i, std::uint64_t &j)const;

    public:
      Ordenador() = default;
      ~Ordenador() = default;

      //************************ MÉTODOS PÚBLICOS DE INVOCACIÓN A LOS ALGORITMOS DE ORDENAMIENTO *************************/
      //* Estos fueron proporcionados por el Dr. Allan Berrocal, manteniéndose intactos en sus firmas como fue indicado. */
      /**
       * @brief Algoritmo de Ordenamiento por Selección (Selection Sort).
       * 
       * La lógica consiste en iterar a través de cada posición del arreglo (excepto la última),
       * asumiendo que el elemento actual es el mínimo, posteriormente itera por segunda vez en
       * el arreglo, buscando un elemento menor al pre-seleccionado como mínimo, y finalmente hace
       * un intercambio entre el mínimo pre-seleccionado con el menor elemento posible para esa posición.
       * 
       * @param[in, out] A Puntero hacia la primer posición del arreglo.
       * @param n Tamaño del arreglo
       */
      void ordenamientoPorSeleccion(std::uint64_t *A, std::uint64_t n) const;
      /**
       * @brief Algoritmo de Ordenamiento por Insercion. (Insertion Sort)
       * 
       * El algoritmo opera tomando una "llave" (key) que es el elemento en la segunda posicion del 
       * arreglo y la posicion anterior a dicha llave (j). En el ciclo while donde se evalua que el
       * el indice j sea mayor a 0 y el elemento en dicha posicion sea mayor a la llave, desplaza a 
       * los elementos izquierdos mayores a la llave a su derecha, cumpliendo el orden correcto.
       * 
       * @param[in, out] A Puntero hacia la primer posición del arreglo.
       * @param n Tamaño del arreglo
       */
      void ordenamientoPorInserccion(std::uint64_t *A, std::uint64_t n) const;
      /**
       * @brief Algoritmo de Ordenamiento por Mezcla. (Merge Sort)
       * 
       * Bajo el paradigma de "Divide y vencerás" funciona este algoritmo, pues divide recursivamente
       * en mitades (o apróximados) el arreglo principal "A", hasta llegar a un sub-arreglo de 
       * tamaño n = 1, regresando al llamado anterior y ordenando dos arreglos n = 1 (o apróximados) entre si, 
       * luego los sub-arreglos ordenados n = 2 con sus iguales (o apróximados), después los sub-arreglos 
       * ordenados n = 4 bajo el mismo razonamiento, y así sucesivamente hasta mezclar todos los sub-arreglos.
       * 
       * @param[in, out] A Puntero hacia la primer posición del arreglo.
       * @param n Tamaño del arreglo
       */
      void ordenamientoPorMezcla(std::uint64_t *A, std::uint64_t n) const;
      /**
       * @brief Algoritmo de Ordenamiento por Montículos. (Heap Sort)
       *
       * Al inicio, se hace un llamado a buildMaxHeap() para asegurar la congruencia al principio del montículo 
       * máximo (el nodo padre siempre debe ser mayor que sus nodos hijos). El ciclo for inicia en la última 
       * posición del arreglo, esto es debido al propósito de intercambiar el nodo raíz (padre de todos los nodos) 
       * con la última posición del arreglo en el presente (el hijo más a la izquierda posible); luego se comienzan
       * a recorrer los nodos con hijos, buscando al nodo hijo mayor e intercambiándose con el nodo padre, y así 
       * seguidamente hasta llegar al nodo raíz, conteniendo este el mayor elemento en dicha iteración. En cada 
       * paso se restaura la propiedad de montículo máximo.
       * 
       * @param[in, out] A Puntero hacia la primer posición del arreglo.
       * @param heapSize tamaño del monticulo
       */
      void ordenamientoPorMonticulos(std::uint64_t *A, std::uint64_t n) const;
      /**
       * @brief Algoritmo de Ordenamiento Rápido (Quick Sort) y Algoritmo de Ordenamiento Rápido Estocástico.
       *
       * En esta función están incluidos dos algoritmos realmente, el Algoritmo de Ordenamiento Rápido (Quick Sort) 
       * y el Algoritmo de Ordenamiento Rápido Estocástico, los cuales son ejecutados uno u otro en base a un valor
       * booleano propio de la clase Ordenador llamado "quicksort_basico_hecho".
       * 
       ** Explicación del Algoritmo de Ordenamiento Rápido (Quick Sort):
       *  Primero se llama a la función partition() en donde se escoge el pivote en la última posición del arreglo, 
       *  luego se comienzan a colocar los elementos del arreglo menores o iguales al pivote del lado izquierdo, 
       *  y por el contrario, en la derecha del pivote se colocan los elementos mayores a este. Recursivamente se 
       *  sigue la misma lógica, con un llamado al lado izquierdo y derecho del pivote, reduciendo cada vez más el 
       *  arreglo a ordenar, cambiando de pivote en cada llamado.
       * 
       ** Explicación del Algoritmo de Ordenamiento Rápido Estocástico:
       *  La diferenciación entre este algoritmo con el pasado (Quick Sort) es la escogencia del pivote, pues en 
       *  esta variación el pivote es aleatorizado, rompiendo la elección fija de Quick Sort de siempre elegir 
       *  a su pivote desde el último elemento del arreglo. Excluyendo esto, este algoritmo opera igual a Quick Sort.
       * 
       * @param[in, out] A Puntero hacia la primer posición del arreglo.
       * @param n Cantidad de elementos dentro del arreglo, fundametal para hacer llamado a ordenamientoRapidoAuxiliar()
       */
      void ordenamientoRapido(std::uint64_t *A, std::uint64_t n) const;
      /**
       * @brief Algoritmo de Ordenamiento por Residuos. (Radix Sort)
       * 
       * Este algoritmo ordena los elementos del arreglo en base a los dígitos desde el menos significativo o LSD 
       * (Least Significant Digit) hasta el más significativo o MSD (Most Significant Digit) utilizando como algoritmo
       * auxiliar al método countingSort(), el cuál cuenta la frecuencia de aparición de los números del arreglo en base
       * al específico dígito en revisión. La cantidad de números a procesar es dado por un valor "r" (el conjunto de bits 
       * que representan a lo interno a los números del arreglo), el cual varía desde el main.cpp ya que se experimentó 
       * el algoritmo con distintos "r".
       *       
       * @param[in, out] A Puntero hacia la primer posición del arreglo.
       * @param n tamaño del arreglo
       */
      void ordenamientoPorResiduos(std::uint64_t *A, std::uint64_t n) const;

      //*********** MÉTODOS PÚBLICOS ADICIONALES PARA EL CORRECTO FUNCIONAMIENTO DE LOS ALGORITMOS **********/
      /** @brief Alterna la variable "quicksort_basico_hecho" de true a false y viceversa.
       * 
       * Alterna el valor de la variable privada booleana "quicksort_basico_hecho" para que Quick Sort decida en 
       * base a este valor si ejecutar a Ordenamiento Rápido (Quick Sort) u Ordenamiento Rápido Estocástico.
      */
      void alternar_quicksort();
      /** @brief Asigna un valor a la variable "r_actual".
       * 
       * Debido a que en la ejecución de Radix Sort se debe experimentar con múltiples conjuntos de bits o con 
       * distintos "r" (referiéndose al conjunto de bits), es necesario que la clase contenga una variable privada de 
       * tipo numérico std::uint64_t que contenga la cantidad de bits a utilizar en la presente ejecución.
       * 
       * @param eleccion El valor de "r" a emplear y asignar a la variable "r_actual" en la ejecución.
      */
      void set_r_para_radixsort(std::uint64_t eleccion);
};