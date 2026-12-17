#include <stdio.h>
#include <omp.h>
#include <stdlib.h>
#include <string.h>

char first[] = "A";
char second[] = "race";
char third[] = "car";

void print_parallel_() {
    printf("%s ",first);

    # pragma omp task
    printf("%s ", second);
        
    # pragma omp task
    printf("%s", third);

    #pragma omp taskwait
    printf("\n"); 
}

int main() {

    #pragma omp parallel
    {
        #pragma omp single
        print_parallel_();
    }

    return 0;
}