// defines.h

#ifndef __DEFINES_H
#define __DEFINES_H

//----------------------------------------macro-------------------------------------------------------------------
#define SETBIT(WORD, BITPOS) (WORD |= 1<<BITPOS)
#define SSETBIT(WORD, BITPOS) (WORD = 1<<BITPOS)
#define CLRBIT(WORD, BITPOS) (WORD &= (~(1<<BITPOS)))
#define SCLRBIT(WORD, BITPOS) SSETBIT(WORD, BITPOS)
#define CPLBIT(WORD, BITPOS) (WORD ^= 1<<BITPOS)
#define READBIT(WORD, BITPOS) ((WORD>>BITPOS)&1)

#define WRITEBYTE(WORD, SBITPOS, BYTE) (WORD = (WORD &~(255<<SBITPOS))| (BYTE<<SBITPOS))
#define WRITENIBBLE(WORD, SBITPOS, NIBBLE) (WORD = (WORD &~(15<<SBITPOS))| (NIBBLE<<SBITPOS))
#define WRITEBIT(WORD, BITPOS, BIT) = ((WORD = (WORD &~(1<<SBITPOS)))| (BIT<<SBITPOS))

#define READBYTE(WORD, SBITPOS) ((WORD>>SBITPOS)&255)
#define READNIBBLE(WORD, SBITPOS) ((WORD>>SBITPOS)&15)

#define READWRITEBIT(WORD, SBIT, DBIT) ((WORD = WORD &~(1<<DBIT)) | (((WORD>>SBIT)&1)<<DBIT))
#define READWRITEBIT2(SWORD, DWORD, SBIT, DBIT) (DWORD=(DWORD&~(1<<DBIT)) | (((SWORD>>SBIT)&1)<<DBIT))

//----------------------------------------LCD_cmd--------------------------------------------------------------------
// LCD pin define
#define LCD_DATA 0	 // p0.0 to p0.7
#define LCD_RS 15   // p0.15
#define LCD_EN 16   // p0.16

// LCD commands
#define CLEAR_LCD 0x01
#define RET_CUR_HOME 0x02
#define MODE_8BIT_1LINE 0x30
#define MODE_8BIT_2LINE 0x38
#define MODE_4BIT_1LINE 0x20
#define MODE_4BIT_2LINE 0x28
#define Disp_OFF 0x08
#define DISP_ON_CUR_OFF 0x0C
#define DISP_ON_CUR_ON 0x0E
#define DISP_ON_CUR_BLINK 0x0F
#define SHIFT_CUR_RIGHT 0x06
#define GOTO_LINE1_POS0 0x80
#define GOTO_LINE2_POS0 0xC0
#define GOTO_LINE3_POS0 0x94
#define GOTO_LINE4_POS0 0xD4
#define GOTO_CGRAM 0x40

//---------------------------------------can_defines------------------------------------------------------------------
// clk defines
#define FOSC 12000000
#define CCLK (FOSC*5)
#define PCLK (CCLK/4)
#define QUANTA  15
#define BITRATE 125000
#define BRP (PCLK/(BITRATE*QUANTA))
#define SAMPLE_POINT (u32)(0.7*QUANTA)

#define TSEG1 (SAMPLE_POINT-1)
#define TSEG2 (QUANTA-1-TSEG1)
#define SJW  (TSEG2 >= 5)? 4:(TSEG2-1)

// defines for cxMOD SFR
#define RM_BIT 0

// define for cxCMRSFR
#define TR_BIT  0
#define RRB_BIT 2
#define STB1_BIT 5

// define for cxGSR SFR
#define RBS_BIT 0
#define TBS_BIT 2
#define TCS_BIT 3

// defines for cxBTR SFR
#define BRP_BITS 0
#define SJW_BITS 14
#define TSEG1_BITS 16
#define TSEG2_BITS 20
#define SAM_BIT 23

// defines for cxRFS/cxTFIy SFR
#define DLC_BITS 16
#define RTR_BIT 30
#define FF_BIT 31


// defines for AFMR SFR
#define AccoFF_BIT 0
#define AccBP_BIT 1

// define for can1 Tx/Rx pin
//#define TD1	   
#define RDIPIN 25

// define for can1 pin_function
#define RD1_PIN_FUNC  0x00040000
#define BITRVAL (((TSEG2-1)<<20)|((TSEG1-1)<<16)|\
                    ((SJW-1)<<14)|(BRP-1))





#endif
