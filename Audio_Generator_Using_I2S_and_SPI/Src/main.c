#include <stdint.h>

/* ==================================================================== */
/* Register Definitions                                                 */
/* ==================================================================== */

// --- RCC (Base: 0x40023800)
uint32_t *RCC_CR          = (uint32_t*)0x40023800;  // RCC Base + CR Offset (0x00)
uint32_t *RCC_PLLI2SCFGR  = (uint32_t*)0x40023884;  // RCC Base + PLLI2SCFGR Offset (0x84)
uint32_t *RCC_AHB1ENR     = (uint32_t*)0x40023830;  // RCC Base + AHB1ENR Offset (0x30)
uint32_t *RCC_APB1ENR     = (uint32_t*)0x40023840;  // RCC Base + APB1ENR Offset (0x40)

// --- GPIOD (Base: 0x40020C00) - For Audio Reset
uint32_t *GPIOD_MODER     = (uint32_t*)0x40020C00;  // GPIOD Base + Mode Reg (0x00)
uint32_t *GPIOD_OSPEEDR   = (uint32_t*)0x40020C08;  // GPIOD Base + Output Speed Reg (0x08)
uint32_t *GPIOD_ODR       = (uint32_t*)0x40020C14;  // GPIOD Base + Output Data Reg (0x14)

// --- GPIOB (Base: 0x40020400) - For I2C1 (SCL, SDA)
uint32_t *GPIOB_MODER     = (uint32_t*)0x40020400;  // GPIOB Base + Mode Reg (0x00)
uint32_t *GPIOB_OTYPER    = (uint32_t*)0x40020404;  // GPIOB Base + Output Type Reg (0x04)
uint32_t *GPIOB_OSPEEDR   = (uint32_t*)0x40020408;  // GPIOB Base + Output Speed Reg (0x08)
uint32_t *GPIOB_PUPDR     = (uint32_t*)0x4002040C;  // GPIOB Base + Pull-up/down Reg (0x0C)
uint32_t *GPIOB_AFRL      = (uint32_t*)0x40020420;  // GPIOB Base + Alt. Func. Low (0x20)
uint32_t *GPIOB_AFRH      = (uint32_t*)0x40020424;  // GPIOB Base + Alt. Func. High (0x24)

// --- GPIOA (Base: 0x40020000) - For I2S3 (WS)
uint32_t *GPIOA_MODER     = (uint32_t*)0x40020000;  // GPIOA Base + Mode Reg (0x00)
uint32_t *GPIOA_OSPEEDR   = (uint32_t*)0x40020008;  // GPIOA Base + Output Speed Reg (0x08)
uint32_t *GPIOA_AFRL      = (uint32_t*)0x40020020;  // GPIOA Base + Alt. Func. Low (0x20)

// --- GPIOC (Base: 0x40020800) - For I2S3 (MCK, SCK, SD)
uint32_t *GPIOC_MODER     = (uint32_t*)0x40020800;  // GPIOC Base + Mode Reg (0x00)
uint32_t *GPIOC_OSPEEDR   = (uint32_t*)0x40020808;  // GPIOC Base + Output Speed Reg (0x08)
uint32_t *GPIOC_AFRL      = (uint32_t*)0x40020820;  // GPIOC Base + Alt. Func. Low (0x20)
uint32_t *GPIOC_AFRH      = (uint32_t*)0x40020824;  // GPIOC Base + Alt. Func. High (0x24)

// --- I2C1 (Base: 0x40005400)
uint32_t *I2C1_CR1        = (uint32_t*)0x40005400;  // I2C1 Base + Control Reg 1 (0x00)
uint32_t *I2C1_CR2        = (uint32_t*)0x40005404;  // I2C1 Base + Control Reg 2 (0x04)
uint32_t *I2C1_SR1        = (uint32_t*)0x40005414;  // I2C1 Base + Status Reg 1 (0x14)
uint32_t *I2C1_SR2        = (uint32_t*)0x40005418;  // I2C1 Base + Status Reg 2 (0x18)
uint32_t *I2C1_CCR        = (uint32_t*)0x4000541C;  // I2C1 Base + Clock Control Reg (0x1C)
uint32_t *I2C1_TRISE      = (uint32_t*)0x40005420;  // I2C1 Base + TRISE Reg (0x20)
uint32_t *I2C1_DR         = (uint32_t*)0x40005410;  // I2C1 Base + Data Reg (0x10)

