#include <unistd.h>
#include "counter.h"
#include "balancer.h"
#include "global.h"
#include "utils.h"
#include "supervisor.h"

int passengers_type[] = {0, 0, 0};
//int counter_type[] = {1, 2, 3};
Queue general, economy, business, international;
atomic_int passengers_attended  = 0;
int counter_en_break     = 0;
int K_MIN = 0, K_MAX = 0, T_MIN = 0, T_MAX = 0;
long start_time_ms = 0;
pthread_mutex_t stats_mutex      = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_t mutex_supervisor = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t  cond_supervisor  = PTHREAD_COND_INITIALIZER;
atomic_bool all_done = false;

void aux_main() {
    srand(time(NULL));                // Random seed
    
    // Initialize passengers' queues
    queue_init(&general);
    queue_init(&economy);
    queue_init(&business);
    queue_init(&international);

    // Creation and general queue-ing of passengers
    for (int i = 0; i < N; i++) {
        Passenger p;
        p.id = i;
        p.arrival_time = get_time_ms();
        p.class = assign_passenger_type();
        p.is_timeout = false;
        p.enqueue_time = get_time_ms(); // tiempo de llegada al sistema
        p.service_start = 0;
        p.service_end   = 0;
        enqueue(&general, p);
    }
    printf("\n\n======== CHECK UP DE DISTRIBUCION DE PASAJEROS (70, 20, 10) ========");
    printf("\nPASSANGERS IN TOTAL:      %d", N);
    printf("\nECONOMY PASSENGERS:       %d", passengers_type[0]);
    printf("\nBUSINESS PASSENGERS:      %d", passengers_type[1]);
    printf("\nINTERNATIONAL PASSENGERS: %d", passengers_type[2]);
    printf("\n==================== PASAJEROS CHECK UP: DONE! :) ==================\n");

    /// =============== Balancer's creation ===============
    pthread_t balancerT;
    // Args con los queues para el balancer
    QueuesPool args = {
        .general = &general,
        .economy = &economy,
        .business = &business,
        .international = &international,
        .Q = Q,
        .moves_done_by_balancer = 0
    };
    pthread_create(&balancerT, NULL, balancer_logic, (void*)&args);
    //printf("Q ingresado = %d", args.Q);
    printf("\n=== ETAPA 1: COUNTERS TIENEN A SUS PASSANGERS ASIGNADOS ===");
    printf("\nSE VIENE LA COLA GENERAL.\n"); fflush(stdout); 
    show_queue(&general);
    printf("\nSE VIENE LA COLA ECONOMY.\n"); fflush(stdout);
    show_queue(&economy);
    printf("\nSE VIENE LA COLA BUSINESS.\n"); fflush(stdout);
    show_queue(&business);
    printf("\nSE VIENE LA COLA INTERNATIONAL.\n"); fflush(stdout);
    show_queue(&international);

    /// =============== Counter's creation ===============
    Counter_Distribution counters_distrib = {
        .total = M,
        .eco_amount = 0,
        .eco_percentage = 0,
        .bus_amount = 0,
        .bus_percentage = 0,
        .int_amount = 0,
        .int_percentage = 0,
        .assign_basic_international = false
    };

    pthread_t counters[M];
    Counter*   counter_args = malloc(sizeof(Counter) * M);
    if (counter_args == NULL) {
        perror("ERROR: malloc() para guardar los counters fallo.");
        exit(1);
    }

    for (int i = 0; i < M; i++) {
        counter_args[i].id = i;
        counter_args[i].type = assign_counter_type(&counters_distrib);
        counter_args[i].active = true;
        counter_args[i].k = K_MIN + (rand() % (K_MAX - K_MIN + 1));
        counter_args[i].q = Q;
        counter_args[i].queue_size  = max_passengers;
        counter_args[i].pasajeros_atendidos = 0;
        counter_args[i].total_atendidos   = 0;
        counter_args[i].total_wait_ms     = 0;
        counter_args[i].total_service_ms  = 0;
        pthread_mutex_init(&counter_args[i].mutex, NULL);
        pthread_create(&counters[i], NULL, counter_logic, &counter_args[i]);
    }

    /// =============== Supervisor's creation ===============
    pthread_t supervisorT;
    pthread_create(&supervisorT, NULL, supervisor_thread, counter_args);

    printf("\n\n======== CHECK UP DE DISTRIBUCION DE COUNTERS ========");
    printf("\nCOUNTERS IN TOTAL: %d", counters_distrib.total);
    printf("\nECONOMY COUNTERS: %d", counters_distrib.eco_amount);
    printf("\nBUSINESS COUNTERS: %d", counters_distrib.bus_amount);
    printf("\nINTERNATIONAL COUNTERS: %d", counters_distrib.int_amount);
    printf("\n============= COUNTERS CHECK UP: DONE! :) ============\n");

    //toma el tiempo a la hora de que empiecen a trabajar
    start_time_ms = get_time_ms();

    // Finalizacion de hilos
    pthread_join(balancerT, NULL);
    for (long i = 0; i < M; ++i)
        pthread_join(counters[i], NULL);

    long program_end_ms = get_time_ms();
    // Señalar al supervisor que todo terminó y esperar
    all_done = true;
    pthread_mutex_lock(&mutex_supervisor);
        pthread_cond_broadcast(&cond_supervisor);
    pthread_mutex_unlock(&mutex_supervisor);
    pthread_join(supervisorT, NULL);

    long tiempo_exec = program_end_ms - start_time_ms;

    printf("\n========= ESTAADISTICAS FINALES ==============");
    printf("\nTiempo total de ejecucion: %ld ms", tiempo_exec);
    printf("\nTotal pasajeros atendidos: %d / %d", passengers_attended, N);

    printf("\n\n ===== Pasajeros por cada clase ====");
    printf("\n  Economy:          %d", passengers_type[0]);
    printf("\n  Business:         %d", passengers_type[1]);
    printf("\n  International:    %d", passengers_type[2]);

    long total_wait    = 0;
    long total_service = 0;
    int  total_served  = 0;

    printf("\n\n-- Breakdown por counter --");
    printf("\n%-10s %-15s %-10s %-15s %-15s", "Counter", "Tipo", "Atendidos", "Espera prom(ms)", "Servicio prom(ms)");
    printf("\n%-10s %-15s %-10s %-15s %-15s", "-------", "----", "---------", "---------------", "-----------------");
 
    for (int i = 0; i < M; i++) {
        const char* tipo = (counter_args[i].type == ECONOMY)       ? "Economy" :
                           (counter_args[i].type == BUSINESS)      ? "Business" :
                                                                      "International";
        int    atendidos    = counter_args[i].total_atendidos;
        double prom_wait    = atendidos > 0 ? (double)counter_args[i].total_wait_ms    / atendidos : 0.0;
        double prom_service = atendidos > 0 ? (double)counter_args[i].total_service_ms / atendidos : 0.0;
 
        printf("\n%-10d %-15s %-10d %-15.1f %-15.1f",
               counter_args[i].id, tipo, atendidos, prom_wait, prom_service);
 
        total_wait    += counter_args[i].total_wait_ms;
        total_service += counter_args[i].total_service_ms;
        total_served  += atendidos;
    }
 
    double avg_wait    = total_served > 0 ? (double)total_wait    / total_served : 0.0;
    double avg_service = total_served > 0 ? (double)total_service / total_served : 0.0;
 
    printf("\n\n-- Promedios globales --");
    printf("\n  Traslados realizados post-queueing general: %d", args.moves_done_by_balancer);
    printf("\n  Tiempo de espera promedio:   %.1f ms", avg_wait);
    printf("\n  Tiempo de servicio promedio: %.1f ms", avg_service);
    printf("\n========================================================\n");
 
    // Limpieza
    for (int i = 0; i < M; i++)
        pthread_mutex_destroy(&counter_args[i].mutex);

    free(counter_args);
    queue_destroy(&general);
    queue_destroy(&economy);
    queue_destroy(&business);
    queue_destroy(&international);
}

