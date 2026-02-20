/*
 * struct node: value , sum_of_diamond(the sum of prefix and this node) , times_of_type3
 * global variable: data[] , global_times_of_type3 , size_of_data , sum_of_diamond
 * type1: adjust the lenth of data , initialize times_of_type3 of the node inserted by type1 = -global_times_of_type3
 * type2: do binary search       !!! when doing this part should notice times_of_type3 + global_times_of_type3
 * type3: global_times_of_type3++ , M-j+1 based on 1
 */

#include<stdio.h>
#include<stdlib.h>
#include<stdbool.h>
#define maxlen 1000010
#define int long long

struct node{
	long long value;
	long long sum_of_diamond;
	long long times_of_type3;
};

struct node *data;
long long M , T;
long long size_of_data = 0;
long long global_times_of_type3 = 0;

void type1(long long N , long long v){
	struct node temp;
	temp.value = v;
	temp.times_of_type3 = -global_times_of_type3;
	temp.sum_of_diamond = 0;
	long long count = 0;
	long long i = size_of_data - 1;
	long long j = data[i].sum_of_diamond;
	while(i >= 0){
		long long times = global_times_of_type3 + data[i].times_of_type3;
		long long min = data[i].value + ((M-j+1) * times);
		j -= ((i <= 0)?data[i].sum_of_diamond:(data[i].sum_of_diamond-data[i-1].sum_of_diamond));
		j++;
		long long max = data[i].value + ((M-j+1) * times);
		j--;
		//printf("max = %lld , min = %lld , v = %lld\n" , max , min , v);
		if(min > v){
			temp.sum_of_diamond = N + data[i].sum_of_diamond;
			data[size_of_data] = temp;
			size_of_data++;
			break;
		}
		else if(v > max){
			count += data[i].sum_of_diamond - ((i <= 0)?0:data[i-1].sum_of_diamond);
			size_of_data--;
		}
		else{
			if(times == 0){
				data[i].sum_of_diamond += N;
				break;
			}
			long long n = (v-min)/times + ((((v-min)%times)==0)?0:1);//the greatest element which is less than v
			count += n;
			data[i].sum_of_diamond -= n;
			temp.sum_of_diamond = N + data[i].sum_of_diamond;
			data[size_of_data] = temp;
			size_of_data++;
			break;
		}
		i--;
	}
	//edge case
	if(size_of_data <= 0){
		temp.sum_of_diamond = N;
		data[size_of_data] = temp;
		size_of_data = 1;
	}
	printf("%lld\n" , count);
	return;
}


void type2(long long p){
	long long l = 0 , r = size_of_data-1;
	long long count = 0;
	while(r >= l){
		long long m = (r + l)/2;
		long long times = global_times_of_type3 + data[m].times_of_type3;
		long long j_left = (m<=0)?1:data[m-1].sum_of_diamond+1;
		long long j_right = data[m].sum_of_diamond;
		long long max = data[m].value + (M - j_left + 1) * times;
		long long min = data[m].value + (M - j_right + 1) * times;
		//printf("max = %d min = %d\n" , max , min);
		if(p > max)
			r = m - 1;
		else if(p < min)
			l = m + 1;
		else if(min <= p && p <= max){
			if(times == 0)
				count = data[m].sum_of_diamond - ((m<=0)?0:data[m-1].sum_of_diamond);
			else
				count = 1;
			long long left_side = (m<=0)?-1:data[m-1].value + (M-(j_left-1)+1) * (global_times_of_type3 + data[m-1].times_of_type3);
			long long right_side = (m >= size_of_data-1)?-1:data[m+1].value + (M-(j_right+1)+1) * (global_times_of_type3 + data[m+1].times_of_type3);
			if(left_side == p){
				if(data[m-1].times_of_type3 + global_times_of_type3 == 0)
					count += data[m-1].sum_of_diamond - (m-1<=0)?0:data[m-2].sum_of_diamond;
				else
					count++;
			}
			if(right_side == p){
				if(data[m+1].times_of_type3 + global_times_of_type3 == 0)
					count += data[m+1].sum_of_diamond - data[m].sum_of_diamond;
				else
					count++;
			}
			break;
		}
	}
	printf("%lld\n" , count);
	return;
}

void type3(void){
	global_times_of_type3++;
	return;
}


int main(void){
	//initialize the arr
	data = (struct node*)malloc(sizeof(struct node) * maxlen);
	scanf("%lld%lld" , &T , &M);
	for(long long i = 0 ; i < T ; i++){
		long long type;
		scanf("%lld" , &type);
		switch(type){
			case 1:
				long long v , N;
				scanf("%lld%lld" , &N , &v);
				type1(N , v);
				break;
			case 2:
				long long p;
				scanf("%lld" , &p);
				type2(p);
				break;
			case 3:
				type3();
				break;
		}
	}
	return 0;
}
	





