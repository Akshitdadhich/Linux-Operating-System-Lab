/* 
---------------------------------------------------------
Assignment 9: Dining Philosophers Problem
Author      : Akshit Dadhich (3E1)
Objective   : To write a C program to simulate the concept 
              of the Dining Philosophers problem, ensuring 
              proper synchronization and avoiding deadlock.
---------------------------------------------------------
*/

#include <stdio.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#define N 5   // number of philosophers

pthread_mutex_t chopstick[N];

void *philosopher(void *num) {
    int id = *(int *)num;

    for (int i = 0; i < 3; i++) {  // repeat few times
        printf("Philosopher %d is thinking\n", id);
        usleep(200000);

        // Pick chopsticks (to avoid deadlock, pick lowest first)
        int first = id < (id + 1) % N ? id : (id + 1) % N;
        int second = id < (id + 1) % N ? (id + 1) % N : id;

        pthread_mutex_lock(&chopstick[first]);
        pthread_mutex_lock(&chopstick[second]);

        printf("Philosopher %d is eating\n", id);
        usleep(200000);

        pthread_mutex_unlock(&chopstick[second]);
        pthread_mutex_unlock(&chopstick[first]);

        printf("Philosopher %d finished eating\n", id);
    }

    return NULL;
}

int main() {
    pthread_t phil[N];
    int id[N];

    for (int i = 0; i < N; i++) {
        pthread_mutex_init(&chopstick[i], NULL);
        id[i] = i;
    }

    // create philosopher threads
    for (int i = 0; i < N; i++) {
        pthread_create(&phil[i], NULL, philosopher, &id[i]);
    }

    // wait for all threads
    for (int i = 0; i < N; i++) {
        pthread_join(phil[i], NULL);
    }

    for (int i = 0; i < N; i++) {
        pthread_mutex_destroy(&chopstick[i]);
    }

    return 0;
}