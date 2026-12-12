
#include <LPC21xx.h>
#include "delay.h"
#include "lcdproj.h"

#define ROWS (0x0F << 16)
#define COLS (0x0F << 20)

unsigned char keys[4][4] =
{
	  {'1','2','3','A'},
    {'4','5','6','B'},
    {'7','8','9','C'},
    {'*','0','#','D'}
};

void InitKeypad(void)
{
    IODIR1 |= ROWS;
    IODIR1 &= ~COLS;

    IOSET1 = ROWS;       // All rows HIGH
}

unsigned char KeyScan(void)
{
    unsigned int row, col, value;

    for(row = 0; row < 4; row++)
    {
        IOSET1 = ROWS;
        IOCLR1 = (1 << (16 + row));

        delay_ms(2);

        value = (IOPIN1 >> 20) & 0x0F;

        for(col = 0; col < 4; col++)
        {
            if(!(value & (1 << col)))
            {
                return keys[row][col];
            }
        }
    }

    return 0;
}

