#include "employee.h"
#include<string.h>
#include<stdio.h>
Employee* find(Employee *ptr1,Employee *ptr2){
    while(ptr1->boss!=ptr1&&ptr1->boss!=ptr2){
        ptr1 = ptr1->boss;
    }
    return ptr1->boss;
}
 
int relation(Employee *employee1, Employee *employee2) {
    Employee *ptr1 = employee1;
    Employee *ptr2 = employee2;
    Employee *boss1 = find(ptr1,ptr2);
    Employee *boss2 = find(ptr2,ptr1);
    if(boss1==ptr2)
        return 1;
    else if(boss2==ptr1)
        return 2;
    else if(boss1==boss2)
        return 3;
    return 4;
}

