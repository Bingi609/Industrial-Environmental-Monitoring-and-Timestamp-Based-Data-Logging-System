//ADC.c

// Include the LPC21xx header file.
#include <LPC21xx.h>
// Include the user-defined data types.
#include "types.h"
// Include the delay function definitions.
#include "delay.h"
// Include the ADC-related macro definitions.
#include "adc_defines.h"

// Declare an array to store the ADC channel pin configurations.
u32 adcChSel[4]={AIN0_PIN_0_27,
                 // Store the configuration for ADC channel 1.
                 AIN1_PIN_0_28,
                 // Store the configuration for ADC channel 2.
                 AIN2_PIN_0_29,
                 // Store the configuration for ADC channel 3.
                 AIN3_PIN_0_30
                };

// Initialize the ADC for the selected channel.
void Init_ADC(u32 chNo)
{
        // Clear the previous pin configurations of P0.27 to P0.30.
        // Clear the required bits in PINSEL1.
        PINSEL1&=~(adcChSel[chNo]);
        // Configure the selected pin as its corresponding ADC input pin.
        // Set the required bits in PINSEL1.
        PINSEL1|=adcChSel[chNo];
        // Configure the ADC control register.
        // Enable the ADC and set its clock division value.
        ADCR|=(1<<PDN_BIT)|(CLKDIV<<CLKDIV_BITS);
}

// Read the analog input and return its digital value and equivalent voltage.
void Read_ADC(u32 chNo,f32 *eAR,u32 *adcDVal)
{
        // Clear the previously selected ADC channel.
        // Clear the previous ADC control settings.
        ADCR&=0xFFFFFF00;
        // Select the required ADC channel and start conversion.
        // Set the conversion start bit and channel selection bit.
        ADCR|=((1<<ADC_CONV_START_BIT)|(1<<chNo));
        // Wait for the ADC conversion time.
        // Provide a delay of 3 microseconds.
        delay_us(3);
        // Check whether the ADC conversion is completed.
        // Wait until the DONE bit becomes 1.
        while(((ADDR>>DONE_BIT)&1)==0);
        // Stop the ADC conversion.
        // Clear the conversion start bit.
        ADCR&=~(1<<ADC_CONV_START_BIT);
        // Extract the 10-bit digital value from the ADC result register.
        *adcDVal=((ADDR>>DIGITAL_DATA_BITS)&1023);

        // Convert the digital value into its corresponding analog voltage.
        *eAR=*adcDVal * (3.3/1023);
}
