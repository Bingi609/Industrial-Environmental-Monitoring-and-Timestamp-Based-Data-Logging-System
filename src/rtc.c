//rtc.c
// Include the LPC21xx header file.
#include <LPC21xx.H>

// Include the RTC definitions.
#include "rtc_defnes.h"
// Include the data type definitions.
#include "types.h"
// Include the LCD function declarations.
#include "lcd.h"
// Include the LCD definitions.
#include "lcd_defines.h"
// Include the LM35 sensor function declarations.
#include "lm35.h"

#include "rtc.h"

// Declare Temp as an external variable.
extern f32 Temp;

// Array containing the names of the days of the week.
// Declare and initialize the array with day names.
u8 week[][4] = {"SUN","MON","TUE","WED","THU","FRI","SAT"};
//extern char week[][4];

/*
// Initialize the Real-Time Clock (RTC).
// Disable the RTC, configure its prescaler values,
// and enable the RTC.
*/
// Initialize the RTC.
void RTC_Init(void)
{

  // Disable and reset the RTC.
      //  CCR = RTC_RESET;
		// Select the RTC clock source.
		CCR=RTC_CLKSRC;

  // Configure the integer and fractional prescaler values.
      //  PREINT = PREINT_VAL;
        //PREFRAC= PREFRAC_VAL;

  // Enable the RTC.
        // Select the clock source and enable the RTC.
        CCR = RTC_CLKSRC|RTC_ENABLE;
				// CCR = RTC_ENABLE;



}

/*
// Read the current RTC time.
// hour: Pointer to store the current hour.
// minute: Pointer to store the current minute.
// second: Pointer to store the current second.
*/
// Get the current RTC time.
void GetRTCTimeInfo(s32 *hour, s32 *minute, s32 *second)
{
        *hour = HOUR;
        *minute = MIN;
        *second = SEC;
}

/*
// Display the RTC time on the LCD.
// hour: Hour value (0-23).
// minute: Minute value (0-59).
// second: Second value (0-59), separated by ':'.
*/
// Display the RTC time.
void DisplayRTCTime(u32 hour, u32 minute, u32 second)
{
                // Move the LCD cursor to the first line.
                CmdLCD(GOTO_LINE1_POS0);
                // Display the tens digit of the hour.
                CharLCD((hour/10)+48);
                // Display the units digit of the hour.
                CharLCD((hour%10)+48);
                // Display the separator.
                CharLCD(':');
                // Display the tens digit of the minute.
                CharLCD((minute/10)+48);
                // Display the units digit of the minute.
                CharLCD((minute%10)+48);
                // Display the separator.
                CharLCD(':');
                // Display the tens digit of the second.
                CharLCD((second/10)+48);
                // Display the units digit of the second.
                CharLCD((second%10)+48);

}

/*
// Read the current RTC date.
// date: Pointer to store the day of the month (1-31).
// month: Pointer to store the month (1-12).
// year: Pointer to store the year (four digits).
*/
// Get the current RTC date.
void GetRTCDateInfo(s32 *date, s32 *month, s32 *year)
{
        *date = DOM;
        *month = MONTH;
        *year = YEAR;
}

/*
// Display the RTC date on the LCD.
// date: Day of the month (1-31).
// month: Month value (1-12).
// year: Year value (four digits), separated by '/'.
*/

// Display the RTC date.
void DisplayRTCDate(u32 date, u32 month, u32 year)
{
                // Move the LCD cursor to the second line.
                CmdLCD(GOTO_LINE2_POS0);
                // Display the tens digit of the date.
                CharLCD((date/10)+48);
                // Display the units digit of the date.
                CharLCD((date%10)+48);
                // Display the separator.
                CharLCD('/');
                // Display the tens digit of the month.
                CharLCD((month/10)+48);
                // Display the units digit of the month.
                CharLCD((month%10)+48);
                // Display the separator.
                CharLCD('/');
                // Display the year on the LCD.
                IntLCD(year);
}
/*
// Set the RTC time.
// hour: Hour value to set (0-23).
// minute: Minute value to set (0-59).
// second: Second value to set (0-59).
*/
// Set the RTC time.
void SetRTCTimeInfo(u32 hour, u32 minute, u32 second)
{
        // Set the RTC hour.
        HOUR = hour;
        // Set the RTC minute.
        MIN = minute;
        // Set the RTC second.
        SEC = second;
}

/*
// Set the RTC date.
// date: Day of the month to set (1-31).
// month: Month to set (1-12).
// year: Year to set (four digits).
*/
// Set the RTC date.
void SetRTCDateInfo(u32 date, u32 month, u32 year)
{
        // Set the day of the month.
        DOM = date;
        // Set the month.
        MONTH = month;
        // Set the year.
        YEAR = year;
}

/*
// Get the current day of the week.
// day: Pointer to store the day (0=Sunday, ..., 6=Saturday).
*/
// Get the current day of the week.
void GetRTCDay(s32 *day)
{
        *day = DOW;
}

/*
// Display the current day of the week on the LCD.
// dow: Day of the week (0=Sunday, ..., 6=Saturday).
*/
// Display the current day of the week.
void DisplayRTCDay(u32 dow)
{
        // Move the LCD cursor to the second line.
        CmdLCD(GOTO_LINE2_POS12);
        // Display the corresponding day name.
        StrLCD(week[dow]);
}

/*
// Set the day of the week in the RTC.
// day: Day value to set (0=Sunday, ..., 6=Saturday).
*/
// Set the RTC day of the week.
void SetRTCDay(u32 day)
{
        // Update the RTC day register.
        DOW = day;
}

// Temperature display functions.

// Display the current temperature.
void DisplayTemp(void)
{
        // Move the LCD cursor to the temperature position.
        CmdLCD(GOTO_LINE1_POS11);
        // Read and display the temperature in Celsius.
        IntLCD(Read_LM35('C'));
        // Select the CGRAM location to store the custom character.
        CmdLCD(0x48);// Move the cursor to the CGRAM location.
        // Store the custom character pattern.
        StoreCustCharFont();
        // Move the LCD cursor to the custom character position.
        CmdLCD(GOTO_LINE1_POS13);
        // Display the custom temperature symbol.
        CharLCD(1);// Read the font from CGRAM address 0x48.
        // Move the LCD cursor to the next position.
        CmdLCD(GOTO_LINE1_POS14);
        // Display the Celsius unit.
        CharLCD('C');
}
