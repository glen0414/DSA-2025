#include<stdio.h>
#include<stdbool.h>
#include<string.h>
#include<ctype.h>
int main(void){
    int food_n;
    scanf("%d",&food_n);
    char food[food_n][65];
    char ingredients[food_n][10][65];
    int number[food_n];
    int index = 0;
    for(int i = 0;i<food_n;i++){
        scanf("%s",food[i]);
        int n;
        scanf("%d",&n);
        number[i] = n;
        for(int j = 0;j<n;j++){
            scanf("%s",ingredients[i][j]);
        }
    }
    int compare_n;
    scanf("%d",&compare_n);
    char s1[65];
    char s2[65];
    for(int i = 0;i<compare_n;i++){
        scanf("%s",s1);
        scanf("%s",s2);
        int index1 = 0;
        int index2 = 0;
        for(int j = 0;j<food_n;j++){
            if(!strcmp(s1,food[j])){
                index1 = j;
            }
            if(!strcmp(s2,food[j])){
                index2 = j;
            }
        }
        bool verdict = true;
        char answer[number[index1]][65];
        int count = 0;
        for(int j = 0;j<number[index1];j++){
            for(int k = 0;k<number[index2];k++){
                if(!strcmp(ingredients[index1][j],ingredients[index2][k])){
                    strcpy(answer[count],ingredients[index1][j]);
                    count++;
                    verdict = false;
                }
            }
        }
        for(int j = count;j>=0;j--){
            for(int k = 0;k<j-1;k++){
                if(strcmp(answer[k],answer[k+1])>0){
                    char temp[65];
                    strcpy(temp,answer[k]);
                    strcpy(answer[k],answer[k+1]);
                    strcpy(answer[k+1],temp);
                }
            }
        }
        for(int j = 0;j<count-1;j++){
            printf("%s ",answer[j]);
        }
        if(!verdict)
            printf("%s",answer[count-1]);
        if(verdict)
            printf("nothing");
        printf("\n");
    }
    return 0;
}
