#include"header.h"
#include<string.h>
int c=3;
int main(){
    //muruga
	char s[5],*otps;
	 cmd(0X80);
	 led_r();
    string("GSM BASED SMART");
		cmd(0XC0);
	 string("SEQURITY SYSTEM");
   delayms(200);
	//request
	cmd(0X80);
    string("DOOR LOCKED");
		cmd(0XC0);
	 string("SEND REQUEST");
	uart_rxstring(s);
	
	if(strcmp(s,"OTP")==0){
      otps=uart_sndotp();
    }
		else{  
cmd(0X80);
	  string("INVALID MESSAGE");
}
		
	cmd(0X80);
	  string("OTP SENT");
	cmd(0XC0);
	 string("CHECK YOUR PHONE");	
   
	  uart_rxstring(s);
		
		if(strcmp(s,otps)==0){
			  //lcd
      	cmd(0X80);
	      string("ACCESS GRANTED");
	      cmd(0XC0);
	      string("DOOR OPENED");
			 //led green
	  		led_g();
			//buzzer
			  buzzer(200);
			//door open close
		  	motor_clk();
			  delays(2);
			  motor_antclk();
			  //to normal state
		  	led_r();
		  	c=0;
    }
		else{
			 c--;
			if(c==0){
        	cmd(0X80);
	        string("SYSTEM BLOKED");
	        cmd(0XC0);
	        string("WAIT:30 SEC");
			   	delays(30);
			   	buzzer(30000);
				}
				else{
					cmd(0X80);
	        string("WRONG OTP!");
	        cmd(0XC0);
	        string("ATTEMPT LEFT : ");			     
	        data(c+48);	 
          buzzer(200);}			
    }		
}

