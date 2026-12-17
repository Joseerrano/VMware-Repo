
#include <stdio.h>
#include <stdlib.h>
#include "counter.h"
#include "global.h"

int main (int argc, char* argv[]) {
    if (argc != 9) {
        fprintf(stderr, "Formato: %s N M K_min K_max T_min T_max T_max business\n"
            "N                  = total de pasajeros\n"
            "  M             = total de counters\n"
            "  K_min         = minimo de pasajeros antes de break\n"
            "  K_max         = maximo de pasajeros antes de break\n"
            "  T_min         = duracion minima de break (ms)\n"
            "  T_max         = duracion maxima de break (ms)\n"
            "  Q             = threshold de cola economia/business\n"
            "  T_max_business= tiempo maximo de espera Business antes de timeout (ms)\n",
        argv[0]);
    return 1;
    }

    N             = atoi(argv[1]);
    M             = atoi(argv[2]);
    K_MIN         = atoi(argv[3]);
    K_MAX         = atoi(argv[4]);
    T_MIN         = atoi(argv[5]);
    T_MAX         = atoi(argv[6]);
    Q             = atoi(argv[7]);
    T_MAX_BUSINESS = atol(argv[8]);

    if (N <= 0 || M <= 0 || K_MIN <= 0 || K_MAX < K_MIN ||
        T_MIN <= 0 || T_MAX < T_MIN || Q <= 0 || T_MAX_BUSINESS <= 0) {
        fprintf(stderr, "ERROR: Todos los parametros deben ser positivos y coherentes.\n");
        return 1;
    }

    aux_main();
    return 0;
}
