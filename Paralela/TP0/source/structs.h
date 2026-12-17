#ifndef STRUCTS_H
#define STRUCTS_H

#include <pthread.h>
#include <semaphore.h>
#include <stdbool.h>

#define max_passengers 100000

typedef enum {
    ECONOMY       = 1,
    BUSINESS      = 2,
    INTERNATIONAL = 3,
} CounterType;

typedef struct {
    int id;
    CounterType class;
    bool is_timeout;
    long arrival_time;
    long enqueue_time; //tiempo a la que entro a la cola del counter
    long service_start; //tiempo en que el counter empezo a atender
    long service_end; //tiempo en el que el counter termino de atender
} Passenger;

typedef struct {
    int id;
    CounterType type;
    int queue[max_passengers];
    int queue_first;
    int queue_size;
    pthread_mutex_t mutex;    // proteger la cola
    int k;                    // límite de pasajeros que pasa antes del break
    int q;                    // configurable threshold (exceso en economy/business)
    int pasajeros_atendidos;
    int total_atendidos;
    bool active;
    long total_wait_ms;
    long total_service_ms;
    
} Counter;

typedef struct {
    int   total;
    int   eco_amount;
    float eco_percentage;
    int   bus_amount;
    float bus_percentage;
    int   int_amount;
    float int_percentage;
    bool  assign_basic_international;  // Primer counter siempre sera international
} Counter_Distribution;

typedef struct Queue Queue;
typedef struct {
    Queue* general;
    Queue* economy;
    Queue* business;
    Queue* international;
    int Q;
    int moves_done_by_balancer;
} QueuesPool;

#endif
