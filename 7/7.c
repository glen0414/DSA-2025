#include<stdio.h>
#include<stdbool.h>
#include<stdlib.h>
 
int dr[9] = {0,1,-1,0,1,-1,0,1,-1};
int dc[9] = {0,0,0,1,1,1,-1,-1,-1};
 
bool in (int row,int col){
    return (row>=0&&row<=8&&col>=0&&col<=8);
}
 
void place(int row,int col,int data[][9],int opd){
    for(int i = 0;i<9;i++){
        int new_row = row + dr[i];
        int new_col = col + dc[i];
        if(in(new_row,new_col)){
            data[new_row][new_col]+=opd;
        }
    }
    return ;
}
 
bool test(int row,int col,int data[][9]){
        for(int i = 0;i<9;i++){
                int new_row = row + dr[i];
                int new_col = col + dc[i];
                if(data[new_row][new_col]<0)
                        return false;
        }
        return true;
}
 
 
bool mine(int data[][9],int res[][9],int pos){
    int row = pos/9;
        int col = pos%9;
        bool judge;
    if(pos==81){
        if(test(row,col,data))
            return true;
        else
            return false;
    }
    if(in(row-1,col-1)){
        if(data[row-1][col-1]>1||!test(row,col,data))
            return false;
        else if(data[row-1][col-1]==0){
            judge = mine(data,res,pos+1);
            return judge;
        }
        else{
            res[row][col] = 1;
            place(row,col,data,-1);
            judge = mine(data,res,pos+1);
            if(!judge){
                res[row][col] = 0;
                place(row,col,data,1);
            }
            return judge;
        }
    }
    else{
        judge = mine(data,res,pos+1);
        if(!judge){
            res[row][col] = 1;
            place(row,col,data,-1);
            judge = mine(data,res,pos+1);
            if(!judge){
                res[row][col] = 0;
                place(row,col,data,1);
            }
            return judge;
        }
        return judge;
    }
}
 
int main(void){
    int data[9][9] = {0};
    int res[9][9] = {0};
    for(int i = 0;i<9;i++){
        for(int j = 0;j<9;j++){
            scanf("%d",&data[i][j]);
        }
    }
 
    bool test = mine(data,res,0);
    if(!test)
        printf("no solution\n");
    else{
        for(int i = 0;i<9;i++){
            for(int j = 0;j<9;j++){
                printf("%d%c",res[i][j],(j==8)?'\n':' ');
            }
        }
    }
    return 0;
}
