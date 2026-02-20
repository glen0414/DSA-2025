#include<stdio.h>
#include<stdbool.h>
#define n_max 10
#define m_max 256
 
void input(char name[][65] , int pos[][m_max * m_max + 1] , int n , int m , int res[]){
    for(int i = 0 ; i < n ; i++){
        scanf("%s", name[i]);
        for(int j = 0 ; j < m ; j++){
            for(int k = 0 ; k < m ; k++){
                int temp;
                scanf("%d" , &temp);
                pos[i][temp] = j * m + k;
            }
        }
    }
    for(int i = 0 ; i < m * m ; i++)
        scanf("%d" , &res[i]);
    return;
}
 
int main(void){
    int n , m , call;
    scanf("%d%d" , &n , &m);
    int  pos[n_max][m_max * m_max + 1];
    char name[n_max][65];
    int res[m_max * m_max];
    input(name , pos , n , m , res);
    int row[n_max][m_max] = {0} , col[n_max][m_max] = {0} ;
           int dia[n_max] = {0} , anti[n_max] = {0};
    bool first = true , bingo = false;
    for(int i = 0 ; i < m * m && !bingo ; i++){
        for(int j = 0 ; j < n ; j++){
            int r = pos[j][res[i]] / m;
            int c = pos[j][res[i]] % m;
            row[j][r]++;
            col[j][c]++;
            if(r == c)
                dia[j]++;
            if(r == m - 1 - c)
                anti[j]++;
            if(row[j][r] == m || col[j][c] == m || dia[j] == m || anti[j] == m){
                if(first){
                    printf("%d" , res[i]);
                    first = false;
                }
                bingo = true;
                printf(" %s" , name[j]);
            }
        }
    }
    return 0;
}
