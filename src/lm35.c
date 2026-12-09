//lm35.c

// Include the user-defined data types.
#include "types.h"
// Include the ADC function declarations.
#include "adc.h"
// Include the ADC-related macro definitions.
#include "adc_defines.h"

// Declare variables to store the ADC digital value, analog voltage and temperature.
u32 adcDVal; f32 eAR,tDeg;

// Read the temperature from the LM35 sensor and return it in the requested unit.
f32 Read_LM35(u8 tType)
{

        // Read the ADC value from channel 1 and obtain its equivalent voltage.
        Read_ADC(CH1,&eAR,&adcDVal);
        // Convert the analog voltage into temperature in Celsius.
        tDeg=eAR * 100;
        // Check whether the requested temperature unit is Celsius.
        if(tType=='C');
        // Check whether the requested temperature unit is Fahrenheit.
        else if(tType=='F')
                // Convert the temperature from Celsius to Fahrenheit.
                tDeg=((tDeg * (9/5.0))+32);
        // Return the calculated temperature.
        return tDeg;
}
/* Read the temperature using two ADC channels (non-contact/differential method).
f32 Read_LM35_NP(u8 tType)
{
        // Declare variables to store the ADC digital values from both channels.
        u32 adcDVal1,adcDVal2;
        // Declare variables to store the analog voltages and calculated temperature.
        f32 eAR1,eAR2,tDeg;
        // Read the ADC value from channel 0 and obtain its equivalent voltage.
        Read_ADC(CH0,&eAR1,&adcDVal1);
        // Read the ADC value from channel 1 and obtain its equivalent voltage.
        Read_ADC(CH1,&eAR2,&adcDVal2);
        // Calculate the temperature using the difference between the two voltages.
        tDeg=(eAR1-eAR2) * 100;
        // Check whether the requested temperature unit is Celsius.
        if(tType=='C');
        // Check whether the requested temperature unit is Fahrenheit.
        else if(tType=='F')
                // Convert the temperature from Celsius to Fahrenheit.
                tDeg=((tDeg * (9/5.0))+32);
        // Return the calculated temperature.
        return tDeg;
// End of the commented-out function.
}*/
