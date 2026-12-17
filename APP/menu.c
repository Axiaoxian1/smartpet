#include "menu.h"

struct menu_t menu_struct={MAINMENU,MENUINIT,0,0,0,0,0,MIN_th_ws,MIN_th_hx711,2,0};
void main_nemu_action();
void main_nemu_init();
void data_show_menu_init();
void data_show_menu_action();
void threshold_menu_init();
void threshold_menu_action();
struct menu menu_page[]={
   {MAINMENU,main_nemu_init,main_nemu_action,2},
   {DATAMENU,data_show_menu_init,data_show_menu_action,2},
	 {THRESHOLDMENUMENU,threshold_menu_init,threshold_menu_action,2},
};
void settim_menu_init()
{



}
void settime_menu_action()
{
		


}
void threshold_menu_init()
{//水位粮食重量阈值
		oled_clear(&oled_i2c1, 0, 8, 0, 128);
	  OLED_ShowCN_String(&oled_i2c1,10,menu_struct.current_sel,(const uint8_t *)">",&CN16_Font);
	  OLED_ShowCN_String(&oled_i2c1,30,2,(const uint8_t *)"水位阈值",&CN14_Font);
    OLED_ShowCN_String(&oled_i2c1,30,4,(const uint8_t *)"重量阈值",&CN14_Font);
}
void threshold_menu_action()
{
	  static uint32_t delay_count=0;
		if(key[0].key_short)//UP
		{
			  key[0].key_short=0;
			  if(menu_struct.th_Selectorset)//如果已经进入设置阈值模式
				{
						if(menu_struct.current_sel==4)//当前选项是重量选项
						{
								menu_struct.th_hx711++;
							  if(menu_struct.th_hx711>=MAX_th_hx711)
								   menu_struct.th_hx711=MAX_th_hx711;
						}
						else//水位  2
						{
								menu_struct.th_ws++;
							  if(menu_struct.th_ws>=MAX_th_ws)
								   menu_struct.th_ws=MAX_th_ws;
						}
				}
				else//在选择选项
				{
					  OLED_ShowCN_String(&oled_i2c1,10,menu_struct.current_sel,(const uint8_t *)" ",&CN16_Font);
					  menu_struct.current_sel-=2;
			      if(menu_struct.current_sel==0)
					      menu_struct.current_sel=4;
						OLED_ShowCN_String(&oled_i2c1,10,menu_struct.current_sel,(const uint8_t *)">",&CN16_Font);
				}
		}
		else if(key[1].key_short)//dowm
		{
			  key[1].key_short=0;
			  if(menu_struct.th_Selectorset)//如果已经进入设置阈值模式
				{
						if(menu_struct.current_sel==4)//当前选项是重量选项
						{
								menu_struct.th_hx711--;
							  if(menu_struct.th_hx711<=MIN_th_hx711)
								   menu_struct.th_hx711=MIN_th_hx711;
						}
						else//水位  2
						{
								menu_struct.th_ws--;
							  if(menu_struct.th_ws<=MIN_th_ws)
								   menu_struct.th_ws=MIN_th_ws;
						}
				}
				else//在选择选项
				{
					  OLED_ShowCN_String(&oled_i2c1,10,menu_struct.current_sel,(const uint8_t *)" ",&CN16_Font);
					  menu_struct.current_sel+=2;
			      if(menu_struct.current_sel==6)
					      menu_struct.current_sel=2;
						OLED_ShowCN_String(&oled_i2c1,10,menu_struct.current_sel,(const uint8_t *)">",&CN16_Font);
				}
		}
		else if(key[2].key_short)//int
		{
			  key[2].key_short=0;
			  menu_struct.th_Selectorset=1;//进入设置值
			 delay_count=HAL_GetTick();
		}
		else if(key[3].key_short)//black
		{
			  key[3].key_short=0;
			  if(menu_struct.th_Selectorset)
			     menu_struct.th_Selectorset=0;//选择选项
				else
				{
						menu_struct.currentnemu=MAINMENU;
			      menu_struct.init_action=MENUINIT;
				}
		}
		if(menu_struct.th_Selectorset)//如果进入设置值模式
		{
				if(HAL_GetTick()-delay_count>=200)
				{
						delay_count=HAL_GetTick(); 
					  oled_clear(&oled_i2c1, menu_struct.current_sel, menu_struct.current_sel+2, 70, 128);
				}
		}
		memset(menu_struct.show_buff,0,sizeof(menu_struct.show_buff));
	  sprintf((char*)menu_struct.show_buff,"%d",menu_struct.th_hx711);
		OLED_ShowCN_String(&oled_i2c1,70,4,menu_struct.show_buff,&CN14_Font);
		memset(menu_struct.show_buff,0,sizeof(menu_struct.show_buff));
	  sprintf((char*)menu_struct.show_buff,"%d",menu_struct.th_ws);
    OLED_ShowCN_String(&oled_i2c1,70,2,menu_struct.show_buff,&CN14_Font);
}
void main_nemu_init()
{
	  oled_clear(&oled_i2c1, 0, 8, 0, 128);
		OLED_ShowCN_String(&oled_i2c1,30,2,(const uint8_t *)"数据选项",&CN16_Font);
	  OLED_ShowCN_String(&oled_i2c1,30,4,(const uint8_t *)"阈值设置",&CN16_Font);
	  OLED_ShowCN_String(&oled_i2c1,30,6,(const uint8_t *)"定时设置",&CN16_Font);
	  OLED_ShowCN_String(&oled_i2c1,10,menu_page[menu_struct.currentnemu].currentControl,(const uint8_t *)">",&CN16_Font);
}
void main_nemu_action()
{
		if(key[0].key_short)//UP
		{
			  key[0].key_short=0;
			  OLED_ShowCN_String(&oled_i2c1,10,menu_page[menu_struct.currentnemu].currentControl,(const uint8_t *)" ",&CN16_Font);
			  menu_page[menu_struct.currentnemu].currentControl-=2;
			  if(menu_page[menu_struct.currentnemu].currentControl==0)
					menu_page[menu_struct.currentnemu].currentControl=6;
				OLED_ShowCN_String(&oled_i2c1,10,menu_page[menu_struct.currentnemu].currentControl,(const uint8_t *)">",&CN16_Font);
		}
		else if(key[1].key_short)//dowm
		{
			  key[1].key_short=0;
			  OLED_ShowCN_String(&oled_i2c1,10,menu_page[menu_struct.currentnemu].currentControl,(const uint8_t *)" ",&CN16_Font);
			  menu_page[menu_struct.currentnemu].currentControl+=2;
			  if(menu_page[menu_struct.currentnemu].currentControl==8)
					menu_page[menu_struct.currentnemu].currentControl=2;
				OLED_ShowCN_String(&oled_i2c1,10,menu_page[menu_struct.currentnemu].currentControl,(const uint8_t *)">",&CN16_Font);
		}
		else if(key[2].key_short)//int
		{
				key[2].key_short=0;
			  if(menu_page[menu_struct.currentnemu].currentControl==2)//数据显示页面
				{
				   menu_struct.currentnemu=DATAMENU;
				}
				else if(menu_page[menu_struct.currentnemu].currentControl==4)//阈值设置页面
				{
					  menu_struct.currentnemu=THRESHOLDMENUMENU;
				}
//				else if(menu_page[menu_struct.currentnemu].currentControl==6)//定时页面
//				{
//						menu_struct.currentnemu=SETTIMEMENU;
//				}
				 menu_struct.init_action=MENUINIT;
				
		}
		else if(key[3].key_short)//black
		{
				
				
		}
}
void data_show_menu_init()
{
	  //显示温度湿度  水位，自动手动模式  粮食重量
	   oled_clear(&oled_i2c1, 0, 8, 0, 128);
	  	OLED_ShowCN_String(&oled_i2c1,0,2,(const uint8_t *)"温度",&CN14_Font);
	    OLED_ShowCN_String(&oled_i2c1,65,2,(const uint8_t *)"湿度",&CN14_Font);
	    OLED_ShowCN_String(&oled_i2c1,0,4,(const uint8_t *)"水位",&CN14_Font);
			OLED_ShowCN_String(&oled_i2c1,65,4,(const uint8_t *)"自动",&CN14_Font);
			OLED_ShowCN_String(&oled_i2c1,0,6,(const uint8_t *)"重量",&CN14_Font);
}

