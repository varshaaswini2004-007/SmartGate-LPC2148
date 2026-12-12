//defines.h
#define WRITEBYTE(WORD,STARTBIT,BYTE) WORD=((WORD&~(0xFF<<STARTBIT))|(BYTE<<STARTBIT))

#define READBIT(WORD,BIT) ((WORD>>BIT)&1)

#define SETBIT(WORD,BIT) WORD|=1<<BIT

#define WRITENIBBLE(WORD,STARTBIT,NIBBLE) WORD=((WORD&~(0xf<<STARTBIT))|(NIBBLE<<STARTBIT))

/*//delay
void delay_us(unsigned long int);
void delay_ms(unsigned long int);
void delay_s(unsigned long int);


//lcd
void InitLCD(void);
void WriteLCD(unsigned char);
void CmdLCD(unsigned char );
void charLCD(unsigned char );
void sstrLCD(unsigned char* );
void intLCD(unsigned int);
void predLCD(void);
void gunLCD(void);
void fullLCD(void);

*/
