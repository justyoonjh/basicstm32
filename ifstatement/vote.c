#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>



int main(){
	int age = 0;
	scanf("%d", &age);
	if ( age >= 18 ){
		printf("You can vote.\n");
	} else {
		printf("You can't vote.\n");
	}
}
