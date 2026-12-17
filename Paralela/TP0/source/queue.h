#ifndef QUEUE_H
#define QUEUE_H

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <pthread.h>
#include "structs.h"

typedef struct Node {
    Passenger data;
    struct Node *next;
} Node;

typedef struct Queue {
    Node *front;
    Node *last;
    size_t size;
    size_t q;                   // configurable threshold (exceso en economy/business)
    size_t passengers_count;
    pthread_mutex_t mutex;
    pthread_cond_t  not_empty;
    pthread_cond_t  not_full;
} Queue;

void      queue_init(Queue *q);
bool      queue_is_empty(Queue *q);
size_t    queue_size(Queue *q);
void      enqueue(Queue *q, Passenger p);
Passenger dequeue(Queue *q);
bool      dequeue_class(Queue* q, CounterType c, Passenger* out);
void      queue_destroy(Queue *q);
void      show_queue(Queue *q);
bool      enqueue_if_not_full(Queue *q, Passenger p, size_t limit);


#endif  // QUEUE_H
