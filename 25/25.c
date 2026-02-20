#include<stdio.h>
#include<stdlib.h>

int time = 0;

struct vertex{
	char color;//W-White , G-Grey , B-Black
	int d;//dicover time
	int f;//finish time
	struct vertex *pi;
};

struct node{
	int index;//1-based
	struct node* next;
	char type;
};


void DFS_Visit(struct vertex V[] , int u , struct node head[]){
	time++;
	V[u].d = time;
	V[u].color = 'G';
	struct node *ptr = head[u].next;
	while(ptr != NULL){
		int v = ptr->index - 1;//convert 1-based to 0-based
		if(V[v].color == 'W'){
			ptr->type = 'T';
			DFS_Visit(V , v , head);
		}
		else if(V[v].color == 'G')
			ptr->type = 'B';
		else if(V[u].d < V[v].d)
			ptr->type = 'F';
		else
			ptr->type = 'C';
		ptr = ptr->next;
	}
	V[u].color = 'B';
	time++;
	V[u].f = time;
	return;
}


void DFS(struct vertex V[] , struct node head[] , int num_V){
	for(int i  = 0 ; i < num_V ; i++){
		V[i].color = 'W';
		V[i].pi = NULL;
	}
	for(int i  = 0 ; i < num_V ; i++){
		if(V[i].color == 'W')
			DFS_Visit(V , i , head);
	}
	return;
}



int main(void){
	int num_V;
	scanf("%d" , &num_V);
	struct vertex V[num_V];
	struct node head[num_V];
	for(int i =  0 ; i < num_V ; i++){
		int degree;
		scanf("%d" , &degree);
		struct node *ptr = &head[i];
		for(int j = 0 ; j < degree ; j++){
			struct node *temp = (struct node*)malloc(sizeof(struct node));
			scanf("%d" , &temp->index);
			ptr->next = temp;
			ptr = ptr->next;
		}
		ptr->next = NULL;
	}

	DFS(V , head , num_V);

	for(int i = 0 ; i < num_V ; i++){
		struct node *ptr;
		ptr = head[i].next;
		printf("%d " , i + 1);
		while(ptr != NULL){
			printf("%c" , ptr->type);
			ptr = ptr->next;
		}
		printf("\n");
	}
	return 0;
}