// ~70% Economy, ~20% Business, ~10% International
int assign_passenger_type() {
    int choice = rand() % 100;
    if (choice < 70) { 
        choice = ECONOMY;
        ++passengers_type[0];  // +1 a los pasajeros economy
    } else if (choice < 90) { 
        choice = BUSINESS;
        ++passengers_type[1];  // +1 a los pasajeros business
    } else { 
        choice = INTERNATIONAL;
        ++passengers_type[2]; // +1 a los pasajeros international
    }
    return choice;
}

// Distribution based on: 30% economy, 30% business, 40% International
int assign_counter_type(Counter_Distribution* dist) {
    int target_eco = (int)(dist->total * 0.3);
    //int target_bus = (int)(dist->total * 0.3);
    int target_int = (int)(dist->total * 0.4);    
    int choice = 0;
    // At least one international is needed
    if (!dist->assign_basic_international) {
        choice = INTERNATIONAL;
        ++dist->int_amount;
        dist->int_percentage = (dist->int_amount * 100.0) / dist->total;
        dist->assign_basic_international = true;
    } else {
        if (dist->int_amount < target_int) {
            choice = INTERNATIONAL;
            ++dist->int_amount;
            dist->int_percentage = (dist->int_amount * 100.0) / dist->total;
        } else if (dist->eco_amount < target_eco) {
            choice = ECONOMY;
            ++dist->eco_amount;
            dist->eco_percentage = (dist->eco_amount * 100.0) / dist->total;
        } else {  // dist->bus_amount < target_bus
            choice = BUSINESS;
            ++dist->bus_amount;
            dist->bus_percentage = (dist->bus_amount * 100.0) / dist->total;
        }
    }
    return choice;
}

