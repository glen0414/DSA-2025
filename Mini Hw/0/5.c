#include<stdio.h>
#include<stdbool.h>
#define max_people 64
 
bool cmp(bool choosed[] , bool res[] , int n){
    for(int i = 0 ; i < n ; i++){
        if(choosed[i] == true && res[i] == false)
            return true;
        else if(choosed[i] == false && res[i] == true)
            return false;
    }
}
 
 
 
void subset(int data[][2] , bool choosed[max_people] , int index , int num , int n , int m , int *min , bool res[max_people]){
    if(num > *min)
        return;
    if(index == m){
        #ifdef debug
        printf("num = %d , min = %d\n" , num , *min);
        #endif
        if(num < *min || (num == *min && cmp(choosed , res , n))){
            *min = num;
            for(int i = 0 ; i < n ; i++)
                res[i] = choosed[i];
        }
        return;
    }
    int a = data[index][0] , b = data[index][1];
    if(choosed[a] || choosed[b]){
        subset(data , choosed , index + 1 , num , n , m , min , res);
        return;
    }
    else{
        choosed[a] = true;
        subset(data , choosed , index + 1 , num + 1 , n , m , min , res);
        choosed[a] = false;
        choosed[b] = true;
        subset(data , choosed , index + 1 , num + 1 , n , m , min , res);
        choosed[b] = false;
    }
    return;
}
 
 
int main(void){
    int n , m;
    scanf("%d%d" , &n , &m);
    int data [max_people * max_people][2];
    for(int i = 0 ; i < m ; i++)
        scanf("%d%d" , &data[i][0] , &data[i][1]);
    bool choosed[max_people] , res[max_people];
    //initialize
    for(int i = 0 ; i < max_people ; i++)
        choosed[i] = res[i] = false;
    int min = max_people + 1;
    subset(data , choosed , 0 , 0 , n , m , &min , res);
    for(int i = 0 ; i < n ; i++){
        if(res[i])
            printf("%d\n" , i);
    }
    return 0;
}
