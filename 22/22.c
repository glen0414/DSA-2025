#include<stdio.h>
int heapsize = 0;

void Heap_Increase_Key(int arr[] , int key){
	arr[heapsize] = key;
	int i = heapsize;
	while(i > 1 && arr[i/2] > arr[i]){
		int temp = arr[i];
		arr[i] = arr[i/2];
		arr[i/2] = temp;
		i/=2;
	}
	return;
}

void Min_Heap_Insert(int arr[] , int key){
	heapsize++;
	arr[heapsize] = -1;
	Heap_Increase_Key(arr , key);
	return;
}

int main(void){
	int N;
	scanf("%d" , &N);
	int arr[N+10];
	for(int i = 0 ; i < N ; i++){
		int temp;
		scanf("%d" , &temp);
		Min_Heap_Insert(arr , temp);
	}
	for(int i = 1 ; i <= N ; i++)
		printf("%d " , arr[i]);
	return 0;
}	

