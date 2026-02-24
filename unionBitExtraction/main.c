#include <stdio.h>
#include <stdint.h>

union Packet{

	uint32_t = target;

	struct{
		short crc : 2;
		char status : 1;
		uint16_t payload : 12;
		int bat : 3;
		int sensor : 3;
		int long_addr : 8;
		short short_addr : 2;
		char addr_mode : 1;
	}packetfields;
}
int main(){
	union Packet packet;
	printf("Enter the 32bit packet value : ");
	scanf("%X",&packet.target);

	printf("crc             :%x\n",packet.packetfields.crc);
	printf("status          :%x\n",packet.packetfields.status);
	printf("payload         :%x\n",packet.packetfields.payload);
	printf("bat             :%x\n",packet.packetfields.bat);
	printf("sensor          :%x\n",packet.packetfields.sensor);
	printf("long_addr       :%x\n",packet.packetfields.long_addr);
	printf("short_addr      :%x\n",packet.packetfields.short_addr);
	printf("add_mode        :%x\n",packet.packetfields.addr_mode);

	printf("Struct Size is : %u\n", sizeof(packet));

	while(getchar() != '\n');
	getchar();

	return 0;
}
