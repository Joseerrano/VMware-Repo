/* Tarea Programada #1: Análisis de Algoritmos y Estructuras de Datos 
   Estudiantes: José Serrano (C4J967), Daniel Rodríguez (C4J199) */

#include <cstdint>
#include <random>
#include <chrono>
#include <iomanip>
#include <iostream>
#include <string>

#include "Ordenador.hpp"

int main() {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<std::uint64_t> distribucionUniforme;

    Ordenador ordenador;
    std::uint64_t tamanios[] = {1000, 10000, 100000, 1000000};

    // Los algoritmos correran 4 veces, con 3 ejecuciones por vez
    for (int repeticion = 0; repeticion < 4; repeticion++) {
        std::uint64_t n = tamanios[repeticion];
        std::uint64_t* original = new std::uint64_t[n];
        std::uint64_t* copia = new std::uint64_t[n];

        // Cargado de valores aleatorios al arreglo a emplear
        for (std::uint64_t i = 0; i < n; i++)
            original[i] = distribucionUniforme(gen);

        double tiempos[6]; double tiempos_radixsort[18]; double promedio = 0;
        std::chrono::time_point<std::chrono::steady_clock> inicio, fin;
        std::chrono::duration<double, std::milli> milisegundos;

        printf("\n=================== ARREGLO Nº %d: %d ===================\n", repeticion+1, (int)n);

        std::cout << "SELECTION SORT ========================" << std::endl;
        std::cout << "Cantidad de elementos: " << n << "\n" << std::endl;

        for (int ejecucion = 0; ejecucion < 3; ejecucion++) {
            for (std::uint64_t i = 0; i < n; i++)
                copia[i] = original[i];

            inicio = std::chrono::steady_clock::now();
            ordenador.ordenamientoPorSeleccion(copia, n);
            fin = std::chrono::steady_clock::now();

            milisegundos = fin - inicio;
            tiempos[ejecucion] = milisegundos.count();

            std::cout << "   Ejecución Nº " << ejecucion+1 << ": " \
              << std::fixed << std::setprecision(3) << tiempos[ejecucion] << " milisegundos" << std::endl;
        }

        promedio = (tiempos[0] + tiempos[1] + tiempos[2]) / 3.0;
        std::cout << "\nPromedio de Selection Sort en tres ejecuciones:" \
          << std::fixed << std::setprecision(3) << promedio << " milisegundos" << std::endl;

        //**************************************************************************************
        std::cout << "\nINSERTION SORT ======================" << std::endl;
        std::cout << "Cantidad de elementos: " << n << "\n" << std::endl;

        for (int ejecucion = 0; ejecucion < 3; ejecucion++) {
            for (std::uint64_t i = 0; i < n; i++)
                copia[i] = original[i];

            inicio = std::chrono::steady_clock::now();
            ordenador.ordenamientoPorInserccion(copia, n);
            fin = std::chrono::steady_clock::now();

            milisegundos = fin - inicio;
            tiempos[ejecucion] = milisegundos.count();

            std::cout << "   Ejecución Nº " << ejecucion+1 << ": " \
            << std::fixed << std::setprecision(3) << tiempos[ejecucion] << " milisegundos" << std::endl;
        }

        promedio = (tiempos[0] + tiempos[1] + tiempos[2]) / 3.0;
        std::cout << "\nPromedio de Insertion Sort en tres ejecuciones:" \
          << std::fixed << std::setprecision(3) << promedio << " milisegundos" << std::endl;

        //**************************************************************************************
        std::cout << "\nMERGE SORT ==========================" << std::endl;
        std::cout << "Cantidad de elementos: " << n << "\n" << std::endl;

        for (int ejecucion = 0; ejecucion < 3; ejecucion++) {
            for (std::uint64_t i = 0; i < n; i++)
                copia[i] = original[i];

            inicio = std::chrono::steady_clock::now();
            ordenador.ordenamientoPorMezcla(copia, n);
            fin = std::chrono::steady_clock::now();

            milisegundos = fin - inicio;
            tiempos[ejecucion] = milisegundos.count();

            std::cout << "   Ejecución Nº " << ejecucion+1 << ": " \
            << std::fixed << std::setprecision(3) << tiempos[ejecucion] << " milisegundos" << std::endl;
        }

        promedio = (tiempos[0] + tiempos[1] + tiempos[2]) / 3.0;
        std::cout << "\nPromedio de Merge Sort en tres ejecuciones:" \
          << std::fixed << std::setprecision(3) << promedio << " milisegundos" << std::endl;

        //**************************************************************************************
        std::cout << "\nHEAPSORT ============================" << std::endl;
        std::cout << "Cantidad de elementos: " << n << "\n" << std::endl;

        for (int ejecucion = 0; ejecucion < 3; ejecucion++) {
            for (std::uint64_t i = 0; i < n; i++) 
                copia[i] = original[i];

            inicio = std::chrono::steady_clock::now();
            ordenador.ordenamientoPorMonticulos(copia, n);
            fin = std::chrono::steady_clock::now();

            milisegundos = fin - inicio;
            tiempos[ejecucion] = milisegundos.count();
            
            std::cout << "   Ejecución Nº " << ejecucion+1 << ": " \
              << std::fixed << std::setprecision(3) << tiempos[ejecucion] << " milisegundos" << std::endl;
        }

        promedio = (tiempos[0] + tiempos[1] + tiempos[2]) / 3.0;
        std::cout << "\nPromedio de Heapsort en tres ejecuciones:" \
          << std::fixed << std::setprecision(3) << promedio << " milisegundos" << std::endl;

        //**************************************************************************************
        std::cout << "\nQUICKSORT ==========================="  << std::endl;
        std::cout << "Cantidad de elementos: " << n << "\n" << std::endl;

        for (int ejecucion = 0; ejecucion < 3; ejecucion++) {
            for (std::uint64_t i = 0; i < n; i++)
              copia[i] = original[i];

            // Primera versión: Estandar
            inicio = std::chrono::steady_clock::now();
            ordenador.ordenamientoRapido(copia, n);
            fin = std::chrono::steady_clock::now();
            ordenador.alternar_quicksort();  // Estándar a estocástico
            
            milisegundos = fin - inicio;
            tiempos[ejecucion] = milisegundos.count();
            
            std::cout << "   Ejecución Nº " << ejecucion+1 << ": " << std::fixed << std::setprecision(3) 
              << tiempos[ejecucion] << " milisegundos [ESTÁNDAR]" << std::endl;

            // Segunda versión: Estocástico
            inicio = std::chrono::steady_clock::now();
            ordenador.ordenamientoRapido(copia, n);
            fin = std::chrono::steady_clock::now();
            ordenador.alternar_quicksort();  // Estocástico a estándar

            milisegundos = fin - inicio;
            tiempos[ejecucion+3] = milisegundos.count();
            
            std::cout << "   Ejecución Nº " << ejecucion+1 << ": " \
              << std::fixed << std::setprecision(3) << tiempos[ejecucion+3] << " milisegundos [ESTOCÁSTICO]" << std::endl;
        }

        double promedio_estandar    = (tiempos[0] + tiempos[1] + tiempos[2]) / 3.0;
        double promedio_estocastico = (tiempos[3] + tiempos[4] + tiempos[5]) / 3.0;
        std::cout << "\nPromedio de Quicksort Estándar en tres ejecuciones: " \
          << std::fixed << std::setprecision(3) << promedio_estandar << " milisegundos";
        std::cout << "\nPromedio de Quicksort Estocástico en tres ejecuciones: " \
          << std::fixed << std::setprecision(3) << promedio_estocastico << " milisegundos";
        std::cout << "\nPromedio de Quicksort (ambas versiones) en tres ejecuciones: " \
          << std::fixed << std::setprecision(3) << (promedio_estandar + promedio_estocastico) / 2 << " milisegundos" << std::endl;

        //**************************************************************************************
        double promedio_radixsort;
        std::vector<std::uint64_t> r_options = {0, 4, 6, 8, 10, 12}; // 0 -> Señal para hacer el log(n)
        std::cout << "\nRADIX SORT ==========================" << std::endl;
        std::cout << "Cantidad de elementos: " << n << "\n" << std::endl;

        for (int ejecucion = 0; ejecucion < 3; ejecucion++) {
          
            for (int ejecucion_por_bits = 0; ejecucion_por_bits < 6; ejecucion_por_bits++) {
                for (std::uint64_t i = 0; i < n; i++)
                    copia[i] = original[i];
                
                ordenador.set_r_para_radixsort(r_options[ejecucion_por_bits]);
                  
                inicio = std::chrono::steady_clock::now();
                ordenador.ordenamientoPorResiduos(copia, n);
                fin = std::chrono::steady_clock::now();
    
                milisegundos = fin - inicio;
                tiempos_radixsort[ejecucion*6+ejecucion_por_bits] = milisegundos.count();
                
                std::string mensaje = 
                    (ejecucion_por_bits == 0) 
                        ? "log(n) = " + std::to_string((int)std::floor(log2(n))) 
                        : std::to_string(r_options[ejecucion_por_bits]);

                std::cout << "   Ejecución Nº " << ejecucion+1 << " [r = " << mensaje << "]: " \
                  << std::fixed << std::setprecision(3) << std::setw(4)  \
                  << tiempos_radixsort[ejecucion*6+ejecucion_por_bits] << " milisegundos" << std::endl;
                
                promedio_radixsort += tiempos_radixsort[ejecucion*6+ejecucion_por_bits];
            }

            promedio_radixsort /= 6;
            tiempos[ejecucion] = promedio_radixsort;
            std::cout << "\nPromedio de Radix Sort en ejecucion #" << ejecucion+1 << ": " << std::fixed  \
              << std::setprecision(3) << promedio_radixsort << " milisegundos\n" << std::endl;
            promedio_radixsort = 0; // Reset para el siguiente
      }

        std::cout << "Promedios de Radix Sort en tres ejecuciones:\n" << std::endl;
        for (int i = 0; i < 6; i++) {
          double promedio_para_r_bits = (tiempos_radixsort[i] + tiempos_radixsort[i+6] + tiempos_radixsort[i+12]) / 3;
          std::string mensaje = 
                    (i == 0) ? "log(n) = " + std::to_string((int)std::floor(log2(n))) 
                             : std::to_string(r_options[i]);
          std::cout << "Promedio con " << mensaje << " bits: "  \
            << std::fixed << std::setprecision(3) << promedio_para_r_bits << " milisegundos" << std::endl;
        }
        
        promedio = (tiempos[0] + tiempos[1] + tiempos[2]) / 3.0;
        std::cout << "Promedio de general de Radix Sort en tres ejecuciones:" \
          << std::fixed << std::setprecision(3) << promedio << " milisegundos" << std::endl;

        delete[] original;
        delete[] copia;
    }
    return 0;
}