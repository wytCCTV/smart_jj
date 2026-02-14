#include "menu.h"
#include "ldr.h"
#include "tim2.h"                  // Device header
#include "usb.h"
#include "motor.h"

u8 Humi,Temp;
uint16_t Lux;	


void Menu1(void)
{		
	//显示“温度：  C”
	OLED_ShowChinese(1,1,0);
	OLED_ShowChinese(1,2,1);
	OLED_ShowChar(1,5,':');
	OLED_ShowChar(1,8,'C');
	
	//显示“湿度:   %”
	OLED_ShowChinese(1,5,2);
	OLED_ShowChinese(1,6,3);
	OLED_ShowChar(1,13,':');	
	OLED_ShowChar(1,16,'%');
	
	//显示”光照强度：  Lux“
	OLED_ShowChinese(2, 1, 5);
	OLED_ShowChinese(2, 2, 20);
	OLED_ShowChinese(2, 3, 21);
	OLED_ShowChinese(2, 4, 22);
	OLED_ShowChar(2, 9, ':');
	OLED_ShowString(2, 14, "Lux"); 

	//显示“灯光：”
	OLED_ShowChinese(3,1,4);
	OLED_ShowChinese(3,2,5);
	OLED_ShowChar(3,5,':');

	//显示“风扇：”
	OLED_ShowChinese(3,5,6);
	OLED_ShowChinese(3,6,7);
	OLED_ShowChar(3,13,':');
	
	//显示“窗帘：”
	OLED_ShowChinese(4,1,8);
	OLED_ShowChinese(4,2,9);
	OLED_ShowChar(4,5,':');
	
	OLED_ShowChinese(4, 6, 24);
	OLED_ShowChinese(4, 7, 26);
	OLED_ShowChinese(4, 8, 27);
	
	DHT11_Read_Data(&Humi, &Temp);
	LDR_LuxData(&Lux); 

	//显示 DHT11温湿度数据
	OLED_ShowNum(1,6,Temp,2);
	OLED_ShowNum(1,14,Humi,2);
	
	//显示光照强度数据
	OLED_ShowNum(2, 10, Lux, 4);


	if(!LEDFlag)
	{
		OLED_ShowChineseOffset(3, 3, 19);
	}
	else
	{	
		OLED_ShowChineseOffset(3, 3, 18);
	}

	if(!FanFlag)
	{
		OLED_ShowChineseOffset(3, 7, 19);
	}
	else
	{
		OLED_ShowChineseOffset(3, 7, 18);
	}

	if(!CurtainFlag)
	{	
		OLED_ShowChineseOffset(4, 3, 19);
	}
	else
	{
		OLED_ShowChineseOffset(4, 3, 18);
	}
	
	if(!mode)
	{
		OLED_ShowChinese(4, 5, 23);
	}
	else
	{
		OLED_ShowChinese(4, 5, 25);
	}
}

void Menu2(void)
{
	//显示“系统阈值调节：”
	OLED_ShowChinese(1,1,12);
	OLED_ShowChinese(1,2,13);
	OLED_ShowChinese(1,3,14);
	OLED_ShowChinese(1,4,15);
	OLED_ShowChinese(1,5,16);
	OLED_ShowChinese(1,6,17);
	OLED_ShowChar(1,13,':');
	
	//显示“温度：”
	OLED_ShowChinese(2,2,0);
	OLED_ShowChinese(2,3,1);
	OLED_ShowChar(2,7,':');
	
	//显示“湿度:”
	OLED_ShowChinese(3,2,2);
	OLED_ShowChinese(3,3,3);
	OLED_ShowChar(3,7,':');
	
	//显示”光照强度：“
	OLED_ShowChinese(4, 2, 5);
	OLED_ShowChinese(4, 3, 20);
	OLED_ShowChinese(4, 4, 21);
	OLED_ShowChinese(4, 5, 22);
	OLED_ShowChar(4, 11, ':');
		
}

void OLED_Option(u8 num)
{
	switch(num)
	{
		case 1:	
			OLED_ShowChar(2, 1, '>');
			OLED_ShowChar(3,1,' ');
			OLED_ShowChar(4, 1, ' ');
			break;
		case 2:	
			OLED_ShowChar(2,1,' ');
			OLED_ShowChar(3,1,'>');
			OLED_ShowChar(4, 1, ' ');
			break;
		case 3:
			OLED_ShowChar(2, 1, ' ');
			OLED_ShowChar(3, 1, ' ');
			OLED_ShowChar(4, 1, '>');
			break;
		default: break;
	}
}
