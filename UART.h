#ifndef UART_H
#define UART_H

#include <LPC21xx.h>

/* UART1, 9600 8N1, PCLK = 15 MHz. Pins (P0.8/P0.9) are set in PINS_INIT(). */
void UART1_CONFIG(void)
{
    U1LCR = 0x83;      /* 8 bit, 1 stop, DLAB = 1 */
    U1DLL = 97;        /* 15000000 / (16 x 9600) = 97 */
    U1DLM = 0;
    U1LCR = 0x03;      /* DLAB = 0 */
    U1FCR = 0x07;      /* enable and clear FIFOs */
}

void UART1_TX(unsigned char d)
{
    while ((U1LSR & (1 << 5)) == 0);   /* wait THR empty */
    U1THR = d;
}

void UART1_STR(const char *s)
{
    while (*s)
        UART1_TX(*s++);
}

void UART1_FLUSH(void)
{
    volatile unsigned char dummy;
    while (U1LSR & 1)
        dummy = U1RBR;
}

#endif
