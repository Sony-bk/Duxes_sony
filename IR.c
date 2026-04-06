/*
 * File:   IR.c
 * Author: sony gowda
 *
 * Created on December 17, 2025, 4:10 PM
 */


#include <xc.h>
#include"IR.h"
#include"micro.h"
#include"config.h"

void IR_Init()
{
    ADCON1 = 0x0F;          //to convert all the pins to digital 
    IR_SENSOR_DIR = INPUT;      //making IR sensor as input
    LED_BULB_DIR = OUTPUT;          // making led as output
}