void data_show_menu_action()
{//获取传感器数据并显示通过buff获取
	
	  if(key[3].key_short)//退出
		{
			  key[3].key_short=0;
				menu_struct.currentnemu=MAINMENU;
			  menu_struct.init_action=MENUINIT;
		}
	  if(key[2].key_short)
		{
				key[2].key_short=0;
			  menu_struct.mode=menu_struct.mode?0:1;
		}
	
	
	  memset(menu_struct.show_buff,0,sizeof(menu_struct.show_buff));
	  sprintf((char*)menu_struct.show_buff,"%.1f",menu_struct.tempture_value);
	  oled_show_string_fixed(&oled_i2c1,2,30,(const char *)menu_struct.show_buff,4);
		// OLED_ShowCN_String(&oled_i2c1,30,2,(const uint8_t *)menu_struct.show_buff,&CN14_Font);//温度
	  memset(menu_struct.show_buff,0,sizeof(menu_struct.show_buff));
	  sprintf((char*)menu_struct.show_buff,"%d",menu_struct.humidity_value);
	  oled_show_string_fixed(&oled_i2c1,2,95,(const char *)menu_struct.show_buff,4);
		// OLED_ShowCN_String(&oled_i2c1,95,2,(const uint8_t *)menu_struct.show_buff,&CN14_Font);//湿度
		// oled_clear(&oled_i2c1,4,6,30,60);
		memset(menu_struct.show_buff,0,sizeof(menu_struct.show_buff));
	  sprintf((char*)menu_struct.show_buff,"%d",menu_struct.ws_value);
	  oled_show_string_fixed(&oled_i2c1,4,30,(const char *)menu_struct.show_buff,4);
		// OLED_ShowCN_String(&oled_i2c1,30,4,(const uint8_t *)menu_struct.show_buff,&CN14_Font);//水位
		if(menu_struct.mode)
		{
				OLED_ShowCN_String(&oled_i2c1,95,4,(const uint8_t *)"开",&CN14_Font);//自动
		}
		else
		{
				OLED_ShowCN_String(&oled_i2c1,95,4,(const uint8_t *)"关",&CN14_Font);//自动
		}
//		OLED_ShowCN_String(&oled_i2c1,95,4,(const uint8_t *)"13.3",&CN14_Font);//自动
		// oled_clear(&oled_i2c1,6,8,30,128);
		memset(menu_struct.show_buff,0,sizeof(menu_struct.show_buff));
	  sprintf((char*)menu_struct.show_buff,"%.1f",menu_struct.hx711_g_value);
	  oled_show_string_fixed(&oled_i2c1,6,30,(const char *)menu_struct.show_buff,4); 
		// OLED_ShowCN_String(&oled_i2c1,30,6,(const uint8_t *)menu_struct.show_buff,&CN14_Font);//重量
}
void menu_loop()
{
//		switch(menu_struct.currentnemu)
//		{
//			case MAINMENU:{
//			
//			}break;
//		  case DATAMENU:{
//			
//			}break;
//			case THRESHOLDMENUMENU:{
//			
//			}break;
//			case SETTIMEMENU:{
//			
//			}break;		
//		}
		switch(menu_struct.init_action)
		{
			case MENUINIT:
			{
					menu_page[menu_struct.currentnemu].menu_init();
				  menu_struct.init_action=MENUACTION;
			}break;
			case MENUACTION:
			{
				  menu_page[menu_struct.currentnemu].menu_action();
			}break;
		}


}






