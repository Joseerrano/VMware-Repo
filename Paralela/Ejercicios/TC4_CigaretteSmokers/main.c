#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <time.h>
#include <unistd.h>
#include <semaphore.h>
 
sem_t sem_tobacco, sem_paper, sem_matches, sem_agent;
 
int disp_tobacco = 0;
int disp_paper = 0;
int disp_matches = 0;
int count = 5;         // Van a fumar 5 veces
int done = 0;
 
#define MATCHES 1
#define PAPER 2
#define TOBACCO 3
 
int random_num() {
    return (rand() % 3) + 1;
}

const char* convert(int n) {
    if (n == TOBACCO) return "Tabaco";
    if (n == PAPER)   return "Papel";
    if (n == MATCHES)  return "Fosforos";
    return "N/A";
}
 
void* agent(void* arg){
    while (1 && count > 0) {
        sem_wait(&sem_agent);       // espera a que algun fumador termine de fumar
        int first = random_num();
        int second;
        do {
            second = random_num();
        } while (first == second);
        
        printf("El agente decidio tirar: %s y %s\n", convert(first), convert(second));
        
        
        if (first != TOBACCO && second != TOBACCO)
            sem_post(&sem_tobacco);  // si falta tacaco, le indica al semaforo del fumador con tabaco para que pueda fumar
        else if (first != PAPER && second != PAPER)
            sem_post(&sem_paper); // si falta papel, le indica al semaforo del fumador con papel para que pueda fumar
        else
            sem_post(&sem_matches); // // si falta fosforos, le indica al semaforo del fumador con fosforos para que pueda fumar
        count--;
    }
    done = 1;
    // Los fumadores bloqueados (si es que hay) se despiertan para finalmente terminar
    sem_post(&sem_tobacco);
    sem_post(&sem_paper);
    sem_post(&sem_matches);
    return NULL;
}
 
void* fumador_tobacco(void* arg) {
    while (1) {
        sem_wait(&sem_tobacco);  // espera que haya papel y fosforos disponibles
        if(done) break; 
        printf("Fumador con tabaco en mano esta fumando.\n");
        usleep(100000);                //0.1segundos para fumar
        sem_post(&sem_agent);   // avisa al agente que puede poner más ingredientes
    }
    return NULL;
}
 
void* fumador_paper(void* arg) {
    while (1) {
        sem_wait(&sem_paper); // espera que haya tabaco y fosforos disponibles
        if(done) break; 
        printf("Fumador con papel en mano esta fumando.\n");
        usleep(100000);                //0.1segundos para fumar
        sem_post(&sem_agent);
    }
    return NULL;
}
 
void* fumador_matches(void* arg) {
    while (1) {
        sem_wait(&sem_matches); // espera que haya papel y tabaco disponibles
        if(done) break; 
        printf("Fumador con fosforos en mano esta fumando.\n");
        usleep(100000);                //0.1segundos para fumar
        sem_post(&sem_agent);
    }
    return NULL;
}

int main () {
    
    srand(time(NULL)); //Semilla para generar numeros aleatorios
    //inicializar los semaforos
    sem_init(&sem_agent, 0, 1); 
    sem_init(&sem_matches, 0, 0); 
    sem_init(&sem_paper, 0, 0); 
    sem_init(&sem_tobacco, 0, 0); 

    pthread_t agent_t, matches_t, paper_t, tobacco_t;
    
    // Llamado para que el agente tire los ingredientes y los fumadores empiecen a fumar conforme vayan apareciendo los ingredientes
    pthread_create(&agent_t, NULL, agent, NULL);
    pthread_create(&matches_t, NULL, fumador_matches, NULL);
    pthread_create(&paper_t, NULL, fumador_paper, NULL);
    pthread_create(&tobacco_t, NULL, fumador_tobacco, NULL);
    
    
    // Finalizacion de hilos
    pthread_join(agent_t, NULL);
    pthread_join(matches_t, NULL);
    pthread_join(paper_t, NULL);
    pthread_join(tobacco_t, NULL);
    
    
    
    // Destrucción de los semáforos
    sem_destroy(&sem_agent); 
    sem_destroy(&sem_matches); 
    sem_destroy(&sem_paper); 
    sem_destroy(&sem_tobacco); 


    return 0;
}
