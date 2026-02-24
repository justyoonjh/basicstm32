#include <stdio.h>
#include <stdint.h>

int main(){

	struct Carmodel{
		int Carnumber;
		int CarType;
		uint32_t CarPrice;
	};
	struct Carmodel Tesla_X = {
			.Carnumber = 2024,
			.CarType = 3,
			.CarPrice = 30000
	};
	printf("Size of struct carModel is %u\n",sizeof(struct Carmodel));
}
