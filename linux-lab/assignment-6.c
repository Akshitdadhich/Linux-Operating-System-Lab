/* 
---------------------------------------------------------
Assignment 6: Contiguous Memory Allocation (FF / BF / WF)
Author      : Akshit Dadhich (3E1)
Objective   : To write a C program to simulate the following
              contiguous memory allocation techniques:
              a) Worst-Fit  b) Best-Fit  c) First-Fit
---------------------------------------------------------
*/

#include <stdio.h>

#define MAXB 50
#define MAXP 50

void copy(int dst[], const int src[], int n){
    for(int i=0;i<n;i++) dst[i]=src[i];
}

void print_result(int proc[], int p, int alloc_block[], int bsize_copy[]){
    // Print table
    printf("\nProc\tSize\tBlock\tBlockRem\n");
    for(int i=0;i<p;i++){
        if(alloc_block[i] == -1){
            printf("P%-2d\t%d\t--\t--\n", i+1, proc[i]);
        }else{
            printf("P%-2d\t%d\tB%-2d\t%d\n", i+1, proc[i], alloc_block[i]+1, bsize_copy[alloc_block[i]]);
        }
    }

    // External fragmentation (sum of all remaining free space)
    int ext = 0;
    for(int i=0;i<MAXB;i++){
        // guard: indexes outside used blocks are 0 by default in our caller
        ext += bsize_copy[i];
    }
    printf("\nTotal external fragmentation (sum free in all blocks): %d\n", ext);
}

void first_fit(const int bsize[], int b, const int psize[], int p){
    int bleft[MAXB]={0}, alloc[MAXP];
    copy(bleft, bsize, b);
    for(int i=0;i<p;i++) alloc[i]=-1;

    for(int i=0;i<p;i++){
        for(int j=0;j<b;j++){
            if(bleft[j] >= psize[i]){
                alloc[i] = j;
                bleft[j] -= psize[i];
                break;
            }
        }
    }

    printf("\n=== First-Fit Allocation ===\n");
    print_result((int*)psize, p, alloc, bleft);
}

void best_fit(const int bsize[], int b, const int psize[], int p){
    int bleft[MAXB]={0}, alloc[MAXP];
    copy(bleft, bsize, b);
    for(int i=0;i<p;i++) alloc[i]=-1;

    for(int i=0;i<p;i++){
        int best = -1;
        for(int j=0;j<b;j++){
            if(bleft[j] >= psize[i]){
                if(best == -1 || bleft[j] < bleft[best]) best = j;
            }
        }
        if(best != -1){
            alloc[i] = best;
            bleft[best] -= psize[i];
        }
    }

    printf("\n=== Best-Fit Allocation ===\n");
    print_result((int*)psize, p, alloc, bleft);
}

void worst_fit(const int bsize[], int b, const int psize[], int p){
    int bleft[MAXB]={0}, alloc[MAXP];
    copy(bleft, bsize, b);
    for(int i=0;i<p;i++) alloc[i]=-1;

    for(int i=0;i<p;i++){
        int worst = -1;
        for(int j=0;j<b;j++){
            if(bleft[j] >= psize[i]){
                if(worst == -1 || bleft[j] > bleft[worst]) worst = j;
            }
        }
        if(worst != -1){
            alloc[i] = worst;
            bleft[worst] -= psize[i];
        }
    }

    printf("\n=== Worst-Fit Allocation ===\n");
    print_result((int*)psize, p, alloc, bleft);
}

int main(){
    int b, p;
    int bsize[MAXB]={0}, psize[MAXP]={0};
    int choice;

    printf("Enter number of memory blocks (<= %d): ", MAXB);
    scanf("%d", &b);
    if(b<1 || b>MAXB){ printf("Invalid blocks.\n"); return 0; }

    for(int i=0;i<b;i++){
        printf("Enter size of Block B%d: ", i+1);
        scanf("%d", &bsize[i]);
        if(bsize[i]<0){ printf("Invalid size.\n"); return 0; }
    }

    printf("Enter number of processes (<= %d): ", MAXP);
    scanf("%d", &p);
    if(p<1 || p>MAXP){ printf("Invalid processes.\n"); return 0; }

    for(int i=0;i<p;i++){
        printf("Enter size of Process P%d: ", i+1);
        scanf("%d", &psize[i]);
        if(psize[i]<0){ printf("Invalid size.\n"); return 0; }
    }

    do{
        printf("\n--- Contiguous Allocation Menu ---\n");
        printf("1. First-Fit\n");
        printf("2. Best-Fit\n");
        printf("3. Worst-Fit\n");
        printf("0. Exit\n");
        printf("Enter choice: ");
        if(scanf("%d", &choice)!=1) return 0;

        if(choice==1) first_fit(bsize, b, psize, p);
        else if(choice==2) best_fit(bsize, b, psize, p);
        else if(choice==3) worst_fit(bsize, b, psize, p);
        else if(choice!=0) printf("Invalid choice.\n");

    }while(choice!=0);

    return 0;
}