/*
File: main.c
Author: Emma Angel
Email: eangel@hmc.edu
Date: 11/2/2025
*/


#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include "main.h"

/////////////////////////////////////////////////////////////////
// Provided Constants and Functions
/////////////////////////////////////////////////////////////////
int current_res = 9;

//Defining the web page in two chunks: everything before the current time, and everything after the current time
char* webpageStart = "<!DOCTYPE html><html><head><title>E155 Web Server Demo Webpage</title>\
	<meta name=\"viewport\" content=\"width=device-width, initial-scale=1.0\">\
	</head>\
	<body><h1>E155 Web Server Demo Webpage</h1>";
char* ledStr = "<p>LED Control:</p><form action=\"ledon\"><input type=\"submit\" value=\"Turn the LED on!\"></form>\
	<form action=\"ledoff\"><input type=\"submit\" value=\"Turn the LED off!\"></form>";
// Adding in button for temp resolution
char* tempStr = "<p>Temperature Resolution Control:</p><form action=\"8-bit\"><input type=\"submit\" value=\"8-bit Resolution\"></form>\
    <form action=\"9-bit\"><input type=\"submit\" value=\"9-bit resolution\"></form>\
    <form action=\"10-bit\"><input type=\"submit\" value=\"10-bit resolution\"></form>\
    <form action=\"11-bit\"><input type=\"submit\" value=\"11-bit resolution\"></form>\
    <form action=\"12-bit\"><input type=\"submit\" value=\"12-bit resolution\"></form>";
char* webpageEnd   = "</body></html>";

//determines whether a given character sequence is in a char array request, returning 1 if present, -1 if not present
int inString(char request[], char des[]) {
	if (strstr(request, des) != NULL) {return 1;}
	return -1;
}

// reads in the temperature request message and returns the resolution integer
int updateTempResolution(char request[]){
  if (inString(request, "8-bit")==1) {
      current_res = 8;
  } if (inString(request, "9-bit")==1) {
      current_res = 9;
  } if (inString(request, "10-bit")==1) {
      current_res = 10;
  } if (inString(request, "11-bit")==1) {
      current_res = 11;
  } if (inString(request, "12-bit")==1) {
      current_res = 12;
  }
  return current_res;
}

int updateLEDStatus(char request[])
{
	int led_status = 0;
	// The request has been received. now process to determine whether to turn the LED on or off
	if (inString(request, "ledoff")==1) {
		digitalWrite(LED_PIN, PIO_LOW);
		led_status = 0;
	}
	else if (inString(request, "ledon")==1) {
		digitalWrite(LED_PIN, PIO_HIGH);
		led_status = 1;
	}

	return led_status;
}

/////////////////////////////////////////////////////////////////
// Solution Functions
/////////////////////////////////////////////////////////////////

int main(void) {
  configureFlash();
  configureClock();

  gpioEnable(GPIO_PORT_A);
  gpioEnable(GPIO_PORT_B);
  gpioEnable(GPIO_PORT_C);

  pinMode(LED_PIN, GPIO_OUTPUT);
  
  RCC->APB2ENR |= (RCC_APB2ENR_TIM15EN);
  initTIM(TIM15);

  digitalWrite(SPI_CS, 0); // moved before USART
  
  USART_TypeDef * USART = initUSART(USART1_ID, 125000);

  // Add SPI initialization code
  configDS();

  while(1) {
    /* Wait for ESP8266 to send a request.
    Requests take the form of '/REQ:<tag>\n', with TAG begin <= 10 characters.
    Therefore the request[] array must be able to contain 18 characters.
    */

    // Receive web request from the ESP
    char request[BUFF_LEN] = "                  "; // initialize to known value
    int charIndex = 0;
  
    // Keep going until you get end of line character
    while(inString(request, "\n") == -1) {
      // Wait for a complete request to be transmitted before processing
      while(!(USART->ISR & USART_ISR_RXNE));
      request[charIndex++] = readChar(USART);
    }

    // Update string with current LED state
    int led_status = updateLEDStatus(request);

    // Update string with the current resolution status 
    int res_status = updateTempResolution(request);

    
    // SPI code here for reading temperature
    float temp = getTemp(res_status);
    printf("Temperature %f \n", temp); // debugging
    printf("Resolution %d \n", res_status); // debugging
    delay_millis(TIM15, 100); // small delay for better performance at higher resolutions

    // Set the temperature status string
    char tempStatusStr[50];
    if (res_status == 8) {
      sprintf(tempStatusStr,"Temperature: %.0f C", temp);
    } else if (res_status == 9) {
      sprintf(tempStatusStr,"Temperature: %.1f C", temp);
    } else if (res_status == 10) {
      sprintf(tempStatusStr,"Temperature: %.2f C", temp);
    } else if (res_status == 11) {
      sprintf(tempStatusStr,"Temperature: %.3f C", temp);
    } else if (res_status == 12) {
      sprintf(tempStatusStr,"Temperature: %.4f C", temp);
    }


    char ledStatusStr[20];
    if (led_status == 1)
      sprintf(ledStatusStr,"LED is on!");
    else if (led_status == 0)
      sprintf(ledStatusStr,"LED is off!");

    // finally, transmit the webpage over UART
    sendString(USART, webpageStart); // webpage header code
    sendString(USART, ledStr); // button for controlling LED

    sendString(USART, "<h2>LED Status</h2>");


    sendString(USART, "<p>");
    sendString(USART, ledStatusStr);
    sendString(USART, "</p>");

    // Adding temperature stuff
    sendString(USART, "<h2>Temperature</h2>");
    sendString(USART, "<p>");
    sendString(USART, tempStatusStr);
    sendString(USART, "</p>");

    // Add resolution stuff 
    sendString(USART, tempStr); // button for temperature resolution

    sendString(USART, webpageEnd);
  }
}
