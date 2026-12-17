#include "bsp_oled.h"

soft_i2c_t oled_i2c1={0};
//scl B13   sda  B12 
static void oled_sda_write(uint8_t level)
{
//		HAL_GPIO_WritePin
	  GPIOB->BSRR =level?GPIO_PIN_12:((uint32_t)GPIO_PIN_12<<16u);
}
static uint8_t  oled_sda_read()
{
	return (GPIOB->IDR & GPIO_PIN_12)?1:0;
}
static void  oled_scl_write(uint8_t level)
{
		GPIOB->BSRR =level?GPIO_PIN_13:((uint32_t)GPIO_PIN_13<<16u);
}
static void delay_us(uint32_t us)
{
    /* 简单循环延时，或使用 DWT */
    uint32_t cnt = us * (SystemCoreClock / 1000000U) / 4U;
    while (cnt--) __NOP();
}
/* 写命令（单条） */
static void oled_write_cmd(soft_i2c_t *i2c, uint8_t cmd)
{
    i2c_write_reg(i2c, OLED_ADDR, OLED_CMD, &cmd, 1);
}

/* 写数据（连续） */
static void oled_write_data(soft_i2c_t *i2c, const uint8_t *data, uint16_t len)
{
    i2c_write_reg(i2c, OLED_ADDR, OLED_DATA, data, len);
}
static uint8_t oled_probe(soft_i2c_t *i2c, uint8_t addr7)
{
    uint8_t ok = 0;
    if (i2c_start(i2c) != I2C_OK) return 0;
    ok = (i2c_write_byte(i2c, (addr7 << 1) & 0xFE) == I2C_OK);  /* 地址+写 */
    i2c_stop(i2c);
    return ok;
}
/**
 * @brief  清除指定区域的 OLED 显示内容
 * @param  i2c   软件 I2C 句柄
 * @param  page_start  起始页 (0 ~ 7，每页 8 像素)
 * @param  page_end    结束页 (不包含，0 ~ 8)
 * @param  col_start   起始列 (0 ~ 127)
 * @param  col_end     结束列 (不包含，0 ~ 128)
 */
void oled_clear(soft_i2c_t *i2c,
                uint8_t page_start, uint8_t page_end,
                uint8_t col_start,  uint8_t col_end)
{
    uint8_t zero[128] = {0};

    /* 参数保护 */
    if (page_end > 8)   page_end = 8;
    if (col_end  > 128) col_end  = 128;
    if (page_start >= page_end || col_start >= col_end) return;

    uint8_t len = col_end - col_start;

    for (uint8_t page = page_start; page < page_end; page++) {
        /* 设置页地址 */
        oled_write_cmd(i2c, 0xB0 + page);
        /* 设置列地址低 4 位 */
        oled_write_cmd(i2c, col_start & 0x0F);
        /* 设置列地址高 4 位 */
        oled_write_cmd(i2c, 0x10 |((col_start >> 4) & 0x0F));
        /* 写入 0 清屏，只写需要的长度 */
        oled_write_data(i2c, zero, len);
    }
}
void oled_init()
{
	  __HAL_RCC_GPIOB_CLK_ENABLE();
	  GPIO_InitTypeDef GPIO_InitTypeStruct={0};
		GPIO_InitTypeStruct.Mode=GPIO_MODE_OUTPUT_OD;
		GPIO_InitTypeStruct.Pin=GPIO_PIN_13|GPIO_PIN_12;
		GPIO_InitTypeStruct.Pull=GPIO_PULLUP;
		GPIO_InitTypeStruct.Speed=GPIO_SPEED_FREQ_MEDIUM;
		HAL_GPIO_Init(GPIOB,&GPIO_InitTypeStruct);
		
		HAL_GPIO_WritePin(GPIOB, GPIO_PIN_13, GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_12, GPIO_PIN_SET);
		soft_i2c_hal_t hal={
				.sda_write    = oled_sda_write,
        .sda_read     = oled_sda_read,
        .scl_write    = oled_scl_write,
        .delay_us     = delay_us,
        .sda_set_dir  = NULL,   /* STM32 用开漏输出即可，无需切方向 */
		
		};
		i2c_init(&oled_i2c1,&hal,100000);
//		oled_probe(&oled_i2c1, OLED_ADDR);
    
		
		oled_write_cmd(&oled_i2c1, 0xAE); /* display off */
    oled_write_cmd(&oled_i2c1, 0xD5); oled_write_cmd(&oled_i2c1, 0x80); /* clock div */
    oled_write_cmd(&oled_i2c1, 0xA8); oled_write_cmd(&oled_i2c1, 0x3F); /* multiplex 64 */
    oled_write_cmd(&oled_i2c1, 0xD3); oled_write_cmd(&oled_i2c1, 0x00); /* display offset */
    oled_write_cmd(&oled_i2c1, 0x40); /* start line 0 */
    oled_write_cmd(&oled_i2c1, 0x8D); oled_write_cmd(&oled_i2c1, 0x14); /* charge pump */
    oled_write_cmd(&oled_i2c1, 0x20); oled_write_cmd(&oled_i2c1, 0x00); /* horizontal addr mode */
    oled_write_cmd(&oled_i2c1, 0xA1); /* segment remap */
    oled_write_cmd(&oled_i2c1, 0xC8); /* COM scan dec */
    oled_write_cmd(&oled_i2c1, 0xDA); oled_write_cmd(&oled_i2c1, 0x12); /* COM pins */
    oled_write_cmd(&oled_i2c1, 0x81); oled_write_cmd(&oled_i2c1, 0xCF); /* contrast */
    oled_write_cmd(&oled_i2c1, 0xD9); oled_write_cmd(&oled_i2c1, 0xF1); /* pre-charge */
     oled_write_cmd(&oled_i2c1, 0xDB); oled_write_cmd(&oled_i2c1, 0x40); /* VCOMH */
    oled_write_cmd(&oled_i2c1, 0xA4); /* resume display */
    oled_write_cmd(&oled_i2c1, 0xA6); /* normal display */
    oled_write_cmd(&oled_i2c1, 0xAF); /* display on */
		oled_clear(&oled_i2c1, 0, 8, 0, 128);
}




