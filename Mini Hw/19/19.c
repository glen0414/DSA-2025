#include<stdio.h>

int bin_search(int arr[] , int key , int l , int r){
        printf("Searching %d in range [%d, %d].\n" , key , l+1 , r+1);
        while(l <= r){
                int m = ( l + r ) / 2;
                if(arr[m] == key)
                        return m;
                else if(arr[m] > key)
                        r = m - 1;
                else
                        l = m + 1;
                printf("Searching %d in range [%d, %d].\n" , key , l+1 , r+1);
        }
        return -1;
}


int main(void){
        int N , key;
        scanf("%d%d" , &N , &key);
        int arr[N];
        for(int i = 0 ; i < N ; i++)
                scanf("%d" , &arr[i]);

        int index = bin_search(arr , key , 0 , N-1);
        if(index < 0)
                printf("Not found.");
        else
                printf("Found at index %d." , index + 1);
        return 0;
}

