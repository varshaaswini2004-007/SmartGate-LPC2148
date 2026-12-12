#include<LPC21xx.h>

#include"defines.h"
#include"delay.h"
#include"lcdproj.h"

void InitLCD(void)
{
	IODIR0|= 0x3ff00; //P0.8-P0.15 are set asoutput direction
	
	delay_ms(15);

  CmdLCD(0x30);
	delay_ms(5);
	CmdLCD(0x30);       //8-bit interface 
	delay_us(160);
	CmdLCD(0x30); //8-bit interface
	delay_us(160);
	CmdLCD(0x38); //8-bit interface with 5*7 font

	CmdLCD(0x10); //Turn off the display
	CmdLCD(0x01); //Clear the screen
	CmdLCD(0x06); //Inc the cursor after every byte written to the disp
//	CmdLCD(0x0f); //Display on ,cursor on with blinking option
	CmdLCD(0x0c);//just only display on

}

void WriteLCD(unsigned char val)
{
	
//	WRITEBYTE(IOPIN0,8,val);
	IOCLR0 = (0xFF << 8);
  IOSET0 = ((unsigned int)val << 8);
	
	SETBIT(IOSET0,17);
	delay_us(1);
	SETBIT(IOCLR0,17);
	delay_ms(2);
}
void CmdLCD(unsigned char cmd)
{
	SETBIT(IOCLR0,16);
	WriteLCD(cmd);
}
void charLCD(unsigned char data)
{
	SETBIT(IOSET0,16);
	WriteLCD(data);
}
void sstrLCD(unsigned char *ptr)
{
	while(*ptr!='\0')
		charLCD(*ptr++);
	
}
void intLCD(int num)
{
	signed char i=0;
	unsigned char a[10];
	if(num==0)
	{
		charLCD('0');
	}
	else
	{
		while(num)
		{
			a[i++]=num%10+48;
			num/=10;
		}
		for(--i;i>=0;i--)
		{
			charLCD(a[i]);
		}
	}
}
