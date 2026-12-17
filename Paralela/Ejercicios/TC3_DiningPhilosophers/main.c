#include <pthread.h>
#include <stdio.h>
#include <unistd.h>
#include <stdbool.h>

pthread_mutex_t lock;  // Semáforo de hilos

// Datos que ocupamos compartir
typedef struct {
    long *container;
    long size;
} ForksData;

// Funcion auxiliar para que cada hilo imprima algo
void* aux(void* args) {
    // Thread ID
    long id = (long)args;
    // Casteo al struct
    ForksData *forks = (ForksData*)args;

    // Get or put forks
    // Intentaran comer cada uno 3 veces
    for (long i = 0; i < 3; ++i) {
        pthread_mutex_lock(&lock);
        if (get_forks(id, &forks->container) != 2) {
            put_forks(id, &forks->container);
        }
        pthread_mutex_unlock(&lock);
    }
    return NULL;
}

int get_forks(long id, long* forks) {
    int forks_count = 0;
    
    // Is right fork available?
    if (forks[id] >= 0) {
        forks[id] =- 100;
        forks_count++;
    }
    
    // Is left fork available?
    if (id+1 >= forks->size) {  // Cuidado con el ultimo elemento
        id = -1;                // En el siguiente if, vuelve a [0]
    }
    else if (forks[id+1] >= 0) {
        forks[id+1] =- 100;
        forks_count++;
    }

    return forks_count;
}

void put_forks(long id, long* forks) {
    // Is right fork not there?
    if (forks[id] <= 0) {
        forks[id] += 100;
    }
    
    // Is left fork available?
    if (id+1 >= forks->size) {  // Cuidado con el ultimo elemento
        id = -1;                // En el siguiente if, vuelve a [0]
    }
    else if (forks[id+1] <= 0) {
        forks[id] += 100;
    }
}

int main () {
    pthread_mutex_init(&lock, NULL);
    
    // Cantidad de nucleos de la maquina
    long cores = sysconf(_SC_NPROCESSORS_ONLN);
    printf("Nucleos: %ld\n", cores);

    // Lista de filósofos y tenedores
    pthread_t philosophers[cores];
    long temp_array[cores];
    ForksData->forks = temp_array;
    ForksData->size  = cores;

    // Llamado a la función de comer y esperar
    for (long i = 0; i < cores; ++i) {
        pthread_create(&philosophers[i], NULL, aux, (void*)ForksData);
    }

    // Finalizacion de hilos
    for (long i = 0; i < cores; ++i) {
        pthread_join(philosophers[i], NULL);
    }

    // Destrucción del semáforo
    pthread_mutex_destroy(&lock);

    return 0;
}