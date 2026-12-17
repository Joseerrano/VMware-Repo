// TODO: NO HE CORRIDO ESTO, debo de verificar si funciona y está bien
// Esto se compila y corre con: 
//   mpic++ -o stencil 1D_stencil.cpp
//   mpirun -np 4 ./stencil

#include <iostream>
#include <random>
#include <mpi.h>

int main(int argc, char** argv) {
    size_t M = 0; size_t N = 0;
    std::cout << "[M] Iteraciones que ejecutará el programa: " << std::endl;
    std::cin >> M;
    std::cout << "[N] Tamaño del arreglo sobre el que hacer el Stencil: " << std::endl;
    std::cin >> N;
    std::cout << "Check M: " << M << "\nCheck N: " << N << std::endl;
    
    std::random_device rd;
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<double> dist(0.0, (double)N);
    double numero = dist(gen);

    // Tarea 0: Generar un arreglo random con números [0.0, N]
    std::vector<double> general(N);
    for (size_t i = 0; i < N; i++)
        general[i] = dist(gen);

    // DISTRIBUCIÓN DE TAREAS Y PARALELIZACIÓN
    MPI_Init(&argc, &argv);
    int size, rank;

    MPI_Comm_size(MPI_COMM_WORLD, &size);  // size = Indica la cantidad de hilos
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);  // rank = Asigna ID a los hilos

    // Medida de seguridad para ver si son exactamente 2 hilos
    // TODO: ESTO SE PUEDE HACER CON ABORT
    /*if (size != 2) {
        std::cerr << "ERROR: El programa debe correr exactamente con 2 hilos" << std::endl;
        MPI_Abort(MPI_COMM_WORLD, 1);
        return 1;
    }*/

    // Tarea 1: Repartir el arreglo dado
    // Repartición equitativa del arreglo en los hilos
    size_t individual_n = N / size;
    size_t residual = N % size;
    size_t start, end;
    if (rank < residual) {
        start = rank * (individual_n + 1);
        end = start + individual_n + 1;
    } else {
        start = (rank * individual_n) + residual;
        end = start + individual_n;
    }



    // Tarea 2: Rellenar apropiadamente los arreglos locales
    // Arreglo local de elementos + 2 para guardar los vecinos
    // de los elementos no propios de este hilo
    std::vector<double> local(individual_n + 2);
    for (size_t i = 0; i < N; i++) {
        // Hilo 0: Debe de tener cuidado con el límite inferior (-1)
        if (rank == 0) { 
            (i == 0) 
                ? local[i] = 0; // Elemento #1 en 0 (Límite inferior)
                : local[i] = ;  // Otros elementos se asignan bien
            MPI_Isend(&counter, 1, MPI_INT, 1, 0, MPI_COMM_WORLD);
            MPI_Irecv(&counter, 1, MPI_INT, 1, 1, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
        } 
        // Hilo N: Debe de tener cuidado con el límite superior (N+1)
        else if (rank == N) {
            MPI_Isend(&counter, 1, MPI_INT, 0, 1, MPI_COMM_WORLD);
            MPI_Irecv(&counter, 1, MPI_INT, 0, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
        
        } 
        // Demás hilos: Cálculo estándar de stencil
        else {

        }
    }

    // Tarea: "M" iteraciones de un Stencil 1D en un arreglo tamaño "N"
    // TAGS (Arg #5): 0 = Enviar desde el hilo 0, 1 = Enviar desde el hilo 1
    int calc = 0;
    for (size_t m = 0; m < M; m++) {
            // Separación de tareas
            // Hilo 0: Debe de tener cuidado con el límite inferior (-1)
            if (rank == 0) { 
                calc = ;
                MPI_Isend(&counter, 1, MPI_INT, 1, 0, MPI_COMM_WORLD);
                MPI_Irecv(&counter, 1, MPI_INT, 1, 1, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
            } 
            // Hilo N: Debe de tener cuidado con el límite superior (N+1)
            else if (rank == N) {
                MPI_Isend(&counter, 1, MPI_INT, 0, 1, MPI_COMM_WORLD);
                MPI_Irecv(&counter, 1, MPI_INT, 0, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
            
            } 
            // Demás hilos: Cálculo estándar de stencil
            else {
    
            }
    }

    MPI_Finalize();
    return 0;
}