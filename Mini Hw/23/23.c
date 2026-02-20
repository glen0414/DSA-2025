#include<stdio.h>
#include<stdbool.h>

int Partition(int A[] , int l , int r , int *step , int B){
	int pivot = A[l];
	int i = l + 1;
	int j = r;
	while(i < j){
		while(i <= r && A[i] <= pivot)
			i++;
		while(j >= l && A[j] > pivot)
			j--;
		if(i >= j)
			break;
		if(*step < B){
			int temp = A[i];
			A[i] = A[j];
			A[j] = temp;
			(*step)++;
		}
		else
			return -1;
	}
	if(l < j && A[l] > A[j] && *step < B){
		int temp = A[l];
		A[l] = A[j];
		A[j] = temp;
		(*step)++;
	}
	else if(*step >= B)
		return -1;
	return j;
}

void QuickSort(int A[] , int l , int r , int *step , int B){
	if(l < r){
		int m = Partition(A , l , r , step , B);
		#ifdef debug
		printf("m = %d\n" , m);
		#endif
		if(m >= 0){
			QuickSort(A , l , m - 1 , step , B);
			QuickSort(A , m + 1 , r , step , B);
		}
		else
			return;
	}
}

int main(void){
	int N , B;
	scanf("%d%d" , &N , &B);
	int Arr[N];
	for(int i = 0 ; i < N ; i++)
		scanf("%d" , &Arr[i]);
	int step = 0;
	QuickSort(Arr , 0 , N-1 , &step , B);
	printf("The array is ");
	for(int i = 0 ; i < N ; i++)
		printf("%d " , Arr[i]);
	printf("after %d swaps." , step);
	return 0;
}

