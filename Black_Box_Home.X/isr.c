#include <xc.h>
#include "main.h"

extern unsigned char sec,return_time;
//unsigned long int actual;
void __interrupt() isr(void)
{
    static unsigned int  count=0 ;   
    if (TMR2IF == 1)
    {        
        //PR2 reg made the ticks buffer 250       //for 1:1 prescale count is 20000 for 1 sec
        //if (++count == 625)           //for 1:16  count is 1250 for 1 sec   and 625 for half sec
        if (++count == 1250)            //for 1:4 count is 5000 for 1 sec. 2500 for half sec.
        {                               //1250*4=5000 made 4 parts hence actual 4 = 1 sec
            //actual++;                   //every 1/4 second the value actual will increment
            //if(actual++==13)
            //{actual=0;}
            count=0;
            if(sec>0)
            {   sec--;  }                   
            else if (return_time > 0 && sec == 0)
            {   return_time--;    }
        }
        TMR2IF = 0;
    } 
    
}