//-----------------------------------------------------------------
// 程序描述:
// 　　外设DA驱动程序
// 作　　者: 凌智电子
// 开始日期: 2014-02-17
// 完成日期: 2014-02-17
// 修改日期: 2014-02-17
// 当前版本: V1.0.0
// 历史版本:
// 　- V1.0: 利用芯片的DAC功能输出一个正弦波
// 调试工具: 凌智STM32核心开发板、LZE_ST_LINK2，示波器
// 说　　明: 
//-----------------------------------------------------------------

//-----------------------------------------------------------------
// 头文件包含
//-----------------------------------------------------------------
#include <stm32f10x.h>
#include "DAC.h"

//-----------------------------------------------------------------
// 初始化程序区
//-----------------------------------------------------------------
//-----------------------------------------------------------------
// void DAC_Configuration(uint32_t DAC_Channel);
//-----------------------------------------------------------------
//
// 函数功能: DAC配置
// 入口参数: 无
// 返回参数: 无
// 全局变量: 无
// 调用模块: 无
// 注意事项: 通道2产生一个固定电压
//
//-----------------------------------------------------------------
void DAC_Configuration(void)
{
	// 使能DAC时钟
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_DAC, ENABLE);	 	
	GPIO_DAC_Configuration();									// DAC IO配置	
 	DAC_Initialization();										// DAC 通道x配置
	DAC_Cmd(DAC_Channel_1, ENABLE);	 			   	  // 使能DAC通道1
	DAC_Cmd(DAC_Channel_2, ENABLE);	 			   	// 关闭DAC通道2
}	

//-----------------------------------------------------------------
// void DAC_Initialization(uint32_t DAC_Channel)
//-----------------------------------------------------------------
//
// 函数功能: DAC初始化
// 入口参数: 无
// 返回参数: 无
// 全局变量: 无
// 调用模块: 无
// 注意事项: 无
//-----------------------------------------------------------------
void DAC_Initialization(void)
{
	DAC_InitTypeDef    DAC_InitStructure;			// 初始化结构体定义
 	DAC_InitStructure.DAC_Trigger = DAC_Trigger_None;
	DAC_InitStructure.DAC_WaveGeneration = DAC_WaveGeneration_None;
 	DAC_InitStructure.DAC_OutputBuffer = DAC_OutputBuffer_Enable ;
	DAC_Init(DAC_Channel_2, &DAC_InitStructure);	
	DAC_SetChannel2Data(DAC_Align_12b_R, 800);	// 设置DAC初始电压
}

//-----------------------------------------------------------------
// void GPIO_DAC_Configuration(void);
//-----------------------------------------------------------------
//
// 函数功能: DAC IO口配置
// 入口参数: 无
// 返回参数: 无
// 全局变量: 无
// 调用模块: 无
// 注意事项: 通道1: PA4;通道2:PA5; 
// 					一旦DAC通道使能，相应的GPIO引脚被自动连接到DAC转换器上
// 					为了避免额外的功耗，GPIO引脚要配置为能模拟输入
//-----------------------------------------------------------------
void GPIO_DAC_Configuration(void)
{
	GPIO_InitTypeDef GPIO_InitStructure;

 	RCC_APB2PeriphClockCmd( RCC_APB2Periph_GPIOA,ENABLE);
 	GPIO_InitStructure.GPIO_Pin =  GPIO_Pin_4 | GPIO_Pin_5 ;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AIN;
	GPIO_Init(GPIOA, &GPIO_InitStructure);
}
 
