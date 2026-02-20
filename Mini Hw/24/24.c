#include<stdio.h>
#include<string.h>
#include<stdlib.h>
#include<stdbool.h>
#define D 52

void Rabin_Karp(char **string , long long arr[] , int k , int q , int len){
	for(int i = 0 ; i < len ; i++){
		long long temp = 0;
		for(int j = 0 ; j < k ; j++){
			if(string[j][i] <= 'Z' && string[j][i] >= 'A')
				temp = temp * D + (string[j][i] - 'A');
			else
				temp = temp * D + (string[j][i] - 'a' + 26);
			temp %= q;
		}
		arr[i] = temp;
	}
	return;
}

void Compute_Prefix(long long Pc[] , int pi[] , int m){
	pi[0] = 0;
	int k = 0;
	for(int i = 1 ; i < m ; i++){
		while(k > 0 && Pc[k] != Pc[i])
			k = pi[k-1];
		if(Pc[k] == Pc[i])
			k++;
		pi[i] = k;
	}
	return;
}


void KMP_Matcher(long long Tc[] , long long Pc[] , int n , int m  , int len , int pi[] , int shift[] , int hits[] , char **T , char **P){
	int q = 0 , k = 0;
	int shift_index = 0 , hits_index = 0;
	for(int i = 0 ; i < n ; i++){
		while(q > 0 && Pc[q] != Tc[i])
			q = pi[q-1];
		if(Pc[q] == Tc[i])
			q++;
		if(q == m){
			bool match = true;
			int s = i - m + 1;
			for(int j = 0 ; j < len && match ; j++){
				if(strncmp(&T[j][s] , &P[j][0] , m) != 0)
					match = false;
			}
			shift[shift_index++] = s;
			if(!match)
				hits[hits_index++] = s;
			q = pi[q-1];
		}
	}
	if(shift_index == 0)
		printf("-1\n");
	else{
		for(int i = 0 ; i < shift_index ; i++)
			printf("%d%c" , shift[i] , (i==shift_index-1)?'\n':' ');
	}
	if(hits_index == 0)
		printf("-1\n");
	else{
		for(int i = 0 ; i < hits_index ; i++)
			printf("%d%c" , hits[i] , (i==hits_index-1)?'\n':' ');
	}
	return;
}

int main(void){
	//initialize
	int k , n , m , q;
	scanf("%d%d%d%d" , &k , &n , &m , &q);
	char **T = (char**)malloc(sizeof(char*) * k);
	char **P = (char**)malloc(sizeof(char*) * k);
	long long *Tc = (long long*)malloc(sizeof(long long) * n);
	long long *Pc = (long long*)malloc(sizeof(long long) * m);
	for(int i = 0 ; i < k ; i++){
		T[i] = (char*)malloc(sizeof(char) * (n + 1));
		scanf("%s" , T[i]);
	}
	for(int j = 0 ; j < k ; j++){
		P[j] = (char*)malloc(sizeof(char) * (m + 1));
		scanf("%s" , P[j]);
	}

	//Rabin_Karp
	Rabin_Karp(T , Tc , k , q , n);
	Rabin_Karp(P , Pc , k , q , m);
	for(int i = 0 ; i < n ; i++)
		printf("%lld%c" , Tc[i] , (i==n-1)?'\n':' ');
	for(int i = 0 ; i < m ; i++)
		printf("%lld%c" , Pc[i] , (i==m-1)?'\n':' ');

	//KMP
	int *hits = (int*)malloc(sizeof(int) * n);
	int *shift = (int*)malloc(sizeof(int) * n);
	int *pi = (int*)malloc(sizeof(int) * m);

	Compute_Prefix(Pc , pi , m);
	/*
	for(int i = 0 ; i < m ; i++)
		printf("pi[%d] = %d\n" , i , pi[i]);
	*/
	KMP_Matcher(Tc , Pc , n , m , k , pi , shift , hits , T , P); 

	return 0;
}
