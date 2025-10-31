/* 
---------------------------------------------------------
Assignment 7: Banker's Algorithm (Deadlock Avoidance)
Author      : Akshit Dadhich (3E1)
Objective   : To write a C program to simulate the Banker's
              algorithm for the purpose of deadlock avoidance,
              checking system safety and showing a safe sequence.
---------------------------------------------------------
*/

#include <stdio.h>

#define MAXP 10
#define MAXR 10

int main() {
    int n, m; // n = processes, m = resource types
    int alloc[MAXP][MAXR], max[MAXP][MAXR], need[MAXP][MAXR];
    int avail[MAXR], work[MAXR];
    int finish[MAXP] = {0}, seq[MAXP], count = 0;

    printf("Enter number of processes (<=%d): ", MAXP);
    scanf("%d", &n);
    printf("Enter number of resource types (<=%d): ", MAXR);
    scanf("%d", &m);
    if (n < 1 || n > MAXP || m < 1 || m > MAXR) { printf("Invalid sizes.\n"); return 0; }

    printf("\nEnter Allocation matrix (n x m):\n");
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            scanf("%d", &alloc[i][j]);

    printf("\nEnter Max matrix (n x m):\n");
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            scanf("%d", &max[i][j]);

    printf("\nEnter Available vector (m):\n");
    for (int j = 0; j < m; j++) {
        scanf("%d", &avail[j]);
        work[j] = avail[j];
    }

    // Need = Max - Allocation
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            need[i][j] = max[i][j] - alloc[i][j];

    // Print Need matrix
    printf("\nNeed matrix:\n");
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) printf("%d ", need[i][j]);
        printf("\n");
    }

    // Safety Algorithm
    while (count < n) {
        int found = 0;
        for (int i = 0; i < n; i++) {
            if (!finish[i]) {
                int canRun = 1;
                for (int j = 0; j < m; j++) {
                    if (need[i][j] > work[j]) { canRun = 0; break; }
                }
                if (canRun) {
                    // pretend to run i, then release its allocation
                    for (int j = 0; j < m; j++) work[j] += alloc[i][j];
                    finish[i] = 1;
                    seq[count++] = i;
                    found = 1;
                }
            }
        }
        if (!found) break; // no suitable process found -> unsafe
    }

    // Result
    int safe = 1;
    for (int i = 0; i < n; i++) if (!finish[i]) { safe = 0; break; }

    if (safe) {
        printf("\nSystem is in a SAFE state.\nSafe sequence: ");
        for (int i = 0; i < n; i++) {
            printf("P%d", seq[i]);
            if (i != n - 1) printf(" -> ");
        }
        printf("\n");
    } else {
        printf("\nSystem is NOT in a safe state (Unsafe).\n");
    }

    return 0;
}