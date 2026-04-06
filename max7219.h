/* 
 * File:   max7219.h
 * Author: LENOVO
 *
 * Created on January 22, 2026, 10:37 AM
 */

#ifndef MAX7219_H
#define	MAX7219_H


// Initialize MAX7219
void MAX7219_Init(void);

// Write data to MAX7219 register
void MAX7219_Write(unsigned char reg, unsigned char data);

// Display one letter on 8x8 LED matrix
void Display_Letter(const unsigned char letter[8]);

// Display the name (SONY)
void Scroll_Text(void);


#endif	/* MAX7219_H */

