// home application based on mode0,1   
//bluetooth mode and manual mode by using cthis controlling the "fan and bulb".

#include<lpc21xx.H>
#include"uart0_header.h"
#include"enti0_interrupt_header.h"
#define LED (1<<17)
#define FAN  (1<<18)
//#define  sw  ((IOPIN0>>14)&1)
#define sw_led ((IOPIN0>>14)&1)
#define sw_fan ((IOPIN0>>15)&1)
  
unsigned int temp;
volatile unsigned int flag=0;
unsigned int c=0,c1=0,c2=0;
void eint0_handler(void)__irq
{
  flag =!flag;
  EXTINT = 1<<0;   //ENABLE  EINT0
  VICVectAddr=0;
}
int main()
{
   IODIR0 |=LED | FAN;
   IOSET0 = FAN;
   uart0_init(9600);
   eint0_init();
   config_vic_for_eint0();
   while(1)
  {    
          if(flag==0)
          {
          uart0_tx_string("enter your choose dear:\r\n");
          uart0_tx_string("A) for LED  ON \r\n");
          uart0_tx_string("B) FOR LED OFF \r\n");
          uart0_tx_string("a) for FAN ON \r\n");
          uart0_tx_string("b) for FAN OFF \r\n");
          uart0_tx_string("\r\n");
          temp=uart0_rx();  //  
          uart0_tx(temp);         //loop back
          //while(uart0_rx() !=13);
    
     switch(temp)
                                           {
          case 'A' :IOSET0 =LED;
                    uart0_tx_string("\r\n");
                    uart0_tx_string("LED ON \r\n");
                                break;
          case 'B' :IOCLR0 =LED;
                uart0_tx_string("\r\n");
                    uart0_tx_string("LED OFF \r\n");
                                break;
          case 'a' :IOCLR0 =FAN;
                    uart0_tx_string("\r\n");
                                uart0_tx_string("FAN ON \r\n");
                                break;
          case 'b' :IOSET0 =FAN;
                    uart0_tx_string("\r\n");
                                uart0_tx_string("FAN OFF \r\n");
                                break;
          default  :uart0_tx_string("\r\n");
                        uart0_tx_string("SORRY DEAR INVALID OPTION TRY AGAIN ONCE\r\n");
                        break;
           }
           }

           //manual mode 
      else
          {
                if(sw_led ==0)     //press
                {
                while(sw_led ==0);       //release
                c1=!c1;  // c=0, c=!0=1
                if(c1==1)
                {
                IOSET0=LED;
                uart0_tx_string("LED ON \r\n");
                }
                else
                {
                IOCLR0 =LED;
                        uart0_tx_string("LED OFF\r\n");
                        }
                }
           if(sw_fan ==0)         //press
           {
              while(sw_fan==0); //release
                        c2=!c2;
          if(c2==1){
                    IOCLR0 =FAN;
                        uart0_tx_string("FAN ON \r\n");
                        }
                  else{
                    IOSET0=FAN;
                        uart0_tx_string("FAN OFF \r\n");
                        }
                }
           }
         }

 }

                                                                                                                                                                  1,8           Top
