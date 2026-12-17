// Pi approximation with loop constructs

#include <stdio.h>
#include <omp.h>

// Variables globales
double pi = 0.0;
double sum = 0.0;
static int n = 10;

int main () {    
    // Hilos a usar (todos los de la compu)
    double step = (1.0) / ((double)n);

    // Version 1 =================================
    // (Solo con critical y parallel)
    omp_set_num_threads(6);
    #pragma omp parallel 
    {
        double x1;
        double local_sum = 0.0;
        
        int id = omp_get_thread_num();
        int num_th = omp_get_num_threads();
        
        // Region local para cada hilo
        for (int i = id; i < n; i += num_th) {
            x1 = (i + 0.5) * step;
            local_sum += 4.0 / (1.0 + x1*x1);
        }
        
        // Region critica ya que modifica al resultado final
        #pragma omp critical
        {
            sum += local_sum;
        }
    }
    pi = sum * step;
    printf("Pi = %f\n", pi);

    // Version 2 =================================
    // (parallel for reduction )
    double tdata = omp_get_wtime();
    pi, sum = 0.0;
    //Setteamos la cantidad de hilos que se quiere usar
    omp_set_num_threads(15);
    // Iniciar región paralela
    #pragma omp parallel 
    {
    //Esto funciona para que solo el hilo 0 lo ejecute y no se imprima el print N veces (la cantidad de hilos disponibles).
        #pragma omp master
        {
            printf("Ejecutando con %d hilos\n", omp_get_num_threads());
        }
    }
    // Divide el for entre hilos y usa 'reduction' para evitar condiciones de carrera en la suma
    #pragma omp parallel for reduction(+:sum)
    for (int i = 0; i < n; i++) {
    //Formula
        double x2 = (i + 0.5) * step;
        double sum_aux = 4.0/(1.0 + x2*x2);
        sum = sum + sum_aux;
    }
    pi = step*sum;
    tdata = omp_get_wtime() - tdata;
    printf("pi = %f in %f secs\n", pi, tdata);
    
    return 0;
}
