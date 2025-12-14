#include <stdint.h>
#include <stdio.h>

#define OTG_HS 77

int main(void)
{
	//Manually Pend the Pending Bit for OTG_HS
	uint32_t *pISPR2 = (uint32_t*)0xE000E208;
	*pISPR2 |= (1<<(OTG_HS % 32));

	//Enable the OTG_HS IRQNO 77 in NVIC
	uint32_t *pISER2 = (uint32_t*)0xE000E108;
	*pISER2 |= (1<<(OTG_HS % 32));
}

// OTG_HS IRQ Handler
void OTG_HS_IRQHandler (void)
{
	while(1);
}
