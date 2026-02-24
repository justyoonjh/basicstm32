
#include <stdio.h>
#include <stdint.h>

typedef struct{
	char data1;
	int data2;
	char data3;
	short data4;
}DATASET_t;

void DisplayText(DATASET_t *data);

DATASET_t data;

int main(void)
{


    data.data1 = 0x11;
    data.data2 = 0xFFFFAAAA;
    data.data3 = 0x55;
    data.data4 = 0xA5A5;

    DisplayText(&data);

    getchar();

    return 0;
}

void DisplayText(DATASET_t *data){
	printf("data1 : %X\n",data->data1);
	printf("data2 : %X\n",data->data2);
	printf("data3 : %X\n",data->data3);
	printf("data4 : %X\n",data->data4);
}
