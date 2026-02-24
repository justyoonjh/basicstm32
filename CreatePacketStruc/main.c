#include <stdio.h>
#include <stdint.h>

typedef struct{
	short crc : 2;
	char status : 1;
	uint16_t payload : 12;
	int bat : 3;
	int sensor : 3;
	int long_addr : 8;
	short short_addr : 2;
	char addr_mode : 1;
}Packet;

int main(){
	uint32_t target;
	printf("Enter the 32bit packet value : ");
	scanf("%X",&target);

	Packet packet;

	packet.crc = (uint8_t)(target & 0x3);
	packet.status = ( (target >> 2) & 0x1 );
	packet.payload = ( (target >> 3) & 0xFFF );
	packet.bat = ( (target >> 15) & 0x7);
	packet.sensor = ( (target >> 18) & 0x7);
	packet.long_addr = ( (target >> 21) & 0xFF);
	packet.short_addr = ( (target >> 29) & 0x3);
	packet.addr_mode = ( (target >> 31) & 0x1);

	printf("crc             :%x\n",packet.crc);
	printf("status          :%x\n",packet.status);
	printf("payload         :%x\n",packet.payload);
	printf("bat             :%x\n",packet.bat);
	printf("sensor          :%x\n",packet.sensor);
	printf("long_addr       :%x\n",packet.long_addr);
	printf("short_addr      :%x\n",packet.short_addr);
	printf("add_mode        :%x\n",packet.addr_mode);

	printf("Struct Size is : %u\n", sizeof(packet));
}
