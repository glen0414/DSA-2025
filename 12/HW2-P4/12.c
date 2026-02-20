#include<stdio.h>
#include<stdbool.h>
#include<stdlib.h>
#include<limits.h>
#define nmax 300001
#define cmax 15
#define logn 20

typedef struct fraction{
	long long numerator;
	long long denominator;
}Fraction;

typedef struct slot{
	Fraction pos[2*cmax];
	int student_index[2*cmax];
	int size;
	int cx;
}Slot;

typedef struct student{
	int current_slot;
	Fraction pos;
	long long ls;
}Student;


typedef struct edge{
	int to;
	struct edge *next;
	int weight;
}Edge;

typedef struct heap{
	long long data[nmax];
	int size;
}MinHeap;

long long dist[nmax] = {0};
int depth[nmax] = {0};
Edge *graph[2*nmax];
int parent[nmax][logn] = {0};
Student students[nmax];
Slot slots[nmax];
MinHeap notify_heap;

void heap_push(MinHeap *h, long long val) {
    int i = h->size++;
    h->data[i] = val;

    while (i > 0) {
        int p = (i - 1) / 2;
        if (h->data[p] <= h->data[i]) break;
        // swap
        long long tmp = h->data[p];
        h->data[p] = h->data[i];
        h->data[i] = tmp;
        i = p;
    }
}
long long heap_pop(MinHeap *h) {
    if (h->size == 0) return -1; // empty

    long long ret = h->data[0];
    h->data[0] = h->data[--h->size];

    int i = 0;
    while (1) {
        int left = 2*i + 1, right = 2*i + 2;
        int smallest = i;

        if (left < h->size && h->data[left] < h->data[smallest]) smallest = left;
        if (right < h->size && h->data[right] < h->data[smallest]) smallest = right;

        if (smallest == i) break;

        long long tmp = h->data[i];
        h->data[i] = h->data[smallest];
        h->data[smallest] = tmp;

        i = smallest;
    }

    return ret;
}
long long heap_peek(MinHeap *h) {
    return h->size > 0 ? h->data[0] : -1;
}


void add_edge(int u , int v , int w){
	Edge *e1 = (Edge*)malloc(sizeof(Edge));
	e1->to = v;
	e1->weight = w;
	e1->next = graph[u];
	graph[u] = e1;

	Edge *e2 = (Edge*)malloc(sizeof(Edge));
	e2->to = u;
	e2->weight = w;
	e2->next = graph[v];
	graph[v] = e2;
	return;
}

void dfs(int u , int par){
	parent[u][0] = par;
	for(int k = 1 ; k < logn ; k++){
		if(parent[u][k-1] != -1)
			parent[u][k] = parent[parent[u][k-1]][k-1];
		else
			parent[u][k] = -1;
	}

	for(Edge *e = graph[u]; e != NULL ; e = e->next){
		int v = e->to;
		int w = e->weight;
		if(v != par){
			depth[v] = depth[u] + 1;
			dist[v] = dist[u] + w;
			dfs(v , u);
		}
	}
	return;
}

int LCA(int u , int v){
	if(depth[u] < depth[v]){
		int temp = v;
		v = u;
		u = temp;
	}

	for(int k = logn - 1 ; k >= 0 ; k--){
		if(parent[u][k] != -1 && depth[parent[u][k]] >= depth[v])
			u = parent[u][k];
	}

	if(u == v)
		return u;

	for(int k = logn - 1 ; k >= 0 ; k--){
		if(parent[u][k] != -1 && parent[u][k] != parent[v][k]){
			u = parent[u][k];
			v = parent[v][k];
		}
	}
	return parent[u][0];
}

long long get_distance(int u , int v){
	int ancestor = LCA(u , v);
	return dist[u] + dist[v] - 2 * dist[ancestor];
}

bool is_occupied(Slot *slot , int p){
	for(int i = 0 ; i < slot->size ; i++){
		if(slot->pos[i].denominator == 1 && slot->pos[i].numerator == p)
			return true;
	}
	return false;
}

int find_nearest_empty_integer(Slot *slot , int p){
	int nearest = -100;
	for(int i = 1 ; i <= slot->cx ; i++){
		if(!is_occupied(slot , i))
			if(abs(p - i) < abs(nearest - p) || (abs(p - i) == abs(nearest - i) && i < nearest))
				nearest = i;
	}
	return nearest;
}

long long gcd(long long  a , long long b){
	if(a < b){
		int temp = a;
		a = b;
		b = temp;
	}
	while(b != 0){
		long long temp = b;
		b = a % b;
		a = temp;
	}
	return a;
}

void simplify(Fraction *f){
	long long factor = gcd(f->numerator , f->denominator);
	f->numerator /= factor;
	f->denominator /= factor;
	return;
}

Fraction average(Fraction f1 , int p){
	Fraction res;
	res.numerator = (f1.numerator + f1.denominator * p);
	res.denominator = f1.denominator * 2;
	//printf("res = %lld/%lld\n" , res.numerator , res.denominator);
	simplify(&res);
	return res;
}

Fraction find_insert_middle_position(Slot *slot , int p){
	Fraction prev;
	if(p == 1){
		for(int i = slot->size - 1 ; i >= 0 ; i--){
			if(slot->pos[i].numerator > p * slot->pos[i].denominator){
				prev.numerator = slot->pos[i].numerator;
				prev.denominator = slot->pos[i].denominator;
			}
		}
	}
	else{
		for(int i = 0 ; i < slot->size ; i++){
			if(slot->pos[i].numerator < p * slot->pos[i].denominator){
				prev.numerator = slot->pos[i].numerator;
				prev.denominator = slot->pos[i].denominator;
			}
		}
	}
	//printf("prev = %lld / %lld\n" , prev.numerator , prev.denominator);
	return average(prev , p);
}

