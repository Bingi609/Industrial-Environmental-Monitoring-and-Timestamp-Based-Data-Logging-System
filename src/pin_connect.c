//Pin_connect.c
// Include the LPC21xx header file to access its register definitions.
#include<LPC21xx.h>


// Define the CfgPinFunc function with PortNo, PinNo and Func as parameters.
void CfgPinFunc(int PortNo,int PinNo,int Func)

{

	// Check whether the selected port number is 0.
	if(PortNo==0)

	{

		// Check whether the selected pin number is less than 16.
		if(PinNo<16)

			// Configure the pin function in PINSEL0 without affecting other pin configurations.
			PINSEL0=((PINSEL0&~(3<<(PinNo*2)))|(Func<<(PinNo*2)));

		// Execute this block when the pin number is 16 or greater.
		else

			// Configure the pin function in PINSEL1 without affecting other pin configurations.
			PINSEL1=((PINSEL1&~(3<<((PinNo-16)*2)))|(Func<<((PinNo-16)*2)));

	}


}
