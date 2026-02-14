#include "stm32f10x.h"                  // Device header
#include "gizwits_product.h"
#include "oled.h"
#include "menu.h"
#include "dht11.h"
#include "motor.h"
#include "key.h"
#include "buzzer.h"
#include "usart.h"
#include "sys.h"
#include "usb.h"
#include "tim3.h"
#include "tim2.h"
#include "iwdg.h"
#include "ldr.h"


u8 Menu = 1;	//菜单变量

u8 SetNum = 1;	

u8 Temp_value=30;	//温度阈值变量
u8 Humi_value=60;	//湿度阈值变量
u16 Lux_value=200;

int main(void)
{
	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
	OLED_Init();
	DHT11_UserConfig();
	MOTOR_UserConfig();
	Key_Init();
	USB_Init();
	Buzzer_Init();
	//ReadSysThre();
	
	Timer2_Init(9,14398);
	uart2_init(9600);
	uart1_init(115200);
    
    OLED_ShowChinese(2,1,0);
    ADCX_Init();
	LDR_Init();
	
	GENERAL_TIM_Init();
	userInit();	//完成初始赋值
	gizwitsInit();
	IWDG_Init();
	//mode自动手动的关键词==1自动 ==0手动
	while (1)
	{
		IWDG_ReloadCounter(); //重新加载计数值 喂狗

		switch(Menu)
			{
				case 1:
					Menu1();	//显示菜单1
					if(KeyNum == 3)    //判断用户是否按下退出按键
					{
						KeyNum = 0;
						OLED_Clear();   //清屏
						Menu = 4;
					}
				break;
					
				case 2:
					OLED_Clear();	//清屏
					Menu2();	//显示菜单2
					Menu = 3;	
				case 3:
					OLED_Option(SetNum);	//显示当前选择的位置
					OLED_ShowNum(2,9,Temp_value,2);	//显示温度阈值数据
					OLED_ShowNum(3,9,Humi_value,2);	//显示湿度阈值数据
					OLED_ShowNum(4,13,Lux_value, 4);
					
				
					/*累计按键1按下的次数*/
					if(KeyNum == 1)
					{
						KeyNum = 0;
						SetNum++;
						if(SetNum > 3)
						{
							SetNum = 1;
						}
					}
					
					/*当位置指向温度阈值根据按键3或4调节数值*/
					if(SetNum == 1)
					{
						if(KeyNum == 3)
						{
							KeyNum = 0;
							Temp_value++;
							if(Temp_value >= 100)
							{
								Temp_value = 0;
							}
						}
						if(KeyNum == 4)
						{
							KeyNum = 0;
							Temp_value--;
							if(Temp_value >= 100)
							{
								Temp_value = 99;
							}
						}
					}

					/*当位置指向湿度阈值根据按键3或4调节数值*/
					if(SetNum == 2)
					{
						if(KeyNum == 3)
						{
							KeyNum = 0;
							Humi_value++;
							if(Humi_value >= 100)
							{
								Humi_value = 0;
							}
						}
						if(KeyNum == 4)
						{
							KeyNum = 0;
							Humi_value--;
							if(Humi_value >= 100)
							{
								Humi_value = 99;
							}
						}
					}
										
					if(SetNum == 3)
					{
						if(KeyNum == 3)
						{
							KeyNum = 0;
							Lux_value+=10;
							if(Lux_value >= 2000)
							{
								Lux_value = 0;
							}
						}
						if(KeyNum == 4)
						{
							KeyNum = 0;
							Lux_value-=10;
							if(Lux_value >= 2000)
							{
								Lux_value = 2000;
							}
						}
					}
					/*当按键2按下时回到主菜单*/
					if(KeyNum == 2)
					{
						KeyNum = 0;
						
						/*将更改过的阈值存入Flash中*/
						FLASH_W(0x0800f000, Temp_value, Humi_value, Lux_value);
						OLED_Clear();	//清屏
						Menu = 1;	//显示菜单1
					}
					break;
				case 4:
					ControlDeviceSwitch(ControlDeviceSetSelection());  //调节传感器阈值
					ControlDeviceOLED_Option(ControlDeviceSetSelection());    //获取按键次数，从而判断“>”显示位置
					//按键次数小于等于4时，显示设置页面1
					if (ControlDeviceSetSelection() <= 4)
					{
						OLED_controlDevicePage1();   //显示阈值设置界面1固定信息
	
					}
					else
					{
						OLED_controlDevicePage2();   //显示阈值设置界面1固定信息
	
					}	
					if (KeyNum == 3 || KeyNum == 4)    //判断用户是否按下退出按键
					{
						KeyNum = 0;
						OLED_Clear();   //清屏
						Menu = 1;   //回到主页面1
					}				
					break;	
				default : break;
		}
		
		/*判断电机启动标志位是否为1*/
		if(Curtain_ON_Flag == 1 && CurtainFlag == 0)
		{
			CurtainFlag = 1;
			MOTOR_Direction_Angle(1, 0, 180, 1);   //顺时针电机旋转 180度
			MOTOR_STOP();   //电机停止
		}
		Curtain_ON_Flag = 0;

		/*判断电机关闭标志位是否为1*/
		if(Curtain_OFF_Flag == 1 && CurtainFlag == 1)
		{
			CurtainFlag = 0;
			MOTOR_Direction_Angle(0, 0, 180, 1);   //逆时针电机旋转 180度
			MOTOR_STOP();   //电机停止
		}
		Curtain_OFF_Flag = 0; 

		userHandle();
		gizwitsHandle((dataPoint_t *)&currentDataPoint);
        Delay_ms(120);
	}
}
 