// --- SPI3 (I2S3) (Base: 0x40003C00)
uint32_t *SPI3_CR2        = (uint32_t*)0x40003C04;  // SPI3 Base + Control Reg 2 (0x04)
uint32_t *SPI3_DR         = (uint32_t*)0x40003C0C;  // SPI3 Base + Data Reg (0x0C)
uint32_t *SPI3_I2SCFGR    = (uint32_t*)0x40003C1C;  // SPI3 Base + I2S Config Reg (0x1C)
uint32_t *SPI3_I2SPR      = (uint32_t*)0x40003C20;  // SPI3 Base + I2S Prescaler Reg (0x20)

// --- DMA1 (Base: 0x40026000)
// Stream 7 is connected to SPI3_TX
uint32_t *DMA1_S7CR       = (uint32_t*)0x400260B8;  // Stream 7 Config Reg (Base + 0x10 + 7*0x18)
uint32_t *DMA1_S7NDTR     = (uint32_t*)0x400260BC;  // Stream 7 Num Data (Base + 0x14 + 7*0x18)
uint32_t *DMA1_S7PAR      = (uint32_t*)0x400260C0;  // Stream 7 Peripheral Addr (Base + 0x18 + 7*0x18)
uint32_t *DMA1_S7M0AR     = (uint32_t*)0x400260C4;  // Stream 7 Memory 0 Addr (Base + 0x1C + 7*0x18)

/* ==================================================================== */
/* Global Variables                                                     */
/* ==================================================================== */

// Sine wave table (32 samples, 16-bit)
const int16_t sine_wave[32] = {
     0,   6393,  12539,  18204,  23170,  27245,  30273,  32137,
 32767,  32137,  30273,  27245,  23170,  18204,  12539,   6393,
     0,  -6393, -12539, -18204, -23170, -27245, -30273, -32137,
-32767, -32137, -30273, -27245, -23170, -18204, -12539,  -6393
};

#define DAC_I2C_ADDRESS 0x94

/* ==================================================================== */
/* Function Prototypes                                                  */
/* ==================================================================== */
void delay(uint32_t count);
void Clock_Init(void);
void GPIO_Init(void);
void I2C_Init(void);
void DAC_Init(void);
void I2S_DMA_Init(void);
void I2S_DMA_Start(void);

void I2C_Start(void);
void I2C_Stop(void);
void I2C_Write(uint8_t data);
void write_dac_register(uint8_t reg, uint8_t value);

/* ==================================================================== */
/* Main Function                                                        */
/* ==================================================================== */
int main()
{
    // 1. Configure Clocks (System and Peripherals)
    Clock_Init();

    // 2. Configure GPIO pins for I2C, I2S, and DAC Reset
    GPIO_Init();

    // 3. Configure the I2C1 peripheral
    I2C_Init();

    // 4. Send the "magic sequence" to wake up and configure the DAC
    DAC_Init();

    // 5. Configure I2S3 and DMA1 (Stream 7)
    I2S_DMA_Init();

    // 6. Start the Audio Stream!
    I2S_DMA_Start();

    // The DMA and I2S peripherals are now running in the background.
    while(1)
    {
        // CPU is free
    }
}

/* ==================================================================== */
/* Helper Functions                                                     */
/* ==================================================================== */

/**
 * @brief Enables all necessary clocks (HSE, PLLI2S, Peripherals)
 */
void Clock_Init(void)
{
    // 1. Enable HSE (High Speed External) oscillator (8MHz on Discovery)
    *RCC_CR |= (1 << 16); // HSEON
    while (!(*RCC_CR & (1 << 17))); // Wait for HSERDY

    // 2. Configure PLLI2S for 48kHz audio
    // I2S_CLK = (HSE / PLLM) * PLLI2SN / PLLI2SR
    // Using default PLLM=8: (8MHz / 8) * 192 / 5 = 38.4 MHz
    // This clock will be used by I2S3
    *RCC_PLLI2SCFGR = (192 << 6) | (5 << 28);

    // 3. Enable PLLI2S
    *RCC_CR |= (1 << 26); // PLLI2SON
    while(!(*RCC_CR & (1 << 27))); // Wait for PLLI2SRDY

    // 4. Enable Peripheral Clocks
    // GPIOA, GPIOB, GPIOC, GPIOD, DMA1
    *RCC_AHB1ENR |= (1<<0) | (1<<1) | (1<<2) | (1<<3) | (1<<21);
    // I2C1, SPI3 (for I2S3)
    *RCC_APB1ENR |= (1<<21) | (1<<15);
}

/**
 * @brief Configures all GPIO pins
 */
