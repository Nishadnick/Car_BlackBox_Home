/*
 * File:   main.c
 */

#include <xc.h>
#include "main.h"

#pragma config WDTE = OFF        // Watchdog Timer Enable bit (WDT disabled)
#define PERIOD                 102
#define MAX_DUTY              102


unsigned char clock_reg[3];  // HH MM SS                  //this is used to save time in array of variables
unsigned char time[7],sec,wait;                         //taking out 1 char at a atime for CLCD display
char log[11];                                           //to save the log in an array of single chacs
char *gear[]={"GN","GR","G1","G2","G3","G4"};           //char pointer of array to convenitnly store th events
//              0    1    2    3    4    5
static void init_config(void) 
{
      init_adc(); 
    
    init_digital_keypad();                          //initailaise everytng you can find here
    init_i2c(100000); //100K
    init_at24c04();
    
    init_timer2();
    //init_uart(9600);
    init_clcd();
    GIE = 1;                            //global bit
    PEIE=1;                                //peripheral  bit
}
void main(void) 
{     
    char menu_pos,wait=0;                       //menu position that we get from logic pos
    unsigned short speed=0;             //    ,adc_reg_val_2;     //1023 or potentiometer
    unsigned char event[3]="ON";                //the default event
    unsigned char event_flag=0, key,pre_key,gr=0;       //event and saving backup keys
    unsigned char control_flag=DASHBORD_FLAG, reset_flag;       //used for fresh run of program
    init_config();
    
    //log_car_event(event,speed);
    eeprom_at24c04_str_write(0x00,"0101");      //0x00 to 0x04 PASSWORD  
    
    while (1) 
    {      
        speed = (read_adc(CHANNEL0))/10; // pot1     
        if(speed>99)
        {   speed=99;   }                       //limiting speed
        key=read_digital_keypad(STATE);
        //__delay_us(3000);
        
        if(key==SW1)
        {        
            strcpy(event,"C ");
            log_car_event(event, speed);
        }
        else if(key==SW2 && gr<=5)   //up
        {           
            strcpy(event,gear[gr]);                     //increment and decrement event
            log_car_event(event, speed);
            gr++;
        }
        else if(key==SW3 && gr>0)  //down
        {           
            gr--;
            strcpy(event,gear[gr]);
            log_car_event(event, speed);
        }
        else if((control_flag==LOGIN_MENU_FLAG) && (read_digital_keypad(LEVEL)==SW4 && wait++==10))       //LONG PRESS
        //else if((read_digital_keypad(LEVEL)==SW4) && (wait++==10))
        {       
            wait=0;
            //(key == //LONG KEY PRESS)    
            clear_screen();
            
            if(menu_pos>0 && menu_pos<4)            //limiting condition
                { menu_pos++; }
            switch(menu_pos)
                {           //call function or change a flag main.h
                    case 0:     
                        clear_screen();
                        control_flag=VIEW_LOG_FLAG;                //VIEW LOG
                        reset_flag =RESET_VIEW_LOG_POS;                //set the flags and resetting conditions     
                           //clcd_print("VIEW LOG",LINE1(0));
                        clcd_putch(menu_pos+'0',LINE1(15));
                        break;
                    case 1:   
                        clear_screen();
                        control_flag=CLEAR_LOG_FLAG;               //CLEAR LOG
                        reset_flag=RESET_MEMORY;                    //so that it directs the flow to its option
                           //clcd_print("CLEAR LOG",LINE1(0));
                        clcd_putch(menu_pos+'0',LINE1(15));
                        break;
                    case 2:     
                        //clear_screen();
                        control_flag=DOWNLOAD_LOG_FLAG;            //DOWNLOAD LOG
                        //reset_flag=                          //and resetters will give the initial first condtions 
                           //clcd_print("LONGPRESSWORK",LINE1(0));
                        clcd_putch(menu_pos+'0',LINE1(15));
                        break;
                    case 3:     
                        clear_screen();
                        control_flag= SET_TIME_FLAG ;              //SET TIME  
                        reset_flag=RESET_TIME;
                           //clcd_print("SET TIME",LINE1(0));
                        clcd_putch(menu_pos+'0',LINE1(15));
                        break;
                    case 4: 
                        clear_screen();
                        control_flag= CHANGE_PASSWORD_FLAG ;       //CHANGE PASSWORD
                        reset_flag=RESET_PASSWORD ;
                           //clcd_print("CHANGE PASS",LINE1(0));
                        clcd_putch(menu_pos+'0',LINE1(15));         //this is just an indication
                        break;
                }
        }
        else if(control_flag==DASHBORD_FLAG && (key==SW4 || key==SW5) && wait++<10)
        {                                                       //this will prompt for password
           // key=ALL_RELEASED;
            wait=0;
            clear_screen();                        
            clcd_print("ENTER PASSWORD",LINE1(0) );           
            clcd_write(CURSOR_POS,INST_MODE);                   //the position is preset
            clcd_write(DISP_ON_AND_CURSOR_ON,INST_MODE);
            control_flag=LOGIN_FLAG;                        //go to login screen
            reset_flag=RESET_PASSWORD;
            TMR2ON=1;            
        }
        switch(control_flag)
        {
            case DASHBORD_FLAG:
            {
                //clcd_print(event,LINE2(11));
                //speed = read_adc(CHANNEL0); // pot1 
                disp_dashbord(event,speed);             //dashbord will ust show everyting on CLCD screen
                //get_time(clock_reg);
                // display_time(clock_reg);
            }
                break;
            case LOGIN_FLAG:
            {
                switch(login(key,reset_flag))
                {
                    case RETURN_BACK:
                        control_flag=DASHBORD_FLAG;
                        clcd_write(CURSOR_POS,INST_MODE);           
                        clcd_write(DISP_ON_AND_CURSOR_OFF,INST_MODE);
                        
                        __delay_us(100);
                        TMR2ON=0;           //we clear aall the timer conditions and closed the clock
                        break;   
                    case TASK_SUCCESS:
                        clear_screen();
                        control_flag=LOGIN_MENU_FLAG;           //while coming back from program
                        reset_flag=RESET_LOGIN_MENU;            //we also direct its flow to the next event we decided
                        clcd_write(DISP_ON_AND_CURSOR_OFF,INST_MODE);
                        __delay_us(100);
                        TMR2ON=0;
                        continue;
                        break;
                }
            }
            break;
            case LOGIN_MENU_FLAG:
                menu_pos=login_menu(key,reset_flag);              //reset flag are also important to give start condition
                break;
                
            case VIEW_LOG_FLAG:
                if( view_log(key,reset_flag,control_flag)==LOGIN_MENU_FLAG)
                {
                    control_flag=LOGIN_MENU_FLAG;               //just re-routing using the condition flags
                    reset_flag=RESET_LOGIN_MENU;
                    key=ALL_RELEASED;
                }
                else if( view_log(key,reset_flag,control_flag)==DASHBORD_FLAG)
                {
                    control_flag=DASHBORD_FLAG;
                    reset_flag=RESET_NOTHING;
                    key=ALL_RELEASED;
                }
                break;
                
            case CLEAR_LOG_FLAG:                //this option is working fine, 
                if(clear_log(reset_flag)==TASK_SUCCESS)         //the long press seems to accept the short press kick first
                {
                    control_flag=LOGIN_MENU_FLAG;
                    //reset_flag=RESET_LOGIN_MENU;
                    TMR2ON=0;
                    clear_screen();
                }                     
                break;
                
            case DOWNLOAD_LOG_FLAG:
                    if(download_log()==TASK_SUCCESS)
                    {
                        control_flag=DASHBORD_FLAG;
                        reset_flag=RESET_NOTHING;
                        key=ALL_RELEASED;
                        TMR2ON=0;
                        clear_screen(); 
                    }
                break;
                
            case SET_TIME_FLAG:
                    if(reset_time(key,reset_flag)==TASK_SUCCESS)
                    {
                        control_flag=DASHBORD_FLAG;
                        reset_flag=RESET_NOTHING;
                        key=ALL_RELEASED;
                        TMR2ON=0;
                        clear_screen(); 
                    }
                break;
                
            case CHANGE_PASSWORD_FLAG:
                //reset_pass(key,reset_flag);
            /*    if(reset_pass(key,reset_flag)==RETURN_BACK)
                {
                        control_flag=DASHBORD_FLAG;
                        clcd_write(CURSOR_POS,INST_MODE);           
                        clcd_write(DISP_ON_AND_CURSOR_OFF,INST_MODE);
                        
                        __delay_us(100);
                        TMR2ON=0;
                }   */
                if(reset_pass(key,reset_flag)==TASK_SUCCESS)
                {
                        clear_screen();
                        control_flag=LOGIN_FLAG;
                        reset_flag=RESET_NOTHING;
                        clcd_write(DISP_ON_AND_CURSOR_OFF,INST_MODE);
                        __delay_us(100);
                        TMR2ON=0;
                        continue;
                }   
                break;              
        }
        reset_flag=RESET_NOTHING;     
    }
    return;
}
