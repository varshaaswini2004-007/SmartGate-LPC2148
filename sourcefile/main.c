#include<LPC21xx.h>
#include"delay.h"
#include"lcdproj.h"
#include"interruptproj.h"
#include"rtc.h"
#include"keypadproj.h"
#include"visitor.h"
#include"uart.h"
#include"menu.h"
 
#define entry_pin 18
#define exit_pin 19

void timer_init(void);
int entry_flag=0,exit_flag=0; // per
//extern int last_activity=0; // for hardware interrupt
extern int counter;

int main()
{
  

    InitLCD();
    init_interrupts();
    RTC_Init();
    InitKeypad();
		timer_init();
	  init_uart();
	
	  // UART start
    UART0_TXString("SMARTGATE READY | ");
    UART0_TXDateTime();
    UART0_TXString("\r\n");
	
    while(1)
    {
        read_rtc();  //rtc reading
        CmdLCD(0xc0);
        sstrLCD("VISTORS IN:");
        intLCD(counter);
        if(((IOPIN0>>entry_pin)& 1 )==1)
        {
            CmdLCD(0x01); //Clear the screen
            entry_flag=1;

        }
        else if(((IOPIN0>>exit_pin)& 1 )==1)
        {
            CmdLCD(0x01); //Clear the screen
            exit_flag=1;

        } 
				
				    // CHECKS AND OPEN MENU
            menu();
				    // LOGS VISITOR IN AND OUT
			    	visitor_in();
            visitor_out();
         
    }

}