void GPIO_Init(void)
{
    // --- PD4: Audio DAC Reset Pin (General Purpose Output) ---
    *GPIOD_MODER &= ~(0x03 << (4*2)); // Clear bits
    *GPIOD_MODER |= (0x01 << (4*2));  // Set to 01 (Output)
    *GPIOD_OSPEEDR |= (0x03 << (4*2));// High speed

    // --- I2C1 Pins (PB6: SCL, PB9: SDA) ---
    // Set to Alternate Function (10)
    *GPIOB_MODER &= ~((0x3 << (6*2)) | (0x3 << (9*2)));
    *GPIOB_MODER |= (0x2 << (6*2)) | (0x2 << (9*2));
    // Set to AF4 (0100)
    *GPIOB_AFRL &= ~(0xF << (6*4));
    *GPIOB_AFRL |= (0x4 << (6*4));
    *GPIOB_AFRH &= ~(0xF << ((9-8)*4)); // 9-8=1
    *GPIOB_AFRH |= (0x4 << ((9-8)*4));
    // Set to Open-Drain (1)
    *GPIOB_OTYPER |= (1 << 6) | (1 << 9);
    // Enable Pull-ups (01)
    *GPIOB_PUPDR &= ~((0x3 << (6*2)) | (0x3 << (9*2)));
    *GPIOB_PUPDR |= (0x1 << (6*2)) | (0x1 << (9*2));
    // Set to High Speed (11)
    *GPIOB_OSPEEDR |= (0x3 << (6*2)) | (0x3 << (9*2));

    // --- I2S3 Pins (PA4: WS, PC7: MCK, PC10: SCK, PC12: SD) ---
    // Set PA4 to Alternate Function (10)
    *GPIOA_MODER &= ~(0x3 << (4*2));
    *GPIOA_MODER |= (0x2 << (4*2));
    // Set PC7, PC10, PC12 to Alternate Function (10)
    *GPIOC_MODER &= ~((0x3 << (7*2)) | (0x3 << (10*2)) | (0x3 << (12*2)));
    *GPIOC_MODER |= (0x2 << (7*2)) | (0x2 << (10*2)) | (0x2 << (12*2));
    // Set to AF6 (0110)
    *GPIOA_AFRL &= ~(0xF << (4*4));
    *GPIOA_AFRL |= (0x6 << (4*4));
    *GPIOC_AFRL &= ~(0xF << (7*4));
    *GPIOC_AFRL |= (0x6 << (7*4));
    *GPIOC_AFRH &= ~((0xF << ((10-8)*4)) | (0xF << ((12-8)*4)));
    *GPIOC_AFRH |= (0x6 << ((10-8)*4)) | (0x6 << ((12-8)*4));
    // Set to High Speed
    *GPIOA_OSPEEDR |= (0x3 << (4*2));
    *GPIOC_OSPEEDR |= (0x3 << (7*2)) | (0x3 << (10*2)) | (0x3 << (12*2));
}

/**
 * @brief Configures I2C1 for 100kHz (Standard Mode)
 */
void I2C_Init(void)
{
    // Assumes APB1 clock is 16MHz (default HSI)
    // This is not strictly true after Clock_Init, but
    // I2C is not speed-critical.
    *I2C1_CR1 |= (1 << 15);   // Reset I2C
    *I2C1_CR1 &= ~(1 << 15);  // Release reset

    *I2C1_CR2 |= (16);          // Set peripheral clock frequency (16MHz)
    *I2C1_CCR = 80;             // 100kHz SCL: (16MHz) / (2 * 100kHz) = 80
    *I2C1_TRISE = 17;           // (1000ns / 62.5ns) + 1 = 17
    *I2C1_CR1 |= (1 << 0);      // Enable I2C (PE bit)
}

/**
 * @brief Sends the configuration sequence to the CS43L22 DAC
 */
void DAC_Init(void)
{
    // 1. Bring DAC out of reset
    *GPIOD_ODR &= ~(1 << 4); // Pull PD4 LOW
    delay(50000);
    *GPIOD_ODR |= (1 << 4);  // Pull PD4 HIGH
    delay(50000);

    // 2. Start the "magic" initialization sequence
    write_dac_register(0x02, 0x01); // Power Ctl 1: Power on
    write_dac_register(0x04, 0xAA); // Power Ctl 2: Headphones ON, Speakers OFF
    write_dac_register(0x05, 0x80); // Clocking Ctl: Auto-detect MCLK
    write_dac_register(0x06, 0x07); // Interface Ctl 1: I2S format, 16-bit
    write_dac_register(0x20, 0x00); // Master Volume A: 0dB
    write_dac_register(0x21, 0x00); // Master Volume B: 0dB
    write_dac_register(0x0E, 0x9E); // Power Ctl (analog sections)
    write_dac_register(0x02, 0x9E); // Power Ctl 1: Final Power ON
}

