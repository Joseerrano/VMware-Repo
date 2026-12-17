// INCREMENTO CON HILOS (Versión con mutex)

#include <pthread.h>
#include <stdio.h>
#include <unistd.h>

int shared_var = 0;
pthread_mutex_t lock;  // Semáforo de hilos

// Función auxiliar para que cada hilo haga el incremento
void* preincrement(void* arg) {
    // 
    for (int i = 0; i < 10000000; i++) {
        pthread_mutex_lock(&lock);
        shared_var++;
        pthread_mutex_unlock(&lock);
    }
    return NULL;
}

int main () {
    /// ================= INICIALIZACIÓN =================
    pthread_mutex_init(&lock, NULL);

    // Cantidad de nucleos de la máquina
    long cores = sysconf(_SC_NPROCESSORS_ONLN);
    printf("Nucleos: %ld\n", cores);

    // Lista de hilos
    pthread_t threads[cores];

    /// ================= EJECUCIÓN =================
    // Creacion y ejecución de hilos
    for (long i = 0; i < cores; ++i) {
        pthread_create(&threads[i], NULL, (void*)&preincrement, (void*)i);
    }
    
    /// ================= FINALIZACIÓN =================
    // Finalización de hilos
    for (long i = 0; i < cores; ++i) {
        pthread_join(threads[i], NULL);
    }
    printf("Resultado: %d", shared_var);
    // Destrucción del semáforo
    pthread_mutex_destroy(&lock);

    return 0;
}

