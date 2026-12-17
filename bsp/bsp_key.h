#ifndef __bsp_key_H
#define __bsp_key_H


#include "stm32f1xx_hal.h"

struct Key{
   uint8_t key_short;
	 uint8_t key_state;
	 uint8_t key_stage;
   uint8_t key_double_EN;
	 uint8_t key_double_count;
	 uint8_t key_double;
	 uint8_t key_count;
	 uint8_t key_long;
};
extern struct Key key[4];
#define key_GPIO_Port  GPIOB

#define key_up GPIO_PIN_0

#define key_dowm  GPIO_PIN_1
#define key_out   GPIO_PIN_11
#define key_inset GPIO_PIN_10
void key_tick();
void key_init();
#endif 

