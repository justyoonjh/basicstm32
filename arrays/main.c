#include <stdio.h>
#include <stdint.h>

int main(void){

	uint8_t somedata[10] = {0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff};

	for(uint32_t i = 0; i < 10; i++){
		somedata[i] = i;
	}
	uint32_t nItems = sizeof(somedata) / sizeof(uint8_t);
	array_display((somedata+2), nItems-2);

	return 0;
}


void array_display(uint8_t  const* pArray, uint32_t nItems ){

	for(uint32_t i = 0 ; i <nItems ; i++){
	printf("%x\t",(*pArray + 1));
	}
}
