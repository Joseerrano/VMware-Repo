#ifndef BALANCER_H
#define BALANCER_H

#include <time.h>
#include <pthread.h>
#include <semaphore.h>
#include <stdio.h>
#include <stdatomic.h>
#include "queue.h"
#include "structs.h"

extern int N, M, Q, moves;
extern atomic_bool done_redirecting;

void* balancer_logic(void* args);
void  redirect_passengers(Queue* gen, Queue* econ, Queue* buss, Queue* internat, int Q);
void  check_timeouts(Queue* src, Queue* international);
void  refill_from_international(Queue* international, Queue* econ, Queue* buss, int* movements_done);
void  enqueue_priority(Queue* q, Passenger data);

#endif  // BALANCER_H
