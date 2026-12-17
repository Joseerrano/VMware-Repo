// Esto se compila y corre con: 
//   mpic++ -o pingpong pingpong.cpp
//   mpirun -np 2 ./pingpong

#include <iostream>
#include <mpi.h>

int main(int argc, char** argv) {
    MPI_Init(&argc, &argv);
    int size, rank;

    // COMM_WORLD = Comunicación universal
    MPI_Comm_size(MPI_COMM_WORLD, &size);  // Indica la cantidad de hilos
    // El size se puede verificar con 
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);  // Asigna ID a los hilos

    // Medida de seguridad para ver si son exactamente 2 hilos
    // TODO: ESTO SE PUEDE HACER CON ABORT
    if (size != 2) {
        std::cerr << "ERROR: El programa debe correr exactamente con 2 hilos" << std::endl;
        MPI_Abort(MPI_COMM_WORLD, 1);
        return 1;
    }

    // Tarea principal: Intercambiar el mensaje 1000 veces
    // TAGS (Arg #5): 0 = Enviar desde el hilo 0, 1 = Enviar desde el hilo 1
    int counter = 0;
    for (int i = 0; i < 1000; i++) {
        // Separación de tareas
        switch (rank) {
            // Hilo 0: Intercambia
            case 0:
                // Solo pasamos 1 mensaje por mejor claridad
                // EL TAG / TOPIC es lo que diagnostica la tarea
                MPI_Send(&counter, 1, MPI_INT, 1, 0, MPI_COMM_WORLD);
                MPI_Recv(&counter, 1, MPI_INT, 1, 1, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
                break;

            // Hilo 1: Intercambia e Incrementa el contador de recepción
            case 1:
                MPI_Recv(&counter, 1, MPI_INT, 0, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
                
                counter++;
                MPI_Send(&counter, 1, MPI_INT, 0, 1, MPI_COMM_WORLD);
                break;
        }
    }

    MPI_Finalize();
    
    std::cout << "Contador resultante: " << counter << std::endl;
    return 0;
}
