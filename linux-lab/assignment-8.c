/* 
---------------------------------------------------------
Assignment 8: Producer–Consumer using Semaphores
Author      : Akshit Dadhich (3E1)
Objective   : To write a C program to simulate the 
              producer–consumer problem using semaphores, 
              ensuring mutual exclusion and synchronization.
---------------------------------------------------------
*/

#include <stdio.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#define BUF 5            // buffer size
#define ITEMS 10         // how many items to produce/consume

int buffer[BUF], in = 0, out = 0;

pthread_mutex_t mutex;   // for critical section (buffer access)
sem_t emptySlots;        // counts empty slots in buffer
sem_t fullSlots;         // counts filled slots in buffer

void *producer(void *arg) {
    for (int item = 1; item <= ITEMS; item++) {
        sem_wait(&emptySlots);            // wait for an empty slot
        pthread_mutex_lock(&mutex);       // enter critical section

        buffer[in] = item;
        printf("Produced: %d -> buffer[%d]\n", item, in);
        in = (in + 1) % BUF;

        pthread_mutex_unlock(&mutex);     // exit critical section
        sem_post(&fullSlots);             // signal a filled slot

        usleep(100000);                   // small delay (optional)
    }
    return NULL;
}

void *consumer(void *arg) {
    for (int c = 1; c <= ITEMS; c++) {
        sem_wait(&fullSlots);             // wait for an available item
        pthread_mutex_lock(&mutex);       // enter critical section

        int item = buffer[out];
        printf("Consumed: %d <- buffer[%d]\n", item, out);
        out = (out + 1) % BUF;

        pthread_mutex_unlock(&mutex);     // exit critical section
        sem_post(&emptySlots);            // signal an empty slot

        usleep(150000);                   // small delay (optional)
    }
    return NULL;
}

int main() {
    pthread_t prod, cons;

    pthread_mutex_init(&mutex, NULL);
    sem_init(&emptySlots, 0, BUF);  // buffer starts empty
    sem_init(&fullSlots, 0, 0);     // no filled slots initially

    pthread_create(&prod, NULL, producer, NULL);
    pthread_create(&cons, NULL, consumer, NULL);

    pthread_join(prod, NULL);
    pthread_join(cons, NULL);

    sem_destroy(&emptySlots);
    sem_destroy(&fullSlots);
    pthread_mutex_destroy(&mutex);

    return 0;
}