#include <stdio.h>
#include <stdint.h>

int main() {
	uint32_t height;
	printf("Enter height of pyramid : ");
	scanf("%d", &height);

	for(uint32_t i = 1; i <= height ; i++){
		for(uint32_t j = i; j > 0 ; j--){
			printf("%d  ",j);
		}
		printf("\n");
	}
}
