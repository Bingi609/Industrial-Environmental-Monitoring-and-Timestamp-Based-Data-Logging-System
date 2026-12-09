//LCD.c

// Include the LPC21xx header file.
#include<LPC21xx.h>
// Include the delay function definitions.
#include"delay.h"
// Include the LCD-related macro definitions.
#include"lcd_defines.h"
// Include the user-defined data types.
#include"types.h"
// Include the general macro definitions.
#include"defines.h"

// Send an 8-bit command or data value to the LCD.
void DispLCD(u8 val)
{
        // Set RW LOW to select write operation.
        IOCLR0=rw;//Clear P0.14 (RW pin) of LCD.
        // Send 8-bit data through P0.5 to P0.12.
        WRITEBYTE(IOPIN0,5,val);//Write command/data to P0.5-P0.12.
        // Set the Enable pin HIGH to enable the LCD.
        IOSET0=en;//Set P0.15 (EN pin) HIGH.
        // Wait for the required LCD timing.
        delay_ms(2);//Minimum delay of 450 nsec expected.
        // Set the Enable pin LOW to complete the operation.
        IOCLR0=en;//Clear P0.15 (EN pin) of LCD.
        // Wait before sending the next command or data.
        delay_ms(5);
}

// Send a command instruction to the LCD.
void CmdLCD(u8 cmd)
{
        // Set RS LOW to select command register.
        IOCLR0=rs;//Clear P0.13 (RS pin) of LCD.
        // Send the command to the LCD.
        DispLCD(cmd);
}

// Initialize the LCD.
void InitLCD(void)
{
        // P0.5 to P0.15 are configured as GPIO pins by default.
        // Configure LCD data, RS, RW and EN pins as output pins.
        IODIR0|=((LCD_DAT<<5)|(rs)|(rw)|(en));

        // Wait for the LCD power-up initialization time.
        delay_ms(20);//Minimum 15 msec required.
        // Configure the LCD to operate in 8-bit, 1-line mode.
        CmdLCD(MODE_8BIT_1LINE);//Enable 8-bit mode.
        // Wait for the required initialization delay.
        delay_ms(10);//Minimum 5 msec required.
        // Send the 8-bit, 1-line mode command again.
        CmdLCD(MODE_8BIT_1LINE);//Enable 8-bit mode.
        // Wait for the required initialization delay.
        delay_ms(1);//Minimum 160 usec required.
        // Send the 8-bit, 1-line mode command again.
        CmdLCD(MODE_8BIT_1LINE);//Enable 8-bit mode.
        // Wait for the required initialization delay.
        delay_ms(1);//Minimum 160 usec required.
        // Configure the LCD for 8-bit, 2-line operation.
        CmdLCD(MODE_8BIT_2LINE);//8-bit mode with 2-line display.
        // Set the display shift direction to the left.
        CmdLCD(SHIFT_DISP_LEFT);
        // Clear all characters from the LCD.
        CmdLCD(CLEAR_LCD);
          // Move the cursor to the right after each character.
          CmdLCD(SHIFT_CUR_RIGHT);
        // Turn ON the display, cursor and cursor blinking.
        CmdLCD(DSP_ON_CUR_BLINK);//Display ON, cursor ON and blinking ON.
        //CmdLCD(0x0f);//Display ON, cursor ON and blinking OFF for battery charge.
}

// Display a single character on the LCD.
void CharLCD(u8 dat)
{
        // Set RS HIGH to select the data register.
        IOSET0=rs;//Set P0.13 (RS pin) of LCD.
        // Send the character to the LCD.
        DispLCD(dat);
}

// Display a complete string on the LCD.
void StrLCD(u8 *ptr)
{
        // Continue reading characters until the null character is reached.
        while(*ptr!='\0')
                // Display the current character and move to the next character.
                CharLCD(*ptr++);
}

// Convert an integer into individual digits and display it on the LCD.
void IntLCD(s32 num)
{
        // Declare an array to store the individual digits.
        u8 a[10];
        // Initialize the array index to zero.
        s8 i=0;
        // Integer-to-string conversion.
        // Check whether the number is zero.
        if(num==0)
                // Display zero on the LCD.
                CharLCD('0');
        // Execute this block if the number is not zero.
        else
        {
                // Check whether the number is negative.
                if(num<0)
                {
                        // Convert the negative number into a positive number.
                        num=-num;
                        // Display the negative sign on the LCD.
                        CharLCD('-');
                }
                // Extract each digit until the number becomes zero.
                while(num>0)
                {
                        // Extract the last digit and store its ASCII value in the array.
                        a[i++]=num%10+48;
                        // Remove the last digit from the number.
                        num=num/10;
                }
                // Display the stored digits in reverse order to get the correct number.
                for(--i;i>=0;i--)
                        // Display each digit on the LCD.
                        CharLCD(a[i]);
        }
}

// Convert a floating-point number into digits and display it on the LCD.
void FltLCD(f32 val)
{
        // Declare variables to store the integer part and loop counter.
        u32 num,i;
        // Check whether the floating-point number is negative.
        if(val<0)
        {
                // Display the negative sign on the LCD.
                CharLCD('-');
                // Convert the negative value into a positive value.
                val=-val;
        }
        // Extract the integer part of the floating-point number.
        num=val;
        // Display the integer part on the LCD.
        IntLCD(num);
        // Display the decimal point.
        CharLCD('.');
        // Repeat the loop six times to display six decimal digits.
        for(i=0;i<6;i++)
        {
                // Extract the next decimal digit by multiplying the fractional part by 10.
                val=(val-num)*10;
                // Store the extracted integer digit.
                num=val;
                // Convert the digit into its ASCII value and display it.
                CharLCD(num+48);
        }
}

// Store the custom degree symbol pattern in the LCD's character memory.
// Define the function to store a custom character pattern.
void StoreCustCharFont(void)
{
        // Declare an array containing the 8 rows of the custom character pattern.
        u8 i,LUT[]={0x07,0x09,0x07,0x00,0x00,0x00,0x00,0x00};
        // Send all 8 bytes of the custom character pattern to the LCD.
        for(i=0;i<8;i++)
                // Send each pattern byte to the LCD.
                CharLCD(LUT[i]);

}
