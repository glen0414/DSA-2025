#include<stdio.h>
#include<stdbool.h>
#include<math.h>
#include<stdint.h>
int main(void){
    unsigned int x;
    unsigned long long int shelf = 0;
    while(scanf("%u",&x)!=EOF){
 
        bool test = true;
        unsigned long long int temp = 0;
        temp |= shelf;
 
        for(int i = 0;i<8;i++){
            uint8_t t = 255;
            t &= temp;
            if(t==x){
                test = false;
                if(i==0)
                    break;
                else{
 
                    unsigned long long right = powl(2,i*8) - 1;
                    unsigned long long left = powl(2,64) - 1;
                    left = left^right;
 
 
                    left = left<<8;
 
                    right &= shelf;
                    left &= shelf;
                    right = right<<8;
                    shelf = 0;
                    shelf |= right;
                    shelf |= left;
                    shelf |= x;
                    break;
                }
            }
            temp = temp>>8;
        }
        if(test){
            shelf = shelf<<8;
            shelf |= x;
        }
 
 
    }
 
    for(int i = 0;i<8;i++){
        unsigned long long int t_shelf = shelf;
        t_shelf = t_shelf>>8*(8-i-1);
        uint8_t temp = 0;
        temp |= t_shelf;
        printf("%u ",temp);
    }
    return 0;
}
