#include "bsp_MH.h"

void MH_Init()
{
		__HAL_RCC_GPIOB_CLK_ENABLE();
	  
	  GPIO_InitTypeDef GPIO_InitTypeStruct={0};
		EXTI_HandleTypeDef hexti3 = {0};
    
   GPIO_InitTypeStruct.Mode=GPIO_MODE_INPUT;
		GPIO_InitTypeStruct.Pin=GPIO_PIN_3;
		GPIO_InitTypeStruct.Pull=GPIO_PULLUP;
		GPIO_InitTypeStruct.Speed=GPIO_SPEED_FREQ_MEDIUM;
		HAL_GPIO_Init(GPIOB,&GPIO_InitTypeStruct);

		EXTI_ConfigTypeDef  EXTI_ConfigStruct={0};
		
		EXTI_ConfigStruct.Line=EXTI_LINE_3;
		EXTI_ConfigStruct.Mode=EXTI_MODE_INTERRUPT;
		EXTI_ConfigStruct.Trigger=EXTI_TRIGGER_FALLING;
		EXTI_ConfigStruct.GPIOSel=EXTI_GPIOB;
		HAL_EXTI_SetConfigLine(&hexti3,&EXTI_ConfigStruct);
		
		HAL_NVIC_SetPriority(EXTI3_IRQn, 2, 0); // 优先级根据实际系统调整
    HAL_NVIC_EnableIRQ(EXTI3_IRQn);
}



void EXTI3_IRQHandler(void)
{
    HAL_GPIO_EXTI_IRQHandler(GPIO_PIN_3);
}

// 5. 回调函数（在 main.c 中重写）
void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{
	  uint8_t count=0;
    if (GPIO_Pin == GPIO_PIN_3) {
      count++;
    }
}

