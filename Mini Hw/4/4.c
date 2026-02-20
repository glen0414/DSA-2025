#include<stdio.h>
#include<string.h>
#include<stdlib.h>
typedef struct linklist{
    char c;
    struct linklist *next;
}linklist;
 
void print_all(linklist *head){
    linklist *ptr = head;
        printf("\n");
        while(ptr != NULL){
                printf("%c" , ptr->c);
                ptr = ptr->next;
        }
    return;
}
 
linklist* gennode(char data){
    linklist *node = (linklist*)malloc(sizeof(linklist));
    node->c = data;
    node->next = NULL;
    return node;
}
 
linklist* insert_left(linklist *head , char x){
    if(head == NULL)
        return gennode(x);
    linklist *node = gennode(x);
    node->next = head;
    return node;
}
 
linklist* insert_right(linklist *head , char x){
    if(head == NULL)
        return gennode(x);
    linklist *node = gennode(x);
    node->next = NULL;
    linklist *ptr = head;
    while(ptr->next != NULL)
        ptr = ptr->next;
    ptr->next = node;
    return head;
}
 
linklist* insert_k(linklist* head , char x , int k){
    if(head == NULL)
        return gennode(x);
    if(k == 1)
        return insert_left(head , x);
    linklist *node = gennode(x);
    int index = 1;
    linklist *ptr = head;
    while(index != k - 1){
        ptr = ptr->next;
        index++;
    }
    linklist *temp = ptr->next;
    ptr->next = node;
    node->next = temp;
    return head;
}
 
linklist* delete_left(linklist* head){
    linklist *node = head->next;
    free(head);
    return node;
}
 
linklist* delete_right(linklist* head){
    if(head->next == NULL){
        free(head);
        return NULL;
    }
    linklist *ptr = head;
    linklist *pre;
    while(ptr->next!=NULL){
        pre = ptr;
        ptr = ptr->next;
    }
    pre->next = NULL;
    free(ptr);
    return head;
}
 
linklist* delete_k(linklist *head , int k){
    if(k == 1)
        return delete_left(head);
    else if(head->next == NULL){
        free(head);
        return NULL;
    }
    linklist *ptr = head->next;
    linklist *pre = head;
    int index = 1;
    while(index != k - 1){
        index++;
        pre = ptr;
        ptr = ptr->next;
    }
    pre->next = ptr->next;
    free(ptr);
    return head;
}
 
int convert_k(char dir[10]){
    int len = strlen(dir);
    int k = 0;
    int pow = 1;
    for(int i = len - 1 ; i >= 0 ; i-- , pow *= 10)
        k += (dir[i] - '0') * pow;
 
    return k;
}
 
 
 
int main(void){
    linklist *head = NULL;
    char command[10] , dir[10];
    char x , space;
    while(scanf("%s" , command) != EOF){
        #ifdef test
        if(strcmp(command , "exit") == 0)
            break;
        #endif
 
        if(strcmp(command , "insert") == 0){
            scanf("%s%c%c" , dir , &space , &x);
            if(strcmp(dir , "right") == 0)
                head = insert_right(head , x);
            else if(strcmp(dir , "left") == 0)
                head = insert_left(head , x);
            else{
                int k = convert_k(dir);
                head = insert_k(head , x , k);
            }
 
        }
        else{
            scanf("%s" , dir);
            if(strcmp(dir , "left") == 0)
                head = delete_left(head);
            else if(strcmp(dir , "right") == 0)
                head = delete_right(head);
            else{
                int k = convert_k(dir);
                head = delete_k(head , k);
            }
        }
    }
 
 
    int count = 1 , max = 0;
    linklist *ptr = NULL;
    char pre;
    if(head != NULL){
        pre = head->c;
        ptr = head->next;
    }
    while(ptr != NULL){
        if(ptr->c == pre)
            count++;
        else{
            if(count > max)
                max = count;
            count = 1;
            pre = ptr->c;
        }
        ptr = ptr->next;
    }
    if(count > max && head != NULL)
        max = count;
 
    count = 1;
    if(head != NULL){
        pre = head->c;
        ptr = head->next;
    }
    while(ptr != NULL){
        if(ptr->c == pre)
            count++;
        else{
            if(count == max)
                printf("%c " , pre);
            count = 1;
            pre = ptr->c;
        }
        ptr = ptr->next;
    }
    if(count == max)
        printf("%c " , pre);
    printf("%d" , max);
 
    #ifdef print
    print_all(head);
    #endif
 
    return 0;
}
