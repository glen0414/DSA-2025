#include<stdio.h>
#include<stdlib.h>
#include<string.h>
typedef struct node{
	int key;
	char color;
	struct node *left;
	struct node *right;
	struct node *p;
}Node;

Node* gennode(int k , char c , Node* l , Node* r , Node* p){
	Node *node = (Node*)malloc(sizeof(Node));
	node->key = k;
	node->color = c;
	node->left = l;
	node->right = r;
	node->p = p;
	return node;
}

Node *nil = NULL;

Node* search(Node* current , int k , int *BD , int *D){
	if(current->key == k)
		return current;
	*BD = (current->color == 'B')?(*BD+1):*BD;
	(*D)++;
	if(k < current->key)
		return search(current->left , k , BD , D);
	else
		return search(current->right , k , BD , D);
}

void left_rotate(Node** root , Node* x){
	Node* y = x->right;
	x->right = y->left;
	if(y->left != nil)
		y->left->p = x;
	y->p = x->p;
	if(x->p == nil)
		*root = y;
	else if(x == x->p->left)
		x->p->left = y;
	else
		x->p->right = y;
	y->left = x;
	x->p = y;
}

void right_rotate(Node** root , Node* x){
	Node* y = x->left;
	x->left = y->right;
	if(y->right != nil)
		y->right->p = x;
	y->p = x->p;
	if(x->p == nil)
		*root = y;
	else if(x == x->p->left)
		x->p->left = y;
	else
		x->p->right = y;
	y->right = x;
	x->p = y;
}

void print(Node* x , int BD , int D){
	int LK = (x->left == nil)?-1:x->left->key;
	int RK = (x->right == nil)?-1:x->right->key;
	printf("%d %d %d %d\n" , LK , RK , BD , D);
}

void input(Node* current , Node* temp){
	if(temp->key < current->key && current->left == nil){
		temp->p = current;
		current->left = temp;
	}
	else if(temp->key > current->key && current->right == nil){
		temp->p = current;
		current->right = temp;
	}
	else if(temp->key < current->key)
		input(current->left , temp);
	else
		input(current->right , temp);
	return;
}

Node* init(int N){
	char c[5];
	int k;
	scanf("%s" , c);
	scanf("%d" , &k);
	Node *root = gennode(k , c[0] , nil , nil , nil);
	for(int i = 1 ; i < N ; i++){
		scanf("%s" , c);
		scanf("%d" , &k);
		Node *temp = gennode(k , c[0] , nil , nil , nil);
		input(root , temp);
	}
	return root;
}


int main(void){
	int N , M;
	scanf("%d" , &N);
	Node *root = init(N);
	scanf("%d" , &M);
	for(int i = 0 ; i < M ; i++){
		int k;
		char type[5];
		scanf("%s" , type);
		scanf("%d" , &k);
		int BD = 0 , D = 0;
		Node* x = search(root , k , &BD , &D);
		if(type[0] == 'L')
			left_rotate(&root , x);
		else if(type[0] == 'R')
			right_rotate(&root , x);
		else
			print(x , BD , D);
	}
	return 0;
}





