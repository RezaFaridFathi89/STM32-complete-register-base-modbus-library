
#include "USART.h"
#include "stm32f1xx.h"

uint8_t receivedByte=0;



/*----------------------------------------------------------------------------
  Initialize UART pins, Baudrate
 *----------------------------------------------------------------------------*/
void USART1_Init (void) {
  int i;

  RCC->APB2ENR |=  (   1UL <<  0);        /* enable clock Alternate Function  */
  AFIO->MAPR   &= ~(   1UL <<  2);        /* clear USART1 remap               */

  RCC->APB2ENR |=  (   1UL <<  2);        /* enable GPIOA clock               */
  GPIOA->CRH   &= ~(0xFFUL <<  4);        /* clear PA9, PA10                  */
  GPIOA->CRH   |=  (0x0BUL <<  4);        /* USART1 Tx (PA9) output push-pull */
  GPIOA->CRH   |=  (0x04UL <<  8);        /* USART1 Rx (PA10) input floating  */

  RCC->APB2ENR |=  (   1UL << 14);        /* enable USART#1 clock             */

  USART1->BRR   = 0x0271;                 /* 9600 baud @ PCLK2 72MHz        */
  USART1->CR1   = ((   1UL <<  2) |       /* enable RX                        */
                   (   1UL <<  3) |       /* enable TX                        */
                   (   0UL << 12) );      /* 1 start bit, 8 data bits         */
  USART1->CR2   = 0x0000;                 /* 1 stop bit                       */
  USART1->CR3   = 0x0000;                 /* no flow control                  */
  for (i = 0; i < 0x1000; i++) __NOP();   /* avoid unwanted output            */

  USART1->CR1  |= ((   1UL << 13) );      /* enable USART                     */
}


void USART2_Init(void) {
    int i;

    RCC->APB2ENR |= RCC_APB2ENR_IOPAEN;   /* Enable GPIOA clock */
    RCC->APB1ENR |= RCC_APB1ENR_USART2EN; /* Enable USART2 clock */

    /* Configure PA2 (TX) and PA3 (RX) */
    GPIOA->CRL &= ~0x00000F00;  // Clear PA2 configuration
    GPIOA->CRL |=  0x00000B00;  // PA2 as AF Push-Pull, 10MHz

    GPIOA->CRL &= ~0x0000F000;  // Clear PA3 configuration
    GPIOA->CRL |=  0x00004000;  // PA3 as Floating Input

    /* PA4 (MAX485 Enable) as Push-Pull Output */
    GPIOA->CRL &= ~0x000F0000;  // Clear PA4 configuration
    GPIOA->CRL |=  0x00030000;  // PA4 as Output Push-Pull, 10MHz

    /* USART2 Configuration */
    USART2->BRR = 0x0EA6;               /* 9600 baud @ PCLK1 36MHz */
    USART2->CR1 = ((1UL << 2) |         /* Enable RX */
                   (1UL << 3) |         /* Enable TX */
                   (0UL << 12));        /* 1 start bit, 8 data bits */
    USART2->CR2 = 0x0000;               /* 1 stop bit */
    USART2->CR3 = 0x0000;               /* No flow control */

    for (i = 0; i < 0x1000; i++) __NOP();  /* Short delay */

    USART2->CR3 |= USART_CR3_DMAT;  // Enable DMA for transmitter
    USART2->CR3 |= USART_CR3_DMAR;    // Enable DMA for Receiver

    USART2->CR1 |= (1UL << 13);         /* Enable USART */
	 // Enable USART2, Receiver, Transmitter and RXNE interrupt
	 USART2->CR1 |= USART_CR1_TE | USART_CR1_UE;
    //USART2->CR1 |= USART_CR1_UE | USART_CR1_TE | USART_CR1_RE | USART_CR1_RXNEIE;

    // Enable the USART2 interrupt in the NVIC (Nested Vectored Interrupt Controller)
    NVIC_EnableIRQ(USART2_IRQn);
		
		 
}




/*----------------------------------------------------------------------------
  SendChar
  Write character to Serial Port.
 *----------------------------------------------------------------------------*/
int USART1_SendChar (int ch)  {

  while (!(USART1->SR & USART_SR_TXE));
  USART1->DR = (ch & 0x1FF);

  return (ch);
}

void USART1_SendString (char *s )
{
	while(*s)
	 {
	    USART1_SendChar (*s++);
	 }
}


int USART2_SendChar(int ch) {
	  
    while (!(USART2->SR & USART_SR_TXE)); // Wait until TXE (Transmit Data Register Empty)
    USART2->DR = (ch & 0x1FF);  // Send character
    return ch;
}

void USART2_SendString(char *s) {
    while (*s) {
        USART2_SendChar(*s++);
    }
}


//// USART2 Interrupt Handler
//void USART2_IRQHandler(void) {
//    if (USART2->SR & USART_SR_RXNE) {  // Check if data is available (RXNE flag is set)
//        receivedByte = USART2->DR;  // Read received byte from data register
//       
//    }
//}


