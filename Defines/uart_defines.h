//uart_defines1.h

// UART0 transmit and receive pins
#define TXD0_PIN 0x00000001
#define RXD0_PIN 0x00000004

// Clock configuration
#define FOSC 12000000
#define CCLK (FOSC*5)
#define PCLK (CCLK/4)

// UART baud rate configuration
#define BAUD 9600
#define DIVISOR (PCLK/(16*BAUD))

// UART Line Control Register (UxLCR)
#define _8BIT 3
#define WORD_LEN _8BIT
#define WORD_LEN_SEL_BITS 0
#define DLAB_BIT 7

// UART Line Status Register (UxLSR)
#define DR_BIT   0
#define TEMT_BIT 6

// UART0 interrupt enable configuration
#define U0_TX_INT_EN 0
#define U0_RX_INT_EN 0
#define U0_TX_RX_INT_EN 0

// UART Interrupt Enable Register (UxIER)
#define RDA_INT_EN_BIT  0
#define THRE_INT_EN_BIT 1

// UART Interrupt Identification Register (UxIIR)
#define THRE_INT 1
#define RDA_INT  2

// UART0 transmit and receive status LEDs
#define U0_TX_STATUS_LED 8
#define U0_RX_STATUS_LED 9

// UART0 VIC interrupt channel number
#define U0_VIC_CHNO 6
