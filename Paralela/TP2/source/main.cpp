//  Tarea Programada #2: Programación paralela y concurrente
//  ======= N-Body Problem - Interacción de Partículas =======
//  Estudiantes: Si Min Liang (C4G500), José Serrano (C4J967)

#include <iostream>
#include <iomanip>
#include <cstring>
#include <string>
#include <mpi.h>
#include <omp.h>
#include <vector>
#include <chrono>
#include "particle.hpp"
#include "simulation.hpp"

/*  Comandos de la terminal (por el momento esta siendo con 5 procesadores):
    Limpieza:
        rm -f cenatMD
    Compilacion:
        mpicxx -g -O0 -fopenmp main.cpp simulation.cpp -o cenatMD -lm
    Ejecucion: (El oversubscribe es porque mi maquina virtual no tiene tantos procesadores, 
    entonces el --oversubscribe ignora esto y deja correr el programa)
        mpiexec --oversubscribe -np 5 ./cenatMD 10 10 1 1
*/

int main (int argc, char** argv) {
    MPI_Init(&argc, &argv);
    
    int size, rank;
    MPI_Comm_size(MPI_COMM_WORLD, &size);  // Cantidad de procesos MPI
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);  // Rank del proceso

    // Para el anillo, como es circular, es importante sasber quien es el siguiente y el anterior
    int next = (rank + 1) % size;
    int prev = (rank - 1 + size) % size;

    // CHECK #1: Los 5 argumentos necesarios para ejecutar al programa
    if (argc != 5) {
        if (rank == 0) {
            std::cerr << std::string(72, '=') << "\nERROR: Cantidad de argumentos ingresados = " << argc
                << "\nLa cantidad correcta de argumentos para este programa son 5"
                << "\nUso: ./cenatMD <N> <ITERACIONES> <BANDERA_IMP> <BANDERA_INI>\n" << std::string(72, '=') << "\n";
        }
        MPI_Abort(MPI_COMM_WORLD, 1);
        return 1;
    }

    // CHECK #2: Cantidad ingresada de procesos es impar
    if (size % 2 == 0) {
        if (rank == 0) {
            std::cerr << std::string(72, '=') << "\nERROR: Cantidad de procesos ingresados = " << size
                << "\nEl programa debe correr con una cantidad impar de procesos\n" << std::string(72, '=') << "\n";
        }
        MPI_Abort(MPI_COMM_WORLD, 1);
        return 1;
    }
    
    int  N           = std::stoi(argv[1]);  // Cantidad de partículas por procesador
    int  ITERACIONES = std::stoi(argv[2]);  // Cantidad de iteraciones a ejecutar
    bool PRINT_FLAG  = std::stoi(argv[3]);  // Habilita la impresión de archivos cada 100 iteraciones
    bool INIT_FLAG   = std::stoi(argv[4]);  // Habilita la inicialización en posiciones fijas de las particulas

    if (rank == 0) {
        std::cout << std::string(24, '=') << " REPORTE RAPIDO DE ARGUMENTOS " << std::string(24, '=') << "\n";
        std::cout << std::setw(13) << N << " = N\n";
        std::cout << std::setw(13) << ITERACIONES << " = Iteraciones\n";
        std::cout << std::setw(13) << (PRINT_FLAG ? "Activada" : "Desactivada") << " = Impresión en archivos\n";
        std::cout << std::setw(13) << (INIT_FLAG ? "Activada" : "Desactivada") << " = Inicialización de posiciones fijas de las partículas\n"; 
        std::cout << std::string(24, '=') << " FIN DEL REPORTE DE ARGUMENTOS " << std::string(23, '=') << "\n";
    }

    // Definir cuantos archivos se deben crear cada 100 iteraciones
    int num_archives = ITERACIONES / 100;

    // Reparticion lo mas equitativa posible de particulas
    //int base = n / size;
    //int residual = n % size;
    //int N = base + (rank < residual ? 1 : 0);
	
    Particle* locals  = new Particle[N];  // Partículas locales de cada rank (hilo)
    Particle* remotes = new Particle[N];  // Partículas remotas de cada rank (hilo)
    Particle* buffer  = new Particle[N];  // Estructura auxiliar

    initializeParticles(locals, N, INIT_FLAG, rank);

    // Cantidad de pasos en el anillo
    int step = (size - 1) / 2;
    // Guarda las posiciones para luego escribirlas
    std::vector<double> paraview_data(num_archives * size * N * 3);
    int index_for_paraview = 0;

    std::vector<double> all_positions;
    if (rank == 0) all_positions.resize(size * N * 3);

    std::chrono::time_point<std::chrono::high_resolution_clock> start_time, end_time;
    std::chrono::duration<double> total_time;
    if (rank == 0) start_time = std::chrono::high_resolution_clock::now();

    for (int i = 0; i < ITERACIONES; i++) {
        if (i != 0) resetForces(locals, N);

        // =================== PARTE 1: INTERACCIÓN DE PARTÍCULAS ===================
        // PASO A: Cada procesador envía sus partículas al siguiente procesador
        MPI_Sendrecv(locals,  N*sizeof(Particle), MPI_BYTE, next, 0,  // Envío
                     remotes, N*sizeof(Particle), MPI_BYTE, prev, 0,  // Recibo
                     MPI_COMM_WORLD, MPI_STATUS_IGNORE);

        // Anillo MPI (Procesadores intercambian partículas y calculan sus fuerzas)
        for (int j = 0; j < step; j++) {
            // PASO B: Calcular fuerzas al recibir un conjunto de partículas
            evolve(locals, remotes, N, N);
            // PASO C: Envío de las particulas remotas al siguiente procesador
            MPI_Sendrecv(remotes, N*sizeof(Particle), MPI_BYTE, next, 0, // Envío
                         buffer,  N*sizeof(Particle), MPI_BYTE, prev, 0, // Recibo
                         MPI_COMM_WORLD, MPI_STATUS_IGNORE);            
            // Cambio de punteros para evitar copias innecesarias
            Particle* temp = remotes;
            remotes = buffer;
            buffer = temp;
        }

        // PASO E: Cada procesador envía las partículas remotas a su procesador original
        int destino = (rank - 1 - step + size) % size;
        int origen = (rank + 1 + step) % size; 
        MPI_Sendrecv(remotes, N*sizeof(Particle), MPI_BYTE, destino, 0, 
                     buffer,  N*sizeof(Particle), MPI_BYTE, origen, 0, 
                     MPI_COMM_WORLD, MPI_STATUS_IGNORE);

        // PASO F: Calcular fuerzas propias
        merge(locals, buffer, N);
        evolve(locals, locals, N, N);

        // PASO G: Actualizar otras propiedades de las partículas
        updateProperties(locals, N);

        // Paso extra: Cada 100 iteraciones se copian todas las posiciones a una fila
        // de la matriz de almacenamiento paraview_data para luego escribirlas en archivos
        if (PRINT_FLAG && (i + 1) % 100 == 0) {
            std::vector<double> local_pos(N * 3);
            for (int i = 0; i < N; i++) {
                local_pos[i*3]     = locals[i].x;
                local_pos[i*3 + 1] = locals[i].y;
                local_pos[i*3 + 2] = locals[i].z;
            }
            // Reune todos los datos locales de cada rank en el vector global "positions"
            if (rank == 0) {
                MPI_Gather(local_pos.data(), N * 3, MPI_DOUBLE, 
                           all_positions.data(), N * 3, MPI_DOUBLE, 0, MPI_COMM_WORLD);
            } else {
                MPI_Gather(local_pos.data(), N * 3, MPI_DOUBLE, 
                           nullptr, 0, MPI_DOUBLE, 0, MPI_COMM_WORLD);
            }
            
            if (rank == 0) {
                std::memcpy(&paraview_data[index_for_paraview * size * N * 3], // Fila de la matriz en donde guardar
                    all_positions.data(), size * N * 3 * sizeof(double));      // Contenido (y tamaño del arreglo) a copiar
                index_for_paraview++;
            }
        }
    }

    if (rank == 0) {
        end_time = std::chrono::high_resolution_clock::now();
        total_time = end_time - start_time;
        std::cout << "\nTiempo de la Interacción de Partículas: " << total_time.count() << " segundos" 
            << " con " << size << " procesos " << std::endl;
    }

    // =================== PARTE 2: IMPRESIÓN DE ARCHIVOS ===================
    // Cada 100 iteraciones, rank 0 recibe de todos los procesadores las 
    // partículas locales y las imprime en un archivo
    int total_particles = N * 3 * size;
    index_for_paraview = 0;

    start_time = std::chrono::high_resolution_clock::now();

    for (int i = 0; i < num_archives; i++) {
        if (PRINT_FLAG && rank == 0)
            writeDataForParaview(paraview_data, index_for_paraview++, total_particles);
    }

    if (rank == 0) {
        end_time = std::chrono::high_resolution_clock::now();
        total_time = end_time - start_time;
        std::cout << "\nTiempo de Escritura de Archivos: " << total_time.count() << " segundos" 
            << " con " << size << " procesos " << std::endl;
    }

    delete[] locals;
    delete[] remotes;
    delete[] buffer;

    MPI_Finalize();
    return 0;
}

