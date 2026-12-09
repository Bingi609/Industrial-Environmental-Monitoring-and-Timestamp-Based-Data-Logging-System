//DELAY.c

// Generate a delay in microseconds.
void delay_us(unsigned int tdly)

{

        // Multiply the required delay by 12 to calculate the loop count.
        tdly*=12;

        // Repeat the loop until the counter reaches zero.
        while(tdly--);

}

// Generate a delay in milliseconds.
void delay_ms(unsigned int tdly)

{

        // Multiply the required delay by 12000 to calculate the loop count.
        tdly*=12000;

        // Repeat the loop until the counter reaches zero.
        while(tdly--);

}

// Generate a delay in seconds.
void delay_s(unsigned int tdly)

{

        // Multiply the required delay by 12000000 to calculate the loop count.
        tdly*=12000000;

        // Repeat the loop until the counter reaches zero.
        while(tdly--);

}
