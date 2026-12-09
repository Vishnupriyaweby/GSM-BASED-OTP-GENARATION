 #ifndef GSMCODE_H
#define GSMCODE_H

#include <string.h>

#define NUMBER "+919080918883"
#define RXLEN  200

char rxbuf[RXLEN];

/* Read UART1 into rxbuf until 'key' appears or 'ms' milliseconds pass */
int wait_for(const char *key, unsigned int ms)
{
    unsigned int i = 0;
    rxbuf[0] = 0;
    while (1)
    {
        while (U1LSR & 1)
        {
            if (i < RXLEN - 1) { rxbuf[i++] = U1RBR; rxbuf[i] = 0; }
            else               { (void)U1RBR; }
            if (strstr(rxbuf, key)) return 1;
        }
        if (ms == 0) return 0;
        delay_milliseconds(1);
        ms--;
    }
}

int gsm_cmd(const char *cmd, const char *ok, unsigned int ms)
{
    UART1_FLUSH();
    UART1_STR(cmd);
    return wait_for(ok, ms);
}

int gsm_config(void)
{
    unsigned char n;
    delay_second(3);
    for (n = 0; n < 5; n++)
        if (gsm_cmd("AT\r\n", "OK", 1000)) break;
	delay_second(1);
    if (n == 5) return 0;

    gsm_cmd("ATE0\r\n", "OK", 1000);
    gsm_cmd("AT+CMGF=1\r\n", "OK", 1000);
   // gsm_cmd("AT+CPMS=\"SM\",\"SM\",\"SM\"\r\n", "OK", 2000);
	gsm_cmd("AT+CNMI=2,2,0,0,0\r\n", "OK", 2000);
    return 1;
}

int gsm_send_otp(char *otp_str)
{
    gsm_cmd("AT+CMGD=1,4\r\n", "OK", 5000);

    UART1_FLUSH();
    UART1_STR("AT+CMGS=\"");
    UART1_STR(NUMBER);
    UART1_STR("\"\r\n");
    if (!wait_for(">", 5000)) return 0;

    UART1_STR("OTP: ");
    UART1_STR(otp_str);
    UART1_TX(0x1A);

    if (!wait_for("+CMGS:", 20000)){ 
UART1_TX(0x1B);
return 0;}
    wait_for("OK", 2000);
    return 1;
}

char UART1_RX(void)
{
    while (!(U1LSR & 1)); /* wait for a byte */
    return U1RBR;
}

int gsm_read_reply(char *rx)
{
    int i = 0, j, n = 0;
    char ch, d[4];

    UART1_FLUSH();

    /* Wait up to 30 seconds for "+CMT:" */
    if (!wait_for("+CMT:", 30000))
    {
        LCD_LINE(0, "NO +CMT RECV");
        LCD_LINE(1, rxbuf);
        delay_second(4);
        return 0;
    }

    /* Skip rest of the +CMT header line */
    while (UART1_RX() != '\n');

    /* Read the message body, 2 s timeout after the last character */
    while (i < 49)
    {
        unsigned int t = 0;
        while (!(U1LSR & 1))
        {
            delay_milliseconds(1);
            if (++t > 2000) break;
        }
        if (t > 2000) break;

        ch = U1RBR;
        if (ch == '\n') break;
        if (ch != '\r' && ch != ' ')
            rx[i++] = ch;
    }
    rx[i] = '\0';

    /* Keep only the LAST 4 digits of the message */
    for (j = 0; j < i; j++)
    {
        if (rx[j] >= '0' && rx[j] <= '9')
        {
            if (n == 4) { d[0] = d[1]; d[1] = d[2]; d[2] = d[3]; n = 3; }
            d[n++] = rx[j];
        }
    }
    for (j = 0; j < n; j++) rx[j] = d[j];
    rx[n] = '\0';

    return 1;
}

#endif
