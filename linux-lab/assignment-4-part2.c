/* 
---------------------------------------------------------
Assignment 4 (Part 2): File Allocation Techniques
Author      : Akshit Dadhich (3E1)
Objective   : To write a C program to simulate file 
              allocation strategies: Sequential, Linked, 
              and Indexed allocation.
---------------------------------------------------------
*/

#include <stdio.h>

#define MAX 60  // max blocks

int freeblk[MAX];    // 1 = free, 0 = allocated
int nextptr[MAX];    // for linked allocation (next block), -1 if none
int n;               // total blocks

void init_disk(int nblocks){
    n = nblocks;
    for(int i=0;i<n;i++){ freeblk[i]=1; nextptr[i]=-1; }
}

void print_map(){
    printf("\nBlock Map (0=alloc,1=free):\n");
    for(int i=0;i<n;i++){
        printf("%d", freeblk[i]);
        if((i+1)%20==0 || i==n-1) printf("\n"); else printf(" ");
    }
}

int has_free(int need){
    int cnt=0;
    for(int i=0;i<n;i++) if(freeblk[i]) cnt++;
    return cnt>=need;
}

/* -------- Sequential Allocation -------- */
int alloc_sequential(int start, int len){
    if(start<0 || start+len>n) return 0;
    for(int i=start;i<start+len;i++)
        if(!freeblk[i]) return 0;
    for(int i=start;i<start+len;i++)
        freeblk[i]=0;
    printf("\nSequential Allocation: start=%d, len=%d\nBlocks: ", start, len);
    for(int i=start;i<start+len;i++) printf("%d ", i);
    printf("\n");
    return 1;
}

/* -------- Linked Allocation -------- */
int alloc_linked(int len){
    if(!has_free(len)) return 0;
    int prev=-1, head=-1, placed=0;
    for(int i=0;i<n && placed<len;i++){
        if(freeblk[i]){
            freeblk[i]=0;
            if(head==-1) head=i;
            if(prev!=-1) nextptr[prev]=i;
            prev=i;
            placed++;
        }
    }
    printf("\nLinked Allocation: len=%d\nChain: ", len);
    int cur=head;
    while(cur!=-1){ 
        printf("%d ", cur);
        cur = nextptr[cur];
    }
    printf("\n");
    return placed==len;
}

/* -------- Indexed Allocation -------- */
int alloc_indexed(int len){
    if(!has_free(len+1)) return 0; // +1 for index block
    int index=-1;
    for(int i=0;i<n;i++) if(freeblk[i]){ index=i; break; }
    freeblk[index]=0;

    int count=0;
    printf("\nIndexed Allocation: index=%d, len=%d\nData Blocks: ", index, len);
    for(int i=0;i<n && count<len;i++){
        if(freeblk[i]){
            freeblk[i]=0;
            printf("%d ", i);
            count++;
        }
    }
    printf("\n");
    return count==len;
}

int main(){
    int choice;
    int nblocks;
    printf("Enter total number of disk blocks (<= %d): ", MAX);
    scanf("%d", &nblocks);
    if(nblocks<1 || nblocks>MAX){ printf("Invalid size.\n"); return 0; }
    init_disk(nblocks);

    do{
        printf("\n--- File Allocation Menu ---\n");
        printf("1. Sequential Allocation\n");
        printf("2. Linked Allocation\n");
        printf("3. Indexed Allocation\n");
        printf("4. Print Block Map\n");
        printf("0. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        if(choice==1){
            int s,l;
            printf("Enter start block and length: ");
            scanf("%d %d",&s,&l);
            if(l<=0){ printf("Invalid length.\n"); continue; }
            if(!alloc_sequential(s,l)) printf("Allocation failed (range invalid or blocks not free).\n");
            print_map();
        }
        else if(choice==2){
            int l;
            printf("Enter length (number of blocks): ");
            scanf("%d",&l);
            if(l<=0){ printf("Invalid length.\n"); continue; }
            if(!alloc_linked(l)) printf("Allocation failed (not enough free blocks).\n");
            print_map();
        }
        else if(choice==3){
            int l;
            printf("Enter length (number of data blocks): ");
            scanf("%d",&l);
            if(l<=0){ printf("Invalid length.\n"); continue; }
            if(!alloc_indexed(l)) printf("Allocation failed (not enough free blocks).\n");
            print_map();
        }
        else if(choice==4){
            print_map();
        }
        else if(choice!=0){
            printf("Invalid choice.\n");
        }
    }while(choice!=0);

    return 0;
}