int Fcmp(Fraction f1 , Fraction f2){
	int judge = f1.numerator * f2.denominator - f2.numerator * f1.denominator;
	return judge;
}
	
void insert(Slot *slot , Fraction p , int s){
	//printf("p = %lld/%lld\n" , p.numerator , p.denominator);
	slot->pos[slot->size] = p;
	slot->student_index[slot->size++] = s;
	int i = slot->size - 1;
	while( i > 0 && Fcmp(slot->pos[i] , slot->pos[i-1]) < 0){
		Fraction ftemp = slot->pos[i];
		slot->pos[i] = slot->pos[i-1];
		slot->pos[i-1] = ftemp;
		int stemp = slot->student_index[i];
		slot->student_index[i] = slot->student_index[i-1];
		slot->student_index[i-1] = stemp;
		i--;
	}
}

Fraction park(int s , int x , int p){
	Slot *slot = &slots[x];
	
	/*if(x == 4){
		for(int i = 0 ; i < slot->size ; i++)
			printf("pos[%d] = %lld/%lld\n" , i , slot->pos[i].numerator , slot->pos[i].denominator);
	}*/

	Fraction res_p;
	if(!is_occupied(slot , p)){
		res_p.numerator = p;
		res_p.denominator = 1;
	}
	else{
		int best_int = find_nearest_empty_integer(slot , p);
		if(best_int > 0){
			res_p.numerator = best_int;
			res_p.denominator = 1;
		}
		else{
			Fraction mid_pos = find_insert_middle_position(slot , p);
			res_p = mid_pos;
		}
	}
	insert(slot , res_p , s);
	students[s].current_slot = x;
	students[s].pos = res_p;
	return res_p;
}
		
void Remove(Slot *slot , Fraction p){
	for(int i = 1 ; i < slot->size ; i++){
		if(Fcmp(slot->pos[i] , p) > 0){
			slot->pos[i-1] = slot->pos[i];
			slot->student_index[i-1] = slot->student_index[i];
		}
	}
	slot->size--;
}

long long move(int s , int y , int p){
	int x = students[s].current_slot;
	Fraction xp = students[s].pos;
	Slot *slot = &slots[x];
	if(x == y)
		return 0;
	Remove(slot , xp);
	park(s , y , p);
	long long distance = get_distance(x , y);
	return distance;
}

void clear(int x , long long t){
	Slot *slot = &slots[x];
	for(int i = 0 ; i < slot->size ; i++)
		heap_push(&notify_heap, t + students[slot->student_index[i]].ls);
	slot->size = 0;
	return;
}

int rearrange(int x , long long t){
	Slot *slot = &slots[x];
	int count = 0;
	//printf("slot->size = %d\n" , slot->size);
	for(int i = 0 ; i < slot->size ;){
		//printf("slot->pos[%d].denominator = %lld\n" , i , slot->pos[i].denominator);
		if(slot->pos[i].denominator != 1){
			heap_push(&notify_heap, t + students[slot->student_index[i]].ls);
			Remove(slot , slot->pos[i]);
			count++;
		}
		else
			i++;
	}
	return count;
}


int fetch(long long t) {
    int count = 0;
    while (notify_heap.size > 0 && heap_peek(&notify_heap) <= t) {
        heap_pop(&notify_heap);
        count++;
    }
    return count;
}


int main(void){
	int n , m , q;
	scanf("%d%d%d" , &n , &m , &q);
	for(int i = 0 ; i < n ; i++){
		int c;
		scanf("%d" , &c);
		slots[i].cx = c;
		slots[i].size = 0;
	}
	for(int i = 0 ; i < m ; i++){
		long long ls;
		scanf("%lld" , &ls);
		students[i].ls = ls;
	}
	for(int i = 0 ; i < n-1 ; i++){
		int x , y , w;
		scanf("%d%d%d" , &x , &y , &w);
		add_edge(x , y , w);
	}

	//initialize dfs
	dfs(0 , -1);
	notify_heap.size = 0;

	for(int i = 0 ; i < q ; i++){
		int type;
		int s , x , y , p , d;
		long long t;
		scanf("%d" , &type);
		//printf("i = %d , type = %d\n" , i , type);
		switch(type){
			case 0:
				scanf("%d%d%d" , &s , &x , &p);
				Fraction Fp = park(s , x , p);
				if(Fp.denominator == 1)
					printf("%d parked at (%d, %lld).\n" , s , x , Fp.numerator);
				else
					printf("%d parked at (%d, %lld/%lld).\n" , s , x , Fp.numerator , Fp.denominator);
				break;
			case 1:
				scanf("%d%d%d" , &s , &y , &p);
				long long cost = move(s , y , p);
				printf("%d moved to %d in %lld seconds.\n" , s , y , cost);
				break;
			case 2:
				scanf("%d%lld" , &x , &t);
				clear(x , t);
				break;
			case 3:
				scanf("%d%lld" , &x , &t);
				int Rcount = rearrange(x , t);
				printf("Rearranged %d bicycles in %d.\n" , Rcount , x);
				break;
			case 4:
				scanf("%lld" , &t);
				int Fcount = fetch(t);
				printf("At %lld, %d bicycles was fetched.\n" , t , Fcount);
				break;
			case 5:
				scanf("%d%d%d" , &x , &y , &d);
				break;
		}
	}
	return 0;
}








	




