void* counter_logic(void* args) {
    Counter* data          = (Counter*)args;
    Queue*   q             = NULL;
    char     counter_initial = '_';
    int economy_sin_atender  = 0; // local a cada hilo

    if (data->type == ECONOMY) {
        q = &economy;
        counter_initial = 'E';
    } else if (data->type == BUSINESS) {
        q = &business;
        counter_initial = 'B';
    } else if (data->type == INTERNATIONAL) {
        q = &international;
        counter_initial = 'I';
    }

    while (true) {
        Passenger p;
        if (data->type == INTERNATIONAL) {
            pthread_mutex_lock(&international.mutex);
            
            // espera si la cola está vacía
            while (international.size == 0 && !done_redirecting) {
                pthread_mutex_lock(&stats_mutex);
                    bool finished = (passengers_attended >= N);
                pthread_mutex_unlock(&stats_mutex);
                if (finished) break;
                pthread_cond_wait(&international.not_empty, &international.mutex);
            }

            pthread_mutex_lock(&stats_mutex);
                bool finished = (passengers_attended >= N);
            pthread_mutex_unlock(&stats_mutex);

            if (international.size == 0 && (done_redirecting || finished)) {
                pthread_mutex_unlock(&international.mutex);
                break;
            }

            pthread_mutex_unlock(&international.mutex);

            // anti-starvation
            if (economy_sin_atender >= 7) {
                if (dequeue_class(&international, ECONOMY, &p)) {
                    economy_sin_atender = 0;
                } else { 
                    p = dequeue(&international);
                    economy_sin_atender++;
                }
            } else {
                p = dequeue(&international);
                (p.class == ECONOMY)
                    ? economy_sin_atender = 0 
                    : economy_sin_atender++;
            }
        } 
        else { // economy y business
            pthread_mutex_lock(&q->mutex);

            while (q->size == 0 && !done_redirecting && passengers_attended < N)
                pthread_cond_wait(&q->not_empty, &q->mutex);
            if (q->size == 0 && (done_redirecting || passengers_attended >= N)) {
                pthread_mutex_unlock(&q->mutex);
                break;
            }
            Node* n  = q->front;
            p        = n->data;
            q->front = n->next;
            if (!q->front) q->last = NULL;
            q->size--;

            pthread_mutex_unlock(&q->mutex);
            free(n);
        }

        long now = get_time_ms();
        long wait_ms = now - p.enqueue_time;
        p.service_start = now;

        int service_ms = 10 + rand() % 91;
        nanosleep(&(struct timespec){
            .tv_sec  = service_ms / 1000,
            .tv_nsec = (service_ms % 1000) * 1000000L
        }, NULL);

        p.service_end = get_time_ms();
        long service_real_ms = p.service_end - p.service_start;

        printf("\n[ATENDIDO] Pasajero %3d | Clase: %s | Counter: %d (%c) | "
            "Espera: %4ld ms | Servicio: %3ld ms%s",
            p.id,
            p.class == ECONOMY ? "Economy      " :
            p.class == BUSINESS ? "Business     " : "International",
            data->id, counter_initial,
            wait_ms, service_real_ms,
            p.is_timeout ? " [PRIORITY BUMP]" : "");

        // Actualizar estadisticas de forma atomica
        pthread_mutex_lock(&stats_mutex);
            passengers_attended++;
            data->pasajeros_atendidos++;
            data->total_atendidos++;
            data->total_wait_ms    += wait_ms;
            data->total_service_ms += service_real_ms;
        pthread_mutex_unlock(&stats_mutex);

        // break si llego al limite de K
        if (data->pasajeros_atendidos >= data->k) {
            int break_ms = T_MIN + (rand() % (T_MAX - T_MIN + 1));

            pthread_mutex_lock(&mutex_supervisor);
                data->active = false;
                counter_en_break++;
                printf("\n[BREAK] Counter %d (%c) -> BREAK por %d ms (atendio %d pasajeros, K=%d)",
                    data->id, counter_initial, break_ms, data->pasajeros_atendidos, data->k);
                pthread_cond_broadcast(&cond_supervisor);
            pthread_mutex_unlock(&mutex_supervisor);

            nanosleep(&(struct timespec){
                .tv_sec  = break_ms / 1000,
                .tv_nsec = (break_ms % 1000) * 1000000L
            }, NULL);

            pthread_mutex_lock(&mutex_supervisor);
                data->active = true;
                counter_en_break--;
                data->pasajeros_atendidos = 0;
                data->k = K_MIN + (rand() % (K_MAX - K_MIN + 1));
                printf("\n[REOPEN] Counter %d (%c) -> ABIERTO, nuevo K = %d",
                    data->id, counter_initial, data->k);
                pthread_cond_broadcast(&cond_supervisor);
            pthread_mutex_unlock(&mutex_supervisor);
        }
    }
    return NULL;
}
