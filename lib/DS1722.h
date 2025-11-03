// DS1722.h
// Emma Angel
// eangel@hmc.edu
// 10/16/2025
// Header for tempertaure sensor functions 

#ifndef STM32L4_DS1722_H
#define STM32L4_DS1722_H

#include <stdint.h>
#include <stm32l432xx.h>

#define READ_CONFIG  ((unsigned char)0x00)
#define WRITE_CONFIG ((unsigned char)0x80)
#define READ_TEMPLSB ((unsigned char)0x01)
#define READ_TEMPMSB ((unsigned char)0x02)

///////////////////////////////////////////////////////////////////////////////
// Function prototypes
///////////////////////////////////////////////////////////////////////////////

/* Initializes the SPI protocol for the chip with a CPOL=0, CPHA=1, and baud rate of 312kHz
 */ 
void configDS(void);

/* Returns the temperature of the sensor at a given resolution
  Sets the thermoter resolution by sending the correct R2-R0 bits based on a bit resolution input
    R2   R1   R0          Resolution
    0    0    0           8-bit
    0    0    1           9-bit
    0    1    0           10-bit
    0    1    1           11-bit
    1    X    X           12-bit
    Returns the temperature reading of the sensor in Celcius
    Uses spiSendRecieve to read back in the temperature value and then convert to C
 */ 
float getTemp(int bit_res);

#endif