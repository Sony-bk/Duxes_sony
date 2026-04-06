/*
 * File:   UART.c
 * Author: LENOVO
 *
 * Created on January 19, 2026, 11:06 AM
 */


#include "UART.h"
#include"config.h"

void UART_Init(void)
{
    TRISC6 = 0;   // TX output
    TRISC7 = 1;   // RX input

    SPBRG = 129;   // 9600 baud @ 20 MHz
    TXSTAbits.BRGH = 1; // high speed
    TXSTAbits.SYNC = 0; // Asynchronous mode
    RCSTAbits.SPEN = 1; // Enable serial port
    TXSTAbits.TXEN = 1; // Enable transmit
    RCSTAbits.CREN = 1; // Enable receive
}

char UART_Read(void)
{
    while(!PIR1bits.RCIF); // Wait until data received
    return RCREG;
}

void UART_Write(char data)
{
    while(!TXSTAbits.TRMT); // Wait until TX ready
    TXREG = data;
}
