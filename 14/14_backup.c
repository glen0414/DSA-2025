#include<stdio.h>
#include<stdlib.h>
#define int long long
#define MQ 500010

typedef struct {
	int vi;
	int diff;
	int lazy;
	int size;
	int p;
}Computer;

typedef struct {
	int d;
	int num;
	int diff;
	int p;
	int r;
}Virus;

int total = 0;
int *cur_id;
Computer *C;
Virus *V;

typedef struct {
	long long *ptr;
	long long original_value;
} Modify;

typedef struct {
	Modify *data;
	int size, capacity;
} ModifyStack;

ModifyStack st;
int op_count = 0;
int hist_size[MQ]; // number of modifications for each operation

void modify(long long *ptr, long long value) {
	if (st.size == st.capacity) {
		st.capacity *= 2;
		st.data = (Modify *)realloc(st.data, sizeof(Modify) * st.capacity);
	}
	/*if(ptr == &C[2].vi)
		printf("st.size = %lld\n" , st.size);*/
	st.data[st.size].ptr = ptr;
	st.data[st.size].original_value = *ptr;
	st.size++;
	hist_size[op_count]++;
	*ptr = value;
}

void init(int N , int Q){
	cur_id = (int *)malloc(sizeof(int) * (N + 1));
	C = (Computer *)malloc(sizeof(Computer) * (N + Q + 2));
	V = (Virus *)malloc(sizeof(Virus) * (N + 1));
	st.capacity = 100;
	st.size = 0;
	st.data = (Modify*)malloc(sizeof(Modify) * st.capacity);
	total = N + 1;
	for(int i = 1 ; i <= N ; i++){
		cur_id[i] = i;

		C[i].vi = i;
		C[i].p = i;
		C[i].lazy = C[i].diff = 0;
		C[i].size = 1;

		V[i].diff = 0;
		V[i].d = 0;
		V[i].num = 1;
		V[i].p = i;
		V[i].r = 1;
	}
}

int FindSet_C(int x){
	if(x != C[x].p){
		int parent = C[x].p;
		int root = FindSet_C(C[x].p);
		C[x].diff = C[x].diff + C[parent].diff;
		C[x].p = root;
	}
	return C[x].p;
}

int FindSet_V(int x){
	if(x != V[x].p){
		int parent = V[x].p;
		int root = FindSet_V(V[x].p);
		V[x].diff = V[x].diff + V[parent].diff;
		V[x].p = root;
	}
	return V[x].p;
}

int damage_V(int x);
int damage_C(int x);

void Merge_Network(int x , int y){
	hist_size[op_count] = 0;
	int xp = cur_id[x];
	int yp = cur_id[y];


	int u = FindSet_C(xp);
	int v = FindSet_C(yp);
	//printf("u = %lld , v = %lld\n" , u , v);
	if(u == v){
		op_count++;
		return;
	}

	int vu = FindSet_V(C[u].vi);
	int vv = FindSet_V(C[v].vi);
	if(vu == vv){
		modify(&C[u].p , v);
		modify(&C[v].size , C[v].size + C[u].size);
		modify(&C[u].size , 0);
		op_count++;
		return;
	}

	int damage_u = damage_C(u) + damage_V(C[u].vi);	
	int damage_v = damage_C(v) + damage_V(C[v].vi);
	
	if(V[vu].r >= V[vv].r){
		modify(&C[v].vi , vu);
		modify(&C[v].lazy , damage_v - damage_V(vu));
		modify(&C[u].diff , damage_u - C[u].diff - C[v].lazy - damage_V(vu));

		modify(&V[vu].num , V[vu].num + C[v].size);
		modify(&V[vv].num , V[vv].num - C[v].size);
	}
	else{
		modify(&C[v].vi , vv);
		modify(&C[v].lazy , damage_v - damage_V(vv));
		modify(&C[u].diff , damage_u - C[u].diff - C[v].lazy - damage_V(vv));

		modify(&V[vv].num , V[vv].num + C[u].size);
		modify(&V[vu].num , V[vu].num - C[u].size);
	}
	modify(&C[u].p , v);
	modify(&C[v].size , C[v].size + C[u].size);
	modify(&C[u].size , 0);
	op_count++;

	#ifdef debug
	printf("After Merge: C[%lld] vi = %lld, size = %lld, lazy = %lld, diff = %lld\n", u, C[u].vi, C[u].size, C[u].lazy, C[u].diff);
	printf("After Merge: C[%lld] vi = %lld, size = %lld, lazy = %lld, diff = %lld\n", v, C[v].vi, C[v].size, C[v].lazy, C[v].diff);
	printf("After Merge: V[%lld] num = %lld, r = %lld, d = %lld\n", vu, V[vu].num, V[vu].r, V[vu].d);
	printf("After Merge: V[%lld] num = %lld, r = %lld, d = %lld\n", vv, V[vv].num, V[vv].r, V[vv].d);
	#endif
}

