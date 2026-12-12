#include<LPC21xx.h>
#include"delay.h"
#include"interruptproj.h"
#include"lcdproj.h"
#include"gpio.h"

 int admin_flag=0;
 int last_activity=0;
void init_interrupts(void)
{
        //declare pin as func 3 AND 7 eint
	      interrupt_config();
       /* PINSEL0 &= ~((3<<sw3*2)| (3<<sw4*2));
        PINSEL0 |=(3<<sw3*2)|(3<<sw4*2);  */
         //out dir for motor pin
        IODIR0|= 1<<motor_pin;

        //VIC select
        VICIntSelect = (1<<sw4_chno);
        // VIC enable eint EI
        VICIntEnable = (1<<sw3_chno)|(1<<sw4_chno);
         EXTINT = (1<<1) | (1<<2); // clearing EINT1 and EINT2

        //VIC CONTRO AND ADRRESS for sw3
        VICVectCntl0= (1<<5)|sw3_chno;
        VICVectAddr0= (unsigned) switch3;

        //VIC CONTRO AND ADRRESS for sw4
//      VICVectCntl1= (1<<5)|sw4_chno;
//      VICVectAddr1= (unsigned) switch4;

        //exitmode and exitpolar select edge
        EXTMODE =(1<<1)|(1<<2);
        // falling edge
        EXTPOLAR=0;

        // VIC enable eint EI
        VICIntEnable = (1<<sw3_chno)|(1<<sw4_chno);

}
  void switch3(void) __irq
 {
         //SW3 is pressed ( eint1)
         admin_flag=1;
	       last_activity=T0TC;
         //making EINT1 0 again
         EXTINT = (1<<1);
         //acknowdleging the ISR completion
         VICVectAddr=0;
 }
 