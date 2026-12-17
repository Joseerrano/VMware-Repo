#include <stdio.h>
#include <omp.h>

// CONSTANTES
long num_steps;
double step;

int main () {    
    double x, pi, sum = 0.0;
    double tdata      = omp_get_wtime();

    // Hilos a usar (todos los de la compu)
    int threads = omp_get_num_threads();
    
    step = 1.0 / ((double)threads);

    // Lock para cuidar a las variables globales
    omp_lock_t lock;
    omp_init_lock(&lock);

    #pragma omp parallel for
    for (int i = 0; i < threads; i++) {
        omp_set_lock(&lock);
        x = (i + 0.5) * step;
        sum += 4.0 / (1.0 + x*x);
        
        int thread_ID = omp_get_thread_num();
        pi = sum * step;
        tdata = omp_get_wtime() - tdata;
        omp_unset_lock(&lock);
        printf("Thread %d made Pi = %f in %f secs.\n", thread_ID, pi, tdata);
    }
    omp_destroy_lock(&lock);
    
    return 0;
}
