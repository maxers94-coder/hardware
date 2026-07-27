//-----------------------------------------------------------------
// 程序描述: 
//		AD8367_STM32增益程控测试程序
// 作    者: 凌智电子
// 开始日期: 2017-07-21
// 完成日期: 2017-07-21
// 修改日期:
// 版    本: V1.0
//   - V1.0: 初步模板
// 调试工具: 凌智STM32F103核心板V2.2、LZE_ST LINK2、LCD1602液晶屏
// 说    明:
//	 程控设置说明：
//		 (1)使用液晶屏LCD1602显示;
//	   (2)可更改需要设置的最大增益MAX_GAIN, 最小增益MIN_GAIN以及增益步进值A_4dB
//     (3)初始化增益默认为0,最大增益38dB, 步进可设置, 默认4dB，
//     (4)增益控制可能有些误差, 可自行校准（具体内容查看143-153行内容）
//     (5)硬件连接:取下模块中J8插针的短路帽, 且标号VG端连接到开发板的DAC通道2--PA5,
//                 标号GND端连接到开发板上的地！ 
//	 程控AD8367按键控制说明：
//		 ‘K1‘ 键：每按一次，增益按照一定的值（A_4dB）加上去，且设置立即生效。
//		 ‘K2‘ 键：每按一次，增益按照一定的值（A_4dB）减上去，且设置立即生效。
//		 ‘K3‘ 键：每按一次，步进加一。
//		 ‘K3‘ 键：每按一次，步进减一。
//-----------------------------------------------------------------

//-----------------------------------------------------------------
// 头文件包含
#include <stm32f10x.h>
#include "CharLCD.h"
#include "DAC.h"
#include "key.h"
#include "Delay.h"
#include "PeripheralInit.h"
#include <stdio.h>

//-----------------------------------------------------------------
// 函数原型声明
void ShowMessage(void);			// 显示增益信息
void DAC_Reset(int AGAIN);	// 输出增益控制电压
int  gain=0;								// 默认初始增益值为0
u8 	 FirstShow = 0;					// 默认初始显示标志

//-----------------------------------------------------------------
// 宏定义
#define MIN_GAIN (-2)  			// 可设置的最小增益
#define MAX_GAIN (40)   		// 可设置的最大增益

//-----------------------------------------------------------------
// 主程序
//-----------------------------------------------------------------
int main(void)
{
	u8 KeyValue=0xff;											// 按键值	
	u16 A_4dB=4;													// 默认步进增益4dB
	
	PeripheralInit();											// 外设初始化
	ShowMessage();												// 界面初始化
	FirstShow ++;
	DAC_Reset(gain);											// 输出初始模拟信号
	WrCLcd_char_num(2,15,A_4dB);					// 显示增益值

	while(1)
	{
		KeyValue = Key_Scan();        			// 得到键值
		switch(KeyValue)          					// 判断
		{
			case 1: 
				if(gain+A_4dB< MAX_GAIN)				// 判断增益是否超过最大值
				{
					gain+=A_4dB;									// 加步进4dB
					ShowMessage();          			// 更新信息
					Delay_1ms(100);								// 延时100ms	
					DAC_Reset(gain);							// 输出相应增益的模拟信号
				}					
				else
				{    
					gain=MAX_GAIN;								// 设置最大增益
					ShowMessage();          			// 更新信息
					Delay_1ms(100);								// 延时100ms	
					DAC_Reset(gain);							// 输出相应增益的模拟信号
				}
				break; 
			case 2: 
				if(gain-A_4dB>=MIN_GAIN)				// 判断增益是否超过最小值
				{
					gain-=A_4dB;									// 减步进4dB
					ShowMessage();          			// 更新信息
					Delay_1ms(100);								// 延时100ms	
					DAC_Reset(gain);							// 输出相应增益的模拟信号
				}
				else
				{
					gain = MIN_GAIN;							// 设置最小增益
					ShowMessage();          			// 更新信息			
					Delay_1ms(100);								// 延时100ms	
					DAC_Reset(gain);							// 输出相应增益的模拟信号
				}
				break;	
			case 3: 
				if(A_4dB+1<=9) 									// 最大步进为9dB
				{
					A_4dB++;											// 步进加一
					WrCLcd_char_num(2,15,A_4dB);	// 显示步进值
					Delay_1ms(100);								// 延时100ms
				}
				else
				{
					A_4dB=9;											// 设置最大步进
					WrCLcd_char_num(2,15,A_4dB);	// 显示步进值
					Delay_1ms(100);								// 延时100ms
				}
				break;
			case 4: 
				if(A_4dB-1>=0) 									// 最小步进为0dB
				{
					A_4dB--;											// 步进减一
					WrCLcd_char_num(2,15,A_4dB);	// 显示步进值
					Delay_1ms(100);								// 延时100ms
				}
				else
				{
					A_4dB=0;											// 设置最小步进
					WrCLcd_char_num(2,15,A_4dB);	// 显示步进值
					Delay_1ms(100);								// 延时10ms
				}
				break;	
			default: KeyValue=0xff;	break;		// 重新赋值未按按键的键值
		}
	}
}

//-----------------------------------------------------------------------------
// void DAC_Reset(u8 AGAIN)
//-----------------------------------------------------------------------------
//
// 函数功能: 增益设置, 输出模拟信号控制模块放大倍数
// 入口参数: 增益数值
// 返回参数: 无
// 全局变量: 无
// 注意事项: 
//-----------------------------------------------------------------------------
void DAC_Reset(int AGAIN)
{
	if(AGAIN<14)
		DAC_SetChannel2Data(DAC_Align_12b_R, (unsigned long int)((22.5*AGAIN+133)*4095/VREF));
	else if(AGAIN>=15 && AGAIN<=23)	
		DAC_SetChannel2Data(DAC_Align_12b_R, (unsigned long int)((22*AGAIN+133)*4095/VREF));
	else if(AGAIN>=24 && AGAIN<=29)
		DAC_SetChannel2Data(DAC_Align_12b_R, (unsigned long int)((21.8*AGAIN+133)*4095/VREF));
	else if(AGAIN>=30&& AGAIN<=34)
		DAC_SetChannel2Data(DAC_Align_12b_R, (unsigned long int)((21.5*AGAIN+133)*4095/VREF));
	else if(AGAIN>=35&& AGAIN<=MAX_GAIN)
		DAC_SetChannel2Data(DAC_Align_12b_R, (unsigned long int)((21.4*AGAIN+133)*4095/VREF));
}
//-----------------------------------------------------------------------------
// void ShowMessage(void)
//-----------------------------------------------------------------------------
//
// 函数功能: 显示信息
// 入口参数: 无
// 返回参数: 无
// 全局变量: 无
// 注意事项: 
//-----------------------------------------------------------------------------
void ShowMessage(void)
{
	char strtemp[14];
	
	if(!FirstShow) 											// 显示提示符
	{
		WrCLcdC(0x01);										// 清屏
		Delay_50ms(10);						   			// 延时0.5s
		WrCLcdC(0x06);										// 设置LCM输入方式:读写操作后AC自增1
		WriteString(1,2," AD8367_TEST!");
	}
	Delay_50ms(2);											// 延时0.1s
	sprintf(strtemp,"GAIN: %ddB  ",gain);
	WriteString(2,1,strtemp);           // 显示增益信息
}



//-----------------------------------------------------------------
// End Of File
//-----------------------------------------------------------------