//void oled_show_char(soft_i2c_t *i2c, uint8_t page, uint8_t col, char ch)
//{
//    if (ch < 0x20 || ch > 0x7E) ch = ' ';
//    uint8_t idx = ch - 0x20;
//    if (idx >= F6x8_COUNT) return;   /* 按每字符 6 字节算边界 */

//    /* 设置光标位置 */
//    oled_write_cmd(i2c, 0xB0 + page);
//    oled_write_cmd(i2c, col & 0x0F);
//    oled_write_cmd(i2c, 0x10 | (col >> 4));

//    /* 字库每字符 6 字节，直接整发，不用补空白 */
//    oled_write_data(i2c, F6x8[idx], 6);
//}
void oled_show_char(soft_i2c_t *i2c, uint8_t page, uint8_t col, char ch)
{
    /* 1. 越界保护：因为高 16 像素，起始页最大只能是 6 (6+1=7，正好写到屏幕底部) */
    if (page > 6 || col > 120) return; 
    
    /* 2. 过滤不可见字符 */
    if (ch < 0x20 || ch > 0x7E) ch = ' ';
    
    uint8_t idx = ch - 0x20;

    /* 3. 写入上半页（前 8 个字节） */
    oled_write_cmd(i2c, 0xB0 + page);
    oled_write_cmd(i2c, col & 0x0F);
    oled_write_cmd(i2c, 0x10 | (col >> 4));
    oled_write_data(i2c, F8x16[idx], 8);

    /* 4. 写入下半页（后 8 个字节） */
    oled_write_cmd(i2c, 0xB0 + page + 1);  // 页地址 +1
    oled_write_cmd(i2c, col & 0x0F);
    oled_write_cmd(i2c, 0x10 | (col >> 4));
    oled_write_data(i2c, F8x16[idx] + 8, 8);
}
/* 在字库中查找 GBK 码对应的字模 */
static const uint8_t *cn_find_msk(const cn_font_t *font, uint16_t gbk)
{
    if (font == NULL || font->chars == NULL) return NULL;
    for (uint16_t i = 0; i < font->count; i++) {
        if (font->chars[i].gbk == gbk) return font->chars[i].msk;
    }
    return NULL;
}

/*
 * 把源文件里的一个汉字（可能是 UTF-8 编码，也可能是 GBK 编码）
 * 统一转换成字库使用的 GBK 码。
 * 返回：GBK 码；0 表示无法识别。
 * 同时通过 *step 返回该汉字在字符串中占用的字节数（UTF-8 为 3，GBK 为 2）。
 */
