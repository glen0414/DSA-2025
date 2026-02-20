#include<stdio.h>
#include<stdbool.h>
#include<stdint.h>
#include<math.h>
int find(unsigned long long id , unsigned long long bookshelf){
	unsigned long long temp = 255;
    for(int i = 0 ; i < 8 ; i++ , bookshelf = bookshelf >> 8){
        unsigned long long test = (temp & bookshelf);
        if(test == id)
            return i;
    }
    return -1;
}
 
void initialize(unsigned long long *left , unsigned long long *right , int pos){
    *left = 0;
    *left = ~*left;
    *right = 0;
    unsigned long long temp = 255;
    for(int i = 0 ; i < pos ; i++ , temp = temp << 8)
        *right |= temp;
    *left ^= *right;
    *left = *left << 8;
    return;
}
 
 
 
int main(void){
    unsigned long long bookshelf = 0;
    int N;
    scanf("%d" , &N);
    for(int i = 0 ; i < N ; i++){
        int command;
        scanf("%d" , &command);
        if(command == 1){
            unsigned long long id;
            scanf("%llu" , &id);
            int pos = find(id , bookshelf);
            #ifdef debug
            printf("pos = %d\n" , pos);
            #endif
            if(pos == -1){
                bookshelf = bookshelf << 8;
                bookshelf |= id;
            }
            else{
                unsigned long long left , right;
                initialize(&left , &right , pos);
                left &= bookshelf;
                right &= bookshelf;
                right = right << 8;
                bookshelf = 0;
                bookshelf |= left;
                bookshelf |= right;
                bookshelf |= id;
            }
        }
        else{
            int type;
            scanf("%d" , &type);
            if(type == 1)
                printf("%llu\n" , bookshelf);
            else{
                for(int i = 7 ; i >= 0 ; i--){
                    unsigned long long temp = 255;
                    temp = temp << (i * 8);
                    temp &= bookshelf;
                    temp = temp >> (i*8);
                    printf("%llu%c" , temp , (i==0)?'\n':' ');
                }
            }
        }
    }
    return 0;
}
