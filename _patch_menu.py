# -*- coding: utf-8 -*-
import io

path = r'APP\menu.c'
with io.open(path, 'r', encoding='utf-8', newline='') as f:
    src = f.read()

old = '''\t  memset(menu_struct.show_buff,0,sizeof(menu_struct.show_buff));
\t  sprintf((char*)menu_struct.show_buff,"%.1f",menu_struct.tempture_value);
\t\tOLED_ShowCN_String(&oled_i2c1,30,2,(const uint8_t *)menu_struct.show_buff,&CN14_Font);//温度
\t  memset(menu_struct.show_buff,0,sizeof(menu_struct.show_buff));
\t  sprintf((char*)menu_struct.show_buff,"%d",menu_struct.humidity_value);
\t\tOLED_ShowCN_String(&oled_i2c1,95,2,(const uint8_t *)menu_struct.show_buff,&CN14_Font);//湿度
\t\toled_clear(&oled_i2c1,4,6,30,60);
\t\tmemset(menu_struct.show_buff,0,sizeof(menu_struct.show_buff));
\t  sprintf((char*)menu_struct.show_buff,"%d",menu_struct.ws_value);
\t\tOLED_ShowCN_String(&oled_i2c1,30,4,(const uint8_t *)menu_struct.show_buff,&CN14_Font);//水位
'''

new = '''\t  /* 数值显示统一用定宽函数：不足宽度用空格补齐，
\t     新数据比旧数据短时旧字符会被空格覆盖，不需要先 clear，因此不会闪烁 */
\t  memset(menu_struct.show_buff,0,sizeof(menu_struct.show_buff));
\t  sprintf((char*)menu_struct.show_buff,"%.1f",menu_struct.tempture_value);
\t\toled_show_string_fixed(&oled_i2c1,2,30,(const char *)menu_struct.show_buff,4);//温度
\t  memset(menu_struct.show_buff,0,sizeof(menu_struct.show_buff));
\t  sprintf((char*)menu_struct.show_buff,"%d",menu_struct.humidity_value);
\t\toled_show_string_fixed(&oled_i2c1,2,95,(const char *)menu_struct.show_buff,4);//湿度
\t\tmemset(menu_struct.show_buff,0,sizeof(menu_struct.show_buff));
\t  sprintf((char*)menu_struct.show_buff,"%d",menu_struct.ws_value);
\t\toled_show_string_fixed(&oled_i2c1,4,30,(const char *)menu_struct.show_buff,4);//水位
'''

if old not in src:
    print('OLD BLOCK NOT FOUND')
else:
    src = src.replace(old, new, 1)
    print('block1 replaced')

old2 = '''\t\toled_clear(&oled_i2c1,6,8,30,128);
\t\tmemset(menu_struct.show_buff,0,sizeof(menu_struct.show_buff));
\t  sprintf((char*)menu_struct.show_buff,"%.1f",menu_struct.hx711_g_value);
\t\tOLED_ShowCN_String(&oled_i2c1,30,6,(const uint8_t *)menu_struct.show_buff,&CN14_Font);//重量
'''

new2 = '''\t\tmemset(menu_struct.show_buff,0,sizeof(menu_struct.show_buff));
\t  sprintf((char*)menu_struct.show_buff,"%.1f",menu_struct.hx711_g_value);
\t\toled_show_string_fixed(&oled_i2c1,6,30,(const char *)menu_struct.show_buff,6);//重量
'''

if old2 not in src:
    print('OLD BLOCK2 NOT FOUND')
else:
    src = src.replace(old2, new2, 1)
    print('block2 replaced')

with io.open(path, 'w', encoding='utf-8', newline='') as f:
    f.write(src)
print('done')
