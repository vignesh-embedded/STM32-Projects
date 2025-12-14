#include <stdio.h>
#include <stdint.h>

void generate_interrupt(void);
void RTC_WKUP_IRQHandler(void);
void change_access_level_unpriv(void);
void Hardfault_handler(void);

int main(void)
{
    printf("In thread mode: before interrupt\n");

    void (*fun_ptr)(void);
    fun_ptr = (void*)0X080001F8;
    fun_ptr();

    generate_interrupt();          // Trigger the interrupt

    printf("In thread mode: after interrupt\n");

    for (;;);
}

void change_access_level_unpriv(void)
{
    // read CONTROL register into R0
    __asm volatile ("MRS R0, CONTROL");
    // modify R0 → set bit 0 (to switch to unprivileged mode)
    __asm volatile ("ORR R0, R0, #0x01");
    // write R0 back into CONTROL register
    __asm volatile ("MSR CONTROL, R0");
}


void generate_interrupt(void)
{
    uint32_t *PSTIR  = (uint32_t *)0xE000EF00; // Software Trigger Interrupt Register
    uint32_t *PISER0 = (uint32_t *)0xE000E100; // Interrupt Set-Enable Register 0

    *PISER0 |= (1 << 3);  // Enable IRQ3 interrupt
    *PSTIR = (3 & 0x1FF); // Trigger IRQ3
}

void RTC_WKUP_IRQHandler(void)
{
    printf("In handler mode: ISR\n");
}

void Hardfault_handler(void)
{
    printf("Hard Fault Detected\n");
    while (1);
}
