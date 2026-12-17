#include <pthread.h>
#include <stdio.h>
#include <unistd.h>
#include <stdatomic.h>



// Funcion auxiliar para que cada hilo imprima algo
void* aux(void* arg) {
    // Thread ID
    long id = (long)arg;
    printf("Este es el hilo: %ld\n", id);
    return NULL;
}

//Variable compartida donde multiples hilos operan sobre ella
atomic_int shared_variable = 0;

//Funcion para iterar 1000 veces
void* incrementar(void* num) {
    for (int i = 0; i < 10000000; i++) {
        atomic_fetch_add(&shared_variable, 1);
    }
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
        pthread_create(&threads[i], NULL, incrementar, NULL);
    }

    // Finalizacion de hilos
    for (long i = 0; i < cores; ++i) {
        pthread_join(threads[i], NULL);
    }

    printf("Resultado: %d\n", atomic_load(&shared_variable));

    return 0;
}