#include "can.h"
#include "timer0.h"

int main()
{
	CANF txF;
	Init_timer0();
	Init_CAN1();
	txF.id = 127;
	txF.bitF.rtr = 0;
	txF.bitF.dlc = 1;
//	txF.data[0] = 0x12345678;
//	txF.data[1] = 0;
	while(1)
	{
		txF.data[0] = 65;
		CAN1_TX(txF);
		tdelay_s(2);
	}
}
