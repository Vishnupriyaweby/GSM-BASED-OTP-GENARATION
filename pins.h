#ifndef PINS_H
#define PINS_H

#include <LPC21xx.h>

/* ================= ALL PIN SETTINGS ARE HERE (LPC2129) =================
   P0.8  = TXD1  -> GSM RX          P0.12 = LCD RS
   P0.9  = RXD1  <- GSM TX          P0.13 = LCD E
   P0.10 = Switch (active low)      P0.14-P0.17 = LCD D4-D7  (LCD RW -> GND)
   P0.20 = Door relay / motor       P0.21 = Buzzer
   Common GND between board, GSM module and LCD is required.
======================================================================== */

#define AL_SW    10
#define LCD_D    (0xFF)
#define RS       (1 << 12)
#define E        (1 << 13)
#define DOOR     (1 << 23)
#define DOOR2     (1 << 22)
#define BUZZER   (1 << 21)
#define LED_G (1 << 24)
#define LED_R (1 << 25)

void PINS_INIT(void)
{
    PINSEL0 = 0x00050000;        /* P0.8 = TXD1, P0.9 = RXD1, all other P0.0-P0.15 = GPIO */
    PINSEL1 = 0x00000000;        /* P0.16-P0.31 = GPIO */
    IODIR0  = LCD_D | RS | E | DOOR | BUZZER|DOOR2| LED_G | LED_R;   /* outputs; every other pin (switch) stays input */
    IOCLR0  = LCD_D | RS | E | DOOR | BUZZER|DOOR2| LED_G ;   /* start with everything off */
}

#endif
