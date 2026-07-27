//-----------------------------------------------------------------------------
// 程序描述：
//    阈值电压可调比较器 
// 作    者: 凌智电子
// 开始日期: 2017-03-29
// 完成日期: 2017-03-30
// 修改日期:
// 版    本: V1.0
// 调式工具: 凌智电子STM32核心板
// 说    明:  
//     (1)调试使用的系统时钟频率Fsysclk=72MHz;
//     (2)使用液晶LCD1602显示;
//     (3)使用一路DA,通道2控制输出阈值电压,使用前请先校准基准电压 
//     (4)可更改需要设置的最大阈值MAX_GAIN, 最小阈值MIN_GAIN以及步进值bujin
//     (5)初始化阈值为0,默认最大阈值2.5V, 最小阈值0V, 步进为10mV,最大步进值为100mV
//     (6)阈值电压控制可能有些误差, 可自行校准
//     (7)硬件连接:TLV3501模块的1脚与开发板的PA5脚相连，并且模块需要共地
//		 (8)按键控制说明: 
//    			'K1'键 ：每按一次，阈值电压按照一定的值(步进值)加上去
//			    'K2'键 ：每按一次，阈值电压按照一定的值(步进值)减下去
//			    'K3'键 ：每按一次，步进值+10mV
//			    'K4'键 ：每按一次，步进值-10mV
//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
// 头文件包含
//-----------------------------------------------------------------------------
#include <stm32f10x.h>
#include "PeripheralInit.h"
#include "CharLCD.h"
#include "Delay.h"
#include "DAC.h"
#include "key.h"

//-----------------------------------------------------------------
// 宏定义
//-----------------------------------------------------------------
#define MIN_GAIN (0)  		// 可设置的最小阈值
#define MAX_GAIN (2500)   // 可设置的最大阈值

//-----------------------------------------------------------------------------
// 全局变量定义
//-----------------------------------------------------------------------------
unsigned long int   Voltage=1000;			// 默认初始阈值为1000
unsigned int  dacval,dacd;

//-----------------------------------------------------------------------------
// 主程序
//-----------------------------------------------------------------------------
int main(void)
{
	u8 keyval;
  int bujin = 10;											// 默认步进10mV
	u16 Digital;												// 送DA中数字量						
	PeripheralInit();										// 外设初始化
	WriteString(1,2,"comparator");			// 显示信息					
	WriteString(2,1,"out:  1000 mv");
	WrCLcd_long_num(2,7,Voltage);	   		// 显示阈值
	WrCLcd_char_num(2,15,bujin);		 		// 显示步进

  while(1)
	{
		keyval = Key_Scan();        			// 得到键值
		switch(keyval)          					// 判断
		{
			case 1: 
				if(Voltage+bujin<=MAX_GAIN)		//判断阈值是否超过最大值
				{	
					WriteString(2,7,"    ");
					Voltage+=bujin;								//加步进10
					WrCLcd_long_num(2,7,Voltage);	//显示阈值
					Delay_50ms(10);							// 延时10ms	
					Digital=(unsigned long int)Voltage*4095/VREF;
				  DAC_SetChannel2Data(DAC_Align_12b_R, Digital);     //写入DAC通道2
				}						// 加键
				else
				{    
					Voltage=MAX_GAIN;							// 设置最大阈值
					WriteString(2,7,"    ");
					WrCLcd_long_num(2,7,Voltage);	// 显示阈值
					Delay_50ms(10);								// 延时500ms	
					Digital=(unsigned long int)Voltage*4095/VREF;
				  DAC_SetChannel2Data(DAC_Align_12b_R, Digital);     //写入DAC通道2
				}break; 
			case 2: 
				if((Voltage-bujin>=MIN_GAIN)&&(Voltage-bujin<=MAX_GAIN))// 判断阈值是否超过最小值
				{	
					WriteString(2,7,"    ");      // 清空阈值
					Voltage-=bujin;								// 减步进10mV
					WrCLcd_long_num(2,7,Voltage);	// 显示阈值
					Delay_50ms(10);								// 延时500ms	
					Digital=(unsigned long int)Voltage*4095/VREF;
				  DAC_SetChannel2Data(DAC_Align_12b_R, Digital);     //写入DAC通道2
				}
				else
				{
					Voltage=0;										// 设置最小阈值
					WriteString(2,7,"    ");
					WrCLcd_long_num(2,7,Voltage);	// 显示阈值
					Delay_50ms(10);								// 延时500ms	
					Digital=(unsigned long int)Voltage*4095/VREF;
				  DAC_SetChannel2Data(DAC_Align_12b_R, Digital);     //写入DAC通道2
				}break;	
			case 3: 
				if(bujin+10<=100) 							// 最大步进为100
				{	
					bujin=bujin+10;								// 步进加10						
					WriteString(2,14,"   ");
					WrCLcd_long_num(2,14,bujin);	// 显示阈值
					Delay_50ms(10);								// 延时500ms		
				}
				else
				{
					bujin=100;		
          WriteString(2,14,"   ");				
					WrCLcd_long_num(2,14,bujin);	// 显示阈值
					Delay_50ms(10);	
				}
				break;
			case 4: 
				if((bujin-1>=0)&&(bujin<=100)) 	// 最小步进为0
				{	
					bujin=bujin-10;								// 步进减10mV
					WriteString(2,14,"   ");
					WrCLcd_long_num(2,14,bujin);	// 显示步进值
					Delay_50ms(10);								// 延时5000ms
				}
				else
				{
					bujin=0;
					WrCLcd_long_num(2,14,bujin);	// 显示步进值
					Delay_50ms(10);								// 延时500ms
				}
				break;	
			default:  
					Delay_1ms(10);								// 延时10ms	
				break;
		}
		keyval=0xff;												// 重新赋值未按按键的键值
	}
	
}


// End Of File
//-----------------------------------------------------------------

