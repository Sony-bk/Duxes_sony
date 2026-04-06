/* 
 * File:   SPI.h
 * Author: LENOVO
 *
 * Created on January 22, 2026, 10:13 AM
 */

#ifndef SPI_H
#define	SPI_H

// Initializes SPI module in MASTER mode
void SPI_Init(void);

// Sends one byte via SPI
void SPI_Write(unsigned char data);

#endif	/* SPI_H */