static uint16_t cn_char_to_gbk(const uint8_t *s, uint8_t *step)
{
    uint8_t b0 = s[0];

    /* ---- UTF-8：3 字节汉字 E4~E9 xx xx ---- */
    if (b0 >= 0xE0 && b0 <= 0xEF) {
        uint32_t cp = ((uint32_t)(b0 & 0x0F) << 12)
                    | ((uint32_t)(s[1] & 0x3F) << 6)
                    |  (uint32_t)(s[2] & 0x3F);
        *step = 3;

        /* Unicode -> GBK 常用字映射（只覆盖本工程用到的字） */
        switch (cp) {
            case 0x6E29: return 0xCEC2; /* 温 */
            case 0x6E7F: return 0xCAAA; /* 湿 */
            case 0x5EA6: return 0xB6C8; /* 度 */
            case 0x6C34: return 0xCBAE; /* 水 */
            case 0x4F4D: return 0xCEBB; /* 位 */
            case 0x81EA: return 0xD7D4; /* 自 */
            case 0x52A8: return 0xB6AF; /* 动 */
            case 0x91CD: return 0xD6D8; /* 重 */
            case 0x91CF: return 0xC1BF; /* 量 */
            case 0x6570: return 0xCAFD; /* 数 */
            case 0x636E: return 0xBEDD; /* 据 */
            case 0x9009: return 0xD1A1; /* 选 */
            case 0x9879: return 0xCFEE; /* 项 */
            case 0x9608: return 0xD3D0; /* 阈 */
            case 0x503C: return 0xD6B5; /* 值 */
            case 0x8BBE: return 0xC9E8; /* 设 */
            case 0x7F6E: return 0xD6C3; /* 置 */
            case 0x5B9A: return 0xB6A8; /* 定 */
            case 0x65F6: return 0xCAB1; /* 时 */
            case 0x95F4: return 0xBCE4; /* 间 */
            case 0x5F00: return 0xBFAA; /* 开 */
            case 0x5173: return 0xB9D8; /* 关 */
            default:     return 0;
        }
    }

    /* ---- GBK：2 字节汉字 ---- */
    if (b0 >= 0x81) {
        *step = 2;
        return ((uint16_t)b0 << 8) | s[1];
    }

    *step = 1;
    return 0;
}

/* 写一页的一列区域：先设页/列，再连续写 len 字节 */
static void oled_write_page_cols(soft_i2c_t *i2c, uint8_t page, uint8_t col,
                                 const uint8_t *data, uint16_t len)
{
    if (page > 7) return;
    oled_write_cmd(i2c, 0xB0 + page);
    oled_write_cmd(i2c, col & 0x0F);
    oled_write_cmd(i2c, 0x10 | (col >> 4));
    oled_write_data(i2c, data, len);
}

/*
 * 在指定位置显示一个 8x16 ASCII 字符，并自动用空格补齐到固定宽度
 * （用于数值显示：新数据比旧数据短时，把多出来的旧字符擦掉，
 *   不需要先 clear 再写，因此不会闪烁）
 * i2c   : I2C 句柄
 * page  : 起始页（字符高 16 像素，占 page 和 page+1 两页）
 * col   : 起始列
 * str   : 要显示的字符串（ASCII）
 * width : 固定显示宽度（字符个数），不足部分用空格填充
 */
void oled_show_string_fixed(soft_i2c_t *i2c, uint8_t page, uint8_t col,
                            const char *str, uint8_t width)
{
    uint8_t n = 0;
    while (n < width) {
        char ch = (str != NULL && str[n] != '\0') ? str[n] : ' ';
        oled_show_char(i2c, page, col, ch);
        col += 8;
        n++;
        if (col > 120) break;
    }
}

/*
 * 通用中英文混合显示
 * i2c  : I2C 句柄
 * x    : 起始字节列 0~127
 * y    : 起始页 0~7
 * str  : GBK 字符串
 * font : 字库描述，NULL 时默认 CN16_Font
 *
 * 字模格式要求：列行式、低位在前（SSD1306 原生纵向格式）
 * 支持高度：任意值。8 倍数直接写；非 8 倍数自动重排跨页。
 */
