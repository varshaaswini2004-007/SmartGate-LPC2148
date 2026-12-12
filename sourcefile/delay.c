void delay_us(unsigned long int tdly)
{
	tdly*=12;
	while(tdly--);
}
void delay_ms(unsigned long int tdly)
{
	tdly*=12000;
while(tdly--);
}
void delay_s(unsigned long int tdly)
{
	tdly*=12000000;
while(tdly--);
}


