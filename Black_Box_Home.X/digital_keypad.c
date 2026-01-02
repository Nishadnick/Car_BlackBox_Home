#include <xc.h>
#include "digital_keypad.h"

void init_digital_keypad(void)
{
    /* Set Keypad Port as input */
    KEYPAD_PORT_DDR = KEYPAD_PORT_DDR | INPUT_LINES;
}

unsigned char read_digital_keypad(unsigned char mode)
{
    static unsigned char once = 1;
   
    unsigned char wait = 0,key=(KEYPAD_PORT & INPUT_LINES),pre_key;
    /*pre_key=key;
    if (((KEYPAD_PORT & INPUT_LINES) != ALL_RELEASED) && wait++>=5 && pre_key==SW4)
    {
        wait=0;
        return LONG4;
    }
    else if (((KEYPAD_PORT & INPUT_LINES) != ALL_RELEASED) && wait++>=5 && pre_key==SW5)
    {
        wait=0;
        return LONG5;
    }*/
    
    if (mode == LEVEL_DETECTION)
    {
        return KEYPAD_PORT & INPUT_LINES;
    }
    else
    {
       // wait=0;
        if ((key != ALL_RELEASED) && once)
        {
            once = 0;
            
            return KEYPAD_PORT & INPUT_LINES;
        }
        else if (key == ALL_RELEASED)
        {
            once = 1;
        }
    }
    
    return ALL_RELEASED;
}
