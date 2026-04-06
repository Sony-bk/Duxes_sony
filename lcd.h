/* 
 * File:   lcd.h
 * Author: sony gowda
 *
 * Created on December 10, 2025, 3:08 PM
 */
#ifndef XC_HEADER_TEMPLATE_H
#define	XC_HEADER_TEMPLATE_H

#include <xc.h> // include processor files - each processor file is guarded.  
#include "config.h"
#define LCD_DATA       LATD
#define LCD_DATA_DIR   TRISD

#define LCD_RS         LATCbits.LATC0
#define LCD_RW         LATCbits.LATC1
#define LCD_EN         LATCbits.LATC2

#define LCD_RS_DIR     TRISCbits.TRISC0
#define LCD_RW_DIR     TRISCbits.TRISC1
#define LCD_EN_DIR     TRISCbits.TRISC2

/* LCD Commands */
#define LCD_CLEAR           0x01
#define LCD_ENTRY_MODE      0x06
#define LCD_DISP_ON_CUR_OFF 0x0C
#define LCD_8BIT_2LINE      0x38
#define LCD_FIRST_ROW       0x80
#define LCD_SECOND_ROW      0xC0

/* Function prototypes */
void LCD_Init(void);
void LCD_Cmd(unsigned char cmd);
void LCD_Write(unsigned char data);
void LCD_WriteText(char *msg);
void LCD_SetCursor(unsigned char row, unsigned char col);
void LCD_Clear(void);

#endif	/* XC_HEADER_TEMPLATE_H */

