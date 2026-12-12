#include <LPC21xx.H>

 void timer_init(void)
{
    T0TCR = 0x02;       // Reset Timer0
    T0PR  = 14999;      // 1 ms per timer count (if PCLK = 15 MHz)
    T0TC  = 0;
    T0PC  = 0;
    T0TCR = 0x01;       // Start Timer0
}