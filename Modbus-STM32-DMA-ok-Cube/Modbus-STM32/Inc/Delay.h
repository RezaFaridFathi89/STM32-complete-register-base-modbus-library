/*
 * Delay.h
 *
 *  Created on: Jun 11, 2025
 *      for simple Delay use
 */

#ifndef DELAY_H_
#define DELAY_H_


#define ms_Delay  0
#define s_Delay   1
#define us_Delay  2


void Delay(uint16_t Delay_value , uint8_t Delay_type);
void Timer4_Init(void);



#endif /* DELAY_H_ */
