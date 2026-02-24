#include <stdio.h>
#include <stdint.h>

int main() {
	int number;
	printf("EvenOdd Test Target : ");
	scanf("%d",&number);

	if (number & 1){
		printf("This number is Odd.");
	} else {
		printf("This number is Even.");
	}
}
