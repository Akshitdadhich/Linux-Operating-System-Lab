/* 
---------------------------------------------------------
Assignment 4 (Part 1): Multilevel Queue Scheduling (FCFS)
Author      : Akshit Dadhich (3E1)
Objective   : To write a C program to simulate a multilevel
              queue scheduling algorithm where system
              processes have higher priority than user
              processes, using FCFS within each queue, and
              compute waiting and turnaround times.
---------------------------------------------------------
*/

#include <stdio.h>

int main() {
    int ns, nu;
    printf("Enter number of SYSTEM processes: ");
    scanf("%d", &ns);
    printf("Enter number of USER processes: ");
    scanf("%d", &nu);

    int bs[ns], bu[nu];        // burst times
    int wts[ns], wtu[nu];      // waiting times
    int tats[ns], tatu[nu];    // turnaround times

    printf("\n-- Enter burst times for SYSTEM queue --\n");
    for (int i = 0; i < ns; i++) {
        printf("S%d BT: ", i + 1);
        scanf("%d", &bs[i]);
    }

    printf("\n-- Enter burst times for USER queue --\n");
    for (int i = 0; i < nu; i++) {
        printf("U%d BT: ", i + 1);
        scanf("%d", &bu[i]);
    }

    // FCFS inside SYSTEM queue (higher priority)
    if (ns > 0) wts[0] = 0;
    for (int i = 1; i < ns; i++) wts[i] = wts[i - 1] + bs[i - 1];
    for (int i = 0; i < ns; i++) tats[i] = wts[i] + bs[i];

    // Total time spent on SYSTEM queue (needed before USER starts)
    int time_after_system = 0;
    for (int i = 0; i < ns; i++) time_after_system += bs[i];

    // FCFS inside USER queue (runs after all SYSTEM)
    if (nu > 0) wtu[0] = time_after_system;                 // waits until system queue finishes
    for (int i = 1; i < nu; i++) wtu[i] = wtu[i - 1] + bu[i - 1];
    for (int i = 0; i < nu; i++) tatu[i] = wtu[i] + bu[i];

    // Output
    printf("\n=== MULTILEVEL QUEUE SCHEDULE (SYSTEM first, then USER) ===\n");

    if (ns > 0) {
        printf("\nSYSTEM Queue (FCFS)\n");
        printf("Proc\tBT\tWT\tTAT\n");
        for (int i = 0; i < ns; i++) {
            printf("S%d\t%d\t%d\t%d\n", i + 1, bs[i], wts[i], tats[i]);
        }
    }

    if (nu > 0) {
        printf("\nUSER Queue (FCFS)\n");
        printf("Proc\tBT\tWT\tTAT\n");
        for (int i = 0; i < nu; i++) {
            printf("U%d\t%d\t%d\t%d\n", i + 1, bu[i], wtu[i], tatu[i]);
        }
    }

    return 0;
}