void OLED_ShowCN_String(soft_i2c_t *i2c, uint8_t x, uint8_t y,
                        const uint8_t *str, const cn_font_t *font)
{
    if (str == NULL) return;
    if (font == NULL) font = &CN16_Font;

    const uint8_t  w        = font->width;
    const uint8_t  h        = font->height;
    const uint8_t  pages    = (h + 7) / 8;          // 向上取整页数：14->2
    const uint16_t bytes_pc = pages;                 // 每列字节数 = 页数

    uint16_t i = 0;
    while (str[i] != '\0') {
        if (str[i] < 0x80) {
            /* ---- ASCII：F6x8 ---- */
            oled_show_char(i2c, y, x, (char)str[i]);
            x += 7;
            i++;
        } else {
            /* ---- 汉字：源文件可能是 UTF-8 或 GBK，统一转成字库的 GBK 码 ---- */
            uint8_t step = 2;
            uint16_t gbk = cn_char_to_gbk(&str[i], &step);
            const uint8_t *msk = cn_find_msk(font, gbk);

            if (msk != NULL) {
                if (h % 8 == 0) {
                    /* ---------- 高为 8 倍数：字模即页式，逐页整块写 ---------- */
                    for (uint8_t p = 0; p < pages; p++) {
                        oled_write_page_cols(i2c, y + p, x, msk + p * w, w);
                    }
                } else {
                    /* ---------- 高非 8 倍数：按列拆到各页 ---------- */
                    /* 每字缓存：pages 行 × w 列。14x14 -> 2*14=28 字节栈上够用 */
                    uint8_t buf[4][32];   /* 最多 4 页 × 32 列，够 32x32 以内 */
                    if (pages > 4 || w > 32) return;  /* 超限保护 */
                    memset(buf, 0, sizeof(buf));

                    /* msk 是 列优先交织：列 c 的 p 页字节在 msk[c*pages + p] */
                    for (uint8_t c = 0; c < w; c++) {
                        for (uint8_t p = 0; p < pages; p++) {
                            buf[p][c] = msk[c * bytes_pc + p];
                        }
                    }
									 
                    /* 逐页写连续 w 列 */
                    for (uint8_t p = 0; p < pages; p++) {
                        /* 最后一页若有效位不足 8，把无效高位清零 */
                        if (p == pages - 1 && (h % 8) != 0) {
                            uint8_t mask = (1 << (h % 8)) - 1;
                            for (uint8_t c = 0; c < w; c++)
                                buf[p][c] &= mask;
                        }
                        oled_write_page_cols(i2c, y + p, x, buf[p], w);
                    }
                }
            } else {
                /* 字库缺失：按宽度补空白，保证后续不错位 */
                uint8_t blank[32] = {0};
                for (uint8_t p = 0; p < pages; p++) {
                    oled_write_page_cols(i2c, y + p, x, blank, w);
                }
            }
            x += w;
            i += step;
        }
        if (x > 127) break;
    }
}
//void oled_show_string(soft_i2c_t *i2c, uint8_t page, uint8_t col, const char *str)
//{
//    while (*str) {
//        oled_show_char(i2c, page, col, *str);
//        col += 6;
//        if (col > 122) { col = 0; page++; if (page > 7) break; }
//        str++;
//    }
//}
void oled_show_string(soft_i2c_t *i2c, uint8_t page, uint8_t col, const char *str)
{
    while (*str) {
        oled_show_char(i2c, page, col, *str);
        col += 8;         // 8x16 字符，宽为 8 像素
        if (col > 120) break;
        str++;
    }
}
char show_buff[256]={0};
void oled_test()
{
		oled_clear(&oled_i2c1, 0, 8, 0, 128);
	
	  OLED_ShowCN_String(&oled_i2c1,0,2,(const uint8_t *)"温度",&CN14_Font);
	    OLED_ShowCN_String(&oled_i2c1,65,2,(const uint8_t *)"湿度",&CN14_Font);
	    OLED_ShowCN_String(&oled_i2c1,0,4,(const uint8_t *)"水位",&CN14_Font);
			OLED_ShowCN_String(&oled_i2c1,65,4,(const uint8_t *)"自动",&CN14_Font);
			OLED_ShowCN_String(&oled_i2c1,0,6,(const uint8_t *)"重量",&CN14_Font);
	
	  OLED_ShowCN_String(&oled_i2c1,30,2,(const uint8_t *)"4095",&CN14_Font);
	    OLED_ShowCN_String(&oled_i2c1,95,2,(const uint8_t *)"13.3",&CN14_Font);
	    OLED_ShowCN_String(&oled_i2c1,30,4,(const uint8_t *)"13.3",&CN14_Font);
			OLED_ShowCN_String(&oled_i2c1,95,4,(const uint8_t *)"13.3",&CN14_Font);
			OLED_ShowCN_String(&oled_i2c1,30,6,(const uint8_t *)"13.3",&CN14_Font);
	  
}


