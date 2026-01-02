/*
 * File:   main.c
 */

#include <xc.h>
#include "main.h"
#include "clcd.h"
#pragma config WDTE = OFF        // Watchdog Timer Enable bit (WDT disabled)

extern unsigned char clock_reg[3];  // HH MM SS     //this is used to save time in array of variables
extern unsigned char time[7];       //taking out 1 char at a atime for CLCD display
unsigned char sec,return_time;
extern unsigned char wait;
static unsigned char pass_change;   //flag to indicate pass change
char the_change,ind;                    
char log[11];                       //to save the log in an array of single chacs
 unsigned int vpos;                 //position to jump addresses and use in clear_log
char sys_pass[4];                   //original pass word when new password is not set
char pos = -1;                      //pos becomes 0 when we go to start logging 
int event_count=-1;                 //everytime we change an event we use this
char *menu[]={"View Log","Clear Log","Download Log","Set Time","Change Password"};

void clear_screen(void)             //clears old screen
{
    clcd_write(CLEAR_DISP_SCREEN, INST_MODE);
    __delay_us(500);
}

void get_time(unsigned char *clock_reg)
{
     //char time[9];  // "HH:MM:SS"
     
    clock_reg[0] = read_ds1307(HOUR_ADDR); // HH -> BCD             //the address for time
    clock_reg[1] = read_ds1307(MIN_ADDR); // MM -> BCD 
    clock_reg[2] = read_ds1307(SEC_ADDR); // SS -> BCD 
        
    time[0] = ((clock_reg[0] >> 4) & 0x03) + '0';       // HH -> //6 bits 0011 1111
    time[1] = (clock_reg[0] & 0x0F) + '0';                          //units
    time[2] = ((clock_reg[1] >> 4) & 0x07) + '0';       // MM   //7 bits 0111 1111
    time[3] = (clock_reg[1] & 0x0F) + '0';                           //units
    time[4] = ((clock_reg[2] >> 4) & 0x07) + '0';       // SS   //7 bits 0111 1111
    time[5] = (clock_reg[2] & 0x0F) + '0';                           //units
    time[6] = '\0';
}
void display_time(unsigned char *clock_reg)
{
    //BCD Format 
    //clock_reg[0] = HH
    //clock_reg[1] = MM
    //clock_reg[2] = SS
   
    /* To store the time in HH:MM:SS format */
    clcd_putch(time[0], LINE2(2)); // HH:MM:SS          //get time from time[]
    clcd_putch(time[1], LINE2(3));
    clcd_putch(':', LINE2(4));
    clcd_putch(time[2], LINE2(5));
    clcd_putch(time[3], LINE2(6));
    clcd_putch(':', LINE2(7));
    clcd_putch(time[4], LINE2(8));
    clcd_putch(time[5], LINE2(9));
}
void display_speed(unsigned short speed)
{
    char buff[3];

    buff[0] = (speed/10) + '0';//10%10 -> 0 + '0'               //potentiometer
    buff[1] = (speed%10) + '0';//10%10 -> 0 + '0' 
    buff[2] = '\0';    
    clcd_putch(buff[0], LINE2(14));   
    clcd_putch(buff[1], LINE2(15)); 
    
}
void disp_dashbord(unsigned char *event, unsigned short speed)
{
    
    clcd_print("  TIME     E  SP",LINE1(0));                    //Display everyting
   
    get_time(clock_reg);
    display_time(clock_reg);
    
    display_speed(speed);
    
    clcd_print(event,LINE2(11));
}


  
char login(unsigned char key, unsigned char reset_flag)
{
        
       static char new_pass[4];                     //container whenever a user inputs password
       static unsigned char i=0,attempt_rem;
       if(reset_flag==RESET_PASSWORD)
        {
           i=0;
           attempt_rem = 3;
           return_time=5;                            //this is the counter which enables us to stay in login screen
           new_pass[0]='\0';                        //long enough to enter pass
           new_pass[1]='\0';                           //initally the pass is set like this
           new_pass[2]='\0';
           new_pass[3]='\0';
           key=ALL_RELEASED;
        }
      
       if(return_time==0)                           //when time is up we go to a dfferent screen 
       {  return RETURN_BACK;  }
       
       if(key==SW4 && i<4)        //'0'             //input till capacity is filled
        {
          
            new_pass[i]='0';
            clcd_putch('*',LINE2(6 + i));           //we increment input position from 6th
            i++;
            return_time=5;                          //re populate extra time 
        }
       else if(key==SW5 && i<4)   //'1'
        {
           
            new_pass[i]='1';
            clcd_putch('*',LINE2(6 + i));
            i++;
            return_time=5;
        }
      
       if(i==4)                                         //if charc capacity is finished, we check for pass
        {
            for(int j=0; j<4; j++)
            {
                if(pass_change!=1)                      //flag to tell is new pass is set
                {
                    sys_pass[j]=eeprom_at24c04_random_read(j);      //extract pass from eeprom
                    pass_change=0;                                  //for initial conditon pass is always system fed pass
                }
            }
          
            if(strncmp(new_pass, sys_pass,4)==0)        //different function
            {                                           //if pass is same then we LOGIN!!
              //clcd_print("Pass is CORRECT ",LINE1(0));
              //__delay_ms(4000);
                //Correct pass grants LOGIN
                return TASK_SUCCESS;
            }
            else
            {
                attempt_rem--;                          //this is no. of attemps that we are loosing
                if(attempt_rem==0)
                {
                   //BLOCKED 
                     clear_screen();
                     
                    clcd_write(DISP_ON_AND_CURSOR_OFF,INST_MODE);
                    __delay_us(100);
                    clcd_print(" YOU'R BLOCKED ",LINE1(0));
                    clcd_print(" wait..  60secs",LINE2(0));
                    sec=60;                                 //setttle for the no. of secs we have to wait 
                                                             // if attempts are finsihed
                    while(sec)                           
                    { 
                        
                        clcd_putch((sec/10+'0'),LINE2(9));    //we block user by displaying a slow countdown               
                        clcd_putch((sec%10+'0'),LINE2(10));  
                    }
                    attempt_rem=3;                              //refersh the no. of attempts
                }
                else
                {
                    clear_screen();
                    clcd_print(" WRONG PASSWORD ",LINE1(0));    //prompt of wrong pass
                    clcd_putch(attempt_rem+'0',LINE2(0));
                    clcd_print("Attempt Remains",LINE2(2));
                    __delay_ms(3000);
                }
                clear_screen();
                clcd_print(" ENTER PASSWORD ",LINE1(0));
                clcd_write(CURSOR_POS,INST_MODE);               //prompt for inset password
                clcd_write(DISP_ON_AND_CURSOR_ON,INST_MODE);
                
                i=0;
                return_time=5;
            }
       
        }
       return 5;
    }

