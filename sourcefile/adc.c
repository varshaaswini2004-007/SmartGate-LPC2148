#include"adc.h"
#include"delay.h"
#include<LPC21xx.h>
void init_adc(void)
{
	// give clkdiv and pnd mode
	ADCR |=(CLKDIV<<CLKDIV_BITS_START_BIT) | (1<<PDN_BIT) ;
}
void read_adc(unsigned int chno ,int *dval,float *eAR)
{
	//clear old chanels
	ADCR &= ~(0xff);
	//select channel
	ADCR |= (1<<START_BIT)|(1<<chno);
	delay_us(3);
	while( ((ADDR>>DONE_BIT) & 1) ==0);
	ADCR &= ~(1<<START_BIT);
	*dval = ((ADDR>>DIGITAL_RESULT_BITS_START) &1023);
	*eAR = (*dval *(3.3/1023));
}
