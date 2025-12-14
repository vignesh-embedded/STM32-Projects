#include <stdint.h>
#include <stdio.h>

#define IRQNO_TIMER2  28
#define IRQNO_I2C1    31

uint32_t *pNVIC_IPRBase  = (uint32_t*)0xE000E400;   // Interrupt Set-Enable Register
uint32_t *pNVIC_ISERBase = (uint32_t*)0xE000E100;	// Interrupt Set-Pending Register
uint32_t *pNVIC_ISPRBase = (uint32_t*)0xE000E200;	// Interrupt Priority Register

// Function Prototype
void configure_priority_for_irqs(uint8_t irq_no, uint8_t priority_value);

int main(void)
{

    configure_priority_for_irqs(IRQNO_TIMER2, 0x80);
    configure_priority_for_irqs(IRQNO_I2C1, 0x80);

    // Set the interrupt pending bit in the NVIC_ISPR
    *pNVIC_ISPRBase |= (1 << IRQNO_TIMER2);

    // Enable the IRQs in NVIC_ISER
    *pNVIC_ISERBase |= (1 << IRQNO_TIMER2);
    *pNVIC_ISERBase |= (1 << IRQNO_I2C1);

}

void configure_priority_for_irqs(uint8_t irq_no, uint8_t priority_value)
{
    // Find out which IPRx
    uint8_t iprx = irq_no / 4;
    uint32_t *ipr = pNVIC_IPRBase + iprx;

    // Position in IPRx
    uint8_t pos = (irq_no % 4) * 8;

    // Configure the priority
    *ipr &= ~(0xFF << pos);
    *ipr |= (priority_value << pos);
}

void TIM2_IRQHandler(void)
{
    //printf("Timer 2 Handler\n");

    // Manually trigger I2C1 interrupt while inside Timer 2 ISR
    *pNVIC_ISPRBase |= (1 << IRQNO_I2C1);

    while(1);
}

void I2C1_EV_IRQHandler(void)
{
    printf("I2C1_EV_IRQHandler\n");
}
