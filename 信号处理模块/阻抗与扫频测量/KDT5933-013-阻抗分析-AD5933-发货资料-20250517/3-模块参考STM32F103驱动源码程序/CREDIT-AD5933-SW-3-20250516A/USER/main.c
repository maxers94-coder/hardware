#include "delay.h"
#include "sys.h"
//#include "led.h"
#include "lcd_init.h"
#include "lcd.h"
#include "pic.h"
#include "beep.h"
#include "key.h"
#include "usart.h"	
#include "AD5933.h"
#include "EXTI.h"

u32 Frequency=5000;//最大为200000
float impedance;
int temp;
int main(void)
{
	u8 key_test=0;
	
	delay_init(); //延时函数初始化
	KEY_Init();   //按键初始化
	BEEP_Init();  //蜂鸣器初始化
	LCD_Init();   //LCD初始化
	uart_init(115200);  //串口1初始化
	EXTIX_Init();
	
	I2C_GPIO_INIT();
	
//	LCD_Fill(0,0,LCD_W,LCD_H,GRED);
//	Display_GB2312_String(25,0,24, "科迪特",BLUE,GRED);
//	Display_GB2312_String(25,0,24, "科迪特",BLUE,GRED);
//	LCD_ShowString(25,24,"AD5933",BRED,GRED,24,0);
//	LCD_ShowString(38,48,"TEST",BRED,GRED,24,0);
//	LCD_ShowString(0,72,"CLK: PB10",BLUE,GRED,16,0);
//	LCD_ShowString(0,88,"SDA: PB11",BLUE,GRED,16,0);
//	LCD_ShowString(0,104,"Rang: 1K-10M",BLUE,GRED,16,0); 
//	delay_ms(100);
//	while(key_test==0)
//	{
//		key_test=KEY_Scan(0);	
//	}
//	key_test=0;
	

	LCD_Fill(0,0,LCD_W,LCD_H,YELLOW);
  LCD_ShowString(0,0,"Frequency:",BLUE,YELLOW,24,0);
	LCD_ShowString(0,48,"Real:",BLUE,YELLOW,16,0);
	LCD_ShowString(0,96,"Imag:",BLUE,YELLOW,16,0);
	LCD_ShowString(0,135,"temp: ",BLUE,YELLOW,16,0);
	LCD_ShowString(112,28,"Hz",BLUE,YELLOW,16,0);
	LCD_ShowString(107,131,"O",BLUE,YELLOW,12,0);
	LCD_ShowString(114,135,"C",BLUE,YELLOW,24,0);

	
	while(1)
	{				
			key_Function();

	    temp=AD5933_Tempter();//温度
//		printf("temp=%d \r\n",temp);
//		
//		printf("Frequency=%d\r\n",Frequency);
		DA5933_Get_Rs();

		LCD_ShowInt_Yiwei(10,24,Frequency,6,RED,YELLOW,24,Yiwei);
		LCD_ShowIntNum(24,64,realArr[2],6,RED,YELLOW,24);
		LCD_ShowIntNum(24,112,imageArr[2],6,RED,YELLOW,24);
		LCD_ShowFloatNum1(40,135,((float)temp/100),4,RED,YELLOW,24);
	}
}

