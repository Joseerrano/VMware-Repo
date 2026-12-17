#include <iostream>
#include <iomanip>
#include <random>
#include <cstdint>
#include <chrono>
#include <vector>
#include <limits>
#include <numeric>
#include <algorithm>
#include <cmath>

#include "Constants.hpp"
#include "BinarySearchTree.hpp"
#include "ChainedHashTable.hpp"
#include "DoublyLinkedList.hpp"
#include "OpenAddressHashTable.hpp"
#include "RedBlackTree.hpp"
#include "SinglyLinkedList.hpp"

// Variables/Datos globales de tiempos y aleatorización
std::random_device rd;
std::mt19937_64 gen(rd());
std::uniform_int_distribution<uint64_t> dist(0, std::numeric_limits<uint64_t>::max());
std::chrono::time_point<std::chrono::steady_clock> inicio, fin;
std::chrono::duration<double, std::milli> milisegundos;
double tiempos;

double calculate_standard_deviation(const std::vector<size_t>& colissions, double promedio) {
  if (!colissions.empty()) {
    double suma_cuadrados = 0.0;
    for (size_t i = 0; i < colissions.size(); i++)
      suma_cuadrados += (colissions[i] - promedio) * (colissions[i] - promedio);
    return std::sqrt(suma_cuadrados / colissions.size());
  }
  return 0.0;
}

void execute_SinglyLinkedList(std::vector<uint64_t>& datos, int ejecucion) {    
    SLList<uint64_t> lista;
    
    // Inserción
    inicio = std::chrono::steady_clock::now();
      for (size_t i = 0; i < N; i++)
          lista.insert(datos[i]);
    fin = std::chrono::steady_clock::now();
    milisegundos = fin - inicio;
    tiempos = milisegundos.count();

    std::cout << "   Inserción (Ejecución Nº " << ejecucion << "): " \
      << std::fixed << std::setprecision(3) << tiempos << " milisegundos" << std::endl;

    // Búsqueda
    size_t succesful_search_counter = 0;
    inicio = std::chrono::steady_clock::now();
      for (size_t i = 0; i < E; i++) {
        uint64_t element = dist(gen);
        SLListNode<uint64_t>* searching_node = lista.search(element);
        if (searching_node != nullptr) ++succesful_search_counter;
      }
    fin = std::chrono::steady_clock::now();
    milisegundos = fin - inicio;
    tiempos = milisegundos.count();

    std::cout << "\n   Búsqueda (Ejecución Nº " << ejecucion << "): "\
      << std::fixed << std::setprecision(3) << tiempos << " milisegundos" << std::endl;
    std::cout << "   Elementos encontrados: " << succesful_search_counter << std::endl;
    std::cout << "   Elementos NO encontrados: " << E - succesful_search_counter << std::endl;

    // Eliminación 
    inicio = std::chrono::steady_clock::now();
      for (size_t i = 0; i < E; i++) {
        uint64_t element = dist(gen);
        lista.remove(element);
      }
    std::cout << "\n";
    fin = std::chrono::steady_clock::now();
    milisegundos = fin - inicio;
    tiempos = milisegundos.count();
    
    std::cout << "   Eliminación (Ejecución Nº " << ejecucion << "): " \
      << std::fixed << std::setprecision(3) << tiempos << " milisegundos" << std::endl;
    std::cout << "   Elementos encontrados y eliminados: " << lista.get_succesful_remove_counter() << std::endl;
    std::cout << "   Elementos NO encontrados y NO eliminados: " << E - lista.get_succesful_remove_counter() << "\n" << std::endl;
}

