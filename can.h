#include "types.h"
typedef struct CAN_Frame
{
	u32 id;
	struct bitfield
	{
		u32 rtr:1;
		u32 dlc:4;
	}bitF;
	u32 data[2];
	
}CANF;

void Init_CAN1(void);
void CAN1_TX(CANF);
void CAN1_RX(CANF*);

