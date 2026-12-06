#include "types.h"
#include <lpc21xx.h>
#include "defines.h"                      
#include "can.h"

void Init_CAN1(void)
{
	// cfg p0.24 as CAN1 TX
	PINSEL1 &= ~(3<<16);
	PINSEL1 &= ~(1<<16);

	// cfg p0.25 as CAN1 RX
	PINSEL1 &= ~(3<<18);
	PINSEL1 &= ~(1<<18);

	PINSEL1 |= 0x15410000;
	PINSEL1 |= 0x15440000;

	// cfg cxMOD for reset mode
	C1MOD |= 1<<RM_BIT;

	// cfg AFMR for no. filteration
	AFMR &= (~(1<<AccoFF_BIT));
	AFMR |= 1<<AccBP_BIT;

	// cfg cxBTR
	C1BTR = BITRVAL;

	//cfg cxmod for operation
	C1MOD &= ~(1<<RM_BIT);

}

void CAN1_TX(CANF txF)
{
	// check if txbuf is available
	while(((C1GSR>>TBS_BIT)&1)==0);

	// cfg id
	C1TID1 = txF.id;

	// cfg rtr, dlc
	C1TFI1 = ((txF.bitF.rtr<<RTR_BIT)|(txF.bitF.dlc<<DLC_BITS));

	// check if data frame
	if((txF.bitF.rtr)==0)
	{
		// data bytes/payload to be transmitted
		C1TDA1 = txF.data[0];
		C1TDB1 = txF.data[1];
	}
	// select tx_buf1, initiatte transmission
	C1CMR = ((1<<STB1_BIT)|(1<<TR_BIT));

	// wait unit transmission status complete
	while(((C1GSR>>TCS_BIT)&1)==0);
}

void CAN1_RX(CANF *rxF)
{
	// wait until/chk if can frame received
	while(((C1GSR>>RBS_BIT)&1)==0);
	// extract id from frame buffer
	rxF->id=C1RID;
	// extract rtr from same buffer
	rxF->bitF.rtr=((C1RFS>>RTR_BIT)&1);
	// extract dlc from same buffers
	rxF->bitF.dlc=((C1RFS>>DLC_BITS)&15);
	// chk if data frame, extract data from buffer
	if(rxF->bitF.rtr==0)
	{
		rxF->data[0]=C1RDA;
		rxF->data[1]=C1RDB;
	}
	// release receive buffer for next reception
	C1CMR |= 1<<RRB_BIT;
}

