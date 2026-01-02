/* 
 * File:   ds1307.h
 */



#ifndef AT24C04_H
#define	AT24C04_H

#define SLAVE_WRITE             0b10100000 // 0xD0      A0
#define SLAVE_READ              0b10100001 // 0xD1      A1

#define SEC_ADDR                0x00

void init_at24c04(void);
unsigned char eeprom_at24c04_random_read(unsigned char addr);
void eeprom_at24c04_byte_write(unsigned char addr, unsigned char data); // SEc_ADDR, data
void eeprom_at24c04_str_write(unsigned char addr, unsigned char *data); // SEc_ADDR, data
#endif	/* AT24C04_H */

