#pragma once
#include "stdint.h"
#include "USART.h"
#include <stdio.h>   
#include "stm32f1xx.h"
 
#define Read_Coils               0x01
#define Read Discrete Input      0x02
#define Read_Holding_Registers   0x03
#define Write_single_Coil        0x05
#define Write_single _Register   0x06
#define Write_Multiple_Coils     0x15
#define Write_Multiple_Registers 0x16
#define Report_Server_ID         0x17
#define Mask_Write_Register      0x22
#define Read_Write_Register      0x23


void DMA_Channel7_TX_Init(void);
void DMA_Channel6_RX_Init(void);
void DMA1_Channel7_Init(uint8_t* buffer, uint16_t size);
void DMA7_TX_Config(uint8_t* buffer, uint16_t size);
void USART2_SendBuffer_DMA(uint8_t *buffer, uint16_t size);
void modbus(uint8_t slaveAddr, uint8_t func, uint16_t registerAddr, uint16_t datavalue); // prototype of modbus send function
uint16_t calculateCRC(uint8_t *data, uint8_t length); // prototype of CRC function




