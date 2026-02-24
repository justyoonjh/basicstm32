#include <stdio.h>
#include <stdint.h>

union address{
	uint16_t shortaddr;
	uint32_t longaddr;
};

int main(void){

	union address addr;
	addr.shortaddr = 0xABCD;
	addr.longaddr = 0xEEEEAAAA;

	printf("short addr = %#X\n",addr.shortaddr);
	printf("long addr = %#X\n",addr.longaddr);
	return 0;
}
