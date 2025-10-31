/* 
---------------------------------------------------------
Assignment 2 (Part 2): SJF Preemptive Scheduling (SRTF)
Author      : Akshit Dadhich (3E1)
Objective   : To write a C program to simulate the SJF 
              preemptive scheduling algorithm (SRTF) 
              for finding waiting time and turnaround time.
---------------------------------------------------------
*/

#include <stdio.h>
#include <limits.h>

int main() {
    int n;
    printf("Enter number of processes: ");
    scanf("%d", &n);

    int bt[n], rt[n], wt[n], tat[n];
    int complete = 0, t = 0, minm = INT_MAX;
    int shortest = 0, finish_time;
    int check = 0;

    // Input burst times
    for (int i = 0; i < n; i++) {
        printf("Enter burst time for P%d: ", i + 1);
        scanf("%d", &bt[i]);
        rt[i] = bt[i];
    }

    // SRTF Scheduling
    while (complete != n) {
        minm = INT_MAX;
        for (int j = 0; j < n; j++) {
            if (rt[j] > 0 && rt[j] < minm) {
                minm = rt[j];
                shortest = j;
                check = 1;
            }
        }

        if (check == 0) {
            t++;
            continue;
        }

        rt[shortest]--;

        if (rt[shortest] == 0) {
            complete++;
            finish_time = t + 1;
            tat[shortest] = finish_time;
            wt[shortest] = tat[shortest] - bt[shortest];
        }
        t++;
    }

    // Display results
    printf("\nProcess\tBT\tWT\tTAT\n");
    for (int i = 0; i < n; i++) {
        printf("P%d\t%d\t%d\t%d\n", i + 1, bt[i], wt[i], tat[i]);
    }

    return 0;
}