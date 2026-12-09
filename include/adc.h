//adc.h

// Include the data type definitions.
#include "types.h"

// Function declaration to initialize the selected ADC channel.
void Init_ADC(u32 chNo);

// Function declaration to read the ADC value and store the converted result.
void Read_ADC(u32 chNo,f32 *eAR,u32 *adcDVal);
