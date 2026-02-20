#include<stdio.h>
#define N_max 1024

void insert_bigger(int arr[] , int m , int *step , int B){
        int data = arr[m];
        int i = m - 1;
        while( i >= 0 && arr[i] < data && *step < B){
                arr[i+1]=arr[i];
                i--;
                (*step)++;
        }
        arr[i+1]=data;
        return;
}

int insertion_sort(int N , int B , int arr[] , int step){
        for(int i = 0 ; i < N ; i++)
               insert_bigger(arr , i , &step , B);
        return step;
}


int main(void){
        int N , B;
        scanf("%d%d" , &N , &B);
        int arr[N_max];
        for(int i = 0 ; i < N ; i++)
                scanf("%d" , &arr[i]);

        int step = insertion_sort(N , B , arr , 0);
        printf("The array is ");
        for(int i = 0 ; i < N ; i++)
                printf("%d " , arr[i]);
        printf("after %d back-moves." , step);
        return 0;
}

