#include<lpc21xx.h>
void eint0_handler(void)__irq;
void eint0_init()
{
  PINSEL1 |=1<<0;   // P0.16 CONFIGURE
  EXTMODE =1<<0;   //EDGE TRIGGER
  EXTPOLAR =0 ;    //SELECT ACTIVE LOW
}
void config_vic_for_eint0()
{
   VICIntSelect =0;   //irq
   VICVectCntl0 = (1<<5)|14;
   VICVectAddr0 =(unsigned int)eint0_handler;
   VICIntEnable=1<<14;
}
