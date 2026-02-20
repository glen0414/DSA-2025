#include<stdio.h>
#include<string.h>
#include<stdlib.h>
#include<stdbool.h>
#define int long long
#define d 26
#define s_max 65

typedef struct linklist{
	char string[s_max];
	int hash;
	struct linklist *next;
	struct linklist *prev;
}LinkList;

typedef struct hashtable{
	LinkList *head;
	LinkList *tail;
	int num;
}HashTable;

HashTable *table;
int r = 2 , q = 0 , pow_r = 4;

LinkList* gennode(char s[] , int hash){
	LinkList* node = (LinkList*)malloc(sizeof(LinkList));
	strcpy(node->string , s);
	node->hash = hash;
	node->next = NULL;
	node->prev = NULL;
	return node;
}

int Hash_Function(char s[]){
	int hash = 0 , len = strlen(s);
	for(int i = 0 ; i < len ; i++)
		hash = hash * d + (s[i] - 'a');
	return hash;
}

int LSB(int hash , int n){
	int test = 1;
	for(int i = 0; i < n ; i++)
		test = test << 1;
	test--;
	//printf("test = %lld , hash = %lld\n" , test , hash);
	return (hash & test);
}

void Rearrange(void){
	int new = pow_r + q - 1 , old = q - 1;
	int num = table[old].num;
	table[new].head = gennode("" , -1);
	table[new].tail = gennode("" , -1);
	table[new].head->next = table[new].tail;
	table[new].tail->prev = table[new].head;
	LinkList *ptr = table[old].head->next;
	for(int i = 0 ; i < num ; i++){
		int index = LSB(ptr->hash , r + 1);
		//printf("new = %lld , old = %lld , index = %lld\n" , new , old , index);
		LinkList *next = ptr->next;
		if(index == new){
			ptr->prev->next = ptr->next;
			ptr->next->prev = ptr->prev;

			table[new].tail->prev->next = ptr;
			ptr->prev = table[new].tail->prev;
			ptr->next = table[new].tail;
			table[new].tail->prev = ptr;

			table[new].num++;
			table[old].num--;
		}
		ptr = next;
	}
}

void Hash_Insert(char s[]){
	int hash = Hash_Function(s);
	int index = LSB(hash , r);
	#ifdef debug1
	printf("index = %lld , hash = %lld\n" , index , hash);
	#endif
	if(index < q)
		index = LSB(hash , r + 1);
	LinkList *node = gennode(s , hash);
	table[index].tail->prev->next = node;
	node->prev = table[index].tail->prev;
	node->next = table[index].tail;
	table[index].tail->prev = node;
	table[index].num++;
	if(table[index].num > 2){
		q++;
		Rearrange();
		if(q == pow_r){
			r++;
			pow_r *= 2;
			q = 0;
		}
	}
	return;
}

void init(int N){
	table = (HashTable*)malloc(sizeof(HashTable) * N);
	for(int i = 0 ; i < N ; i++){
		table[i].head = gennode("" , -1);
		table[i].tail = gennode("" , -1);
		table[i].head->next = table[i].tail;
		table[i].tail->prev = table[i].head;
	}
}

int main(void){
	int N;
	scanf("%lld" , &N);
	init(N);
	for(int i = 0 ; i < N ; i++){
		char S[s_max];
		scanf("%s" , S);
		Hash_Insert(S);
	}
	for(int k = 0 ; k <= pow_r + q - 1 ; k++){
		if(table[k].num == 0){
			printf("-1\n");
			continue;
		}
		LinkList *ptr = table[k].head->next;
		printf("%s" , ptr->string);
		ptr = ptr->next;
		while(ptr->next != NULL){
			printf(" %s" , ptr->string);
			ptr = ptr->next;
		}
		printf("\n");
	}
	return 0;
}

