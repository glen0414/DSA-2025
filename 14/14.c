#include<stdio.h>
#include<stdlib.h>
#define int long long
#define MQ 500010

typedef struct {
	int vi;
	int diff;
	int damage;
	int size;
	int p;
	int rank;
}Computer;

typedef struct {
	int hurt;
	int num;
	int diff;
	int p;
	int r;
	int rank;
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
		C[i].damage = C[i].diff = 0;
		C[i].size = 1;
		C[i].rank = 1;

		V[i].diff = 0;
		V[i].hurt = 0;
		V[i].num = 1;
		V[i].p = i;
		V[i].r = 1;
		V[i].rank = 1;
	}
}

int FindSet_C(int x){
	if(x != C[x].p)
		return FindSet_C(C[x].p);
	return C[x].p;
}

int FindSet_V(int x){
	if(x != V[x].p)
		return FindSet_V(V[x].p);
	return V[x].p;
}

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
	int damage_vu = 0 , i = C[u].vi;
	int damage_vv = 0 , j = C[v].vi;
	while(V[i].p != i){
		damage_vu += V[i].hurt - V[i].diff;
		i = V[i].p;
	}
	damage_vu += V[i].hurt;
	while(V[j].p != j){
		damage_vv += V[j].hurt - V[j].diff;
		j = V[j].p;
	}
	damage_vv += V[j].hurt;
	modify(&C[u].damage , C[u].damage + damage_vu);
	modify(&C[v].damage , C[v].damage + damage_vv);

	if(C[u].rank <= C[v].rank){
		if(C[u].rank == C[v].rank)
			modify(&C[v].rank , C[v].rank + 1);
		if(vu == vv){
			modify(&C[u].p , v);
			modify(&C[v].vi , vu);
			modify(&C[v].size , C[v].size + C[u].size);
			modify(&C[u].size , 0);
			modify(&C[u].diff , C[v].damage);
			modify(&C[v].damage , C[v].damage - V[vu].hurt);
			op_count++;
			return;
		}
	
		if(V[vu].r >= V[vv].r){
			modify(&C[v].vi , vu);
			modify(&C[u].diff , C[v].damage);
			modify(&C[v].damage , C[v].damage - V[vu].hurt);

			modify(&V[vu].num , V[vu].num + C[v].size);
			modify(&V[vv].num , V[vv].num - C[v].size);
		}
		else{
			modify(&C[v].vi , vv);
			modify(&C[u].diff , C[v].damage);
			modify(&C[v].damage , C[v].damage - V[vv].hurt);

			modify(&V[vv].num , V[vv].num + C[u].size);
			modify(&V[vu].num , V[vu].num - C[u].size);
		}
		modify(&C[u].p , v);
		modify(&C[v].size , C[v].size + C[u].size);
		modify(&C[u].size , 0);
	}
	else{
		if(vu == vv){
			modify(&C[v].p , u);
			modify(&C[u].vi , vu);
			modify(&C[u].size , C[u].size + C[v].size);
			modify(&C[v].size , 0);
			modify(&C[v].diff , C[u].damage);
			modify(&C[u].damage , C[u].damage - V[vu].hurt);
			op_count++;
			return;
		}
                
                if(V[vu].r >= V[vv].r){
                        modify(&C[u].vi , vu);
                        modify(&C[v].diff , C[u].damage);
			modify(&C[u].damage , C[u].damage - V[vu].hurt);

                        modify(&V[vu].num , V[vu].num + C[v].size);
                        modify(&V[vv].num , V[vv].num - C[v].size);
                }
                else{
                        modify(&C[u].vi , vv);
                        modify(&C[v].diff , C[u].damage);
                        modify(&C[u].damage , C[u].damage - V[vv].hurt);

                        modify(&V[vv].num , V[vv].num + C[u].size);
                        modify(&V[vu].num , V[vu].num - C[u].size);
                }
                modify(&C[v].p , u);
                modify(&C[u].size , C[u].size + C[v].size);
                modify(&C[v].size , 0);
        }

	op_count++;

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
	modify(&V[tr].hurt , V[tr].hurt + V[tr].r);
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

	int damage_s = 0 , i = s;
	while(V[i].p != i){
		damage_s += V[i].hurt - V[i].diff;
		i = V[i].p;
	}
	damage_s += V[i].hurt;
	
	modify(&cur_id[k] , total);
	modify(&C[total].vi , s);
	modify(&C[total].damage , -damage_s);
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

	if(V[ar].rank <= V[br].rank){
		if(V[ar].rank == V[br].rank)
			modify(&V[br].rank , V[br].rank + 1);
		modify(&V[ar].p , br);
		modify(&V[br].r , V[br].r + V[ar].r);
		modify(&V[ar].diff , V[br].hurt);
	
		modify(&V[br].num , V[br].num + V[ar].num);
		modify(&V[ar].num , 0);
	}
	else{
		modify(&V[br].p , ar);
		modify(&V[ar].r , V[ar].r + V[br].r);
		modify(&V[br].diff , V[ar].hurt);

		modify(&V[ar].num , V[ar].num + V[br].num);
		modify(&V[br].num , 0);
	}
	op_count++;
}

void Query_Computer_Status(int k){
	int kp = cur_id[k];
	int kr = FindSet_C(kp);
	int v = C[kr].vi;
	int vr = FindSet_V(v);
	int num = V[vr].num;
	int level = V[vr].r;
	int damage = 0 , i = kp , j = v;
	while(C[i].p != i){
		//printf("C[%lld].damage = %lld , C[%lld].diff = %lld\n" , i , C[i].damage , i , C[i].diff);
		damage += C[i].damage - C[i].diff;
		i = C[i].p;
	}
	//printf("C[%lld].damage = %lld , C[%lld].diff = %lld\n" , i , C[i].damage , i , C[i].diff);
	damage += C[i].damage;
	while(V[j].p != j){
		//printf("V[%lld].hurt = %lld , V[%lld],diff = %lld\n" , j , V[j].hurt , j , V[j].diff);
		damage += V[j].hurt - V[j].diff;
		j = V[j].p;
	}
	//printf("V[%lld].hurt = %lld , V[%lld],diff = %lld\n" , j , V[j].hurt , j , V[j].diff);
	damage += V[j].hurt;
	
	//printf("v = %lld , kr = %lld , vr = %lld , kp = %lld\n" , v , kr , vr , kp);
	printf("%lld %lld %lld\n" , damage , level , num);
}

void Revert(void){
	if(op_count == 0)
		return;
	op_count--;
	int size = hist_size[op_count];
	for(int i = 0 ; i < size ; i++){
		st.size--;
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
		//printf("C[%lld].damage = %lld\n" , cur_id[9] , C[cur_id[9]].damage);
	}
	return 0;
}


