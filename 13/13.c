#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<stdbool.h>
#define nmax 100000
#define emax 1000000

struct Vertex{
	int d;
	int low;
	int count_for_child;
	struct Vertex *pi;
};

struct ListNode{
	int index;
	struct ListNode *next;
};

struct edge{
	int start;
	int end;
};

struct BCC{
	int len;
	int *data;
};

struct Vertex *V;
struct ListNode **head;
struct edge *stack;
int top_of_stack = -1;
int time = 0;
bool *Arp;
int num_of_Arp = 0;
int num_of_bridge = 0;
struct BCC *BCC;
int num_of_BCC = 0;

void push(struct edge stack[] , struct edge e){
	top_of_stack++;
	stack[top_of_stack] = e;
	return;
}

struct edge pop(struct edge stack[]){
	struct edge e = stack[top_of_stack--];
	return e;
}

int min(int a , int b){
	if(a < b)
		return a;
	else
		return b;
}

int Dcmp(const void *data1 , const void *data2){
	return (*(int*)data1 - *(int*)data2);
}

int Icmp(const void *data1 , const void *data2){
	struct BCC *b1 = (struct BCC*)data1;
	struct BCC *b2 = (struct BCC*)data2;
	for(int i = 0 ; i < min(b1->len , b2->len) ; i++){
		if(b1->data[i] != b2->data[i])
			return (b1->data[i] - b2->data[i]);
	}
	return b1->len - b2->len;
}

void DFS_Visit(int u , int mode , int N){
	//printf("u = %d , top_of_stack = %d\n" , u , top_of_stack);
	time++;
	V[u].d = V[u].low = time;
	struct ListNode *ptr = head[u];
	while(ptr != NULL){
		int v = ptr->index;
		bool visit = false;
		if(V[v].d == 0){
			//the operation of stack
			struct edge e;
			e.start = u;
			e.end = v;
			push(stack , e);
			//
			
			V[u].count_for_child++;
			V[v].pi = &V[u];
			DFS_Visit(v , mode , N);
			V[u].low = min(V[u].low , V[v].low);
			visit = true;
		}
		else if(V[u].pi != &V[v])
			V[u].low = min(V[u].low , V[v].d);
		if(visit){
			switch(mode){
				case 1:
					if(V[v].low >= V[u].d && !Arp[u] && u != 0){
						num_of_Arp++;
						Arp[u] = true;
					}
					break;
				case 2:
					if(V[v].low > V[u].d)
						num_of_bridge++;
					break;
				case 3:
					if(V[v].low >= V[u].d && top_of_stack >= 0){
						//printf("u = %d , v = %d , num_of_BCC = %d\n" , u , v , num_of_BCC);
						num_of_BCC++;
						int arr[N+1];	
						int i = num_of_BCC - 1 , j = 0;
						struct edge e = pop(stack);
						while(top_of_stack >= 0 && (e.start != u || e.end != v)){
							//printf("e.start = %d , e.end = %d , top_of_stack = %d\n" , e.start , e.end , top_of_stack);
							arr[j++] = e.end;
							e = pop(stack);
						}
						
						arr[j++] = v;
						arr[j++] = u;
						//update BCC and reallocate memory
						BCC = (struct BCC*)realloc(BCC , sizeof(struct BCC) * num_of_BCC);
						BCC[i].data = (int*)malloc(sizeof(int) * (j + 1));
						for(int k = 0 ; k < j ; k++)
							BCC[i].data[k] = arr[k];
						qsort(BCC[i].data , j , sizeof(int) , Dcmp);
						BCC[i].len = j;
					}
					break;
			}
		}
		ptr = ptr->next;
	}
	time++;
}

void DFS(int N , int mode){
	for(int i = 0 ; i < N ; i++){
		V[i].d = 0;
		V[i].count_for_child = 0;
		V[i].pi = NULL;
	}
	for(int i = 0 ; i < N ; i++){
		if(V[i].d == 0)
			DFS_Visit(i , mode , N);
	}
}


int main(void){
	int N , M , mode;
	scanf("%d%d%d" , &N , &M , &mode);

	//initialize
	V = (struct Vertex*)malloc(sizeof(struct Vertex) * N);
	head = (struct ListNode**)malloc(sizeof(struct ListNode*) * N);
	stack = (struct edge*)malloc(sizeof(struct edge) * M);
	Arp = (bool*)malloc(sizeof(bool) * N);
	BCC = (struct BCC*)malloc(sizeof(struct BCC));//realloc in dfs
	for(int i = 0 ; i < N ; i++){
		Arp[i] = false;
		head[i] = NULL;
	}

	for(int i = 0 ; i < M ; i++){
		struct ListNode *u = (struct ListNode*)malloc(sizeof(struct ListNode));
		struct ListNode *v = (struct ListNode*)malloc(sizeof(struct ListNode));
		scanf("%d%d" , &u->index , &v->index);
		v->next = head[u->index];
		head[u->index] = v;
		u->next = head[v->index];
		head[v->index] = u;
	}

	#ifdef debug_input
	for(int i = 0 ; i < N ; i++){
		struct ListNode *ptr = head[i];
		printf("index = %d : " , i);
		while(ptr != NULL){
			printf("%d " , ptr->index);
			ptr = ptr->next;
		}
		printf("\n");
	}
	#endif
	
	DFS(N , mode);
	
	//output
	switch(mode){
		case 1:
			if(V[0].count_for_child >= 2){
				Arp[0] = true;
				num_of_Arp++;
			}
			printf("%d\n" , num_of_Arp);
			for(int i = 0 ; i < N ; i++){
				if(Arp[i])
					printf("%d " , i);
			}
			break;
		case 2:
			printf("%d" , num_of_bridge);
			break;
		case 3:
			qsort(BCC , num_of_BCC , sizeof(struct BCC) , Icmp);
			printf("%d\n" , num_of_BCC);
			for(int i = 0 ; i < num_of_BCC ; i++){
				int len = BCC[i].len;
				for(int j = 0 ; j < len ; j++)
					printf("%d%c" , BCC[i].data[j] , (j == len - 1)?'\n':' ');
			}
				
			break;
	}
	
	
	return 0;
}

		




