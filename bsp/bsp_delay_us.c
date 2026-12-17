#include "bsp_delay_us.h"


static uint32_t s_cycles_per_us = 1;
// 初始化 DWT (以 Cortex-M3/M4 为例)
void DWT_Init(void) {
    CoreDebug->DEMCR |= CoreDebug_DEMCR_TRCENA_Msk; // 使能跟踪
    DWT->CYCCNT = 0;                                // 清零计数器
    DWT->CTRL |= DWT_CTRL_CYCCNTENA_Msk;            // 启动计数


}

// 微秒级延时
void delay_us_DWT(uint32_t us) {
    uint32_t start = DWT->CYCCNT;
    uint32_t ticks = us * (SystemCoreClock / 1000000); // 计算需要的周期数
    while ((DWT->CYCCNT - start) < ticks);             // 等待

}


