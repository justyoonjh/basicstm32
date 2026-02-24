#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>

int main(){
	int32_t num1, num2;
	printf("Enter 2 numbers(give space between 2 numbers) : ");
	scanf("%d %d",&num1,&num2);

	printf("AND(&) : %d\n", (num1 & num2));
	printf("OR(|) : %d\n", (num1 | num2));
	printf("XOR(^) : %d\n", (num1 ^ num2));
	printf("NOT(~) : %d\n", (~num1));


}
