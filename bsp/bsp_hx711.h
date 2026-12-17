#ifndef __bsp_hx711_H
#define __bsp_hx711_H


#include "stm32f1xx_hal.h"
#include <stdint.h>
#include <stdbool.h>
#include "menu.h"
//B6 sck B5  dout  B4不行因为b4是调试口
#define HX711_DOUT_PORT  GPIOB
#define HX711_SCK_PORT  GPIOB
#define HX711_DOUT_PIN  GPIO_PIN_5
#define HX711_SCK_PIN   GPIO_PIN_6

/* 平台适配：替换成你的 GPIO 操作 */
#define HX711_DOUT_READ()   HAL_GPIO_ReadPin(HX711_DOUT_PORT, HX711_DOUT_PIN)
#define HX711_SCK_HIGH()    HAL_GPIO_WritePin(HX711_SCK_PORT, HX711_SCK_PIN, 1)
#define HX711_SCK_LOW()     HAL_GPIO_WritePin(HX711_SCK_PORT, HX711_SCK_PIN, 0)



void hx711_init(void);
int32_t hx711_read_raw(void);
bool hx711_wait_ready(uint32_t timeout_ms);
void hx711_text();
#endif



