#include "Turbo_Modbus.h"
#include <string.h>

/*
STM32F103R8T6
Saeed board pins
PA2 TX toward MAX485
PA3 RX toward MAX485
PA4 EN/Selector MAX485
*/

/*
Reza board pins
PA9 TX toward MAX485
PA10 RX toward MAX485
*/


// Struct of modbus frame
typedef struct __attribute__((packed)){
    uint8_t  SlaveAddr;
    uint8_t  Func;
    uint16_t RegisterAddr;
    uint16_t Datavalue;
    uint16_t Crc;

}PDU;

PDU SendFrame;
PDU RcvFrame;



#define MAX_FRAME_SIZE 8  // Modbus RTU frame size (maximum 8 bytes)
#define SWAP16(x) (((x) >> 8) | ((x) << 8))

// Global buffer to store the received Modbus frame


uint8_t modbusRxBuffer[sizeof(PDU)]; //DMA store buffer for RX frame

#define DMAModbus 1




void DMA_Channel7_TX_Init(void)
{
   RCC->AHBENR |= RCC_AHBENR_DMA1EN; // Enable clock
   DMA1_Channel7->CCR &= ~DMA_CCR_EN; // Disable DMA before config

   DMA1_Channel7->CCR =
       DMA_CCR_MINC |        // Memory increment
       DMA_CCR_DIR  |        // Memory to peripheral
       DMA_CCR_PL_1 |        // High priority
       DMA_CCR_TCIE;         // Transfer complete interrupt

   NVIC_EnableIRQ(DMA1_Channel7_IRQn);  // Enable NVIC interrupt
   // Do NOT enable DMA yet; wait until you want to transfer
}


void DMA7_TX_Config (uint8_t* buffer, uint16_t size) {
   GPIOA->BSRR = GPIO_BSRR_BS4; // Set PA4 HIGH (TX mode)
   DMA1_Channel7->CCR &= ~DMA_CCR_EN;
   DMA1_Channel7->CNDTR = size;
   DMA1_Channel7->CPAR = (uint32_t)&USART2->DR;
   DMA1_Channel7->CMAR = (uint32_t)buffer;
   DMA1_Channel7->CCR |= DMA_CCR_EN;
}





void DMA1_Channel7_IRQHandler(void)
{
    if(DMA1->ISR & DMA_ISR_TCIF7)  // Check Transfer Complete
    {

      DMA1->IFCR |= DMA_IFCR_CTCIF7;  // Clear transfer complete flag
      GPIOA->BSRR = GPIO_BSRR_BR4;  // Now switch to RX mode (Set PA4 Low)

    }
}



// Transmit function

void modbus(uint8_t slaveAddr, uint8_t func, uint16_t registerAddr, uint16_t datavalue) {

    //printf("Modbus send\n");
	const uint16_t POLYNUMERIC = 0xA001;
    uint16_t crc = 0xFFFF;
    SendFrame.SlaveAddr = slaveAddr;
    SendFrame.Func = func;
    SendFrame.RegisterAddr = (uint16_t)((registerAddr >> 8) | (registerAddr << 8));
    SendFrame.Datavalue = (uint16_t)((datavalue >> 8) | (datavalue << 8));
    SendFrame.Crc = calculateCRC((uint8_t*)&SendFrame, sizeof(SendFrame) - 2);

		if(DMAModbus == 0)
		{
	 // Transmit over UART,Send Data Over USART2 Byte by Byte
	 // GPIOA->BSRR = GPIO_BSRR_BS4; //Set PA4 HIGH (Enable MAX485 TX mode)
      uint8_t *data = (uint8_t*)&SendFrame;
      for ( int i = 0; i < (sizeof(SendFrame)); i++)
	        {
           USART2_SendChar(data[i]);  // Send each byte
          }
		//  GPIOA->BSRR = GPIO_BSRR_BR4;  // Now switch to RX mode (Set PA4 Low)
		}
		else
      {
        // start DMA transfer
       DMA7_TX_Config((uint8_t*)&SendFrame, (sizeof(SendFrame)));
      }
}




void DMA_Channel6_RX_Init(void)
{
    RCC->AHBENR |= RCC_AHBENR_DMA1EN;         // Enable DMA1 clock
    DMA1_Channel6->CCR &= ~DMA_CCR_EN;        // Disable DMA before config

    DMA1_Channel6->CNDTR = sizeof(PDU);       // Number of bytes to receive
    DMA1_Channel6->CPAR = (uint32_t)&USART2->DR;      // Peripheral address
    DMA1_Channel6->CMAR = (uint32_t)modbusRxBuffer;   // Memory address

    DMA1_Channel6->CCR =
        DMA_CCR_MINC |     // Memory increment
        DMA_CCR_TCIE |     // Enable transfer complete interrupt
        DMA_CCR_PL_1;      // Priority level = high

    NVIC_EnableIRQ(DMA1_Channel6_IRQn);       // Enable interrupt in NVIC

    DMA1_Channel6->CCR |= DMA_CCR_EN;         // Finally, enable DMA channel
}


