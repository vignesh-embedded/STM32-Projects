#include <stdint.h>

// RCC Registers (Base Address: 0x40023800)
uint32_t *RCC_AHB1ENR = (uint32_t*)0x40023830; // AHB1 Enable Register
uint32_t *RCC_APB2ENR = (uint32_t*)0x40023844; // APB2 Enable Register

// GPIOA Registers (Base Address: 0x40020000)
// Used for Potentiometer (PA1)
uint32_t *GPIOA_MODER = (uint32_t*)0x40020000; // Mode Register

// --- GPIOD Registers (Base Address: 0x40020C00)
// Used for LED (PD13)
uint32_t *GPIOD_MODER = (uint32_t*)0x40020C00; // Mode Register
uint32_t *GPIOD_ODR   = (uint32_t*)0x40020C14; // Output Data Register

// ADC1 Registers (Base Address: 0x40012000)
uint32_t *ADC1_SR     = (uint32_t*)0x40012000; // Status Register
uint32_t *ADC1_CR1    = (uint32_t*)0x40012004; // Control Register 1
uint32_t *ADC1_CR2    = (uint32_t*)0x40012008; // Control Register 2
uint32_t *ADC1_SQR1   = (uint32_t*)0x4001202C; // Regular Sequence Register 1
uint32_t *ADC1_SQR3   = (uint32_t*)0x40012034; // Regular Sequence Register 3
uint32_t *ADC1_DR     = (uint32_t*)0x4001204C; // Regular Data Register

// ADC Common Registers (Base Address: 0x40012300)
uint32_t *ADC_CCR     = (uint32_t*)0x40012304; // Common Control Register

#define GPIOA_EN       (1U << 0)
#define GPIOD_EN       (1U << 3)
#define ADC1_EN        (1U << 8)
#define ADC_ADON       (1U << 0)
#define ADC_SWSTART    (1U << 30)
#define ADC_EOC        (1U << 1)

// Function Prototypes
void ADC_Init(void);
uint16_t ADC_Read(void);
void LED_Init(void);
void My_Delay(volatile uint32_t count);

int main(void)
{
    LED_Init(); // Setup Orange LED (PD13)
    ADC_Init(); // Setup ADC1 on PA1

    uint16_t sensorValue = 0;

    while(1)
    {
        // Read the Potentiometer
        sensorValue = ADC_Read();

        // Blink LED based on Potentiometer value
        *GPIOD_ODR |= (1U << 13);       // Turn LED ON (PD13)
        My_Delay(sensorValue * 50);

        *GPIOD_ODR &= ~(1U << 13);      // Turn LED OFF (PD13)
        My_Delay(sensorValue * 50);
    }
}

void ADC_Init(void)
{
    *RCC_AHB1ENR |= GPIOA_EN;    // Enable GPIOA clock
    *RCC_APB2ENR |= ADC1_EN;     // Enable ADC1 clock

    // Configure GPIOA Pin (PA1), Mode To Analog (11) at bits 2,3
    *GPIOA_MODER |= (3U << 2);

    // Configure ADC Prescaler
    // Set Prescaler to /4 (Bits 16:17 = 01)
    *ADC_CCR &= ~(3U << 16); // Clear
    *ADC_CCR |= (1U << 16);  // Set

    // Configure ADC Sequence
    // Sequence Length = 1 conversion (L=0 in SQR1 bits 20-23)
    *ADC1_SQR1 &= ~(0xF << 20);

    // Assign Channel 1 to first sequence slot (SQ1 in SQR3 bits 0-4)
    *ADC1_SQR3 &= ~(0x1F << 0);
    *ADC1_SQR3 |= (1U << 0);

    // Enable ADC
    *ADC1_CR2 |= ADC_ADON;

    // Delay to power up ADC
    for(int i=0; i<1000; i++);
}

uint16_t ADC_Read(void)
{
    // Start Conversion
    *ADC1_CR2 |= ADC_SWSTART;

    // Wait for End Of Conversion (EOC) flag
    while(!(*ADC1_SR & ADC_EOC));

    // Return Data
    return (uint16_t)(*ADC1_DR);
}

void LED_Init(void)
{
    // Enable GPIOD Clock
    *RCC_AHB1ENR |= GPIOD_EN;

    // Configure PD13 as Output (Bits 26,27 = 01)
    *GPIOD_MODER |= (1U << 26);
    *GPIOD_MODER &= ~(1U << 27);
}

void My_Delay(volatile uint32_t count)
{
    while(count--);
}
