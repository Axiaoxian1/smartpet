#include "bsp_ws.h"
//a7
 ADC_HandleTypeDef hadc;
void ws_init()
{
	 
	  ADC_ChannelConfTypeDef sConfig = {0};
		__HAL_RCC_GPIOA_CLK_ENABLE();
		__HAL_RCC_ADC1_CLK_ENABLE();
	  GPIO_InitTypeDef GPIO_InitTypeStruct={0};
		GPIO_InitTypeStruct.Mode=GPIO_MODE_ANALOG;
		GPIO_InitTypeStruct.Pin=GPIO_PIN_7;
//		GPIO_InitTypeStruct.Pull=GPIO_PULLUP;
//		GPIO_InitTypeStruct.Speed=GPIO_SPEED_FREQ_MEDIUM;
		HAL_GPIO_Init(GPIOA,&GPIO_InitTypeStruct);


    hadc.Instance = ADC1;
    hadc.Init.ScanConvMode = ADC_SCAN_DISABLE;       // 单通道，禁用扫描
    hadc.Init.ContinuousConvMode = DISABLE;          // 单次转换
    hadc.Init.DiscontinuousConvMode = DISABLE;
    hadc.Init.ExternalTrigConv = ADC_SOFTWARE_START; // 软件触发
    hadc.Init.DataAlign = ADC_DATAALIGN_RIGHT;       // 右对齐
    hadc.Init.NbrOfConversion = 1;
		HAL_ADC_Init(&hadc);


    sConfig.Channel = ADC_CHANNEL_7;
    sConfig.Rank = ADC_REGULAR_RANK_1;
    sConfig.SamplingTime = ADC_SAMPLETIME_55CYCLES_5;

    HAL_ADC_ConfigChannel(&hadc, &sConfig);

//    HAL_ADCEx_Calibration_Start(&hadc);
		
//		HAL_NVIC_SetPriority(ADC1_2_IRQn, 1, 0);
//    HAL_NVIC_EnableIRQ(ADC1_2_IRQn);
//		HAL_ADC_Start_IT(&hadc);
}

// 读取一次 ADC 原始值
uint16_t Get_ADC_Value(void)
{
    HAL_ADC_Start(&hadc); // 启动转换
    if (HAL_ADC_PollForConversion(&hadc, 10) == HAL_OK) // 等待转换完成，超时 10ms
    {  
			  menu_struct.ws_value=HAL_ADC_GetValue(&hadc);
//        return (uint16_t)HAL_ADC_GetValue(&hadc);
    }
    return 0;
}


// 在 stm32f1xx_it.c 中调用此函数，或直接在工程中实现 ADC1_2_IRQHandler
void ADC1_2_IRQHandler(void)
{
    HAL_ADC_IRQHandler(&hadc);
}

// 转换完成回调：HAL 库在中断中自动调用
void HAL_ADC_ConvCpltCallback(ADC_HandleTypeDef* hadc)
{
    if (hadc->Instance == ADC1)
    {
//        uint16_t adc_raw = HAL_ADC_GetValue(hadc);  // 读取结果
			  menu_struct.ws_value = HAL_ADC_GetValue(hadc);
//        adc_ready_flag = 1;                // 通知主循环数据已就绪
//			  HAL_ADC_Start_IT(hadc);
    }
}

// 启动一次中断式转换（可在主循环中调用）
void ADC_Start_IT(void)
{
    HAL_ADC_Start_IT(&hadc);
}








