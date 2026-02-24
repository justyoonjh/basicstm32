#include <stdio.h>
#include <stdint.h>

struct DataSet{
	char data1;
	int data2;
	char data3;
	short data4;
};

int main() {
	struct DataSet number1 = {
			0x11,
			0xFFFFEEEE,
			0x22,
			0xABCD
	};

	uint8_t *ptr;

	ptr = (uint8_t*)&number1; //struct DataSet

	uint32_t totalSize = sizeof(struct DataSet);

	printf("Memory address        content\n");
	printf("======================================\n");

	for(uint32_t i = 0;i < totalSize; i++){
		printf("%p        %X\n", ptr, *ptr);
		ptr++;
	}


	printf("Total Memory consumed by this struct variable = %u\n",sizeof(struct DataSet));
	getchar();

}