void execute_BinarySearchTree(std::vector<uint64_t>& datos, int ejecucion, std::string orden_de_los_datos) {
  BSTree<uint64_t> binarySearchTree;
  
  // Inserción
  inicio = std::chrono::steady_clock::now();
    for (size_t i = 0; i < N; i++) {
      if (orden_de_los_datos == "aleatorios")
        binarySearchTree.insert(datos[i]);
      else
        //binarySearchTree.obtain_sorted_elements(datos);
        binarySearchTree.fastInsert(datos[i]);
    }
  fin = std::chrono::steady_clock::now();
  milisegundos = fin - inicio;
  tiempos = milisegundos.count();

  std::cout << "   Inserción (Ejecución Nº " << ejecucion << "): " \
      << std::fixed << std::setprecision(3) << tiempos << " milisegundos" << std::endl;

  // Búsqueda
  size_t succesful_search_counter = 0;
  inicio = std::chrono::steady_clock::now();
    for (size_t i = 0; i < E; i++) {
      uint64_t element = dist(gen);
      BSTreeNode<uint64_t>* searching_node = binarySearchTree.search(binarySearchTree.getRoot(), element);
      if (searching_node != nullptr) ++succesful_search_counter;
    }
  fin = std::chrono::steady_clock::now();
  std::cout << "\n";
  milisegundos = fin - inicio;
  tiempos = milisegundos.count();

  std::cout << "   Búsqueda (Ejecución Nº " << ejecucion << "): "\
    << std::fixed << std::setprecision(3) << tiempos << " milisegundos" << std::endl;
  std::cout << "   Elementos encontrados: " << succesful_search_counter << std::endl;
  std::cout << "   Elementos NO encontrados: " << E - succesful_search_counter << std::endl;

  inicio = std::chrono::steady_clock::now();
    for (size_t i = 0; i < E; i++) { // Eliminación 
        uint64_t element = dist(gen);
        binarySearchTree.remove(element);
    }
  fin = std::chrono::steady_clock::now();
  std::cout << "\n";
  milisegundos = fin - inicio;
  tiempos = milisegundos.count();

  std::cout << "   Ejecución Nº " << ejecucion << " (Eliminación aleatoria de elementos): " \
    << std::fixed << std::setprecision(3) << tiempos << " milisegundos" << std::endl;
  std::cout << "   Elementos encontrados y eliminados: " << binarySearchTree.get_succesful_remove_counter() << std::endl;
  std::cout << "   Elementos NO encontrados y NO eliminados: " << E - binarySearchTree.get_succesful_remove_counter() << "\n" << std::endl;
}

void execute_RedBlackTree(std::vector<uint64_t>& datos, int ejecucion) {
  RBTree<uint64_t> redBlackTree;
  
  // Inserción
  inicio = std::chrono::steady_clock::now();
    for (size_t i = 0; i < N; i++)
      redBlackTree.insert(datos[i]);
  fin = std::chrono::steady_clock::now();
  milisegundos = fin - inicio;
  tiempos = milisegundos.count();

  std::cout << "   Inserción (Ejecución Nº " << ejecucion << "): " \
      << std::fixed << std::setprecision(3) << tiempos << " milisegundos" << std::endl;

  // Búsqueda
  size_t succesful_search_counter = 0;
  inicio = std::chrono::steady_clock::now();
    for (size_t i = 0; i < E; i++) {
      uint64_t element = dist(gen);
      RBTreeNode<uint64_t>* searching_node = redBlackTree.search(redBlackTree.getRoot(), element);
      if (searching_node != redBlackTree.getNil()) ++succesful_search_counter;
    }
  fin = std::chrono::steady_clock::now();
  std::cout << "\n";
  milisegundos = fin - inicio;
  tiempos = milisegundos.count();

  std::cout << "   Búsqueda (Ejecución Nº " << ejecucion << "): "\
    << std::fixed << std::setprecision(3) << tiempos << " milisegundos" << std::endl;
  std::cout << "   Elementos encontrados: " << succesful_search_counter << std::endl;
  std::cout << "   Elementos NO encontrados: " << E - succesful_search_counter << std::endl;

  inicio = std::chrono::steady_clock::now();
    for (size_t i = 0; i < E; i++) { // Eliminación 
        uint64_t element = dist(gen);
        redBlackTree.remove(element);
    }
  fin = std::chrono::steady_clock::now();
  std::cout << "\n";
  milisegundos = fin - inicio;
  tiempos = milisegundos.count();

  std::cout << "   Ejecución Nº " << ejecucion << " (Eliminación aleatoria de elementos): " \
    << std::fixed << std::setprecision(3) << tiempos << " milisegundos" << std::endl;
  std::cout << "   Elementos encontrados y eliminados: " << redBlackTree.get_succesful_remove_counter() << std::endl;
  std::cout << "   Elementos NO encontrados y NO eliminados: " << E - redBlackTree.get_succesful_remove_counter() << "\n" << std::endl;
}

