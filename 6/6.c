#include"6.h"
#include<stdio.h>
void prepare_array(int buffer[], int *array[], int row, int column[]){
    int *iptr = &buffer[0];
    for(int i = 0;i<row;i++){
        array[i] = iptr;
        iptr += column[i];
    }
    return;
}
