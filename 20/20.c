#include<stdio.h>
#include<stdbool.h>
#include<stdlib.h>

typedef struct linklist{
        int data;
        struct linklist *next;
}linklist;

bool floyd_cycle_detection(linklist *head){
        linklist *hare = head;
        linklist *tortoise = head;
        while(hare != NULL && hare->next != NULL){
                printf("%d " , hare->data);
                hare = hare->next->next;
                tortoise = tortoise->next;
                if(hare == tortoise){
                        printf("%d" , hare->data);
                        return true;
                }
        }
        if(hare != NULL)
                printf("%d" , hare->data);
        return false;
}

int main(void){
        int N;
        scanf("%d" , &N);
        linklist arr[N];
        int index;
        for(int i = 0 ; i < N ; i++){
                scanf("%d%d" , &arr[i].data , &index);
                if(index == 0)
                        arr[i].next = NULL;
                else
                        arr[i].next = &arr[index-1];
        }

        #ifdef debug
                linklist *ptr = &arr[0];
                while(ptr != NULL){
                        printf("%d " , ptr->data);
                        ptr = ptr->next;
                }
                printf("\n");
        #endif

        bool test = floyd_cycle_detection(&arr[0]);
        return 0;
}