void execute_ChainedHashTable(std::vector<uint64_t>& datos, int ejecucion) {
  ChainedHashTable<uint64_t> ChainedHashTable(M);
  
  // Inserción
  inicio = std::chrono::steady_clock::now();
    for (size_t i = 0; i < N; i++) {
      ChainedHashTable.insert(datos[i]);
    }
  fin = std::chrono::steady_clock::now();
  milisegundos = fin - inicio;
  tiempos = milisegundos.count();

  std::cout << "   Inserción (Ejecución Nº " << ejecucion << "): " \
    << std::fixed << std::setprecision(3) << tiempos << " milisegundos" << std::endl;
  size_t* alphas = ChainedHashTable.get_collisions();
  std::cout << "   Ejecución Nº " << ejecucion << " (Inserción aleatoria de elementos): \n"\
    << "      Cantidad de colisiones con alpha = 0.25: " << alphas[0] << "\n"
    << "      Cantidad de colisiones con alpha = 0.50: " << alphas[0] + alphas[1] << "\n"
    << "      Cantidad de colisiones con alpha = 0.75: " << alphas[0] + alphas[1] + alphas[2] << "\n"
    << "      Cantidad de colisiones con alpha ≈ 1:    " << alphas[0] + alphas[1] + alphas[2] + alphas[3] << "\n"
    << "      Promedio de colisiones: " << static_cast<double>(alphas[0] + alphas[1] + alphas[2] + alphas[3]) / ChainedHashTable.get_keys_inserted() << "\n";

  // Búsqueda
  size_t succesful_search_counter = 0;
  inicio = std::chrono::steady_clock::now();
    for (size_t i = 0; i < E; i++) {
      uint64_t element = dist(gen);
      DLListNode<uint64_t>* searching_node = ChainedHashTable.search(element);
      if (searching_node->getKey() != static_cast<uint64_t>(-1))
        ++succesful_search_counter;
    }
  fin = std::chrono::steady_clock::now();
  std::cout << "\n";
  milisegundos = fin - inicio;
  tiempos = milisegundos.count();

  std::cout << "   Búsqueda (Ejecución Nº " << ejecucion << "): "\
  << std::fixed << std::setprecision(3) << tiempos << " milisegundos" << std::endl;
  std::cout << "   Elementos encontrados: " << succesful_search_counter << std::endl;
  std::cout << "   Elementos NO encontrados: " << E - succesful_search_counter << std::endl;
  

  size_t total, minimo, maximo;
  double promedio, desviacion_estandar;
  // Estadísticas de colisiones para BÚSQUEDA
  std::vector<size_t> collisions_per_element = ChainedHashTable.get_collisions_per_search();
  // Quitamos los elementos que tuvieron 0 colisiones 
  std::vector<size_t> colissions;
  for (size_t i = 0; i < collisions_per_element.size(); i++) {
    if (collisions_per_element[i] > 0) 
      colissions.push_back(collisions_per_element[i]);
  }
  if (colissions.empty()) {
    std::cout << "No hubo colisiones registradas.\n";
  } else {
    total = std::accumulate(colissions.begin(), colissions.end(), 0ULL);
    minimo = *std::min_element(colissions.begin(), colissions.end());
    maximo = *std::max_element(colissions.begin(), colissions.end());
    promedio = static_cast<double>(total) / colissions.size();
    desviacion_estandar = calculate_standard_deviation(colissions, promedio);
    std::cout << "   Estadísticas de colisiones para la Búsqueda: " <<
      "\n      Total de colisiones: " << total <<
      "\n      Mínimo de colisiones: " << minimo <<
      "\n      Máximo de colisiones: " << maximo <<
      "\n      Promedio de colisiones: " << promedio <<
      "\n      Desviación Estándar de colisiones: " << desviacion_estandar << std::endl;
  }

  // Eliminación 
  inicio = std::chrono::steady_clock::now();
    for (size_t i = 0; i < E; i++) {
        uint64_t element = dist(gen);
        ChainedHashTable.remove(element);
    }
    std::cout << "\n";
  fin = std::chrono::steady_clock::now();
  milisegundos = fin - inicio;
  tiempos = milisegundos.count();

  std::cout << "   Ejecución Nº " << ejecucion << " (Eliminación aleatoria de elementos): " \
    << std::fixed << std::setprecision(3) << tiempos << " milisegundos" << std::endl;
  std::cout << "   Elementos encontrados y eliminados: " << ChainedHashTable.get_succesful_remove_counter() << std::endl;
  std::cout << "   Elementos NO encontrados y NO eliminados: " << E - ChainedHashTable.get_succesful_remove_counter() << "\n" << std::endl;

  // Estadísticas de colisiones para ELIMINACIÒN
  collisions_per_element = ChainedHashTable.get_collisions_per_removal();
  // Quitamos los elementos que tuvieron 0 colisiones
  colissions.clear();
  for (size_t i = 0; i < collisions_per_element.size(); i++) {
    if (collisions_per_element[i] > 0) 
      colissions.push_back(collisions_per_element[i]);
  }
  if (colissions.empty()) {
    std::cout << "No hubo colisiones registradas.\n";
  } else {
    total = std::accumulate(colissions.begin(), colissions.end(), 0ULL);
    minimo = *std::min_element(colissions.begin(), colissions.end());
    maximo = *std::max_element(colissions.begin(), colissions.end());
    promedio = static_cast<double>(total) / colissions.size();
    desviacion_estandar = calculate_standard_deviation(colissions, promedio);
    std::cout << "   Estadísticas de colisiones para la Eliminación: " <<
      "\n      Total de colisiones: " << total <<
      "\n      Mínimo de colisiones: " << minimo <<
      "\n      Máximo de colisiones: " << maximo <<
      "\n      Promedio de colisiones: " << promedio <<
      "\n      Desviación Estándar de colisiones: " << desviacion_estandar << std::endl;
  }
}

