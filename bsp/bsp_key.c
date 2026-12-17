#include "bsp_key.h"
uint8_t tick_count=0;
struct Key key[4]={0};
/*
B0 B1 B10 B11  
b0 b1 上下 b10 取消退出   b11进入确认    
*/
void key_init()
{
		__HAL_RCC_GPIOB_CLK_ENABLE();
	  GPIO_InitTypeDef GPIO_InitTypeStruct={0};
		GPIO_InitTypeStruct.Mode=GPIO_MODE_INPUT;
		GPIO_InitTypeStruct.Pin=key_up|key_dowm|key_out|key_inset;
		GPIO_InitTypeStruct.Pull=GPIO_PULLUP;
		GPIO_InitTypeStruct.Speed=GPIO_SPEED_FREQ_MEDIUM;
		HAL_GPIO_Init(key_GPIO_Port,&GPIO_InitTypeStruct);
}
//放在tick中10ms一次
void key_tick()
{
	  tick_count=(tick_count+1)%10;
	  if(tick_count!=0)
			return ;
		key[0].key_state=HAL_GPIO_ReadPin(key_GPIO_Port,key_up);
		key[1].key_state=HAL_GPIO_ReadPin(key_GPIO_Port,key_dowm);
		key[2].key_state=HAL_GPIO_ReadPin(key_GPIO_Port,key_inset);
		key[3].key_state=HAL_GPIO_ReadPin(key_GPIO_Port,key_out);
		for(uint8_t i=0;i<4;i++)
		{
			 switch(key[i].key_stage)
			 {
				 case 0:{
						if(key[i].key_state==0)
						{
							 key[i].key_stage=1;
						}
				 }break;
					case 1:{
						if(key[i].key_state==0)
						{
							 key[i].key_stage=2;
						}
						else{
							 key[i].key_stage=0;
						}
						
				 }break;
				 case 2:{
						 if(key[i].key_state==1)
						 {
								if(key[i].key_count<70)
									key[i].key_short=1;
								key[i].key_stage=0;
								key[i].key_count=0;
						 }
						 else{
								key[i].key_count++;
								if(key[i].key_count>70)
									key[i].key_long=1;
						 }
				 }break;	 
			 }	
		}
}
