#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include "9.h"


//head,tail are dummy node
struct Node* head = NULL;
struct Node* tail = NULL;
int next_node_id;


/*
Finish your implementation for the 3 routines and 7 types of operations HERE
*/

void initialize(void){
	head = (struct Node*)malloc(sizeof(struct Node));
	tail = (struct Node*)malloc(sizeof(struct Node));
	head->neighbors = tail;
	tail->neighbors = head;
	return;
}

void Insert_After(struct Node* node, struct Node* prev){
	struct Node *next = Next_Node(node , prev);
	struct Node *newNode = New_XOR_Node((struct Node*)((uintptr_t)next ^ (uintptr_t)node));
	next->neighbors = (struct Node*)((uintptr_t)next->neighbors ^ (uintptr_t)node ^ (uintptr_t)newNode);
	node->neighbors = (struct Node*)((uintptr_t)prev ^ (uintptr_t)newNode);
	return;
}

void Remove_Here(struct Node* node, struct Node* prev){
	struct Node *next = Next_Node(node , prev);
	prev->neighbors = (struct Node*)((uintptr_t)prev->neighbors ^ (uintptr_t)node ^ (uintptr_t)next);
	next->neighbors = (struct Node*)((uintptr_t)next->neighbors ^ (uintptr_t)node ^ (uintptr_t)prev);
	free(node);
	return;
}

void Reverse(struct Node* prev, struct Node* begin, struct Node* end, struct Node* next){
	prev->neighbors = (struct Node*)((uintptr_t)prev->neighbors ^ (uintptr_t)begin ^ (uintptr_t)end);
	begin->neighbors = (struct Node*)((uintptr_t)begin->neighbors ^ (uintptr_t)prev ^ (uintptr_t)next);
	end->neighbors = (struct Node*)((uintptr_t)end->neighbors ^ (uintptr_t)next ^ (uintptr_t)prev);
	next->neighbors = (struct Node*)((uintptr_t)next->neighbors ^ (uintptr_t)end ^ (uintptr_t)begin);
	return;
}


int type_0(int k){
	int count = 1;
	struct Node* prev = head;
	struct Node* cursor = Next_Node(head , NULL);
	while(count < k){
		struct Node* next = Next_Node(cursor , prev);
		prev = cursor;
		cursor = next;
		count++;
	}
	return cursor->data;
}
		
void type_1(){
	if(head == NULL || tail == NULL)
		initialize();
	Insert_After(head , NULL);
	return;
}

void type_2(int k){
	int count = 1;
	struct Node *prev = head;
	struct Node *cursor = Next_Node(head , NULL);
	while(count < k){
		struct Node *next = Next_Node(cursor , prev);
		prev = cursor;
		cursor = next;
		count++;
	}
	Insert_After(cursor , prev);
	return;
}
	
void type_3(int k){
	int count = 1;
	struct Node *prev = tail;
	struct Node *cursor = Next_Node(tail , NULL);
	while(count < k){
		struct Node *next = Next_Node(cursor , prev);
		prev = cursor;
		cursor = next;
		count++;
	}
	struct Node *next = Next_Node(cursor , prev);
	Insert_After(cursor , next);
	return;
}

void type_4(int k){
	int count = 1;
	struct Node *prev = head;
	struct Node *cursor = Next_Node(head , NULL);
	while(count < k){
		struct Node *next = Next_Node(cursor , prev);
		prev = cursor;
		cursor = next;
		count++;
	}
	Remove_Here(cursor , prev);
	return;
}
	
void type_5(int k){
	int count = 1;
	struct Node *prev = tail;
	struct Node *cursor = Next_Node(tail , NULL);
	while(count < k){
		struct Node *next = Next_Node(cursor , prev);
		prev = cursor;
		cursor = next;
		count++;
	}
	Remove_Here(cursor , prev);
	return;
}

void type_6(int k){
	int forward_count = 1;
	struct Node *forward_prev = head;
	struct Node *forward_cursor = Next_Node(head , NULL);
	while(forward_count < k){
		struct Node *forward_next = Next_Node(forward_cursor , forward_prev);
		forward_prev = forward_cursor;
		forward_cursor = forward_next;
		forward_count++;
	}

	int backward_count = 1;
	struct Node *backward_prev = tail;
	struct Node *backward_cursor = Next_Node(tail , NULL);
	while(backward_count < k){
		struct Node *backward_next = Next_Node(backward_cursor , backward_prev);
		backward_prev = backward_cursor;
		backward_cursor = backward_next;
		backward_count++;
	}
	
	Reverse(forward_prev , forward_cursor , backward_cursor , backward_prev);
	return;
}






