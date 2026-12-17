#ifndef __bsp_oled_H
#define __bsp_oled_H

#include "bsp_iic.h"
#include "stm32f1xx_hal.h"
#include "bsp_dht11.h"
#include "bsp_font.h"
#define OLED_ADDR      0x3c
#define OLED_CMD       0x00
#define OLED_DATA      0x40
//typedef struct {
//    uint16_t gbk;
//    const uint8_t *msk;
//} cn_char_t;

//typedef struct {
//    uint8_t  width;        // 字宽（像素）
//    uint8_t  height;       // 字高（像素），可以是 14 等非 8 倍数
//    const cn_char_t *chars;
//    uint16_t count;
//} cn_font_t;
extern soft_i2c_t oled_i2c1;
//extern const cn_font_t CN16_Font;
void oled_init();
//void OLED_ShowCN_String(soft_i2c_t *i2c, uint8_t x, uint8_t y,
//                        const uint8_t *str, const cn_font_t *font);
void OLED_ShowCN_String(soft_i2c_t *i2c, uint8_t x, uint8_t y,
                        const uint8_t *str, const cn_font_t *font);
void oled_test();
void oled_clear(soft_i2c_t *i2c,
                uint8_t page_start, uint8_t page_end,
                uint8_t col_start,  uint8_t col_end);
/* 定宽显示 ASCII 字符串：不足 width 个字符用空格补齐，避免旧字符残留且不闪烁 */
void oled_show_string_fixed(soft_i2c_t *i2c, uint8_t page, uint8_t col,
                            const char *str, uint8_t width);
#endif
