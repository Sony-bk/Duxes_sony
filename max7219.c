/*
 * File:   max7219.c
 * Author: LENOVO
 *
 * Created on January 22, 2026, 10:37 AM
 */


#include "config.h"
#include "SPI.h"
#include "pinconfig.h"
#include "max7219.h"


//  WRITE TO MAX7219 
void MAX7219_Write(unsigned char reg, unsigned char data)
{
    CS = 0;                 // Enable MAX7219
    __delay_us(5);

    SPI_Write(reg);         // Send register address
    SPI_Write(data);        // Send data

    CS = 1;                 // Latch data
    __delay_us(5);
}

//  MAX7219 INITIALIZATION
void MAX7219_Init(void)
{
    MAX7219_Write(0x0F, 0x00);   // Disable display test
    MAX7219_Write(0x0C, 0x01);   // Normal operation
    MAX7219_Write(0x09, 0x00);   // No decode mode
    MAX7219_Write(0x0B, 0x07);   // Scan all 8 rows
    MAX7219_Write(0x0A, 0x08);   // Brightness
}

//  8x8 LETTER DATA 
// Letters: S O N Y
const unsigned char font[][8] =
{

    {0x3E,0x40,0x40,0x3C,0x02,0x02,0x7C,0x00}, // S
    {0x3C,0x42,0x42,0x42,0x42,0x42,0x3C,0x00}, // O
    {0x42,0x62,0x52,0x4A,0x46,0x42,0x42,0x00}, // N
    {0x42,0x24,0x18,0x18,0x18,0x18,0x18,0x00}  // Y
};

#define LETTERS_COUNT 4   // Number of letters in SONY

//  DISPLAY SINGLE LETTER 
void Display_Letter(const unsigned char letter[8])
{
    unsigned char row;
    for (row = 0; row < 8; row++)
    {
        // MAX7219 rows are addressed from 1 to 8
        MAX7219_Write(row + 1, letter[row]);
    }
}

//  DISPLAY NAME 
void Scroll_Text(void)
{
    unsigned char i;
    for (i = 0; i < LETTERS_COUNT; i++)
    {
        Display_Letter(font[i]);   // Display each letter
        __delay_ms(600);           // Delay between letters
    }
}
