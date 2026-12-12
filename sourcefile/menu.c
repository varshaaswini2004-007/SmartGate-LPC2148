#include<LPC21xx.h>
#include"delay.h"
#include"lcdproj.h"
#include"rtc.h"
#include"keypadproj.h"
#include"uart.h"


extern int admin_flag;
extern int last_activity; // for hardware interrupt


int lockout_start=0;
int password,attempt=0;  
extern int counter;
    void menu(void)
		{
			unsigned char key,r;
			unsigned char d[10];
			int count=0;
      if(admin_flag==1)
      {
          //admin
          // sw3 interrupt rtc
					//UART OUTPUT
					   UART0_TXTime(HOUR,MIN,SEC);
             UART0_TXString(" EINT1 ADMIN REQUEST\r\n");
				
             CmdLCD(0x01); //clear lcd
             count=0;
            do
            {
                CmdLCD(0x80);
                sstrLCD("ENTER PASSWORD");
							  while((r = KeyScan()) == 0)
                {
                 if((T0TC - last_activity) >= 60000)
                  {
                    admin_flag = 0;
                    CmdLCD(0x01);
                    sstrLCD("SESSION EXPIRED");

                    delay_s(1);

                    CmdLCD(0x01);
                    break;
                   }
                 }
						    	if(admin_flag == 0)
							    {
                     break;
						    	}
                  if(r=='#')
                  {
                     while(KeyScan() != 0);
									   last_activity = T0TC;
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
												last_activity = T0TC;
                         continue;
                   }
                   CmdLCD(0xC0 + count);
                   charLCD('*');
                   d[count]=r;
                   while(KeyScan() != 0);
									 last_activity = T0TC;
                   delay_ms(50);

                   count++;
              }while(1);
              count=0;
              CmdLCD(0x01); // clear the screen
						if(admin_flag==1)
						{
                password = (d[0]-'0')*1000 + (d[1]-'0')*100 +(d[2]-'0')*10 + (d[3]-'0');
                r=0;
              if(attempt<3)
              {
                 if(password==2580)
                 {
								  	//UART OUTPUT
								  	UART0_TXTime(HOUR,MIN,SEC);
                    UART0_TXString(" AUTHENTICATION SUCCESS\r\n");
                    CmdLCD(0x01);
                    /*CmdLCD(0x80);
                    sstrLCD("SET TIME HHMMSS");*/

                    if(counter==0)
                    {
                        // 1.rtc
                        count=0;
                        while(1)
                        {   
                     CmdLCD(0x80);
                     sstrLCD("SET TIME HHMMSS");
													while((r = KeyScan()) == 0)
                           {
                            if((T0TC - last_activity) >= 60000)
                              {
                                admin_flag = 0;
                                CmdLCD(0x01);
                                sstrLCD("SESSION EXPIRED");
                                delay_s(1);
                                CmdLCD(0x01);
                                 break;
                              }
                           }
													 if(admin_flag == 0)
													 {
                              break;
													 }
                            if(r=='#')
                            {
                                while(KeyScan() != 0);
															last_activity = T0TC;
                                break;
                            }
														if(r=='*')
                            {
                                CmdLCD(0xC0 + count-1);
                                charLCD(' ');
                                count--;
                                while(KeyScan() != 0);
															last_activity = T0TC;
                                continue;
                            }
                            CmdLCD(0xC0 + count);
                            charLCD(r);
                            d[count]=r;
                            while(KeyScan() != 0);
														last_activity = T0TC;
                            delay_ms(50);

                            count++;
                        }
												if(admin_flag == 1)
													 {
                              
												count=0;
                        CmdLCD(0x01); // clear the screen
														 
														 // UART OUTPUT - RTC OLD
                         UART0_TXString("RTC OLD: ");
                         UART0_TXDateTime();
                         UART0_TXString("\r\n");
														 
                        HOUR = (d[0]-'0')*10 + (d[1]-'0');
                        MIN  = (d[2]-'0')*10 + (d[3]-'0');
                        SEC  = (d[4]-'0')*10 + (d[5]-'0');
														 
														 	 // UART OUTPUT - RTC NEW
                         UART0_TXString("RTC NEW: ");
                         UART0_TXDateTime();
                         UART0_TXString("\r\n");
													 }

                    }
                    else
                    {

                        CmdLCD(0x01); // clear the screen
                        CmdLCD(0x80);
                        sstrLCD(" INVALID ");
                        CmdLCD(0xC0);
                        sstrLCD("VISITORS PRESENT ");
                        delay_s(1);
                        CmdLCD(0x01); // clear the screen
											
                    }
                }
                else
                {
                    CmdLCD(0x01); // clear the screen
                    CmdLCD(0x80);
                    sstrLCD(" INVALID PASSWORD ");
                    delay_s(1);
                    attempt++;
                    CmdLCD(0x01); // clear the screen
									if(attempt==3)
                     {
                       CmdLCD(0x01); // clear the screen
                       CmdLCD(0x80);
                       sstrLCD(" ATTEMPTS FAILED");
                       delay_s(1);
                       CmdLCD(0x01); // clear the screen
							         //lockout for 30 sec
							         lockout_start=T0TC;
						         	CmdLCD(0x80);
                        sstrLCD("LOCKOUT");
						         	while(( T0TC - lockout_start ) <= 30000);
							
						         	CmdLCD(0x80);
                     sstrLCD("LOCKOUT DONE");
							      CmdLCD(0x01); // clear the screen
							      attempt=0;
							
                       }
                }
            }
            
					}
            admin_flag=0;
					// UART OUTPUT - ADMIN SESSION CLOSED
          UART0_TXString("ADMIN SESSION CLOSED\r\n");
        }
			}