//uart.h

// Include the data type definitions.
#include"types.h"

// Function declaration to initialize UART communication.
void InitUART(void);

// Function declaration to transmit a single character through UART.
void UARTTxChar(s8);

// Function declaration to transmit a string through UART.
void UARTTxStr(s8 *);

// Function declaration to receive a character through UART.
s8 UARTRxChar(void);

// Function declaration to transmit an unsigned integer through UART.
void UARTTxU32(u32);

// Function declaration to transmit a floating-point number through UART.
void UARTTxF32(f32);

// Function declaration to transmit the RTC date and time through UART.
void UARTTx_SendRTC(void);
