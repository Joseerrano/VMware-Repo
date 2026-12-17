#include <stdio.h>
#include <pthread.h>
#include "supervisor.h"
#include "global.h"

static const char* type_str(CounterType t) {
    if (t == ECONOMY)       return "ECONOMY      ";
    if (t == BUSINESS)      return "BUSINESS     ";
    if (t == INTERNATIONAL) return "INTERNATIONAL";
    return "?";
}

// El supervisor espera señales enviadas por cond_supervisor.
// Cada vez que un counter entra o sale de break lo notifica con broadcast.
// El supervisor imprime el estado actualizado del counter (ABIERTO / EN BREAK).
void* supervisor_thread(void* arg) {
    Counter* counters = (Counter*) arg;

    pthread_mutex_lock(&mutex_supervisor);
    while (true) {
        pthread_cond_wait(&cond_supervisor, &mutex_supervisor);

        pthread_mutex_lock(&stats_mutex);
        printf("\n\n[SUPERVISOR] ============== Estado de counters ==============");
        for (int i = 0; i < M; i++) {
            printf("\n  Counter %d [%s] -> %s | K asignado: %d/%d | total : %d",
                counters[i].id,
                type_str(counters[i].type),
                counters[i].active ? "ABIERTO " : "EN BREAK",
                counters[i].pasajeros_atendidos,
                counters[i].k,
                counters[i].total_atendidos);
        }
        printf("\n  # de Counters en break: %d / %d", counter_en_break, M);
        printf("\n  Pasajeros atendidos: %d / %d\n", passengers_attended, N);
        pthread_mutex_unlock(&stats_mutex);
        fflush(stdout);

        if (all_done || (counter_en_break == 0 && passengers_attended >= N))
            break;
    }
    pthread_mutex_unlock(&mutex_supervisor);

    printf("\n[SUPERVISOR] Todos los counters terminaron.\n");
    return NULL;
}
