#include<LPC21xx.H>
#include"lcdproj.h"
#include"delay.h"
#include"rtc.h"


void RTC_Init()
{
        //reset CTC
        CCR = (1<<1);
        //configure 1 sec tick time
        //PREINT = 456;
        PREINT = PREINT_VAL;;
        //PREFRAC = 25024;
        PREFRAC = PREFRAC_VAL;
        //Enable colock
        CCR = (1<<0);

//      InitLCD();
//      CmdLCD(0x80);
//      sstrLCD("DIGITAL CLOCK");
//      delay_s(1);
//      CmdLCD(0x01);
        DOM = 21;
        MONTH = 01;
        YEAR = 2027;
        HOUR = 12;
        MIN = 48;
        SEC = 15;
        DOW = 2;
}
void read_rtc(void)
{


                CmdLCD(0x80);
                charLCD((HOUR/10)+48);
                charLCD((HOUR%10)+48);
                //intLCD(HOUR);
                charLCD(':');
                charLCD((MIN/10)+48);
                charLCD((MIN%10)+48);
                charLCD(':');
                charLCD((SEC/10)+48);
                charLCD((SEC%10)+48);

        /*      CmdLCD(0xc0);
                charLCD((DOM/10)+48);
                charLCD((DOM%10)+48);
                charLCD('/');
                charLCD((MONTH/10)+48);
                charLCD((MONTH%10)+48);
                charLCD('/');
                intLCD(YEAR);

                CmdLCD(0x80+10);
                sstrLCD(RTC_DAY_LUT[DOW]);
                        */
        /*      if(SEC%3==0)
                {
                        IOSET0=1<<4;
                }
                else
                {
                        IOCLR0=1<<4;
                }*/

}