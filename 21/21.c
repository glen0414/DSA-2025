#include<stdio.h>
#include<stdbool.h>
#include<string.h>
#include<ctype.h>
#include<stdlib.h>
#define maxlen 4010

struct data{
	long long opd;
	char opr;
};

struct data postfix[maxlen];
long long size_of_postfix = 0;

bool priority(char S , char token){
	if(S == '(')
		return false;
	else if(token == '+' || token == '-')
		return true;
	else{
		if(S == '*' || S == '/' || S == '%')
			return true;
	}
	return false;
}

void Infix_to_Postfix(char *string){
	char stack[maxlen];
	long long size_of_stack = 0;
	size_of_postfix = 0;
	while(*string != '\0'){
		if(isdigit(*string)){
			char *end;
			postfix[size_of_postfix].opd = strtoll(string , &end , 10);
			postfix[size_of_postfix++].opr = '@';
			string = end;
		}
		else{
			if(*string == '(')
				stack[size_of_stack++] = *string;
			else if(*string == ')'){
				while(size_of_stack != 0 && stack[size_of_stack-1] != '(')
					postfix[size_of_postfix++].opr = stack[--size_of_stack];
				size_of_stack--;//skip (
			}
			else{
				while(size_of_stack != 0 && priority(stack[size_of_stack-1] , *string))
					postfix[size_of_postfix++].opr = stack[--size_of_stack];
				stack[size_of_stack++] = *string;
			}
			string++;
		}
	}
	while(size_of_stack != 0)
		postfix[size_of_postfix++].opr = stack[--size_of_stack];
	return;
}

long long calculate(long long n1 , char opr , long long n2){
	if(opr == '+')
		return n1 + n2;
	else if(opr == '-')
		return n1 - n2;
	else if(opr == '*')
		return n1 * n2;
	else if(opr == '/')
		return n1 / n2;
	else
		return n1 % n2;
}

long long Postfix_Eval(void){
	long long stack[maxlen];
	long long size_of_stack = 0;
	for(int i = 0 ; i < size_of_postfix ; i++){
		if(postfix[i].opr == '@')
			stack[size_of_stack++] = postfix[i].opd;
		else{
			long long n2 = stack[--size_of_stack];
			long long n1 = stack[--size_of_stack];
			stack[size_of_stack++] = calculate(n1 , postfix[i].opr , n2);
		
		}
	}
	return stack[--size_of_stack];
}


int main(void){
	for(int i = 0 ; i < 3 ; i++){
		char string[maxlen];
		scanf("%s" , string);
		Infix_to_Postfix(&string[0]);
		long long value = Postfix_Eval();
		for(int j = 0 ; j < size_of_postfix ; j++){
			if(postfix[j].opr == '@')
				printf("%lld" , postfix[j].opd);
			else
				printf("%c" , postfix[j].opr);
		}
		printf("=%lld\n" , value);
	}
	return 0;
}
