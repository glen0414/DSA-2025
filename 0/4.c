#include<stdio.h>
#include<stdbool.h>
#include<string.h>
#include<ctype.h>
#include<math.h>
int main(void){
    char command[10];
    scanf("%s",command);
    if(command==EOF){
        printf("0");
        return 0;
    }
    char direction[10];
    scanf("%s",direction);
    char x[2];
    scanf("%s",x);
    char *result = (char*)malloc(sizeof(char)*2);
    result[0] = x[0];
    result[1] = '\0';
    while(scanf("%s",command)!=EOF){
        if((int)command[0]==48)
            break;
        int len = strlen(result);
        if(!strcmp(command,"insert")){
            scanf("%s",direction);
            if(!strcmp(direction,"left")){
                scanf("%s",x);
                char *temp = (char*)malloc(sizeof(char)*(len+1));
                strcpy(temp,result);
                free(result);
                result = (char*)malloc(sizeof(char)*(len+2));
                strcpy(&result[1],temp);
                result[0] = x[0];
                result[len+1] = '\0';
                free(temp);
            }
            else if(!strcmp(direction,"right")){
                scanf("%s",x);
                char *temp = (char*)malloc(sizeof(char)*(len+1));
                strcpy(temp,result);
                free(result);
                result = (char*)malloc(sizeof(char)*(len+2));
                strcpy(result,temp);
                result[len] = x[0];
                result[len+1] = '\0';
                free(temp);
            }
            else{
                int i = 0;
                for(int j = 0;j<strlen(direction);j++){
                    i += ((int)direction[j]-48)*pow(10,strlen(direction)-j-1);
                }
                scanf("%s",x);
                char *temp = (char*)malloc(sizeof(char)*(len+1));
                strcpy(temp,result);
                free(result);
                result = (char*)malloc(sizeof(char)*(len+2));
                strncpy(&result[0],temp,i-1);
                result[i-1] = x[0];
                result[i] = '\0';
                if(len-i+1>0)
                    strncat(result,&temp[i-1],len-i+1);
                result[len+1] = '\0';
                free(temp);
            }
        }
 
        else{
            scanf("%s",direction);
            if(!strcmp(direction,"left")){
                char *temp = (char*)malloc(sizeof(char)*(len+1));
                strcpy(temp,result);
                free(result);
                result = (char*)malloc(sizeof(char)*(len));
                strncpy(result,&temp[1],len-1);
                result[len-1] = '\0';
                free(temp);
            }
            else if(!strcmp(direction,"right")){
                char *temp = (char*)malloc(sizeof(char)*(len+1));
                strcpy(temp,result);
                free(result);
                result = (char*)malloc(sizeof(char)*(len));
                strncpy(result,temp,len-1);
                result[len-1] = '\0';
                free(temp);
            }
            else{
                int i = 0;
                for(int j = 0;j<strlen(direction);j++){
                    i += ((int)direction[j]-48)*pow(10,strlen(direction)-j-1);
                }
                char *temp = (char*)malloc(sizeof(char)*(len+1));
                strcpy(temp,result);
                free(result);
                result = (char*)malloc(sizeof(char)*(len));
                strncpy(result,temp,i-1);
                result[i-1] = '\0';
                strncat(result,&temp[i],len-i);
                result[len-1] = '\0';
                free(temp);
            }
        }
    }
    char character = result[0];
    int max = 0;
    int index = 0;
    int len = strlen(result);
    for(int i = 0;i<len;i++){
        if(result[i]==character)
            index++;
        else{
            if(index>max){
                max = index;
            }
            character = result[i];
            index = 1;
        }
    }
    if(index>max){
        max = index;
    }
    character = result[0];
    index = 0;
    for(int i = 0;i<len;i++){
        if(result[i]==character)
            index++;
        else{
            if(index==max){
                printf("%c ",result[i-1]);
            }
            character = result[i];
            index = 1;
        }
    }
    if(index==max&&len!=0){
        printf("%c ",result[len-1]);
    }
    printf("%d",max);
    return 0;
}