char login_menu(unsigned char key, unsigned char reset_flag)
{
    static char menu_pos;
//*menu[]={"View Log","Clear Log","Download Log","Set Time","Change Password"};
    if(reset_flag==RESET_LOGIN_MENU)                        //this is the start of menus
    {
        menu_pos=0;
    }
    if(key==SW5 && menu_pos < 4)                
    {
        menu_pos++;
        clear_screen();
        
    }
    else if(key==SW4 && menu_pos > 0)               //traversal
    {
        menu_pos--;
        clear_screen();       
    }
   
    if(menu_pos <= 3 )
    {
         clcd_putch('*',LINE1(0));
        clcd_print(menu[menu_pos],LINE1(2));
        clcd_print(menu[menu_pos+1],LINE2(2));
    }
    else if(menu_pos == 4 )                         //traverse *
    {
        clcd_print(menu[menu_pos-1],LINE1(2));
        clcd_print(menu[menu_pos],LINE2(2));
        clcd_putch('*',LINE2(0));
    }
    return menu_pos;                            // this thing we send back to main menu call for position
}

void log_car_event(unsigned char *event, unsigned short speed)                  //general function can be called anywhere anytime
{
    get_time(clock_reg);                    //clock_Reg has time in numeric values
    strncpy(log,time,6);           //6char      
    strncpy(&log[6],event,2);      //2char
                                            //making a log of time , speed and event
    log[8]= (speed/10)+'0';     //speed
    log[9]= (speed%10)+'0';
    
    log_event();                //total 10 chars/event
}

void log_event()
{
    int add;
    //add=5;
    ++pos;  //pos=0 
    if(pos==10)             //10 events
   {
       pos=0;
   }
    add = (pos*10)+5;   //add=5                     //jump locations for address
  
    eeprom_at24c04_str_write(add,log);              //stuff this log in a memory location
  
   if(event_count<10)                               //increment event count
  {
       event_count++;
  }
  
}

