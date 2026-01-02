#include <xc.h>
#include "at24c04.h"
#include "i2c.h"

void init_at24c04(void)
{
    unsigned char dummy;
   
    dummy = eeprom_at24c04_random_read(SEC_ADDR);
    dummy = dummy & 0x7F;
    eeprom_at24c04_byte_write(SEC_ADDR, dummy);// ch = 0
}

unsigned char eeprom_at24c04_random_read(unsigned char addr)
{
    unsigned char data=0;         //recieved data
    
    i2c_start();
    i2c_write(SLAVE_WRITE);
    i2c_write(addr);            //mmeory loc
    i2c_rep_start();
    i2c_write(SLAVE_READ);
    data = i2c_read(0);
    i2c_stop();
    
    return data;
}

void eeprom_at24c04_byte_write(unsigned char addr, unsigned char data) // SEc_ADDR, data
{
    i2c_start();
    i2c_write(SLAVE_WRITE);
    i2c_write(addr);
    i2c_write(data);
    i2c_stop();
    
//    __delay_ms(3);
}

void eeprom_at24c04_str_write(unsigned char addr, unsigned char *data) // SEc_ADDR, data
{
    while(*data !=0 )
    {
        eeprom_at24c04_byte_write(addr, *data);
        data++;
        addr++;
    }
}