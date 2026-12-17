#include <pthread.h>
#include <stdio.h>
#include <unistd.h>


//Variable compartida donde multiples hilos operan sobre ella
int shared_variable = 0;

//Funcion para iterar n veces
void* incrementar(void* num) {
    for (int i = 0; i < 10000000; i++) {
        shared_variable++;
    }
    return NULL;
}

int main () {
    // Cantidad de nucleos de la maquina
    long cores = sysconf(_SC_NPROCESSORS_ONLN);
    printf("Nucleos: %ld\n", cores);
    printf("Resultado: %d\n", shared_variable);

    
    // Lista de hilos
    pthread_t threads[cores];

    // Creacion de hilos
    for (long i = 0; i < cores; ++i) {
        pthread_create(&threads[i], NULL, incrementar, NULL);
    }

    // Finalizacion de hilos
    for (long i = 0; i < cores; ++i) {
        pthread_join(threads[i], NULL);
    }

    printf("Resultado: %d\n", shared_variable);
    return 0;
}