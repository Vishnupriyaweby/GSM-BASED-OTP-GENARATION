#include<LPC21XX.H>
#include<stdlib.h>
#include<stdio.h>
#include"lcdheader.h"
#define LCD_D 0xff
#define RS 1<<23
#define E 1<<24
#define TX 1<<8
#define  RX 1<<9
#define  LED_GREEN 1<<10
#define  LED_RED 1<<11
#define  BUZZER 1<<25
#define  MOTOR_IN1 1<<16//IN1 1 IN2 0 CLOCKWISE
#define  MOTOR_IN2 1<<17//IN2  1 IN1 0 ANTICLOKWISE
void generate_otp(char *s);

void init(){
	IODIR0=LCD_D|RS|E|LED_GREEN|LED_RED|BUZZER|MOTOR_IN1|MOTOR_IN2;
	 //LCD
    cmd(0X01);
    cmd(0X02);
    cmd(0X0C);
    cmd(0X38);	
	//UART1
     PINSEL0|=(1<<16);
	   PINSEL0&=~(1<<17);
    PINSEL0|=(1<<18);
	   PINSEL0&=~(1<<19);
	 
	   U1LCR=0X83;
	U1DLL=98;
	U1DLM=0;
	   U1LCR=0X03;
}
void led_g(){
	//DOOR UNLOKED,OTP IS CORRECT
  IOSET0|=LED_GREEN;
	IOCLR0|=LED_RED;
}
void led_r(){
	//DOOR LOKED ATT TIME OTHER THAT OTP IS CORRECT
	 IOSET0|=LED_RED;
	IOCLR0|=LED_GREEN;
 

}
void motor_clk(){
	//clockwise
   IOSET0=MOTOR_IN1;
	IOCLR0=MOTOR_IN2;
	delayms(200);
	IOCLR0=MOTOR_IN2|MOTOR_IN1;
}
void motor_antclk(){
	//anticlkwise
	IOSET0=MOTOR_IN2;
	IOCLR0=MOTOR_IN1;
	delayms(200);
	IOCLR0=MOTOR_IN2|MOTOR_IN1;
}
void buzzer(unsigned int c){
	  
    IOSET0=BUZZER;
	   delayms(c);
	  IOCLR0=BUZZER;
}
//tx data
void uart_tx(char data){
     while(!(U1LSR&(1<<5)));
	   U1THR=data;
}
//rx data
char uart_rx(){
     while(!(U1LSR&(1<<0)));
	   return U1RBR;
}
//tx string
void uart_txstring(char *s){
    while(*s){
     uart_tx(*s);
			s++;
}}
//rx string
void uart_rxstring(char *s){
  char ch;  
	int i=0;
	while(1){
       ch=uart_rx();
		if(ch=='\n'||ch=='\r') 
			break;
			s[i++]=ch;
    }
  s[i]='\0';
}
//SED OPT
char* uart_sndotp(){
	 char* msg;
   generate_otp(msg);
    uart_txstring("AT+CMGF=1\r");
	  uart_txstring("AT+CMGF=\"9384379386\"\r");  
	  uart_txstring(msg);
	  msg[4]='\0';
	  return msg;
}
void generate_otp(char *s)
{
  int otp;
	otp=(rand()%8888)+1111;
	sprintf(s,"%d",otp);
}