char view_log(unsigned char key,unsigned char reset_flag,unsigned char control_flag)
{
    
  
    unsigned char vadd,vlog[10],i,index;            //address for jumping and char array to temp store log to display
    key=read_digital_keypad(STATE);
    if(reset_flag==RESET_VIEW_LOG_POS)
    {
        vpos=0;                                 //get to start position
        
    }
    if(event_count==-1)                         //no events
    {
        clcd_print("# TIME     E  SP",LINE1(0));
        clcd_print(" No Logs Found ",LINE2(0));
         //return RESET_NOTHING;
        if((control_flag==VIEW_LOG_FLAG) && (read_digital_keypad(LEVEL)==SW4) && wait++>=10)
        //if((key==SW4) && wait==10 )read_digital_keypad(LEVEL)
        {
        wait=0;                     //PRESS ATLEAST FOR 5 SECs
        clear_screen();
        return LOGIN_MENU_FLAG;             //go to logic screen 
        }
        if((control_flag==VIEW_LOG_FLAG) && (read_digital_keypad(LEVEL)==SW5) && wait++>=10)
        {
        wait=0;                     //PRESS ATLEAST FOR 5 SECs
        clear_screen();
        return DASHBORD_FLAG;                //go to dashbord  
        }
    }
    else
    {         
        //++vpos;  //pos=0 
        if(key==SW4 && vpos > 0 )               //PRESS a number of times to traverse the log list
        {
            vpos--;
            clear_screen();                         //have to press a little longer
            //vadd = (vpos*10)+5;
            //clcd_putch(vpos+'0',LINE1(0));           
        }
        else if(key==SW5 && vpos < event_count)      //PRESS a number of times to traverse the log list
        {
            vpos++;                             //the buttons are slow
            clear_screen();
            //vadd = (vpos*10)+5;
            //clcd_putch(vpos+'0',LINE1(0));            
        }
        else if(vpos>9 || vpos<1)           //10 events     //over cover of the position
        {
            vpos=0;
        }
        vadd = (vpos*10)+5;   //add=5   //vpos=0,1,2,3...vadd=5,15,25...jumping address
    
        //index=vpos/2;
        
        clcd_print("# TIME     E  SP",LINE1(0));
        for(i=0;i<10;i++)                               //traverse the events number
        {
            vlog[i]=eeprom_at24c04_random_read(vadd+i);           //traversing the chars of vlog array
        }
        clcd_putch(vpos+'0',LINE2(0));
        clcd_putch('\0',LINE2(1));
        clcd_putch(vlog[0],LINE2(2));
        clcd_putch(vlog[1],LINE2(3));
        clcd_putch(':',LINE2(4));
        clcd_putch(vlog[2],LINE2(5));
        clcd_putch(vlog[3],LINE2(6));
        clcd_putch(':',LINE2(7));
        clcd_putch(vlog[4],LINE2(8));                   //this is the char log array
        clcd_putch(vlog[5],LINE2(9));
         clcd_putch('\0',LINE2(10));
        clcd_putch(vlog[6],LINE2(11));
        clcd_putch(vlog[7],LINE2(12));
         clcd_putch('\0',LINE2(13));
        clcd_putch(vlog[8],LINE2(14));
        clcd_putch(vlog[9],LINE2(15));
        __delay_ms(200);
    }                                                                                        
       if((control_flag==VIEW_LOG_FLAG) && (read_digital_keypad(LEVEL)==SW4) && wait++>=15)
        //if((key==SW4) && wait==10 )read_digital_keypad(LEVEL)
        {
        wait=0;                     //PRESS ATLEAST FOR 5 SECs
        clear_screen();
        return LOGIN_MENU_FLAG;           //go to logic screen 
        }
        if((control_flag==VIEW_LOG_FLAG) && (read_digital_keypad(LEVEL)==SW5) && wait++>=15)
        {
        wait=0;                     //PRESS ATLEAST FOR 5 SECs
        clear_screen();
        return DASHBORD_FLAG;            //go to dashbord  
        }
    
    
}

char clear_log(unsigned char reset_flag)                //the LONG PRESS sw4 is not stable for this 
{                                                       //but the logic and function works fine
    clear_screen();
    clcd_print("  LOGS CLEARED  ",LINE1(0));
    clcd_print("  SUCCESSFULLY  ",LINE2(0));
    return_time=5;
        TMR2ON=1;                           //start the timer to count down return_time
    while(return_time)
    { 
               
        clcd_print("  LOGS CLEARED  ",LINE1(0));
        clcd_print("  SUCCESSFULLY  ",LINE2(0)); 
    }
    if(reset_flag==RESET_MEMORY)               //after the clearing go to dashbord
    {
        vpos=-1;
        pos=-1;                             //make these values so theat new values will be over written
        event_count=-1;
        return TASK_SUCCESS;
    }
    return TASK_FAIL;
}

