#include <LPC21xx.h>
#include <string.h>
#include "pins.h"
#include "lcdheaderr.h"
#include "UART.h"
#include "gsmcode.h"

#define MAX_TRY        3
#define REPLY_WAIT_S   60
#define DOOR_OPEN_S    5
#define LOCK_S         30
#define DOOR_MOVE_S 3
char otp_str[5];

/* Random 4 digit OTP from Timer1 (free running at 15 MHz).
   a = timer value when switch pressed, b = value when released.
   Human timing makes both values unpredictable. */
void make_otp(unsigned int a, unsigned int b)
{
    unsigned int x = a^(b<<7)^(b>>3);
    unsigned int otp = 1111 + (x % 8888);      
    otp_str[0] = (otp / 1000) + '0';
    otp_str[1] = ((otp / 100) % 10) + '0';
    otp_str[2] = ((otp / 10) % 10) + '0';
    otp_str[3] = (otp % 10) + '0';
    otp_str[4] = '\0';
}
int main(void)
{	 
    unsigned int a, b ;
    unsigned char tries, ok, timeout, got;

    char rx[50];
    char msg[] = "TRIES LEFT: 3";
		IOCLR0  = DOOR|DOOR2|LED_G ;
        IOSET0  = LED_R ;
    PINS_INIT();         /* 1. all pins            */
    LCD_INIT();          /* 2. LCD                 */
    UART1_CONFIG();      /* 3. UART1 for GSM       */
    T1TCR = 0x02;        /* Timer1 free running: random source */
    T1PR  = 0;
    T1TCR = 0x01;
    LCD_LINE(0, "GSM BASED SMART");
    LCD_LINE(1, "SECURITY SYSTEM");
    delay_second(2);
    LCD_LINE(0, "GSM STARTING...");
    LCD_LINE(1, "");
    if (!gsm_config())
    {
        LCD_LINE(0, "GSM NOT FOUND");
        LCD_LINE(1, "CHECK WIRING");
        while (1);
    }

   while (1)
    {
        LCD_LINE(0, "DOOR CLOSED");
        LCD_LINE(1, "PRESS SWITCH");
       
			while (((IOPIN0 >> AL_SW) & 1) == 1);     /* wait press */
       a = T1TC;
       delay_milliseconds(30);
     
			while (((IOPIN0 >> AL_SW) & 1) == 0);     /* wait release */
       b = T1TC;			
  
      delay_milliseconds(30);
        make_otp(a, b);
        LCD_LINE(0, "SENDING OTP...");
        LCD_LINE(1, "XXXX");
        if (!gsm_send_otp(otp_str))
        {
            LCD_LINE(0, "OTP SEND FAIL");
            LCD_LINE(1, "");
            delay_second(2);
    {
    char tmp[17]; unsigned char i;
    for (i = 0; i < 16 && rxbuf[i]; i++)
        tmp[i] = (rxbuf[i] < 32 || rxbuf[i] > 126) ? ' ' : rxbuf[i];
    tmp[i] = 0;
    LCD_LINE(1, tmp);
    }
    delay_second(3);
            continue;
        }
        tries = 0; ok = 0; timeout = 0;
		gsm_cmd("AT+CMGD=1,4\r\n", "OK", 5000);
        while (tries < MAX_TRY && !ok && !timeout)
        {
            msg[12] = (MAX_TRY - tries) + '0';
            LCD_LINE(0, "REPLY WITH OTP");
            LCD_LINE(1, msg);
            got = 0;
delay_milliseconds(100);

got = gsm_read_reply(rx);
            if (!got) { timeout = 1; break; }
			
LCD_LINE(0, "GOT REPLY:");
LCD_LINE(1, rx);
delay_second(5);
            gsm_cmd("AT+CMGD=1,4\r\n", "OK", 5000);
            if (strlen(rx) == 4 && strcmp(rx, otp_str) == 0)
                  ok = 1;


            else
            {
                tries++;
                if (tries < MAX_TRY)
                {
                    LCD_LINE(0, "WRONG OTP");
                    LCD_LINE(1, "");
                    delay_second(2);
                }
            }
        }

       
if (ok)
{
    LCD_LINE(0, "OTP CORRECT");
    LCD_LINE(1, "DOOR OPENING");
    IOCLR0 = LED_R; /* red off */
    IOSET0 = LED_G; /* green on */
    IOCLR0 = DOOR2;
    IOSET0 = DOOR; /* open */
    delay_second(DOOR_MOVE_S);
    IOCLR0 = DOOR;

    LCD_LINE(1, "DOOR OPEN");
    delay_second(DOOR_OPEN_S);

    LCD_LINE(1, "DOOR CLOSING");
    IOSET0 = DOOR2; /* close */
    delay_second(DOOR_MOVE_S);
    IOCLR0 = DOOR2;

    IOCLR0 = LED_G; /* green off */
    IOSET0 = LED_R; /* red on again */
}
        else if (timeout)
        {
            LCD_LINE(0, "TIMEOUT");
            LCD_LINE(1, "TRY AGAIN");
            delay_second(2);
        }
        else
        {
            LCD_LINE(0, "SYSTEM BLOCKED");
            LCD_LINE(1, "3 WRONG TRIES");
            IOSET0 = BUZZER;
            delay_second(LOCK_S);
            IOCLR0 = BUZZER;
        }
    }
}
