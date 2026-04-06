/* 
 * File:   I2C.h
 * Author: LENOVO
 *
 * Created on January 27, 2026, 10:24 AM
 */

#ifndef I2C_H
#define I2C_H


#define LCD_ADDR 0x4E   // PCF8574 I2C address

#define RS 0x01
#define RW 0x02
#define EN 0x04

void I2C_init(void);
void I2C_Start(void);
void I2C_Stop(void);
void I2C_Write(unsigned char data);

void LCD_cmd(unsigned char cmd);
void LCD_Char(unsigned char data);
void LCD_String(const char *str);
void LCD_init(void);

#endif