//void DMA6_RX_Config(uint8_t* buffer, uint16_t size)
//{
//    DMA1_Channel6->CCR &= ~DMA_CCR_EN;
//    DMA1_Channel6->CNDTR = size;
//    DMA1_Channel6->CPAR = (uint32_t)&USART2->DR;
//    DMA1_Channel6->CMAR = (uint32_t)buffer;
//    DMA1_Channel6->CCR |= DMA_CCR_EN;
//}



void DMA1_Channel6_IRQHandler(void)
{
	   GPIOA->BSRR = GPIO_BSRR_BR4;  // Now switch to RX mode (Set PA4 Low)
    if(DMA1->ISR & DMA_ISR_TCIF6)  // Transfer Complete
    {
        DMA1->IFCR |= DMA_IFCR_CTCIF6;  // Clear interrupt flag

        // Copy the received data into your Modbus Frame struct
        memcpy(&RcvFrame, modbusRxBuffer, sizeof(PDU));

//        RcvFrame.SlaveAddr = modbusRxBuffer[0];
//        RcvFrame.Func = modbusRxBuffer[1];
//        RcvFrame.RegisterAddr = (modbusRxBuffer[2] << 8) | (modbusRxBuffer[3]);
//        RcvFrame.Datavalue    = (modbusRxBuffer[4] << 8) | (modbusRxBuffer[5]);
//        RcvFrame.Crc          = (modbusRxBuffer[6] << 8) | (modbusRxBuffer[7]);
//
//        uint8_t *rcvdata = (uint8_t*)&RcvFrame;
//
//        USART1_SendString("slaveaddr = ");
//        USART1_SendChar(rcvdata[0]);
//
//        USART1_SendString("func = ");
//        USART1_SendChar(rcvdata[1]);
//
//        USART1_SendString("RegisterAddr = ");
//        USART1_SendChar(rcvdata[2]);
//        USART1_SendChar(rcvdata[3]);
//
//        USART1_SendString("data = ");
//        USART1_SendChar(rcvdata[4]);
//        USART1_SendChar(rcvdata[5]);
//
//        USART1_SendString("crc = ");
//        USART1_SendChar(rcvdata[6]);
//        USART1_SendChar(rcvdata[7]);
        USART1_SendString(modbusRxBuffer);



        // Validate CRC
        uint16_t calculated = calculateCRC((uint8_t*)&RcvFrame, sizeof(PDU) - 2);
        if (calculated == RcvFrame.Crc) {
            // ? Valid Modbus frame received!
            // You can now process: ReceivedFrame.Func, ReceivedFrame.Datavalue, etc.
					GPIOA->BSRR = (1<<4) ;
        }

				else {
            // ? CRC mismatch � discard or flag error
					GPIOA->BRR  = (1<<4)  ;

        }
    }
}












//CRC16 Calculation Function
uint16_t calculateCRC(uint8_t *data, uint8_t length) {
	  int i,j;
    const uint16_t POLYNUMERIC = 0xA001;
    uint16_t crc = 0xFFFF;
    for (i = 0; i < length; i++) {
        crc ^= data[i];
        for (j = 0; j < 8; j++) {
            if (crc & 0x0001) {
                crc >>= 1;
                crc ^= POLYNUMERIC;
            } else {
                crc >>= 1;
            }
        }
    }
    return crc;
}














//Recived function
// Function to parse and validate the Modbus response
    uint8_t parse_modbus_response(uint8_t *buffer, PDU *RcvFrame) {
    // Calculate CRC from received data (excluding last 2 bytes which are CRC)
    uint16_t received_crc = (buffer[6] | (buffer[7] << 8));  // CRC is little-endian
    uint16_t calculated_crc = calculateCRC(buffer, sizeof(PDU) - 2);

    // Verify CRC
    if (calculated_crc != received_crc) {
        return 0; // CRC mismatch, return error
    }

    // Parse data only if CRC is valid
    RcvFrame->SlaveAddr = buffer[0];
    RcvFrame->Func = buffer[1];
    RcvFrame->RegisterAddr = (buffer[2] << 8) | buffer[3];  // Convert Big-endian to uint16_t
    RcvFrame->Datavalue = (buffer[4] << 8) | buffer[5];      // Convert Big-endian to uint16_t
    RcvFrame->Crc = received_crc;  // Store CRC for reference

    return 1; // Success
}








