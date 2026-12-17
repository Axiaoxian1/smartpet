#include "bsp_hx711.h"

//B6 sck B5  dout
void hx711_init(void)
{
    /* 初始化 GPIO：SCK 推挽输出，DOUT 上拉输入 */
    __HAL_RCC_GPIOB_CLK_ENABLE();
	  GPIO_InitTypeDef GPIO_InitTypeStruct={0};
		GPIO_InitTypeStruct.Mode=GPIO_MODE_OUTPUT_PP;
		GPIO_InitTypeStruct.Pin=HX711_SCK_PIN;
		GPIO_InitTypeStruct.Pull=GPIO_NOPULL;
		GPIO_InitTypeStruct.Speed=GPIO_SPEED_FREQ_MEDIUM;
		HAL_GPIO_Init(HX711_DOUT_PORT,&GPIO_InitTypeStruct);
		
		GPIO_InitTypeStruct.Mode=GPIO_MODE_INPUT;
		GPIO_InitTypeStruct.Pin=HX711_DOUT_PIN;
		GPIO_InitTypeStruct.Pull=GPIO_PULLUP;
		HAL_GPIO_Init(HX711_DOUT_PORT,&GPIO_InitTypeStruct);
		
    HX711_SCK_LOW();  /* 确保 SCK 初始为低，避免进入掉电模式 */
}

/* 非阻塞式等待：只轮询状态，不占用 CPU 死等转换完成 */
bool hx711_wait_ready(uint32_t timeout_ms)
{
    uint32_t waited = 0;
    while (waited < timeout_ms) {
        if (HX711_DOUT_READ() == 0) {  /* DOUT 拉低表示数据就绪 */
            return true;
        }
        HAL_Delay(1);
        waited++;
    }
    return false;  /* 超时，传感器可能未连接 */
}

/* 阻塞式读取原始值：调用前请先用 wait_ready 确认就绪 */
int32_t hx711_read_raw(void)
{
    uint32_t raw = 0;
    uint8_t i;

    /*
     * 关键：从开始发送时钟到读完 24 位，中间不能被中断打断。
     * 如果 SCK 保持高电平超过 60us，HX711 会进入掉电模式[citation:14]。
     * 裸机环境下建议关中断，RTOS 下用临界区。
     */
    /* __disable_irq(); 或 taskENTER_CRITICAL(); */
    __disable_irq();
    /* 读取 24 位数据，高位先出 */
    for (i = 0; i < 24; i++) {
        HX711_SCK_HIGH();
			  __NOP(); 
//        delay_us(1);               /* 满足 SCK 高电平最小宽度 */
        raw <<= 1;
        if (HX711_DOUT_READ()) {
            raw |= 1;
        }
        HX711_SCK_LOW();
				__NOP(); 
//        delay_us(1);               /* 满足 SCK 低电平最小宽度 */
    }

    /* 第 25 个脉冲：选择下次转换通道 A、增益 128 */
    HX711_SCK_HIGH();
		__NOP(); 
//    delay_us(1);
    HX711_SCK_LOW();
    __enable_irq();
    /* __enable_irq(); 或 taskEXIT_CRITICAL(); */

    /* 24 位补码转 32 位有符号数 */
    if (raw & 0x800000) {
        raw |= 0xFF000000;
    }
    return (int32_t)raw;
}

int32_t raw=0;
float hx711_g=0;
//系数 = (1024710 - 1004800) / 99 = 19910 / 99 ≈ 201.11   //99-1024710
void hx711_text()
{
		if (hx711_wait_ready(100)) {         /* 最多等 100ms，10Hz 模式下转换周期约 100ms */
    raw = hx711_read_raw();  /* 此时读取不会卡住 */
		hx711_g=(raw - 1004800) / 199.1f;
		if(hx711_g<=0)
			hx711_g=0;
		menu_struct.hx711_g_value=hx711_g;

    /* raw 是原始 ADC 值，需要配合校准系数换算成重量 */
		} else {
				/* 超时，检查接线或供电 */
		}
}


