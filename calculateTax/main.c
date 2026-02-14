#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>

int main() {
	float income;
	printf("Enter your total income(Integer) : ");
	scanf("%f",&income);

	int Intincome;
	Intincome = income;

	printf("Tax payable : $");

	if (Intincome < 9526){
		printf("0\n");
	}
	else if ((Intincome >= 9526) && (Intincome < 38701)){
		printf("%f\n", Intincome*0.12);
	}
	else if ((Intincome >= 38701) && (Intincome < 82501)){
		printf("%f\n", Intincome*0.22);
	}
	else if (Intincome >= 82501){
		printf("%f\n", Intincome*0.32+1000);
	}
}
