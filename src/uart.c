//UART.c

// Include the LPC21xx header file.
#include<LPC21xx.h>
// Include the general definitions.
#include"defines.h"
// Include the UART register definitions.
#include "uart_defines.h"
// Include the pin configuration function declarations.
#include"Pin_connect.h"
// Include the data type definitions.
#include"types.h"

// Initialize UART communication.
void InitUART(void)
{
        //PINSEL0|=0x00000001;
        //CfgPinFunc(0,0,1);//Configure P0.0 as TXD0.
        //CfgPinFunc(0,1,1);//Configure P0.1 as RXD0.
		// Clear the function selection bits for P0.0 and P0.1.
		PINSEL0&=~((3<<2)|(3<<0));

	 	// Select TXD0 and RXD0 functions for the corresponding pins.
	 	PINSEL0|=TXD0_PIN|RXD0_PIN;
        // Configure UART for 8-bit data transmission and one stop bit.
        U0LCR=0x03;//8-bit word length with 1 stop bit.
        // Enable DLAB and select the 8-bit word length.
        U0LCR|=((1<<DLAB_BIT) |(_8BIT<<WORD_LEN_SEL_BITS));;//DLAB=1
        // Set the lower 8 bits of the baud rate divisor.
        U0DLL=DIVISOR;
        // Set the upper 8 bits of the baud rate divisor.
        U0DLM=DIVISOR>>8;
        // Disable DLAB after configuring the baud rate.
        U0LCR&=~(1<<DLAB_BIT);//DLAB=0

}

// Receive one character through UART.
s8 UARTRxChar(void)
{
                // Wait until the Data Ready bit becomes 1.
                while(!READBIT(U0LSR,DR_BIT));
                // Return the received character.
                return (U0RBR);

}

// Transmit a single character through UART.
void UARTTxChar(s8 ch)
{
        // Load the character into the UART transmit holding register.
        U0THR=ch;
        // Wait until the transmitter becomes empty.
        while(!READBIT(U0LSR,TEMT_BIT));
}

// Transmit a string through UART.
void UARTTxStr(s8 *ptr)
{
        // Continue transmitting until the null character is reached.
        while(*ptr)
                // Transmit the current character and move to the next character.
                UARTTxChar(*ptr++);
}

// Transmit an unsigned integer through UART.
void UARTTxU32(u32 num)
{
        // Array to store the individual digits.
        u8 a[10];
        // Initialize the array index to 0.
        s8 i=0;
        // Integer-to-string conversion.
        // Check whether the number is zero.
        if(num==0)
                // Transmit the character '0'.
                UARTTxChar('0');
        // Execute this block when the number is not zero.
        else
        {
                // Extract each digit and store it in the array.
                while(num>0)
                {
                        // Convert the last digit into its ASCII value and store it.
                        a[i++]=num%10+48;
                        // Remove the last digit from the number.
                        num=num/10;
                }
                // Transmit the stored digits in reverse order.
                for(--i;i>=0;i--)
                        // Transmit each digit through UART.
                        UARTTxChar(a[i]);
        }
}

// Transmit a floating-point number through UART.
void UARTTxF32(f32 fnum)
{
        // Declare variables to store the integer and fractional parts.
        u32 num,i;
        // Check whether the number is negative.
        if(fnum<0)
        {
                // Transmit the negative sign.
                UARTTxChar('-');
                // Convert the number into a positive value.
                fnum=-fnum;
        }
        // Extract the integer part of the number.
        num=fnum;
        // Transmit the integer part through UART.
        UARTTxU32(num);
        // Transmit the decimal point.
        UARTTxChar('.');
        // Extract and transmit two digits after the decimal point.
        for(i=0;i<2;i++)
        {
                // Shift the fractional part to extract the next digit.
                fnum=(fnum-num)*10;
                // Extract the integer value of the fractional digit.
                num=fnum;
                // Convert the digit into ASCII and transmit it.
                UARTTxChar(num+48);
        }
}

// Transmit the RTC date and time through UART.
void UARTTx_SendRTC(void)
{
	// Transmit the tens digit of the date.
	UARTTxChar((DOM/10)+48);
    // Transmit the units digit of the date.
    UARTTxChar((DOM%10)+48);
	// Transmit the date separator.
	UARTTxChar('/');
    // Transmit the tens digit of the month.
    UARTTxChar((MONTH/10)+48);
	// Transmit the units digit of the month.
	UARTTxChar((MONTH%10)+48);
    // Transmit the month separator.
    UARTTxChar('/');

    // Transmit the thousands digit of the year.
    UARTTxChar((YEAR/1000)%10 + '0');
    // Transmit the hundreds digit of the year.
    UARTTxChar((YEAR/100)%10 + '0');
    // Transmit the tens digit of the year.
    UARTTxChar((YEAR/10)%10 + '0');
    // Transmit the units digit of the year.
    UARTTxChar(YEAR%10 + '0');
	// Transmit spaces between the date and time.
	UARTTxStr("    ");

    // Transmit the tens digit of the hour.
    UARTTxChar((HOUR/10)+48);
	// Transmit the units digit of the hour.
	UARTTxChar((HOUR%10)+48);
    // Transmit the time separator.
    UARTTxChar(':');
    // Transmit the tens digit of the minute.
    UARTTxChar((MIN/10)+48);
	// Transmit the units digit of the minute.
	UARTTxChar((MIN%10)+48);
    // Transmit the time separator.
    UARTTxChar(':');
    // Transmit the tens digit of the second.
    UARTTxChar((SEC/10)+48);
	// Transmit the units digit of the second.
    UARTTxChar((SEC%10)+48);





}
