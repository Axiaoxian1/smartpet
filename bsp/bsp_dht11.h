#ifndef __bsp_dht11_H
#define __bsp_dht11_H


#include "stm32f1xx_hal.h"
#include "bsp_delay_us.h"
#include <stdint.h>
#include "menu.h"
#define DHT_PORT  GPIOA
#define DHT_PIN  GPIO_PIN_1

//A15
#define dht11_high HAL_GPIO_WritePin(DHT_PORT, DHT_PIN,1)
#define dht11_low HAL_GPIO_WritePin(DHT_PORT, DHT_PIN,0)
#define Read_Data HAL_GPIO_ReadPin(DHT_PORT, DHT_PIN)

void DHT11_GPIO_Init_OUT(void);
void DHT11_GPIO_Init_IN(void);
void DHT11_Start(void);
unsigned char DHT11_REC_Byte(void);
void DHT11_REC_Data(void);
float get_tempture();
uint8_t get_humidity();
#endif 



