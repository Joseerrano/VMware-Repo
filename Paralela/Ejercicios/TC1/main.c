#include <pthread.h>
#include <stdio.h>
#include <unistd.h>

// Funcion auxiliar para que cada hilo imprima algo
void* aux(void* arg) {
    // Thread ID
    long id = (long)arg;
    printf("Este es el hilo: %ld\n", id);
    return NULL;
}

int main () {
    // Cantidad de nucleos de la maquina
    long cores = sysconf(_SC_NPROCESSORS_ONLN);
    printf("Nucleos: %ld\n", cores);
    
    // Lista de hilos
    pthread_t threads[cores];

    // Creacion de hilos
    for (long i = 0; i < cores; ++i) {
        pthread_create(&threads[i], NULL, aux, (void*)i);
    }

    // Finalizacion de hilos
    for (long i = 0; i < cores; ++i) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}