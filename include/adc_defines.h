//adc_defines.h


// Include the RTC definitions.
#include "rtc_defnes.h"

// Define the oscillator frequency as 12 MHz.
#define FOSC 12000000
//#define CCLK (FOSC*5)
//#define PCLK (CCLK/4)

// Define the ADC clock frequency as 3 MHz.
#define ADCCLK 3000000

// Calculate the ADC clock divider value.
#define CLKDIV ((PCLK/ADCCLK)-1)

// Definitions for the ADCR register.

// Define the bit position for the clock divider (bits 8-15).
#define CLKDIV_BITS        8 //@8-15

// Define the power-down control bit position.
#define PDN_BIT            21

// Define the ADC conversion start bit position.
#define ADC_CONV_START_BIT 24

// Definitions for the ADDR register.

// Define the starting bit position of the digital conversion data (bits 6-15).
#define DIGITAL_DATA_BITS 6//@6-15

// Define the ADC conversion completion status bit.
#define DONE_BIT          31

// Define the ADC input pin configurations.

// Define AIN0 on pin P0.27.
#define AIN0_PIN_0_27 0x00400000

// Define AIN1 on pin P0.28.
#define AIN1_PIN_0_28 0x01000000

// Define AIN2 on pin P0.29.
#define AIN2_PIN_0_29 0x04000000

// Define AIN3 on pin P0.30.
#define AIN3_PIN_0_30 0x10000000

// Define ADC channel numbers.

// Define ADC channel 0.
#define CH0 0

// Define ADC channel 1.
#define CH1 1

// Define ADC channel 2.
#define CH2 2

// Define ADC channel 3.
#define CH3 3

// Add more definitions as required.
