#include "stm32f1xx.h"
#include "Turbo_Modbus.h"
#include "Defines.h"
#include "global.h"
#include "USART.h"
#include <stdio.h>
#include "Delay.h"

void clock_init(void);   // set core clock to 72 Mhz (we can trust the clock speed is set to 72 Mhz)

#define FRAME_SIZE 1024  // Your buffer size here

uint8_t frame_buffer[FRAME_SIZE];


int main(void) {
	clock_init();    // initial the core clock (set it to 72Mhz)
	USART2_Init();   // initial the USART2 for modbus
	USART1_Init();
	DMA_Channel7_TX_Init();  // initial the DMA channel7 for transmit data over modbus
	DMA_Channel6_RX_Init();  // initial the DMA channel6 for recive data over modbus
	Timer4_Init();           // initial the timer4 for simple Delay use


	RCC->APB2ENR |= RCC_APB2ENR_IOPAEN; /* Enable GPIOA clock  */
	GPIOA->CRL &= ~0x0000F000;         // Clear PA4 configuration bits
	GPIOA->CRL |= 0x00003000;         // PA4 output, max speed 10MHz, push-pull
	GPIOA->CRH &= ~0x000FF000;        // PA11 clear  //
	GPIOA->CRH |= 0x00033000;         // PA11  output Max Speed 10 Mz(push-pull)

//new commite3

	while (1) {



		GPIOA->BSRR = (1 << 11);
		modbus(0x01, 0x06, 0x1000, 0x0001);    //// check kardan network
		GPIOA->BRR = (1 << 11);
		Delay(1000,ms_Delay);

	}
}



// enable clock for 72MHz
void clock_init(void) {
	// 1. Enable HSE
	RCC->CR |= RCC_CR_HSEON;
	while (!(RCC->CR & RCC_CR_HSERDY))
		; // Wait for HSE ready

	// 2. Set flash latency (2 wait states for 72 MHz)
	FLASH->ACR |= FLASH_ACR_PRFTBE; // Enable prefetch buffer
	FLASH->ACR &= ~FLASH_ACR_LATENCY;
	FLASH->ACR |= FLASH_ACR_LATENCY_2; // 2 wait states

	// 3. Configure prescalers
	RCC->CFGR |= RCC_CFGR_HPRE_DIV1;   // AHB = SYSCLK / 1
	RCC->CFGR |= RCC_CFGR_PPRE1_DIV2;  // APB1 = HCLK / 2 (max 36 MHz)
	RCC->CFGR |= RCC_CFGR_PPRE2_DIV1;  // APB2 = HCLK / 1

	// 4. Configure PLL: PLL source = HSE, multiplier = 9
	RCC->CFGR &= ~RCC_CFGR_PLLSRC;
	RCC->CFGR |= RCC_CFGR_PLLSRC;               // HSE as PLL source
	RCC->CFGR &= ~RCC_CFGR_PLLMULL;
	RCC->CFGR |= RCC_CFGR_PLLMULL9;             // PLL multiplier = 9

	// 5. Enable PLL
	RCC->CR |= RCC_CR_PLLON;
	while (!(RCC->CR & RCC_CR_PLLRDY))
		; // Wait for PLL ready

	// 6. Select PLL as system clock
	RCC->CFGR &= ~RCC_CFGR_SW;
	RCC->CFGR |= RCC_CFGR_SW_PLL;
	while ((RCC->CFGR & RCC_CFGR_SWS) != RCC_CFGR_SWS_PLL)
		; // Wait for switch
}





