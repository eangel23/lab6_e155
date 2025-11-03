// DS1722.c
// Emma Angel
// eangel@hmc.edu
// 11/2/2025
// Defines the functions for the DS1722 temperature sensor, configures the SPI and gets the temperature reading

#include "DS1722.h"
#include "STM32L432KC_SPI.h"
#include "STM32L432KC_GPIO.h"
#include "STM32L432KC_TIM.h"

////////////////////////////////////////////////////////////////////////////////////////////////////
// DS1722 Helper Functions
////////////////////////////////////////////////////////////////////////////////////////////////////

void configDS(){
    // intialize SPI
    initSPI(7, 0, 1); // br = 80MHz/256, CPOL = 0, CPHA = 1
}
// void setResolution(int bit_res){
//    // Write to configuration register
//    unsigned char set_res = 0x00; 
//    if (bit_res == 8) {
//        set_res = 0xE0;
//    } else if (bit_res == 9) {
//        set_res = 0xE2; // 11100010
//    } else if (bit_res == 10){
//        set_res = 0xE4;
//    } else if (bit_res == 11) {
//        set_res = 0xE6;
//    } else if (bit_res == 12) {
//        set_res = 0xE8;
//    } else {
//        set_res = 0xE0;
//    }
//    digitalWrite(SPI_CS, 1);
//    spiSendReceive(WRITE_CONFIG); // byte to write to config reg
//    spiSendReceive(set_res);
//    digitalWrite(SPI_CS, 0);
//}

float getTemp(int bit_res){
  // set the resolution bits
  unsigned char set_res = 0x00; 
    if (bit_res == 8) {
        set_res = 0xE0;
    } if (bit_res == 9) {
        set_res = 0xE2;
    } if (bit_res == 10){
        set_res = 0xE4;
    } if (bit_res == 11) {
        set_res = 0xE6;
    } if (bit_res == 12) {
        set_res = 0xE8;
    }
    // set resolution
    digitalWrite(SPI_CS, 1);
    spiSendReceive(WRITE_CONFIG); // byte to write to config reg
    spiSendReceive(set_res);
    digitalWrite(SPI_CS, 0);
    
    // need to read LSB and read MSB and then decode to a temperature
    digitalWrite(SPI_CS, 1);
    spiSendReceive(READ_TEMPMSB);
    unsigned char temp_MSB = spiSendReceive(0x11); // dummy bits to read back temp MSB
    digitalWrite(SPI_CS, 0);

    digitalWrite(SPI_CS, 1);
    spiSendReceive(READ_TEMPLSB);
    unsigned char temp_LSB = spiSendReceive(0x11); // dummy bits to read back temp LSB
    digitalWrite(SPI_CS, 0);

    // Convert to degress Celsius
    int16_t raw_data = ((uint16_t)temp_MSB << 8) | temp_LSB;

    // Convert to a decimal value
    float temp = (float)raw_data / (float) 256.0;  // 8 fractional bits

    // return the temperature
    return temp;
}