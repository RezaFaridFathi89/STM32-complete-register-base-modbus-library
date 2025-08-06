/*
 * Delay.c
 *
 *  Created on: Jun 11, 2025
 *      for simple Delay use
 */

#include <stm32f1xx.h>

void Delay(uint16_t Delay_value, uint8_t Delay_type) {

	// part for millisecond delay

	if (Delay_type == 0) {
		TIM4->CNT = 0; // set the timer4 base counter to 0
		TIM4->ARR = 10 - 1; // set timer4 auto-reload-register value to 10 ( for ms delay )
		TIM4->CR1 |= TIM_CR1_CEN;           // enable the timer4

		for (uint16_t i = 0; i < Delay_value; i++) {
			while (!(TIM4->SR & TIM_SR_UIF))
				;   // wait for finish the counter
			TIM4->SR &= ~TIM_SR_UIF;            // clear the interrupt flag

		}

	}

	/////////////////////////////////////////////////////////////////////////////////////////////////

	// part for second delay

	if (Delay_type == 1) {
		TIM4->CNT = 0; // set the timer4 base counter to 0
		TIM4->ARR = 10000 - 1; // set timer4 auto-reload-register value to 10000 ( for s delay )
		TIM4->CR1 |= TIM_CR1_CEN;           // enable the timer4

		for (uint16_t i = 0; i < Delay_value; i++) {
			while (!(TIM4->SR & TIM_SR_UIF))
				;   // wait for finish the counter
			TIM4->SR &= ~TIM_SR_UIF;            // clear the interrupt flag

		}

	}

	////////////////////////////////////////////////////////////////////////////////////////////////////


	// part for microsecond delay

	if (Delay_type == 2) {
		TIM4->CNT = 0; // set the timer4 base counter to 0
		TIM4->ARR = 1 - 1; // set timer4 auto-reload-register value to 1 ( for us delay )
		TIM4->CR1 |= TIM_CR1_CEN;           // enable the timer4

		for (uint16_t i = 0; i < Delay_value; i++) {
			while (!(TIM4->SR & TIM_SR_UIF))
				;   // wait for finish the counter
			TIM4->SR &= ~TIM_SR_UIF;            // clear the interrupt flag

		}

	}

}

void Timer4_Init(void) {
	RCC->APB1ENR |= RCC_APB1ENR_TIM4EN; // enable the timer4 clock
	TIM4->PSC = 7200 - 1;               // set timer4 prescaler to 7200 (72,000,000 / 7200 = 10000)
	//TIM4->ARR = 10000 - 1;            // set timer4 auto-reload-register value to 10
	TIM4->CNT = 0;                      // set the timer4 base counter to 0
	//TIM4->CR1 |= TIM_CR1_CEN;         // enable the timer4
}
