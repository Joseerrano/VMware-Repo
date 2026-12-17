// Esto se compila y corre con: 
//   mpic++ -o collectives collectives.cpp
//   mpirun -np N ./collectives siendo N un valor cualquiera

#include <iostream>
#include <mpi.h>
#include <cstdlib> 
#include <ctime>   

int main(int argc, char** argv) {
    MPI_Init(&argc, &argv);
    int size, rank;

    // COMM_WORLD = Comunicación universal
    MPI_Comm_size(MPI_COMM_WORLD, &size);  // Indica la cantidad de hilos
    // El size se puede verificar con 
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);  // Asigna ID a los hilos

    //asegurar que cada rank tenga numeros aleatorios diferentes, evita el uso de la misma semilla
    srand(time(NULL) + rank);

    int counter1, counter2;
    //random integer value [0, p]
    int aleatorio = rand() % (size + 1); 

    if (rank == 0) {
        printf("VALORES INICIALES:");
    }

    //BARRERA PARA ASEGURARNOS EL ORDEN DE LOS PRINTS
    MPI_Barrier(MPI_COMM_WORLD);

    printf("Rank %d: valor inicial = %d\n", rank, aleatorio);

    MPI_Barrier(MPI_COMM_WORLD);

    //VERSION 1: USING BROADCAST & REDUCTION

    MPI_Reduce(&aleatorio, &counter1, 1, MPI_INT, MPI_SUM, 0, MPI_COMM_WORLD);
    MPI_Bcast(&counter1, 1, MPI_INT, 0, MPI_COMM_WORLD);

    //VERSION 2: SINGLE-COLLECTIVE COMMUNICACTION FUNCTION CALL 

    MPI_Allreduce(&aleatorio, &counter2, 1, MPI_INT, MPI_SUM, MPI_COMM_WORLD);

    
    printf("Rank %d: suma total (VER 1) = %d | (VER 2) = %d\n", rank, counter1, counter2);
    
    MPI_Barrier(MPI_COMM_WORLD);

    MPI_Finalize();
    return 0;
}
