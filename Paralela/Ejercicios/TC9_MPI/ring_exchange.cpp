// Esto se compila y corre con: 
//   mpic++ -o ring ring_exchange.cpp
//   mpirun -np 4 ./ring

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

    int counter, send;
    //random integer value [0, p]
    int aleatorio = rand() % (size + 1); 

    MPI_Request reqs[2];


    //calcula los vecinos de cada ranks
    int right = (rank + 1) % size;
    int left = (rank - 1 + size) % size;

    counter = aleatorio; //Acumula la suma
    send = aleatorio; //Valor que se va a enviar
    int recieve; //Valor que entra

    printf("Rank %d: valor inicial = %d\n", rank, aleatorio);

     for (int i = 0; i < size - 1; i++) {
        /*A diferencia del recv "normal" (MPI_Recv), el programa NO se detiene (o
        en palabras mas tecnicas: "es no-bloqueante"). "Inicia" la solicitud de recepción en segundo plano 
        y avanza de inmediato.Para que esto funcione, ocupa guardar en reqs el estado de "Recepción Pendiente".*/
        MPI_Irecv(&recieve, 1, MPI_INT, left, 0, MPI_COMM_WORLD, &reqs[0]);

        /*A diferencia del send "normal", el programa NO se detiene
        y avanza independientemente si otro proceso contesta y recibe el dato.
        EL codigo puede seguir ejecutandose sin esperar a que llegue a su destino.
        Para que esto funcione, ocupa guardar en reqs el estado de "Envio pendiente".*/
        MPI_Isend(&send, 1, MPI_INT, right, 0, MPI_COMM_WORLD, &reqs[1]);

        /*Funciona como una barrera. MPI_Waitall permite detener el
        programa hasta que los dos estados ENVIADO y RECIBIDO se hayan guardado.
        Esto porque SIN los datos NO SE PUEDE REALIZAR CORRECTAMENTE LA SUMA*/
        MPI_Waitall(2, reqs, MPI_STATUS_IGNORE);

        //sumar al contador global, el valor recibido
        counter += recieve;
        send = recieve; //el valor recibido es el que se envia en la proxima vuelta
    }

    //Ordena las impresiones en consola
    MPI_Barrier(MPI_COMM_WORLD);

    printf("Rank %d: suma total = %d\n", rank, counter);
    
    MPI_Finalize();
    return 0;
}