void execute_OpenAdressHashTable(std::vector<uint64_t>& datos, int ejecucion) {
  OpenAddressHashTable<uint64_t> OpenAddressHashTable(M);
  
  size_t total, minimo, maximo;
  double promedio, desviacion_estandar;

  // Inserción
  inicio = std::chrono::steady_clock::now();
    for (size_t i = 0; i < N; i++) {
      OpenAddressHashTable.insert(datos[i]);
    }
  fin = std::chrono::steady_clock::now();
  milisegundos = fin - inicio;
  tiempos = milisegundos.count();

  std::cout << "   Inserción (Ejecución Nº " << ejecucion << "): " \
    << std::fixed << std::setprecision(3) << tiempos << " milisegundos" << std::endl;
  size_t* alphas = OpenAddressHashTable.getCollisions();
  
  // Estadísticas de colisiones para INSERCIÓN
  std::vector<size_t> collisions_per_element = OpenAddressHashTable.get_collisions_per_insert();
  // Quitamos los elementos que tuvieron 0 colisiones 
  std::vector<size_t> colissions;
  for (size_t i = 0; i < collisions_per_element.size(); i++) {
    if (collisions_per_element[i] > 0) 
      colissions.push_back(collisions_per_element[i]);
  }
  if (colissions.empty()) {
    std::cout << "No hubo colisiones registradas.\n";
  } else {
    total = std::accumulate(colissions.begin(), colissions.end(), 0ULL);
    minimo = *std::min_element(colissions.begin(), colissions.end());
    maximo = *std::max_element(colissions.begin(), colissions.end());
    promedio = static_cast<double>(total) / colissions.size();
    desviacion_estandar = calculate_standard_deviation(colissions, promedio);
    std::cout << "   Estadísticas de colisiones para la Inserción: " <<
      "\n      Cantidad de colisiones con alpha = 0.25: " << alphas[0] << 
      "\n      Cantidad de colisiones con alpha = 0.50: " << alphas[0] + alphas[1] << 
      "\n      Cantidad de colisiones con alpha = 0.75: " << alphas[0] + alphas[1] + alphas[2] << 
      "\n      Cantidad de colisiones con alpha ≈ 1:    " << alphas[0] + alphas[1] + alphas[2] + alphas[3] <<
      "\n      Total de colisiones: " << total << 
      "\n      Mínimo de colisiones: " << minimo <<
      "\n      Máximo de colisiones: " << maximo <<
      "\n      Promedio de colisiones: " << promedio <<
      "\n      Desviación Estándar de colisiones: " << desviacion_estandar << std::endl;
  }

  colissions.clear();
  // Búsqueda
  size_t succesful_search_counter = 0;
  inicio = std::chrono::steady_clock::now();
    for (size_t i = 0; i < E; i++) {
        uint64_t element = dist(gen);
        size_t searching_node = OpenAddressHashTable.search(element);
        if (searching_node != static_cast<size_t>(-1)) ++succesful_search_counter; 
    }
  fin = std::chrono::steady_clock::now();
  std::cout << "\n";
  milisegundos = fin - inicio;
  tiempos = milisegundos.count();

  std::cout << "   Ejecución Nº " << ejecucion << " (Búsqueda aleatoria de elementos): "\
    << std::fixed << std::setprecision(3) << tiempos << " milisegundos" << std::endl;
  std::cout << "   Elementos encontrados: " << succesful_search_counter << std::endl;
  std::cout << "   Elementos NO encontrados: " << E - succesful_search_counter << std::endl;

  // Estadísticas de colisiones para BÚSQUEDA
  collisions_per_element = OpenAddressHashTable.get_collisions_per_search();
  // Quitamos los elementos que tuvieron 0 colisiones 
  for (size_t i = 0; i < collisions_per_element.size(); i++) {
    if (collisions_per_element[i] > 0) 
      colissions.push_back(collisions_per_element[i]);
  }
  if (colissions.empty()) {
    std::cout << "No hubo colisiones registradas.\n";
  } else {
    total = std::accumulate(colissions.begin(), colissions.end(), 0ULL);
    minimo = *std::min_element(colissions.begin(), colissions.end());
    maximo = *std::max_element(colissions.begin(), colissions.end());
    promedio = static_cast<double>(total) / colissions.size();
    desviacion_estandar = calculate_standard_deviation(colissions, promedio);
    std::cout << "   Estadísticas de colisiones para la Búsqueda: " <<
      "\n      Total de colisiones: " << total << 
      "\n      Promedio de colisiones: " << promedio << 
      "\n      Mínimo de colisiones: " << minimo <<
      "\n      Máximo de colisiones: " << maximo <<
      "\n      Desviación Estándar de colisiones: " << desviacion_estandar << std::endl;
  }

  // Eliminación 
  OpenAddressHashTable.reset_collision_per_search(); // Remove utiliza a search, es necesario hacer un reset
  inicio = std::chrono::steady_clock::now();
    for (size_t i = 0; i < E; i++) {
        uint64_t element = dist(gen);
        OpenAddressHashTable.remove(element);
    }
    std::cout << "\n";
  fin = std::chrono::steady_clock::now();
  milisegundos = fin - inicio;
  tiempos = milisegundos.count();

  std::cout << "   Ejecución Nº " << ejecucion << " (Eliminación aleatoria de elementos): " \
    << std::fixed << std::setprecision(3) << tiempos << " milisegundos" << std::endl;
  std::cout << "   Elementos encontrados y eliminados: " << OpenAddressHashTable.get_succesful_remove_counter() << std::endl;
  std::cout << "   Elementos NO encontrados y NO eliminados: " << E - OpenAddressHashTable.get_succesful_remove_counter() << "\n" << std::endl;

    // Estadísticas de colisiones para ELIMINACIÓN
  collisions_per_element = OpenAddressHashTable.get_collisions_per_search();
  // Quitamos los elementos que tuvieron 0 colisiones 
  colissions.clear();
  for (size_t i = 0; i < collisions_per_element.size(); i++) {
    if (collisions_per_element[i] > 0) 
      colissions.push_back(collisions_per_element[i]);
  }
  if (colissions.empty()) {
    std::cout << "No hubo colisiones registradas.\n";
  } else {
    total = std::accumulate(colissions.begin(), colissions.end(), 0ULL);
    minimo = *std::min_element(colissions.begin(), colissions.end());
    maximo = *std::max_element(colissions.begin(), colissions.end());
    promedio = static_cast<double>(total) / colissions.size();
    desviacion_estandar = calculate_standard_deviation(colissions, promedio);
    std::cout << "   Estadísticas de colisiones para la Eliminación: " <<
      "\n      Total de colisiones: " << total << 
      "\n      Mínimo de colisiones: " << minimo <<
      "\n      Máximo de colisiones: " << maximo <<
      "\n      Promedio de colisiones: " << promedio <<
      "\n      Desviación Estándar de colisiones: " << desviacion_estandar << std::endl;
  }
}

