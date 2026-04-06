/*
 * File:   SPI.c
 * Author: LENOVO
 *
 * Created on January 22, 2026, 10:14 AM
 */


#include "config.h"
#include "SPI.h"

//  SPI INITIALIZATION 
void SPI_Init(void)
{
    // Configure SPI pins
    TRISCbits.TRISC5 = 0;   // RC5 - SDO (Master Out Slave In)
    TRISCbits.TRISC3 = 0;   // RC3 - SCK (Clock)
    TRISCbits.TRISC0 = 0;   // RC0 - CS (Chip Select)

    SSPSTAT = 0x40;      // CKE = 1,Data changes on rising edge
    SSPCON1 = 0x20;  // Enable SPI (Fosc/4)
}

//   SPI WRITE FUNCTION
void SPI_Write(unsigned char data)
{
    SSPBUF = data;              // Load data into SPI buffer
    while (!PIR1bits.SSPIF);    // Wait until transmission complete
    PIR1bits.SSPIF = 0;         // Clear SPI interrupt flag
}
