/*
 * File:   main.c
 * Author: sony gowda
 *
 * Created on 5 December, 2025, 3:28 PM
 */


#include<xc.h>
#include<stdio.h>
#include"config.h"
#include"interfaceselector.h"
#include"pinconfig.h"
#include"stdtypes.h"
#include "lcd.h"
#include"sevensegment.h"
#include"L293 MOTOR.h"
#include"IR.h"
#include"LM35.h"
#include"HC_SR04.h"
#include"UART.h"
#include"SPI.h"
#include"max7219.h"
#include "I2C.h"


void main(void) 
{
    
#if (BLINK_LED_INTERFACE_ENABLE == STD_ON)
    
    KEYPRESS_LED_DIR = 0x0u;
    while(1)
    {
        KEYPRESS_LED = STD_ON;
        __delay_ms(1000);
        
        
        KEYPRESS_LED = STD_OFF;
        __delay_ms(1000);
    }    
#endif
    
      
#if (KEYPRESS_LED_INTERFACE_ENABLE == STD_ON)
    
    
    KEYPRESS_LED_DIR = OUTPUT;
    KEYPRESS_KEY_DIR = INPUT;
    
    
    while(TRUE)
    {
        if(STD_ON == KEYPRESS_KEY)
        {
            KEYPRESS_LED = 1;
        }
        else
        {
            KEYPRESS_LED = 0;
        }        
    }  
#endif
    
     
    
#if (LED_TOGGLE_KEYPRESS_DEBOUNCE_ENABLE == STD_ON)
    
    KEYPRESS_KEY_DIR = INPUT;
    KEYPRESS_LED_DIR = OUTPUT;
    
    boolean keystate = FALSE;
    
    while(TRUE)
    {
        
        
        if((STD_ON == KEYPRESS_KEY) && (keystate == FALSE))
        {
            __delay_ms(20);
            if((STD_ON == KEYPRESS_KEY) && (keystate == FALSE))
            {
                keystate = TRUE;
                
                
                KEYPRESS_LED = !KEYPRESS_LED;
                        
            }    
        }
        
        
        if((STD_ON == KEYPRESS_KEY) && (keystate == TRUE))
        {
            __delay_ms(20);
            if((STD_ON == KEYPRESS_KEY) && (keystate == TRUE))
            {
                keystate = FALSE;                        
            }    
        }
    }    
#endif
    
#if (LCD_16x2_LCD_INTERFACE_ENABLE == STD_ON)   
    LCD_Init();
    LCD_SetCursor(1,1);
    LCD_WriteText("8-bit LCD Mode");
    LCD_SetCursor(2,1);
    LCD_WriteText("Hello World");
    
    
#endif
 
    
    #if(SEVEN_SEGMENT_INTERFACE_ENABLE == STD_ON)


    unsigned char i;
    SEG_Init(); // Function to initialize 7-segment
    for (i = 60; i >= 0; i--) {
        SEG_DisplayNumber(i); // Display the number on the 7-segment display
        __delay_ms(500); // Wait for 500ms
    }
    while (1) {
        // Infinite loop 

    }
#endif

    
 #if(L293_MOTOR_INTERFACE_ENABLE == STD_ON)

    MOTOR_Init();

    while (1) {

        // Both motors forward
        MotorA_Forward();
        MotorB_Forward();
        __delay_ms(2000);

        // Stop both motors
        MotorA_Stop();
        MotorB_Stop();
        __delay_ms(1000);

        // Both motors backward
        MotorA_Backward();
        MotorB_Backward();
        __delay_ms(2000);

        // Stop both motors
        MotorA_Stop();
        MotorB_Stop();
        __delay_ms(1000);

    }
#endif
    
    
#if(IR_SENSOR_INTERFACE_ENABLE == STD_ON)
    
    IR_Init();              //initialize the pin modes
   
    while (1) 
    {
        if (IR_SENSOR == HIGH)      //object detected
        {
            LED_BULB = HIGH;        //led ON
        }
        
        else                        // else it will be OFF
            
        {
            LED_BULB = LOW;         //led OFF
        }
    }
#endif
    
#if(LM35_SENSOR_INTERFACE_ENABLE == STD_ON && LCD_16x2_LCD_INTERFACE_ENABLE == STD_ON )

    char string[16];
    
    ADC_Init();
    LCD_Init();

    while (1) {
                
      float  tempC =  ADC_GetTemperature();          
        sprintf(string, "Temp: %.2f C", tempC);     // Format string

        LCD_SetCursor(1, 1);
        LCD_WriteText(string);

        __delay_ms(1000);
    }

#endif
    
    

#if(HC_SR04_SENSOR_INTERFACE_ENABLE == STD_ON && LCD_16x2_LCD_INTERFACE_ENABLE == STD_ON)
  
    HCSR04_Init();   // Initialize HC-SR04 ultrasonic sensor 
    LCD_Init();      // Initialize 16x2 LCD display

    while(1)
    {
       unsigned int dist = HCSR04_Read();     // Read distance from ultrasonic sensor
       DisplayDistance(dist);                 // Display the measured distance on LCD
       __delay_ms(500);                        
    } 
    
#endif
    
    
#if(UART_INTERFACE_ENABLE == STD_ON && KEYPRESS_LED_INTERFACE_ENABLE == STD_ON)
    
    
    LED_TRIS = 0;   // LED output
    LED = 0;        // LED OFF initially

    UART_Init();

    while(1)
    {
        char data = UART_Read();  // Wait for incoming data

        if(data == '1')
        {
            LED = 1;          // Turn LED ON
        }
        else if(data == '0')
        {
            LED = 0;          // Turn LED OFF
        }
    }
#endif

    
#if(SPI_INTERFACE_ENABLE == STD_ON && KEYPRESS_LED_INTERFACE_ENABLE == STD_ON)

    
    TRISC = 0x00;   // Set PORTC as output
    LATC  = 0x00;   // Clear PORTC

    SPI_Init();        // Initialize SPI 
    MAX7219_Init();    // Initialize MAX7219

    while (1)
    {
        Scroll_Text(); // Display SONY continuously
    }
#endif

#if(I2C_INTERFACE_ENABLE == STD_ON )
   
    
    I2C_init();       
    LCD_init();       

    LCD_cmd(0x80);              // Move cursor to first line   
    LCD_String("HELLO DUXES");  // Display text   

    LCD_cmd(0xC0);                // Move cursor to first line
    LCD_String("HELLO MERCURY");  // Display text
    

    while(1);         

#endif
  
}

