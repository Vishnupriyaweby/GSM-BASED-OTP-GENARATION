#include<LPC21XX.H>
#define LCD_D 0xffe
#define RS 1<<1
#define E 1<<3
void cmd(unsigned char CMD);
void data(unsigned char data);
void delays(unsigned int s){
 T0PR=15000000-1;
	T0TCR=1;
	while(T0TC<s);
	T0TCR=3;
	T0TCR=0;
}
void delayms(unsigned int ms){
 T0PR=15000-1;
	T0TCR=1;
	while(T0TC<ms);
	T0TCR=3;
	T0TCR=0;
}
void cmd(unsigned char CMD){
    IOCLR0=LCD_D;
	IOSET0=CMD;
	IOCLR0=RS;
	IOSET0=E;
	delayms(200);
	IOCLR0=E;
}
void data(unsigned char data){
     IOCLR0=LCD_D;
	 IOSET0=data;
	 IOSET0=RS;
	 IOSET0=E;
	 delayms(200);
	 IOCLR0=E;
}
void integer(int n){
  int a[5],i=0;
  if(n==0){
     data(0);
  }
  else{
     if(n<0){
	    data('-');
	 }
      n=-n;
	 while(n!=0){
	   a[i++]=(n%10);
	   n=n/10;
	 }
	 for(i-=1;i>=0;i--){
	   data(a[i]);
	 }
  
  }
}


void string(char *s){
int p=0;
    while(*s){
	  data(*s);
	  s++;
	  p++;
	  if(p==16){
	    cmd(0xc0);
	  }
	}
}

