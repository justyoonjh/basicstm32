#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>

void wait_for_user_input(void);

int main(){
	float Aage, Bage;
	printf("Enter first number(integer) : ");

	if(scanf("%f",&Aage) == 0){
		printf("invaild input! Exiting ..\n");
		wait_for_user_input();
		return 0;
	}

	printf("Enter Second number(integer) : ");

	if(scanf("%f",&Bage) == 0){
			printf("invaild input! Exiting ..\n");
			wait_for_user_input();
			return 0;
		}

	int Aintage, Bintage;

	Aintage = Aage;
	Bintage = Bage;

	if ((Aintage != Aage) || (Bintage != Bage)){
		printf("Warning! comparing only integer part.\n");
	}

	if (Aintage > Bintage){
		printf("A is older than B");
	}
	else {
		if (Bintage > Aintage){
			printf("B is older than A");
		}
		else{
			printf("Both is same age.");
		}
	}
}

void wait_for_user_input(void){
	printf("Press Enter key to exit this application.");

	while(getchar() != '\n'){

	}
	getchar();
}