/**
 * @brief Configures I2S3 and DMA1 (Stream 7, Channel 0)
 */
void I2S_DMA_Init(void)
{
    // --- I2S3 Configuration ---
    *SPI3_I2SCFGR = 0; // Reset
    *SPI3_I2SPR = 0;   // Reset

    // Set sample rate (48kHz)
    // From Clock_Init: I2S_CLK = 38.4 MHz
    // 48000 = 38,400,000 / [ (32 * 25) + 0 ] = 38.4M / 800
    *SPI3_I2SPR |= (25 << 0);    // I2SDIV = 25
    *SPI3_I2SPR |= (1 << 9);     // MCKOE (Master Clock Output Enable)

    // Configure I2S in Master Transmit, 16-bit, Philips Standard
    *SPI3_I2SCFGR |= (1 << 11);   // I2SMOD: I2S Mode
    *SPI3_I2SCFGR |= (0x2 << 8);  // I2SCFG: Master Transmit

    // --- DMA1 Configuration (Stream 7, Channel 0) ---
    *DMA1_S7CR = 0; // Reset
    while(*DMA1_S7CR & (1 << 0)); // Wait for EN bit to be cleared

    *DMA1_S7CR |= (0 << 25); // CHSEL[2:0]: Channel 0
    *DMA1_S7PAR = (uint32_t)SPI3_DR;      // Peripheral addr
    *DMA1_S7M0AR = (uint32_t)sine_wave;   // Memory addr
    *DMA1_S7NDTR = 32;                   // Number of items
    *DMA1_S7CR |= (0x1 << 6);            // DIR[1:0]: Memory-to-Peripheral
    *DMA1_S7CR |= (1 << 8);              // CIRC: Circular Mode
    *DMA1_S7CR |= (1 << 10);             // MINC: Memory Increment
    *DMA1_S7CR |= (0x1 << 11);           // PSIZE[1:0]: 16-bit
    *DMA1_S7CR |= (0x1 << 13);           // MSIZE[1:0]: 16-bit
    *DMA1_S7CR |= (0x3 << 16);           // PL[1:0]: Priority Very High

    // Enable DMA requests from I2S3
    *SPI3_CR2 |= (1 << 1); // TXDMAEN
}

/**
 * @brief Starts the DMA stream and I2S peripheral
 */
void I2S_DMA_Start(void)
{
    // Enable DMA Stream 7
    *DMA1_S7CR |= (1 << 0); // EN: Enable Stream

    // Enable I2S3
    *SPI3_I2SCFGR |= (1 << 10); // I2SE: I2S Enable
}

/**
 * @brief Simple blocking delay
 */
void delay(uint32_t count)
{
    // Volatile keyword prevents compiler optimization
    volatile uint32_t i = count;
    while(i--)
    {
        // Do nothing
    }
}


/* ==================================================================== */
/* I2C Helper Functions (Robust Version)                                */
/* ==================================================================== */

void I2C_Start(void)
{
    *I2C1_CR1 |= (1 << 8); // Generate START condition
    while (!(*I2C1_SR1 & (1 << 0))); // Wait for START bit (SB) to be set
}

void I2C_Stop(void)
{
    *I2C1_CR1 |= (1 << 9); // Generate STOP condition
}

/**
 * @brief This new I2C_Write is for sending the address
 */
void I2C_Write_Address(uint8_t address)
{
    *I2C1_DR = address; // Send address
    while (!(*I2C1_SR1 & (1 << 1))); // Wait for ADDR flag
    // Clear ADDR flag by reading SR1 then SR2
    volatile uint32_t temp = *I2C1_SR1 | *I2C1_SR2;
}

/**
 * @brief This new I2C_Write is for sending data bytes
 */
void I2C_Write_Data(uint8_t data)
{
    while (!(*I2C1_SR1 & (1 << 7))); // Wait for TXE (Data Register empty)
    *I2C1_DR = data;
}

/**
 * @brief Replaces the old write_dac_register function
 */
void write_dac_register(uint8_t reg, uint8_t value)
{
    I2C_Start();
    I2C_Write_Address(DAC_I2C_ADDRESS);
    I2C_Write_Data(reg);
    I2C_Write_Data(value);

    // Wait for BTF (Byte Transfer Finished) before sending STOP
    while (!(*I2C1_SR1 & (1 << 2)));

    I2C_Stop();
}
