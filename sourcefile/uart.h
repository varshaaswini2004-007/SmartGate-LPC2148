#define FOSC 12000000
#define CCLK (FOSC*5)
#define PCLK (CCLK/4)

#define UART_BAUD 9600
#define UART_DIVISOR (PCLK/(16*UART_BAUD))

//U0LCR line control register
#define _8BITS 3
#define WORD_LEN _8BITS
#define DLAB_BIT 7


//U0lSR status register
#define DR_BIT 0
#define TEMP_BIT 6
#define THRE_BIT 5



void init_uart(void);
void UART0_TX(unsigned char);
void UART0_TXString(char *);
void UART0_TXInt(unsigned int);
void UART0_TX2Digit(unsigned int);
void UART0_TXTime(unsigned int, unsigned int, unsigned int);
void UART0_TXDateTime(void);