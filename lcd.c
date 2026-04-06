/*
 * File:   lcd.c
 * Author: sony gowda
 *
 * Created on December 10, 2025, 3:11 PM
 */

#include "lcd.h"
static unsigned char lcd_initialized = 0;

void LCD_EnablePulse(void)
{
    LCD_EN = 1;
    __delay_us(10);
    LCD_EN = 0;
    __delay_us(50);
}

void LCD_Cmd(unsigned char cmd)
{
    LCD_RS = 0;
    LCD_RW = 0;
    LCD_DATA = cmd;       // Send full 8-bit command
    LCD_EnablePulse();
    __delay_ms(2);
}

void LCD_Write(unsigned char data)
{
    LCD_RS = 1;
    LCD_RW = 0;
    LCD_DATA = data;      // Send full 8-bit data
    LCD_EnablePulse();
    __delay_ms(2);
}

void LCD_WriteText(char *msg)
{
    while(*msg)
        LCD_Write(*msg++);
}

void LCD_SetCursor(unsigned char row, unsigned char col)
{
    unsigned char pos;
    if(row == 1) pos = LCD_FIRST_ROW + (col - 1);
    else pos = LCD_SECOND_ROW + (col - 1);
    LCD_Cmd(pos);
}

void LCD_Clear(void)
{
    LCD_Cmd(LCD_CLEAR);
    __delay_ms(2);
}

void LCD_Init(void)
{
    LCD_DATA_DIR = 0x00; // RD0-RD7 as output
    LCD_RS_DIR = 0;
    LCD_RW_DIR = 0;
    LCD_EN_DIR = 0;

    __delay_ms(20);

    LCD_Cmd(LCD_8BIT_2LINE);
    LCD_Cmd(LCD_DISP_ON_CUR_OFF);
    LCD_Cmd(LCD_ENTRY_MODE);
    LCD_Clear();

    lcd_initialized = 1;
}
