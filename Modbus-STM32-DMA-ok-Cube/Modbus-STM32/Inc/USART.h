#include "stm32f1xx.h"

void USART1_Init(void);
void USART2_Init(void);
int USART1_SendChar(int ch);
void USART1_SendString(char *s);
int USART2_SendChar(int ch);
void USART2_SendString(char *s);
void USART2_IRQHandler(void);
void USART2_IRQHandler(void);

