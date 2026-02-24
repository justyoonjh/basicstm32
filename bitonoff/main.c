#include <stdio.h>
#include <stdint.h>

int main(void)
{
	int32_t num1, output;
	printf("Test1 target : ");
	scanf("%d",&num1);

	output = num1 | (1 << 4) | (1 << 7);
	printf("Test1 : [input] [output] -> 0x%x 0x%x\n",num1,output);

	int32_t num2, output2;
	printf("Test2 target : ");
	scanf("%d",&num2);

	output2 = num2 & ~(1 << 4) & ~(1 << 5) & ~(1 << 6);
	printf("Test2 : [input] [output] -> 0x%x 0x%x\n",num2,output2);
}
