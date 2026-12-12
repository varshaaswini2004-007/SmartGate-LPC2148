#include<LPC21xx.h>
#include"interruptproj.h"

void interrupt_config(void)
{
	      PINSEL0 &= ~((3<<sw3*2)| (3<<sw4*2));
        PINSEL0 |=(3<<sw3*2)|(3<<sw4*2);
}
void uart_config(void)
{
	      PINSEL0 &=~(0xf);
	      PINSEL0|=(1<<0)|(1<<2);
}