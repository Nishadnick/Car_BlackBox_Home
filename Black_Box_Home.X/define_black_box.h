/* 
 * File:   clock.h
 */

#ifndef CLOCK_H
#define	CLOCK_H
void clear_screen(void);
void get_time(unsigned char *clock_reg);
void display_time(unsigned char *clock_reg);
void display_speed(unsigned short adc_reg_val_1);
void disp_dashbord(unsigned char *event, unsigned short speed);
void log_event();
void log_car_event(unsigned char *event, unsigned short speed);
char login(unsigned char key, unsigned char reset_flag);
char login_menu(unsigned char key, unsigned char reset_flag);
char view_log(unsigned char key,unsigned char reset_flag,unsigned char control_flag);
char clear_log(unsigned char reset_flag);
char download_log(void);
char reset_pass(unsigned char key,unsigned char reset_flag);
char reset_time(unsigned char key,unsigned char reset_flag);


#endif	/* CLOCK_H */

