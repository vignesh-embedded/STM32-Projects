#include <stdio.h>
#include <stdint.h>

void generate_interrupt(void);
void RTC_WKUP_IRQHandler(void);

int main(void)
{
    printf("In thread mode: before interrupt\n");

    generate_interrupt();   // Trigger the interrupt from thread mode

    printf("In thread mode: after interrupt\n");

    for (;;);
}

/*
 * This function executes in "Thread Mode" of the processor.
 * It manually triggers a software interrupt.
 */
void generate_interrupt(void)
{
    uint32_t *PSTIR  = (uint32_t *)0xE000EF00; // Software Trigger Interrupt Register
    uint32_t *PISER0 = (uint32_t *)0xE000E100; // Interrupt Set-Enable Register 0

    // Enable IRQ3 interrupt (set bit 3)
    *PISER0 |= (1 << 3);

    // Generate a software interrupt for IRQ3
    *PSTIR = (3 & 0x1FF);
}

/*
 * This function (ISR) executes in "Handler Mode" of the processor.
 * It is automatically called when IRQ3 interrupt occurs.
 */
void RTC_WKUP_IRQHandler(void)
{
    printf("In handler mode: ISR\n");
}
