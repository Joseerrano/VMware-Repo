#include <time.h>
#include <stdlib.h>
#include <stdio.h>
#include "balancer.h"
#include "global.h"
#include "queue.h"
#include "utils.h"


int N, M, Q, moves;
atomic_bool done_redirecting = false;
long T_MAX_BUSINESS = 300;


// Balancer's creation (Contains in its args the program's queues)
void* balancer_logic(void* args) {
    QueuesPool* data = (QueuesPool*) args;

    // redistribuye la cola general
    redirect_passengers(
        data->general,
        data->economy,
        data->business,
        data->international,
        data->Q
    );

    // Revisa constantemente Business timeout
    while (passengers_attended < N) {
        struct timespec timeout;
        clock_gettime(CLOCK_REALTIME, &timeout);
        timeout.tv_nsec += T_MAX_BUSINESS  * 1000000;
        if (timeout.tv_nsec >= 1000000000) {
            timeout.tv_sec++;
            timeout.tv_nsec -= 1000000000;
        }

        pthread_mutex_lock(&data->business->mutex);
            pthread_cond_timedwait(&data->business->not_empty,
                                   &data->business->mutex, &timeout);
        pthread_mutex_unlock(&data->business->mutex);

        // solo revisa Business timeout
        check_timeouts(data->business, data->international);
        refill_from_international(data->international, 
            data->economy, data->business, &data->moves_done_by_balancer);
    }

    done_redirecting = true;
    pthread_mutex_lock(&data->economy->mutex);
        pthread_cond_broadcast(&data->economy->not_empty);
    pthread_mutex_unlock(&data->economy->mutex);

    pthread_mutex_lock(&data->business->mutex);
        pthread_cond_broadcast(&data->business->not_empty);
    pthread_mutex_unlock(&data->business->mutex);
    
    pthread_mutex_lock(&data->international->mutex);
        pthread_cond_broadcast(&data->international->not_empty);
    pthread_mutex_unlock(&data->international->mutex);

    return NULL;
}

// Checkea todo el queue general
void redirect_passengers(Queue *gen, Queue *econ, Queue *buss, Queue *internat, int Q) {
    while (true) {
        pthread_mutex_lock(&gen->mutex);
        if (gen->size == 0) {
            pthread_mutex_unlock(&gen->mutex);
            break;
        }
        
        Node* n = gen->front; 
        Passenger p = n->data;

        gen->front = n->next;
        if (!gen->front) gen->last = NULL;
        gen->size--;

        pthread_mutex_unlock(&gen->mutex);
        free(n);
        
        switch (p.class) {
          case INTERNATIONAL:
              enqueue(internat, p);                 // International will always have space
              break;
          case ECONOMY:  // 1
              if (!enqueue_if_not_full(econ, p, Q)) // Economy has space -> Enqueue
                  enqueue(internat, p);             // No space in queue -> Enqueue Internat
              break;
          case BUSINESS: // 2
              if (!enqueue_if_not_full(buss, p, Q)) // Business has space -> Enqueue
                  enqueue(internat, p);             // No space in queue  -> Enqueue Internat
              break;
          default:
              printf("[BALANCER] Pasajero con clase inválida: %d\n", p.class);
              exit(EXIT_FAILURE);
        }
    }
}

void refill_from_international(Queue* international,  \
    Queue* econ, Queue* buss, int* movements_done) {
    // Mientras alguna queue este vacia -> Counters no tienen trabajo ahi 
    while(true) {    
        // Economy vacío ?
        pthread_mutex_lock(&econ->mutex);
            bool econ_empty = (econ->size == 0);
        pthread_mutex_unlock(&econ->mutex);
        // Business vacío ?
        pthread_mutex_lock(&buss->mutex);
            bool buss_empty = (buss->size == 0);
        pthread_mutex_unlock(&buss->mutex);

        if (!econ_empty && !buss_empty) 
            break;

        // Economy y Business no estan vacios -> Fin
        Passenger p;
        bool moved = false;
        
        if (econ_empty && dequeue_class(international, ECONOMY, &p)) {
            enqueue(econ, p);
            (*movements_done)++;
            moved = true;
            printf("\n[BALANCER] Pasajero: #%d Clase: E -> Trasladado a ECONOMY QUEUE, hay espacio.\n", p.id);
        }
        if (buss_empty && dequeue_class(international, BUSINESS, &p)) {
            printf("\n[BALANCER] Pasajero: #%d Clase: B -> Trasladado a BUSINESS QUEUE, hay espacio.\n", p.id);
            enqueue(buss, p);
            (*movements_done)++;
            moved = true;
        }
        if (!moved) 
            break;
    }
}


void check_timeouts(Queue* src, Queue* international) {
    long now = get_time_ms();

    pthread_mutex_lock(&src->mutex);
    Node* current = src->front;
    Node* prev    = NULL;

    while (current != NULL) {
        long wait_ms = now - current->data.arrival_time;
        // solo Business tiene timeout
        if (current->data.class == BUSINESS 
           && !current->data.is_timeout && wait_ms > T_MAX_BUSINESS) {

            printf("\n[BALANCER] Pasajero %d TIMEOUT (%ld ms), max (%ld ms), se pasa a international",
                    current->data.id, wait_ms, T_MAX_BUSINESS);
            if (prev) prev->next = current->next;
            else      src->front = current->next;
            if (!current->next) src->last = prev;
            src->size--;

            Passenger copy  = current->data;
            copy.is_timeout = true;
            copy.enqueue_time = get_time_ms();
            Node* to_free   = current;
            current = prev ? prev->next : src->front;
            free(to_free);

            pthread_mutex_unlock(&src->mutex);
            enqueue_priority(international, copy);
            pthread_mutex_lock(&src->mutex);
        } else {
            prev    = current;
            current = current->next;
        }
    }
    pthread_mutex_unlock(&src->mutex);
}
