#include<LPC21xx.h>
#include"delay.h"
#include"lcdproj.h"
#include"rtc.h"
#include"keypadproj.h"
#include"visitor.h"
#include"uart.h"
int counter=0;
int id;
extern int entry_flag,exit_flag;
unsigned char present[11]={0,0,0,0,0,0,0,0,0,0,0};
int total_secs,in_secs,out_secs;
void visitor_in(void)
{
	    unsigned char r;
			unsigned char d[10];
			int count=0;
	
        if(entry_flag==1)
        {
            //SW1 is pressed (entry)

            CmdLCD(0x01); //clear lcd
            count=0;
            do
            {

                CmdLCD(0x80);
                sstrLCD("ENTER VISITOR ID");
                while((r = KeyScan())==0);
                if(r=='#')
                {
                    while(KeyScan() != 0);
                    break;
                }
								if(r=='*')
                 {
                      CmdLCD(0xC0 + count-1);
                      charLCD(' ');
                      count--;
					  if(count<0)
					     count=0;
                      while(KeyScan() != 0);
                      continue;
                            }
								
                CmdLCD(0xC0 + count);
                charLCD(r);
                d[count]=r;
                while(KeyScan() != 0);
                delay_ms(50);

                count++;
            }while(1);


            count=0;
            id = (d[0]-'0')*1000 + (d[1]-'0')*100 +(d[2]-'0')*10 + (d[3]-'0') - 1000;
            if((id<1)||(id>10))
            {
						   //UART OUTPUT
							  UART0_TXTime(HOUR,MIN,SEC);
                UART0_TXString(" ID=");
                UART0_TXInt(id+1000);
                UART0_TXString(" UNAUTHORIZED\r\n");
							   //LCD OUTPUT
                CmdLCD(0x01); //clear lcd
                sstrLCD("INVALID ID");
                CmdLCD(0xc0);
                sstrLCD("ACCESS DENIED");
                delay_s(1);
            }
            else if(present[id]==0)
            {
							  


                present[id]=1;
                counter++;
                in_secs= (HOUR*3600)+(MIN*60)+SEC;

			          //UART OUTPUT
							  UART0_TXTime(HOUR,MIN,SEC);
                UART0_TXString(" ID=");
                UART0_TXInt(id+1000);
                UART0_TXString(" ENTRY | INSIDE=");

                 UART0_TX2Digit(counter); 
							UART0_TXString("\r\n");
							
                 //LCD OUTPUT 							
                CmdLCD(0x01); //clear lcd
                CmdLCD(0x80);
                sstrLCD("ID:");
                intLCD(id+1000);
                sstrLCD("ENTRY OK");
                CmdLCD(0xc0);
                sstrLCD("VISTORS IN:");
                intLCD(counter);
                delay_s(1);
                CmdLCD(0x01); //clear lcd

            }
            else if(present[id]==1)
            {
                CmdLCD(0x01); //clear lcd
                CmdLCD(0x80);
                sstrLCD("INVALID ENTRY");
                CmdLCD(0xc0);
                sstrLCD("VISITOR PRESENT");
                delay_s(1);
            }
            entry_flag=0;
            CmdLCD(0x01); //clear lcd
        }
}
	void visitor_out(void)
	{		
		 unsigned char r;
			unsigned char d[10];
			int count=0;
         if(exit_flag==1)
        {
            //SW2 is pressed (exit)
            CmdLCD(0x01); //clear lcd
            count=0;
            do
            {
                CmdLCD(0x80);
                sstrLCD("ENTER VISITOR ID");
                while((r = KeyScan())==0);
                if(r=='#')
                {
									while(KeyScan() != 0);
                    break;
                }
								if(r=='*')
                 {
                         CmdLCD(0xC0 + count-1);
                         charLCD(' ');
                         count--;
						 if(count<0)
					     count=0;
                          while(KeyScan() != 0);
                         continue;

                  }
                CmdLCD(0xC0 + count);
                charLCD(r);
                d[count]=r;
                while(KeyScan() != 0);
                delay_ms(50);

                count++;
            }while(1);

            count=0;
            id = (d[0]-'0')*1000 + (d[1]-'0')*100 +(d[2]-'0')*10 + (d[3]-'0') - 1000;
            if((id<1)||(id>10))
            {

                CmdLCD(0x01); //clear lcd
                CmdLCD(0x80);
                sstrLCD("invalid id");
                CmdLCD(0xc0);
                sstrLCD("EXIT DENIED");

                delay_s(1);
            }
            else if(present[id]==0)
            {
                CmdLCD(0x01); //clear lcd
                CmdLCD(0x80);
                sstrLCD("INVALID EXIT");
                //CmdLCD(0xc0);
               // sstrLCD(" INVALID");
                delay_s(1);
            }
            else if(present[id]==1)
            {
                //cal exit
                present[id]=0;
                counter--;
                out_secs = (HOUR*3600) + (MIN*60) + SEC;
                total_secs = out_secs - in_secs ;
							
							//UART OUPTPUT
							UART0_TXTime(HOUR,MIN,SEC);
              UART0_TXString(" ID=");
              UART0_TXInt(id+1000);
              UART0_TXString(" EXIT | DURATION=");

              UART0_TX2Digit(total_secs/3600);
              UART0_TX(':');
              UART0_TX2Digit((total_secs%3600)/60);
              UART0_TX(':');
              UART0_TX2Digit(total_secs%60);

              UART0_TXString(" | INSIDE=");
              UART0_TX2Digit(counter);
              UART0_TXString("\r\n");
							//LCD OUPTPUT
                CmdLCD(0x01); //clear lcd
                CmdLCD(0x80);
								sstrLCD("DURATION= ");
               /* intLCD(total_secs / 3600);
                charLCD(':');
                intLCD((total_secs % 3600) / 60);
                charLCD(':');
                intLCD(total_secs % 60);*/
								CmdLCD(0xc0);
								charLCD(((total_secs / 3600)/10)+48);
                charLCD(((total_secs / 3600)%10)+48);
                //intLCD(HOUR);
                charLCD(':');
                charLCD((((total_secs % 3600) / 60)/10)+48);
                charLCD((((total_secs % 3600) / 60)%10)+48);
                charLCD(':');
                charLCD(((total_secs % 60)/10)+48);
                charLCD(((total_secs % 60)%10)+48);

                delay_s(2);


            }
            exit_flag=0;
            CmdLCD(0x01); //clear lcd
        }
}
	