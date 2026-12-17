#ifndef __menu_H
#define __menu_H


#include "stm32f1xx_hal.h"
#include "bsp_key.h"
#include "bsp_oled.h"
#include "stdio.h"
#include <string.h>

#define MAX_th_hx711  1000//最大阈值粮食
#define MAX_th_ws     4095//最大的水位阈值

#define MIN_th_hx711  0//最大阈值粮食
#define MIN_th_ws     2//最大的水位阈值
enum{
		MAINMENU,//主页面
	  DATAMENU,//数据显示页面
	  THRESHOLDMENUMENU,//阈值设置页面
	  SETTIMEMENU,//定时页面
	
	
	
	  MENUINIT,//界面初始化
	  MENUACTION//动作
};
struct menu_t{
		uint16_t currentnemu;//当前的菜单
    uint8_t init_action;
	  float tempture_value;
	  uint16_t humidity_value;
	  float hx711_g_value;
	  uint16_t ws_value;//水位
	  uint8_t mode;//自动手动模式
	  int16_t th_ws;//水位阈值
	  int16_t th_hx711;//粮食阈值
	  uint8_t current_sel;//当前选项  2水位阈值  4重量阈值
	  uint8_t th_Selectorset;//选择或者设置阈值模式  1设置值  0选择选项
    unsigned char show_buff[256];
};
//每个页面一个状态
struct menu{
	  uint8_t page;//当前页
		void (*menu_init)();//初始化页面
	  void (*menu_action)();//改变页面的值
	  uint8_t currentControl;//当前页面控制对象的位置
};
extern struct menu_t menu_struct;
void menu_loop();
#endif 






