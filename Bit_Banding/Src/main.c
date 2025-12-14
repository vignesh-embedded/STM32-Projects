#include <stdint.h>
#define ALIAS_BASE 0x22000000U
#define BIT_BAND_BASE 0x20000000U
int main(void)
{
	uint8_t *ptr = (uint8_t*)0x20000200; //Given Address => 0x20000200
	// We have to modify the value of the 7 th bit
	*ptr = 0xFF;
	//  Normal Method
	*ptr &= ~(1<<7);

	// Reset to 0xFF
	*ptr = 0xFF;
	// Bit Band Method
	uint8_t *alias_address = (uint8_t*)(ALIAS_BASE +(32*(0x20000200-BIT_BAND_BASE))+ 7*4);
	// Clearing 7th Bit of Address 0x20000200
	*alias_address = 0;

}
