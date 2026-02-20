#include<stdio.h>
#include<stdlib.h>
#include<string.h>

typedef struct {
	int p;
	int rank;
}node;

node *arr;

void Link(int x , int y){
	if(arr[x].rank > arr[y].rank)
		arr[y].p = x;
	else{
		arr[x].p = y;
		if(arr[x].rank == arr[y].rank)
			arr[y].rank++;
	}
}

int FindSet(int x){
	if(x != arr[x].p)
		arr[x].p = FindSet(arr[x].p);
	return arr[x].p;
}

void Union(int x , int y){
	int u = FindSet(x);
	int w = FindSet(y);
	if(u != w)
		Link(u , w);
}

void PrintPath(int x){
	int k = x;
	while(arr[k].p != k){
		printf("%d " , k);
		k = arr[k].p;
	}
	printf("%d\n" , k);
}

int main(void){
	int N , M;
	scanf("%d" , &N);
	arr = (node*)malloc(sizeof(node) * (N + 5));
	//init
	for(int i = 1 ; i < N + 1 ; i++){
		arr[i].rank = 0;
		arr[i].p = i;
	}
	scanf("%d" , &M);

	for(int i = 0 ; i < M ; i++){
		char type[5];
	       	int x , y;
		scanf("%s" , type);
		if(strcmp(type , "F") == 0){
			scanf("%d" , &x);
			FindSet(x);
		}
		else if(strcmp(type , "U") == 0){
			scanf("%d%d" , &x , &y);
			Union(x , y);
		}
		else{
			scanf("%d" , &x);
			PrintPath(x);
		}
		
	}
	return 0;
}
		

