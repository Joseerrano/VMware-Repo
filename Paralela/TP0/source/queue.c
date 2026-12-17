#include "queue.h"

void queue_init(Queue *q) {
    q->front = q->last = NULL;
    q->size = 0;
    q->q = 0;
    q->passengers_count = 0;
    pthread_mutex_init(&q->mutex, NULL);
    pthread_cond_init(&q->not_empty, NULL);
    pthread_cond_init(&q->not_full, NULL);
}

bool queue_is_empty(Queue *q) {
    pthread_mutex_lock(&q->mutex);
    bool empty = (q->size == 0);
    pthread_mutex_unlock(&q->mutex);
    return empty;
}

size_t queue_size(Queue *q) {
    pthread_mutex_lock(&q->mutex);
    size_t size = q->size;
    pthread_mutex_unlock(&q->mutex);
    return size;
}

void enqueue(Queue *q, Passenger p) {
    pthread_mutex_lock(&q->mutex);

    Node *n = (Node*) malloc(sizeof(Node));
    if (!n) exit(EXIT_FAILURE);

    n->data = p;
    n->next = NULL;

    if (q->last)
        q->last->next = n;
    else
        q->front = n;

    q->last = n;
    q->size++;

    pthread_cond_signal(&q->not_empty);
    pthread_mutex_unlock(&q->mutex);
}



void enqueue_priority(Queue* q, Passenger data) {
    pthread_mutex_lock(&q->mutex);

    Node* n = malloc(sizeof(Node));
    n->data = data;
    n->next = NULL;

    Node* current = q->front;
    Node* prev    = NULL;

    if (data.class == BUSINESS && data.is_timeout) {
        // avanza mientras haya Business timeouts
        while (current != NULL &&
               current->data.class == BUSINESS &&
               current->data.is_timeout) {
            prev    = current;
            current = current->next;
        }
      }

    // inserta entre prev y current
    n->next = current;
    if (prev) prev->next = n;
    else      q->front   = n;
    if (!n->next) q->last = n;

    q->size++;
    pthread_cond_signal(&q->not_empty);
    pthread_mutex_unlock(&q->mutex);
}

Passenger dequeue(Queue *q) {
    pthread_mutex_lock(&q->mutex);

    while (q->size == 0)
        pthread_cond_wait(&q->not_empty, &q->mutex);

    Node *n = q->front;
    Passenger data = n->data;

    q->front = n->next;
    if (!q->front) q->last = NULL;

    q->size--;

    pthread_cond_signal(&q->not_full);
    pthread_mutex_unlock(&q->mutex);
    free(n);

    return data;
}

bool dequeue_class(Queue* q, CounterType class, Passenger* out) {
    pthread_mutex_lock(&q->mutex);

    Node* current = q->front;
    Node* prev    = NULL;

    // busca el primer Economy
    while (current != NULL) {
        if (current->data.class == class) {
            if (prev) prev->next = current->next;
            else q->front = current->next;

            if (!current->next) q->last = prev;
            q->size--;

            *out = current->data;
            free(current);

            pthread_mutex_unlock(&q->mutex);
            return true;
        }
        prev = current;
        current = current->next;
    }
    pthread_mutex_unlock(&q->mutex);
    return false;
}



void queue_destroy(Queue *q) {
    pthread_mutex_lock(&q->mutex);
    
    Node* current = q->front;
    while (current) {
        Node* temp = current;
        current = current->next;
        free(temp);
    }
    q->front = q->last = NULL;
    q->size = 0;

    pthread_mutex_unlock(&q->mutex);
    pthread_mutex_destroy(&q->mutex);
    pthread_cond_destroy(&q->not_empty);
    pthread_cond_destroy(&q->not_full);
}

void show_queue(Queue *q) {
    pthread_mutex_lock(&q->mutex);
    Node *current = q->front;
    while (current != NULL) {
        Passenger p = current->data;
        printf("[ID: %d, Clase: %d, en la cola].\n", p.id, p.class);
        current = current->next;
    }
    pthread_mutex_unlock(&q->mutex);
}

bool enqueue_if_not_full(Queue *q, Passenger p, size_t limit) {
    pthread_mutex_lock(&q->mutex);

    if (q->size >= limit) {
        pthread_mutex_unlock(&q->mutex);
        return false;
    }

    Node *n = malloc(sizeof(Node));
    if (!n) exit(EXIT_FAILURE);
    
    n->data = p;
    n->next = NULL;
    if (q->last)
        q->last->next = n;
    else
        q->front = n;
    q->last = n;
    q->size++;

    pthread_cond_signal(&q->not_empty);
    pthread_mutex_unlock(&q->mutex);
    return true;
}
