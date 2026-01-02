/* 
 * File:   main.h
 * Author: CFT
 *
 * Created on 22 April, 2020, 11:03 PM
 */
#include "adc.h"
#include "clcd.h"
#include "define_black_box.h"
#include "digital_keypad.h"
#include "ds1307.h"
#include "i2c.h"

#include "at24c04.h"
#include "timers.h"
#include "uart.h"
#include <string.h>


#ifndef MAIN_H
#define	MAIN_H

#define RETURN_BACK             0x02
#define LOGIC_SUCCESS           0x01
#define TASK_SUCCESS            0x11
#define TASK_FAIL               0x22

#define DASHBORD_FLAG           0x01    
#define LOGIN_FLAG              0x02
#define LOGIN_MENU_FLAG         0x04
#define VIEW_LOG_FLAG           0x08
#define CLEAR_LOG_FLAG          0x10

#define DOWNLOAD_LOG_FLAG       0x20
#define SET_TIME_FLAG           0x40
#define CHANGE_PASSWORD_FLAG    0x80
#define RESET_NOTHING           0x00
#define RESET_PASSWORD          0x01

#define RESET_LOGIN_MENU        0x02
#define RESET_MEMORY            0x04
#define RESET_VIEW_LOG_POS      0x08
#define RESET_TIME               0x10
#define LED1                    RD0

#endif	/* MAIN_H */

