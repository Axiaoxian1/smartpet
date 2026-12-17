#include "bsp_w_bump.h"
//b8
void bump_init()
{
		GPIO_InitTypeDef GPIO_InitStructure;
	
	__HAL_RCC_GPIOB_CLK_ENABLE();
	
	GPIO_InitStructure.Mode  = GPIO_MODE_OUTPUT_PP; 
	GPIO_InitStructure.Pin   = GPIO_PIN_8;
	GPIO_InitStructure.Speed = GPIO_SPEED_FREQ_MEDIUM;
//	GPIO_InitStructure.Pull = GPIO_PULLUP;
	HAL_GPIO_Init(GPIOB, &GPIO_InitStructure);


}


void Set_bump()
{
		HAL_GPIO_WritePin(GPIOA,GPIO_PIN_8,1);
}



void Reset_bump()
{
		HAL_GPIO_WritePin(GPIOA,GPIO_PIN_8,0);
}























