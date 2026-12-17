#ifndef __bsp_font_H
#define __bsp_font_H


#include "stm32f1xx_hal.h"



typedef struct {
    uint16_t gbk;
    const uint8_t *msk;
} cn_char_t;

typedef struct {
    uint8_t  width;        // 字宽（像素）
    uint8_t  height;       // 字高（像素），可以是 14 等非 8 倍数
    const cn_char_t *chars;
    uint16_t count;
} cn_font_t;
extern const cn_font_t CN16_Font;
extern const cn_font_t CN14_Font;
extern const unsigned char F8x16[][16];
extern const unsigned int F6x8_COUNT;


#endif 





