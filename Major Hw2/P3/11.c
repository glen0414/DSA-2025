#include<stdio.h>
#include<math.h>
int length = 0;

struct job{
	int ID;
	int priority;
};

void PUSH_DOWN(struct job heap[] , int i);
void PUSH_UP(struct job heap[] , int i);

void swap(struct job *a , struct job *b){
	struct job temp = *a;
	*a = *b;
	*b = temp;
	return;
}

int smallest(struct job heap[] , int i){
	int min = 2*i;
	if(2*i+1 <= length)
		min = (heap[min].priority < heap[2*i+1].priority)?min:2*i+1;
	if(2*2*i <= length)
		min = (heap[min].priority < heap[2*2*i].priority)?min:2*2*i;
	if(2*2*i+1 <= length)
		min = (heap[min].priority < heap[2*2*i+1].priority)?min:2*2*i+1;
	if(2*(2*i+1) <= length)
		min = (heap[min].priority < heap[2*(2*i+1)].priority)?min:2*(2*i+1);
	if(2*(2*i+1)+1 <= length)
		min = (heap[min].priority < heap[2*(2*i+1)+1].priority)?min:2*(2*i+1)+1;
	return min;
}

int largest(struct job heap[] , int i){
        int max = 2*i;
        if(2*i+1 <= length)
                max = (heap[max].priority > heap[2*i+1].priority)?max:2*i+1;
        if(2*2*i <= length)
                max = (heap[max].priority > heap[2*2*i].priority)?max:2*2*i;
        if(2*2*i+1 <= length)
                max = (heap[max].priority > heap[2*2*i+1].priority)?max:2*2*i+1;
        if(2*(2*i+1) <= length)
                max = (heap[max].priority > heap[2*(2*i+1)].priority)?max:2*(2*i+1);
        if(2*(2*i+1)+1 <= length)
                max = (heap[max].priority > heap[2*(2*i+1)+1].priority)?max:2*(2*i+1)+1;
        return max;
}


void PUSH_DOWN_MIN(struct job heap[] , int i){
	if( i*2 <= length){
		int m = smallest(heap , i);
		if(m > 2*i+1){
			if(heap[m].priority < heap[i].priority){
				swap(&heap[m] , &heap[i]);
				if(heap[m].priority > heap[m/2].priority)
					swap(&heap[m] , &heap[m/2]);
				PUSH_DOWN(heap , m);
			}
		}
		else if(heap[m].priority < heap[i].priority)
			swap(&heap[m] , &heap[i]);
	}
	return;
}


void PUSH_DOWN_MAX(struct job heap[] , int i){
	if(i*2 <= length){
		int m = largest(heap , i);
		if(m > 2*i+1){
			if(heap[m].priority > heap[i].priority){
				swap(&heap[m] , &heap[i]);
				if(heap[m].priority < heap[m/2].priority)
					swap(&heap[m] , &heap[m/2]);
				PUSH_DOWN(heap , m);
			}
		}
		else if(heap[m].priority > heap[i].priority)
			swap(&heap[m] , &heap[i]);
	}
	return;
}


void PUSH_DOWN(struct job heap[] , int i){
	int level = (int)floor(log2(i));
	if(level % 2 == 0)
		PUSH_DOWN_MIN(heap , i);
	else
		PUSH_DOWN_MAX(heap , i);
	return;
}

void PUSH_UP_MIN(struct job heap[] , int i){
	if(i/4 > 0 && heap[i].priority < heap[i/4].priority){
		swap(&heap[i] , &heap[i/4]);
		PUSH_UP_MIN(heap , i/4);
	}
	return;
}

void PUSH_UP_MAX(struct job heap[] , int i){
	if(i/4 > 0 && heap[i].priority > heap[i/4].priority){
		swap(&heap[i] , &heap[i/4]);
		PUSH_UP_MAX(heap , i/4);
	}
	return;
}

void PUSH_UP(struct job heap[] , int i){
	int level = (int)floor(log2(i));
	if(i != 1){
		if(level % 2 == 0){
			if(heap[i].priority > heap[i/2].priority){
				swap(&heap[i] , &heap[i/2]);
				PUSH_UP_MAX(heap , i/2);
			}
			else
				PUSH_UP_MIN(heap , i);
		}
		else{
			if(heap[i].priority < heap[i/2].priority){
				swap(&heap[i] , &heap[i/2]);
				PUSH_UP_MIN(heap , i/2);
			}
			else
				PUSH_UP_MAX(heap , i);
		}
	}
	return;
}

void Remove_Max(struct job heap[]){
	int max;
	if(length == 1)
		max = 1;
	else if(length <= 2)
		max = 2;
	else
		max = (heap[2].priority > heap[3].priority)?2:3;
	printf("job %d with priority %d completed\n" , heap[max].ID , heap[max].priority);
	heap[max] = heap[length];
	length--;
	PUSH_DOWN(heap , max);
	return;
}

void Remove_Min(struct job heap[]){
	printf("job %d with priority %d dropped\n" , heap[1].ID , heap[1].priority);
	heap[1] = heap[length];
	length--;
	PUSH_DOWN(heap , 1);
	return;
}

int main(void){
	int N;
	scanf("%d" , &N);
	struct job heap[N+1];
	for(int i = 0 ; i < N ; i++){
		int type;
		scanf("%d" , &type);
		switch(type){
			case 1:
				int ID , priority;
				scanf("%d%d" , &ID , &priority);
				length++;
				printf("%d jobs waiting\n" , length);
				int i = length;
				heap[i].ID = ID;
				heap[i].priority = priority;
				PUSH_UP(heap , i);
				break;
			case 2:
				if(length <= 0)
					printf("no job in queue\n");
				else
					Remove_Max(heap);
				break;
			case 3:
				if(length <= 0)
					printf("no job in queue\n");
				else
					Remove_Min(heap);
				break;
		}
		#ifdef debug
		for(int i = 0 ; i < length ; i++)
			printf("heap[%d].id = %d , heap[%d].priorith = %d | " , i+1 , heap[i+1].ID , i+1 , heap[i+1].priority);
		printf("\n\n");
		#endif
	}
	return 0;
}











