#ifndef GLOBAL_H
#define GLOBAL_H

#include <pthread.h>
#include <semaphore.h>
#include <stdatomic.h>


//tiempo max que un pasajero Business puede esperar en la cola
extern long T_MAX_BUSINESS;  

extern int N; //total de pasajeros
extern int M; //total de Counters
extern int Q; // threshold de cola para balancear 
extern int K_MIN; 
extern int K_MAX;
extern int T_MIN; //duracion minima de break (ms)
extern int T_MAX; //duracion maxima de break (ms)
extern atomic_int passengers_attended;
extern int counter_en_break;
extern long start_time_ms;

extern atomic_bool all_done;
extern pthread_mutex_t stats_mutex;
extern pthread_mutex_t mutex_supervisor;
extern pthread_cond_t  cond_supervisor;

#endif

