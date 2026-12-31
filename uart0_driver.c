 /// uart0_driver.c

#include<lpc21xx.h>
#include"uart0_header.h"
extern unsigned int flag;
void uart0_init(unsigned int baud)
{
        unsigned int pclk,res=0;
        if(VPBDIV==0X0)
           pclk=15000000;
        else if(VPBDIV == 0X01)
            pclk=60000000;
        else if(VPBDIV==0X02)
           pclk=30000000;

        res=pclk/(16*baud);

        PINSEL0 |=0X05;
        U0LCR  =0X83;                   // UNCLOCK THE BAUDRASTE
        U0DLL  =res & 0xFF;                             //extract the loweeer bits
        U0DLM  =(res >> 8) & 0XFF;     // extract the higher bits
        U0LCR =0X03;
}

     ///  tramitter 1 byte data
#define THRE ((U0LSR >> 5)&1)
void uart0_tx(unsigned char data)
{
      U0THR=data;
          while(THRE ==0);
}
 /// REXCEIVER SECTION 1 BYTE DATA NEEDED

#define RDR (U0LSR&1)
unsigned char uart0_rx()
{
    while(RDR==0)
        {
        if(flag==1)
        return 0;
        }
        return U0RBR;
}

void uart0_tx_string(char *p)
{
     while(*p !=0)
         {
          uart0_tx(*p);
          p++;
         }
}

