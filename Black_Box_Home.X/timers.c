#include <xc.h>
#include "timers.h"

//#include "main.h"


void init_timer2(void)
{    
    T2CKPS0=1;          //prescale =1:16;
    T2CKPS1=1;
    /* Setting the internal clock source */
   
    PR2=250;            //this is the limit TMR2=0->250  
    /* The timer interrupt is enabled */
 
    TMR2IE = 1;          //switch it off for now
    
     TMR2ON=0;           //Switch ON timer
}