int main() {  
  std::vector<uint64_t> datos_aleatorios, datos_ordenados;

  // Vectores de datos a implementar en todas las estructuras
  for (size_t i = 0; i < N; i++)
    datos_aleatorios.push_back(dist(gen));
  
  for (size_t i = 0; i < N; i++)
    datos_ordenados.push_back(dist(gen));
  std::sort(datos_ordenados.begin(), datos_ordenados.end());

  // Tres ejecuciones sobre el mismo data set
  for (size_t i = 1; i <= 3; i++) {
    std::cout << "=================== EJECUCIÓN Nº " << i << " ===================" << std::endl;

    //* ============================= LISTA SIMPLEMENTE ENLAZADA =========================
    std::cout << "\n=== PRUEBAS DE LISTA SIMPLEMENTE ENLAZADA ===" << std::endl;
    std::cout << "\n1. Inserción Aleatoria" << std::endl;
    execute_SinglyLinkedList(datos_aleatorios, i);
    std::cout << "\n2. Inserción Ordenada Ascendentemente" << std::endl;
    execute_SinglyLinkedList(datos_ordenados, i);
  
    //* ============================== ÁRBOL DE BÚSQUEDA BINARIA =========================
    std::cout << "\n=== PRUEBAS DE ÁRBOL DE BÚSQUEDA BINARIA ===" << std::endl;
    std::cout << "\n1. Inserción Aleatoria" << std::endl;
    execute_BinarySearchTree(datos_aleatorios, i, "aleatorios");
    std::cout << "\n2. Inserción Ordenada Ascendentemente" << std::endl;
    execute_BinarySearchTree(datos_ordenados, i, "ordenados");
  
    //* ================================= ÁRBOL ROJINEGRO ================================
    std::cout << "\n=== PRUEBAS DE ÁRBOL ROJINEGRO ===" << std::endl;
    std::cout << "\n1. Inserción Aleatoria" << std::endl;
    execute_RedBlackTree(datos_aleatorios, i);
    std::cout << "\n2. Inserción Ordenada Ascendentemente" << std::endl;
    execute_RedBlackTree(datos_ordenados, i);
  
    //* ========================= TABLA DE DISPERSIÓN - ENCADENAMIENTO ===================
    std::cout << "\n=== PRUEBAS DE TABLA DE DISPERSIÓN (ENCADENAMIENTO) ===" << std::endl;
    std::cout << "\n1. Inserción Aleatoria" << std::endl;
    execute_ChainedHashTable(datos_aleatorios, i);
    std::cout << "\n2. Inserción Ordenada Ascendentemente" << std::endl;
    execute_ChainedHashTable(datos_ordenados, i);
    
    //* ================= TABLA DE DISPERSIÓN - DIRECCIONAMIENTO ABIERTO =================
    std::cout << "\n=== PRUEBAS DE TABLA DE DISPERSIÓN (DIRECCIONAMIENTO ABIERTO) ===" << std::endl;
    std::cout << "\n1. Inserción Aleatoria" << std::endl;
    execute_OpenAdressHashTable(datos_aleatorios, i);
    std::cout << "\n2. Inserción Ordenada Ascendentemente" << std::endl;
    execute_OpenAdressHashTable(datos_ordenados, i);
  }

  return 0;
}
