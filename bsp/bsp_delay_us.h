#ifndef __bsp_delay_us_H
#define __bsp_delay_us_H


#include "stm32f1xx_hal.h"

void DWT_Init(void) ;
void delay_us(uint32_t us);
#endif 