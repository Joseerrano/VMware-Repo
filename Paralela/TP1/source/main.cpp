/* Tarea Programada #2: Programación paralela y concurrente
   -- Simulación 3D de la propagación de calor en un cubo --
   Estudiantes: Si Min Liang (C4G500), José Serrano (C4J967) */

#ifdef _OPENMP
    #include <omp.h>
#endif
#include <iostream>
#include <chrono>
#include "cubo.hpp"

int main (int argc, char* argv[]) {
    // Lectura de inputs N y threads (en caso de que fueran dados)
    int N = 100;
    int N_threads = 8;
    if (argc >= 2) N = atoi(argv[1]);
    if (argc >= 3) N_threads = atoi(argv[2]);

    double* array_old = malloc_3D_array(N);
    double* array_new = malloc_3D_array(N);
    double** paraview_data = malloc_matrix(N);
    initialize(array_old, N); initialize(array_new, N);

    // Directivas para implementacion paralela (inclusion de OpenMP) o serial:
    // make serial   -> No activa a OPENMP y solo hay 1 hilo en el programa
    // make parallel -> Activa a OPENMP y hay varios hilos en el programa

    //* Asignacion Nª 1: Simulación de la ecuacion de calor 3D
    #ifdef _OPENMP
        omp_set_num_threads(N_threads);
        int threads = omp_get_max_threads();
        double start_time, end_time, total_time;
        start_time = omp_get_wtime();
    #else
        int threads = 1;
        std::chrono::time_point<std::chrono::high_resolution_clock> start_time, end_time;
        std::chrono::duration<double> total_time;
        start_time = std::chrono::high_resolution_clock::now();
    #endif
        
    simulation(array_old, array_new, paraview_data, N);
    
    std::cout << "\nPrograma corriendo con: N = " << N << " | Hilos = " << threads;
    #ifdef _OPENMP
        end_time = omp_get_wtime();
        total_time = end_time - start_time; // Segundos
        std::cout << "\nTiempo de ejecucion (Propagacion de calor): " << total_time << " segundos" 
            << " con " << threads << " hilo(s)" << std::endl;
    #else
        end_time = std::chrono::high_resolution_clock::now();
        total_time = end_time - start_time; // Segundos
        std::cout << "\nTiempo de ejecucion (Propagacion de calor): " << total_time.count() << " segundos" 
            << " con " << threads << " hilo(s)" << std::endl;
    #endif


    //* Asignacion Nª 2: Escritura de archivos para Paraview
    #ifdef _OPENMP
        start_time = omp_get_wtime();
    #else
        start_time = std::chrono::high_resolution_clock::now();
    #endif

    write_data_for_paraview(paraview_data, N);
    
    #ifdef _OPENMP
        end_time = omp_get_wtime();
        total_time = end_time - start_time; // Segundos
        std::cout << "Tiempo de ejecucion (Escritura de archivos): " << total_time << " segundos" 
            << " con " << threads << " hilo(s)" << std::endl;
    #else
        end_time = std::chrono::high_resolution_clock::now();
        total_time = end_time - start_time; // Segundos
        std::cout << "Tiempo de ejecucion (Escritura de archivos): " << total_time.count() << " segundos" 
            << " con " << threads << " hilo(s)" << std::endl;
    #endif

    free(array_old);
    free(array_new);
    free_matrix(paraview_data);

    return 0;
}
