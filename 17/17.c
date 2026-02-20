#include<stdio.h>
#define N_max 1030

void swap(int *a , int *b){
        int temp = *a;
        *a = *b;
        *b = temp;
        return;
}

int Get_Min_Index(int Arr[] , int l , int N , int B , int *step){
        int m = l;
        for(int i = l + 1 ; i < N ; i++){
                if(*step < B){
                        if(Arr[i] < Arr[m])
                                m = i;
                        (*step)++;
                }
                else
                        return -1;
        }
        return m;
}

int Selection_Sort(int Arr[] , int B , int N){
        int step = 0;
        for(int i = 0 ; i < N ; i++){
                int m = Get_Min_Index(Arr , i , N , B , &step);
		if(m < 0)
			return step;
		else if(i != m)
                        swap(&Arr[i] , &Arr[m]);
        }
        return step;
}

int main(void){
        int N , B;
        int Arr[N_max];
        scanf("%d%d" , &N , &B);
        for(int i = 0 ; i < N ; i++)
                scanf("%d" , &Arr[i]);
        int step = Selection_Sort(Arr , B , N);
        printf("The array is ");
        for(int i = 0 ; i < N ; i++)
                printf("%d " , Arr[i]);
        printf("after %d comparisons." , step);
        return 0;
}


