#include<LPC21xx.h>
#include"delay.h"
#include"lcdproj.h"
#include"uart.h"
#include"gpio.h"


void init_uart(void)
{
   // PINSEL0 &= ~(0x0F);
   // PINSEL0 |= 0x05;
	    uart_config();

    U0LCR = (1<<DLAB_BIT) | WORD_LEN;

    U0DLL = UART_DIVISOR;
    U0DLM = UART_DIVISOR >> 8;

    U0LCR &= ~(1<<DLAB_BIT);
}

void UART0_TX(unsigned char ch)
{
    while(((U0LSR >> THRE_BIT)&1)==0);

    U0THR = ch;
}

void UART0_TXString(char *str)
{
    while(*str)
    {
        UART0_TX(*str++);
    }
}

void UART0_TXInt(unsigned int num)
{
    unsigned char d[10];
    int i=0;

    if(num==0)
    {
        UART0_TX('0');
        return;
    }

    while(num>0)
    {
        d[i++] = (num%10)+'0';
        num=num/10;
    }

    while(i>0)
    {
        UART0_TX(d[--i]);
    }
}
void UART0_TX2Digit(unsigned int n)
{
    UART0_TX((n/10)+'0');
    UART0_TX((n%10)+'0');
}
void UART0_TXDateTime(void)
{
    UART0_TX2Digit(DOM);
    UART0_TX('/');
    UART0_TX2Digit(MONTH);
    UART0_TX('/');
    UART0_TXInt(YEAR);
    UART0_TX(' ');

    UART0_TXTime(HOUR, MIN, SEC);
}
void UART0_TXTime(unsigned int h, unsigned int m, unsigned int s)
{
    UART0_TX((h/10)+'0');
    UART0_TX((h%10)+'0');
    UART0_TX(':');

    UART0_TX((m/10)+'0');
    UART0_TX((m%10)+'0');
    UART0_TX(':');

    UART0_TX((s/10)+'0');
    UART0_TX((s%10)+'0');
}
