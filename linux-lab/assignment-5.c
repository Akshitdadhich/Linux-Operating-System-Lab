/* 
---------------------------------------------------------
Assignment 5: MVT & MFT Memory Management
Author      : Akshit Dadhich (3E1)
Objective   : To write a C program to simulate the MVT and
              MFT memory management techniques.
---------------------------------------------------------
*/

#include <stdio.h>

#define MAXP 50

void simulate_MFT() {
    int M, P, n, i, allocated = 0;
    int s[MAXP];
    long long internal = 0;

    printf("\n--- MFT (Fixed Partitions) ---\n");
    printf("Enter total memory size: ");
    scanf("%d", &M);
    printf("Enter partition size: ");
    scanf("%d", &P);
    if (P <= 0 || M <= 0 || P > M) { printf("Invalid sizes.\n"); return; }

    int parts = M / P;
    printf("Total partitions available: %d\n", parts);

    printf("Enter number of processes (<= %d): ", MAXP);
    scanf("%d", &n);
    if (n < 1 || n > MAXP) { printf("Invalid n.\n"); return; }

    for (i = 0; i < n; i++) {
        printf("Enter size of process P%d: ", i + 1);
        scanf("%d", &s[i]);
    }

    printf("\nAllocation (partition size = %d):\n", P);
    for (i = 0; i < n; i++) {
        if (allocated < parts && s[i] <= P) {
            printf("P%-2d -> Partition %-2d  (Internal Frag = %d)\n",
                   i + 1, allocated + 1, P - s[i]);
            internal += (P - s[i]);
            allocated++;
        } else if (s[i] > P) {
            printf("P%-2d -> NOT ALLOCATED (Process too large)\n", i + 1);
        } else {
            printf("P%-2d -> NOT ALLOCATED (No free partition)\n", i + 1);
        }
    }

    int free_parts = parts - allocated;
    int free_mem = free_parts * P;
    int leftover = M - parts * P; // if M not perfectly divisible

    printf("\n=== MFT Summary ===\n");
    printf("Allocated partitions : %d\n", allocated);
    printf("Free partitions      : %d\n", free_parts);
    printf("Total Internal Frag  : %lld\n", internal);
    printf("Memory in free parts : %d\n", free_mem);
    printf("Unusable tail memory : %d\n", leftover);
    printf("(External fragmentation in pure MFT is considered 0.)\n");
}

void simulate_MVT() {
    int M, n, i, s[MAXP];
    int used = 0;

    printf("\n--- MVT (Variable Partitions) ---\n");
    printf("Enter total memory size: ");
    scanf("%d", &M);
    if (M <= 0) { printf("Invalid memory size.\n"); return; }

    printf("Enter number of processes (<= %d): ", MAXP);
    scanf("%d", &n);
    if (n < 1 || n > MAXP) { printf("Invalid n.\n"); return; }

    for (i = 0; i < n; i++) {
        printf("Enter size of process P%d: ", i + 1);
        scanf("%d", &s[i]);
    }

    printf("\nAllocation (First-Fit, single region):\n");
    for (i = 0; i < n; i++) {
        if (used + s[i] <= M) {
            printf("P%-2d -> ALLOCATED at [%d .. %d)\n", i + 1, used, used + s[i]);
            used += s[i];
        } else {
            printf("P%-2d -> NOT ALLOCATED (Insufficient contiguous free memory)\n", i + 1);
        }
    }

    int free_mem = M - used;
    printf("\n=== MVT Summary ===\n");
    printf("Total used memory     : %d\n", used);
    printf("Free memory remaining : %d\n", free_mem);
    printf("Internal fragmentation: 0 (variable partitions)\n");
    printf("External fragmentation: %d (free but may be unusable for next request)\n", free_mem);
}

int main() {
    int ch;
    do {
        printf("\n==== Memory Management Simulator ====\n");
        printf("1. MFT (Fixed Partitions)\n");
        printf("2. MVT (Variable Partitions)\n");
        printf("0. Exit\n");
        printf("Enter choice: ");
        if (scanf("%d", &ch) != 1) return 0;

        if (ch == 1) simulate_MFT();
        else if (ch == 2) simulate_MVT();
        else if (ch != 0) printf("Invalid choice.\n");

    } while (ch != 0);

    return 0;
}