void Virus_Evolution(int t){
	hist_size[op_count] = 0;
	int tr = FindSet_V(t);
	modify(&V[tr].r , V[tr].r + 1);
	op_count++;
}

void Virus_Attack(int t){
	hist_size[op_count] = 0;
	int tr = FindSet_V(t);
	modify(&V[tr].d , V[tr].d + V[tr].r);
	op_count++;
}

void Reinstall_Computer(int k , int s){
	hist_size[op_count] = 0;
	int kr = FindSet_C(cur_id[k]);
	modify(&C[kr].size , C[kr].size - 1);
	int vr = FindSet_V(C[kr].vi);
	int sr = FindSet_V(s);
	/*
	if(vr == 1960 || sr == 1960)
		printf("kr = %lld , C[kr].vi = %lld , sr = %lld\n" , kr , C[kr].vi , sr);
		*/
	modify(&V[vr].num , V[vr].num - 1);

	modify(&cur_id[k] , total);
	modify(&C[total].vi , s);
	modify(&C[total].lazy , -damage_V(s));
	modify(&C[total].diff , 0);
	modify(&C[total].p , total);
	modify(&C[total].size , 1);
	
	modify(&V[sr].num , V[sr].num + 1);

	modify(&total , total + 1);
	op_count++;
}

void Virus_Fusion(int a , int b){
	hist_size[op_count] = 0;
	int ar = FindSet_V(a);
	int br = FindSet_V(b);
	if(ar == br){
		op_count++;
		return;
	}

	modify(&V[ar].p , br);
	modify(&V[br].r , V[br].r + V[ar].r);
	modify(&V[ar].diff , V[ar].d - V[br].d);
	
	modify(&V[br].num , V[br].num + V[ar].num);
	modify(&V[ar].num , 0);	
	op_count++;
}

int damage_C(int x){
	//printf("x = %lld , C[x].diff = %lld , C[x].lazy = %lld , C[x].p = %lld\n" , x , C[x].diff , C[x].lazy , C[x].p);
	if(x == C[x].p)
		return C[x].lazy;
	else
		return C[x].diff + damage_C(C[x].p);
}

int damage_V(int x){
	//printf("V[%lld].d = %lld , V[%lld].diff = %lld , V[%lld].p = %lld\n" , x , V[x].d , x , V[x].diff , x , V[x].p);
	if(x == V[x].p)
		return V[x].d;
	else
		return V[x].diff + damage_V(V[x].p);
}

void Query_Computer_Status(int k){
	int kp = cur_id[k];
	int kr = FindSet_C(kp);
	int v = C[kr].vi;
	int vr = FindSet_V(v);
	int num = V[vr].num;
	int level = V[vr].r;
	int damage = damage_C(kp) + damage_V(v);
	/*
	if(k == 591)
		printf("v = %lld , kr = %lld , vr = %lld , kp = %lld\n" , v , kr , vr , kp);
	*/
	printf("%lld %lld %lld\n" , damage , level , num);
}

void Revert(void){
	if(op_count == 0)
		return;
	op_count--;
	int size = hist_size[op_count];
	for(int i = 0 ; i < size ; i++){
		st.size--;
		if(st.data[st.size].ptr == &C[2].vi)
			printf("st.size = %lld\n" , st.size);
		(*st.data[st.size].ptr) = st.data[st.size].original_value;
	}
}

int main(void){
	int N , Q;
	scanf("%lld%lld" , &N , &Q);
	init(N , Q);
	for(int i = 0 ; i < Q ; i++){
		int type , x , y , k , s , t , a , b;
		scanf("%lld" , &type);
		switch(type){
			case 1:
				scanf("%lld%lld" , &x , &y);
				Merge_Network(x , y);
				break;
			case 2:
				scanf("%lld" , &t);
				Virus_Evolution(t);
				break;
			case 3:
				scanf("%lld" , &t);
				Virus_Attack(t);
				break;
			case 4:
				scanf("%lld%lld" , &k , &s);
				Reinstall_Computer(k , s);
				//printf("4 %lld %lld\n" , k , s);
				break;
			case 5:
				scanf("%lld%lld" , &a , &b);
				Virus_Fusion(a , b);
				break;
			case 6:
				scanf("%lld" , &k);
				Query_Computer_Status(k);
				break;
			case 7:
				Revert();
				//printf("7\n");
				break;
		}
		/*
		if(type == 4 || type == 7)
			printf("V[%d].num = %lld\n" , 1960 , V[1960].num);
		*/
	}
	return 0;
}


