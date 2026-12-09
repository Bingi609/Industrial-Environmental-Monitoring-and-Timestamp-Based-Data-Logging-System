//MAIN.c

// Include the main header file containing required declarations and definitions.
#include "main.h"

// Set the temperature threshold to 35 degrees Celsius.
u32 TT=35;

// Temporary variable to store the current temperature.
f32 tt;


// Declare and initialize the flag used to request RTC configuration.
volatile unsigned char rtc_config_requested = 0;

// Main function: execution starts from here.


int main()
{

    // Configure the buzzer pin as an output.
    SETBIT(IODIR0,BUZZER); // Set BUZZER pin as output.
        // Set the buzzer output pin LOW initially.
        SETBIT(IOCLR0,BUZZER);

    // Initialize all required peripherals and modules.
    all_init();

    // Set the initial RTC time (hours, minutes, seconds).
    SetRTCTimeInfo(15,37,00);
    // Set the initial RTC date (day, month, year).
    SetRTCDateInfo(29,10,2026);      
        // Set the day of the week in the RTC.
        SetRTCDay(4);

        // Transmit the temperature, time and date heading through UART.
        //UARTTxStr("Temparature   Time    Date\t");
        // Turn ON the LCD display and turn OFF the cursor.
        CmdLCD(DSP_ON_CUR_OFF);


    // Continuously execute the application.
    while(1)
    {
                // Read the temperature from the LM35 sensor in Celsius.
                tt=Read_LM35('C');
       // Check whether the current temperature is greater than 35 degrees Celsius.

       // Execute this condition when the temperature exceeds the threshold.
       if(tt>TT)
       // Display the alert information on the LCD.
       {  
                        alert_info();
             }

       // Check whether the switch has been pressed.
       // Execute this condition when the temperature is not above the threshold.
       else if(rtc_config_requested)// Switch press detected.
       {                 
                // Enter the RTC time and date editing mode.
                menu_edit_mode();

       }
         // Execute normal operation when no alert or RTC configuration request is active.
         // Check this condition when the previous conditions are false.
        else if(flag==0)
        {
            // Display the normal operating information.
            disp_info();   
        }
     }
}
