#ifndef LCD_HEADERR_H
#define LCD_HEADERR_H

#include "pins.h"

void delay_milliseconds(unsigned int ms)
{
    T0TCR = 0x02;            /* reset  */
    T0PR  = 15000 - 1;       /* 1 ms   */
    T0TCR = 0x01;            /* start  */
    while (T0TC < ms);
    T0TCR = 0x00;            /* stop   */
}

void delay_second(unsigned int s)
{
    T0TCR = 0x02;            /* reset  */
    T0PR  = 15000000 - 1;       /* 1 ms   */
    T0TCR = 0x01;            /* start  */
    while (T0TC < s);
    T0TCR = 0x00; 
}

void LCD_COMMAND(unsigned char cmd)
{
    IOCLR0 = LCD_D;
    IOSET0 = cmd;
    IOCLR0 = RS;
    IOSET0 = E;
    delay_milliseconds(2);
    IOCLR0 = E;


}

void LCD_DATA(unsigned char d)
{
    IOCLR0 = LCD_D;
    IOSET0 = d;
    IOSET0 = RS;
    IOSET0 = E;
    delay_milliseconds(2);
    IOCLR0 = E;

}

void LCD_INIT(void)             
{delay_milliseconds(20);
  	LCD_COMMAND(0x01);
	LCD_COMMAND(0x02);	
LCD_COMMAND(0x38);
	LCD_COMMAND(0x0C);
	
}


void LCD_LINE(unsigned char row, const char *s)
{
    unsigned char n = 0;
    LCD_COMMAND(row ? 0xC0 : 0x80);
    while (*s && n < 16) { LCD_DATA(*s++); n++; }
    while (n < 16)       { LCD_DATA(' ');  n++; }
}

#endif