char download_log(void)
{
    init_uart(9600);                            //initialise here otherwise  uart don't work
    unsigned char i,upos=0,uadd,vlog[10],index=0;
    if(event_count==-1)                         //incase no events
    {
        clcd_print("# TIME     E  SP",LINE1(0));
        clcd_print(" No Logs Found ",LINE2(0));        
    }
    else
    {     
        if(upos>9 || upos<1)           //10 events
        {
            upos=0;
        }
         //index=upos/2;
       // void puts(const char *s)
       // void putchar(unsigned char data)
        
        clcd_print("# TIME     E  SP",LINE1(0));        //just an indication
        clcd_print("UART",LINE2(4));
        
        //Start displaying logs 
		puts("Logs :");
		putchar('\n');
		putchar('\n');
		putchar('\r');
        puts("# TIME     E  SP");
        putchar('\n');
		putchar('\n');
        for(upos=0;upos<event_count;upos++)             //cycle through events
        { 
            uadd = (upos*10)+5;   //add=5   //upos=0,1,2,3...vadd=5,15,25...jump address
            for(i=0;i<10;i++)
            {
                vlog[i]=eeprom_at24c04_random_read(uadd+i);         //access all chars of log 
            }
            putchar(upos+'0');
            putchar(' ');
            putchar(vlog[0]);
            putchar(vlog[1]);
            putchar(':');
            putchar(vlog[2]);
            putchar(vlog[3]);
            putchar(':');
            putchar(vlog[4]);               //putchar will send everything to uart
            putchar(vlog[5]);
             putchar(' ');
            putchar(vlog[6]);
            putchar(vlog[7]);
             putchar(' ');
            putchar(vlog[8]);
            putchar(vlog[9]);
            putchar('\n');
            putchar('\r');
            
            __delay_ms(100);
        }
        return_time=5;                      //timer part to count down display time
        TMR2ON=1;             
        while(return_time)
        { 
               
        clcd_print(" LOGS DOWNLOAD  ",LINE1(0));
        clcd_print("  SUCCESSFUL  ",LINE2(0)); 
        }
       
    return TASK_SUCCESS;
    }    
}

char reset_pass(unsigned char key,unsigned char reset_flag)
{        
    
        static unsigned int i;              //index of input
    static char change_pass[4];             //container to get the new password
    
     //clcd_print(" ENTER PASSWORD ",LINE1(0));
     clcd_write(LINE2(6),INST_MODE);
    // clcd_write(DISP_ON_AND_CURSOR_ON,INST_MODE);
     //  __delay_ms(500);
        
    if(reset_flag==RESET_PASSWORD)          //initialise the new pass
    {
        i=0,pass_change=0;
        return_time=5;
        change_pass[0]='\0';
        change_pass[1]='\0';
        change_pass[2]='\0';
        change_pass[3]='\0';
        key=ALL_RELEASED;
    }
    //key=read_digital_keypad(STATE);*/
    
     if(i<4)                        //if index of input is less
     {
         clcd_print("ENTER NEW PASS:",LINE1(0));
     }
        if(key==SW4 )    
        {               
            change_pass[i]='0';
            clcd_putch('*',LINE2(6 + i));       
            i++;
            return_time=5;          //we need to give time again and agian  
            if(i==4)    
            clear_screen();
        }
       //if((key=read_digital_keypad(STATE))==SW5 && i<4)   //'1'
        else if(key==SW5 )   
        {   
            change_pass[i]='1';
            clcd_putch('*',LINE2(6 + i));
            i++;
            return_time=5;          //or else it won't take input!   
            if(i==4)
            clear_screen();                 
        }
        if(i==4)                //when enough chars are passed then we check
        {
            clear_screen();            
            change_pass[4]='\0';   
            i++;
            strncpy(sys_pass,change_pass,4);            //selected copy into system pass
            if(strncmp(change_pass,sys_pass,4)==0)          //chk if new system pass is ok
            {
                clear_screen();
                clcd_print("#PASSWORD  ",LINE1(0));
                clcd_print(sys_pass,LINE2(3));   
                clcd_print(change_pass,LINE2(9));
            pass_change=1;                          //flag indicating pass change is SUCCESS
            __delay_ms(1500);
            //return_time=10;
            }
        if(pass_change==1)                          //Further used in Resets
        {  
            return_time=5;
            TMR2ON=1;             
            while(return_time)                          //again timer countdown
            {               
                clcd_print(" PASS CHANGED ",LINE1(1)); 
                clcd_print(" SUCCESSFULLY ",LINE2(1)); 
                
            }
            return  TASK_SUCCESS;
        }               
    }       
}

