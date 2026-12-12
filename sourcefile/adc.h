

#define FOSC 12000000
#define CCLK (FOSC*5)
#define PCLK (CCLK/4)
#define ADC_CLK 3000000
#define CLKDIV ((PCLK/ADC_CLK)-1)

//ADCR
#define CLKDIV_BITS_START_BIT 8
#define PDN_BIT 21
#define START_BIT 24	

//ADDR
#define DIGITAL_RESULT_BITS_START 6
#define DONE_BIT 31

void read_adc(unsigned int,int*,float*);
void init_adc(void);
