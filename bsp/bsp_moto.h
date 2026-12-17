#ifndef __bsp_moto_H
#define __bsp_moto_H


#include "stm32f1xx_hal.h"
#include "bsp_delay_us.h"
#include <stdint.h>
void moto_Init();
void moto_SetDuty(uint16_t compare);

#endif 
