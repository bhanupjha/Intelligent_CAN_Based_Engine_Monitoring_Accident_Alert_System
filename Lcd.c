// LCD.c

#include<lpc21xx.h>
#include "types.h"
#include "defines.h"
#include "timer0.h"

void WRITE_LCD_CMD(u8 cmd)
{
	// select command register (rs=0)
	SCLRBIT(IOCLR0, LCD_RS);

	// write command to the data pins
	WRITEBYTE(IOPIN0, LCD_DATA, cmd);

	// Apply H-L pulse on EN
	SSETBIT(IOSET0, LCD_EN);   // EN=1

	// delay 1s
	tdelay_us(1);

	SCLRBIT(IOCLR0, LCD_EN);  //EN=0

	// delay for internal process
	tdelay_ms(2);
}

void Init_LCD(void)
{
	// select gpio functionality
	PINSEL0 &= ~0xC000FFFF;
	PINSEL1 &= ~(3<<0);
	// cfg p0.8 to p0.15 LCD data pin as o/p
	WRITEBYTE(IODIR0, LCD_DATA, 0XFF);

	// cfg P0.15(rs), P0.16(rw) as o/p
	SETBIT(IODIR0, LCD_RS);
	SETBIT(IODIR0, LCD_EN);

	IOCLR0 = (1<<LCD_RS) | (1<<LCD_EN);

	tdelay_ms(20);

	WRITE_LCD_CMD(MODE_8BIT_1LINE);
	tdelay_ms(5);
	WRITE_LCD_CMD(MODE_8BIT_1LINE);
	tdelay_ms(1);
	WRITE_LCD_CMD(MODE_8BIT_1LINE);

	WRITE_LCD_CMD(MODE_8BIT_2LINE);
	WRITE_LCD_CMD(Disp_OFF);
	WRITE_LCD_CMD(CLEAR_LCD);
	WRITE_LCD_CMD(SHIFT_CUR_RIGHT);
	WRITE_LCD_CMD(DISP_ON_CUR_OFF);

}

void WRITE_LCD_DATA(u8 ascii)
{
	// select data register (rs=1)
	SSETBIT(IOSET0, LCD_RS);

	// write data on the data pins
	WRITEBYTE(IOPIN0, LCD_DATA, ascii);

	//apply H-L pulse on EN
	SSETBIT(IOSET0, LCD_EN); // EN=1

	tdelay_us(1);

	SCLRBIT(IOCLR0, LCD_EN); // EN=0

	// delay for internal process
	tdelay_ms(2);
}

void strLCD(s8 *str)
{
	while(*str)
	{
		WRITE_LCD_DATA(*str++);
	}
}

void u32LCD(u32 n)
{
	u8 a[10];
	s32 i=0;
	if(n==0)
	{
		WRITE_LCD_DATA('0');
	}
	else
	{
		while(n)
		{
			a[i++]=n%10+48;
			n/=10;
		}
	for(--i; i>=0; i--)
	{
		WRITE_LCD_DATA(a[i]);
	}
	}
}

void s32LCD(s32 n)
{
	if(n<0)
	{
		WRITE_LCD_DATA('-');
		n=-n;
	}
	u32LCD(n);
}

void f32LCD(f32 fn, u8 nDP)
{
	u32 inum, i;
	if(fn<0)
	{
		WRITE_LCD_DATA('-');
		fn =-fn;
	}
	inum=fn;
	u32LCD(inum);
	WRITE_LCD_DATA('.');
	for(i=0; i<nDP; i++)
	{
		fn=(fn-inum)*10;
		inum=fn;
		WRITE_LCD_DATA(inum+'0');
	}
}
