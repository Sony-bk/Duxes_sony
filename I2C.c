/*
 * File:   I2C.c
 * Author: LENOVO
 *
 * Created on January 27, 2026, 10:24 AM
 */



#include <xc.h>           
#include "config.h"       
#include "I2C.h"          

void I2C_init(void)
{
    TRISC3 = 1;           
    TRISC4 = 1;           

    SSPCON1 = 0x28;       
    SSPCON2 = 0x00;       
    SSPADD = ((_XTAL_FREQ/4)/100000)-1; 
    
    SSPSTAT = 0x00;       
}

void I2C_Start(void)
{
    SSPCON2bits.SEN = 1;  
    while(SSPCON2bits.SEN); 
}

void I2C_Stop(void)
{
    SSPCON2bits.PEN = 1;  
    while(SSPCON2bits.PEN); 
}

void I2C_Write(unsigned char data)
{
    SSPBUF = data;        
    while(!SSPSTATbits.BF); 
    while(SSPCON2bits.ACKSTAT); 
}

void LCD_Send(unsigned char data)
{
    I2C_Start();           
    I2C_Write(LCD_ADDR);   
    I2C_Write(data);       
    I2C_Stop();            
}

void LCD_cmd(unsigned char cmd)
{
    unsigned char high = cmd & 0xF0;      // Extract high nibble
    unsigned char low = (cmd << 4) & 0xF0; // Extract low nibble

    LCD_Send(high | EN);  
    LCD_Send(high);      

    LCD_Send(low | EN);   
    LCD_Send(low);        

    __delay_ms(2);        
}

void LCD_Char(unsigned char data)
{
    unsigned char high = data & 0xF0;      // Extract high nibble
    unsigned char low = (data << 4) & 0xF0; // Extract low nibble

    LCD_Send(high | RS | EN); 
    LCD_Send(high | RS);      

    LCD_Send(low | RS | EN);  
    LCD_Send(low | RS);       

    __delay_ms(2);            // Wait for data to write
}

void LCD_String(const char *str)
{
    while(*str)              // Loop until null character
        LCD_Char(*str++);    // Send each character
}

void LCD_init(void)
{
    __delay_ms(20);          

    LCD_cmd(0x02);           
    LCD_cmd(0x28);           
    LCD_cmd(0x0C);           
    LCD_cmd(0x06);           
    LCD_cmd(0x01);           
}
