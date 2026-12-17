#ifndef COUNTER_H
#define COUNTER_H

#include <pthread.h>
#include <semaphore.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "queue.h"
#include "structs.h"
#include "balancer.h"


void  aux_main();
void* counter_thread(void* arg);     // hilo principal del counter
void* counter_logic(void* args);
int assign_passenger_type();
int assign_counter_type(Counter_Distribution* dist);

extern int counter_type[];
extern Queue general, economy, business, international;

#endif