char reset_time(unsigned char key,unsigned char reset_flag)
{
    static unsigned int new_time[3];                //int array to store 2 digit numerical value
    static unsigned char modify,blinking=1,count;       //modify is the position in question that we intend to change
    unsigned char mask, time_flag=0;                    //blikning isa flag to tell when to blink
    if(reset_flag==RESET_TIME)
    {
        new_time[0]=(time[0]-'0')*10+(time[1]-'0');         //get 2 digit numerical values of HH:MM:SS
         //new_time[1]=(time[1]-'0');
          new_time[1]=(time[2]-'0')*10+(time[3]-'0'); 
           //new_time[3]=(time[3]-'0');
            new_time[2]=(time[4]-'0')*10+(time[5]-'0');
             //new_time[5]=(time[5]-'0');
        clcd_print("Time (HH:MM:SS)",LINE1(0));
        key = ALL_RELEASED;
    }
    
    if(key==SW4)                //the Blinking part just used to incremtnt the value
    {        
        if(modify==0)               //if position is 1st
        {
            new_time[modify]++;        
            if(new_time[modify]>23)
            {
                new_time[modify]=0;
            }                    
        }
        else if(modify==1)           //if position is 2st
        {
            new_time[modify]++;        
            if(new_time[modify]>59)     //limiting condition
            {
                new_time[modify]=0;
            }                  
        }
        else if(modify==2)           //if position is 3st
        {
            new_time[modify]++;       
            if(new_time[modify]>59)
            {
                new_time[modify]=0;
            }                                             
        }
    }
    if(key==SW5)                    //change the position
    {
        if(modify++>1)              //this condition should be 3 but it for some reason it is working for this
        {        modify=0;   }      //maybe because we are scaning 2 places at once
    }
    if(key==SW6)                    //save this time as new current time
    {
            get_time(clock_reg);         
			mask = ((new_time[0] / 10 ) << 4 ) | new_time[0] % 10 ; 
			clock_reg[0] = (clock_reg[0] & 0xc0) | mask ;           //fill 6 bits-> 5 4 . 3 2 1 0
			write_ds1307(HOUR_ADDR, clock_reg[0] );                 //for hours
			mask = ((new_time[1] / 10 ) << 4 ) | new_time[1] % 10 ; 
			clock_reg[1] = (clock_reg[1] & 0x80) | mask;            //fill 7bit -> 6 5 4 . 3 2 1 0
			write_ds1307(MIN_ADDR, clock_reg[1] );                  //for mins
			mask = ((new_time[2] / 10 ) << 4 ) | new_time[2] % 10 ; 
			clock_reg[2] = (clock_reg[2] & 0x80) | mask;            //fill 7bit -> 6 5 4 . 3 2 1 
			write_ds1307(SEC_ADDR, clock_reg[2] );                   //for secs
            clear_screen();
                                    //we are saving and ipdating the time in ds1307 beacuse the clock will not stop
           
            time_flag=1;
    }
    
     if(count++==10)                //this si for Blinkking secs
        {
            count=0;
            blinking=!blinking;             //negate the condition everytime
        clcd_putch( new_time[0] / 10 + 48, LINE2(0));
		clcd_putch( new_time[0] % 10 + 48 , LINE2(1));
		clcd_putch( ':', LINE2(2));
		clcd_putch( new_time[1] / 10 + 48, LINE2(3));
		clcd_putch( new_time[1] % 10 + 48, LINE2(4));
		clcd_putch( ':', LINE2(5));
		clcd_putch( new_time[2] / 10 + 48 , LINE2(6));
		clcd_putch( new_time[2] % 10 + 48, LINE2(7));
        
        
            if(blinking)
            {
                if(modify==0)            
                {   clcd_print("  ",LINE2(0)); }           //the position that we'll just clear for the time being
                else if(modify==1)                      //could've used cursor macro but that was too much
                {   clcd_print("  ",LINE2(3)); }
                else if(modify==2) 
                {   clcd_print("  ",LINE2(6)); }
            } 
        }    
                    
        if(time_flag==1)
        {  
            return_time=5;
            TMR2ON=1;                               //agani the timer countdown
            while(return_time)
            {               
                clcd_print(" TIME CHANGED ",LINE1(1)); 
                clcd_print(" SUCCESSFULLY ",LINE2(1)); 
                
            }
            return  TASK_SUCCESS;
        }
        else
        {  return  TASK_FAIL;}
    
}