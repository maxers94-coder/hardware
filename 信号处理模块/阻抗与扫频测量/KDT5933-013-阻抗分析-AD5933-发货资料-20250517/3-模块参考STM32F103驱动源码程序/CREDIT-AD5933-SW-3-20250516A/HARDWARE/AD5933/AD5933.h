#ifndef _I2C_h_
#define _I2C_h_

#include "sys.h"
#include "delay.h"
#include <math.h>

#define uint unsigned int

//IO方向设置
#define SDA_IN()  {GPIOA->CRL&=0XFFFFFF0F;GPIOA->CRL|=8<<4;}
#define SDA_OUT() {GPIOA->CRL&=0XFFFFFF0F;GPIOA->CRL|=3<<4;}

//IO操作函数	 
#define SCL        PAout(0) 
#define SDA        PAout(1) 
#define READ_SDA   PAin(1)  

#define AD5933_SYS_Init					0x1000   //(1)<<12  
#define AD5933_Begin_Fre_Scan		0x2000   //(2)<<12
#define AD5933_Fre_UP						0x3000   //(3)<<12
#define AD5933_Fre_Rep					0x4000   //(4)<<12

#define AD5933_Get_Temp					0x9000   //(9)<<12
#define AD5933_Sleep						0xA000   //(10)<<12
#define AD5933_Standby					0xB000   //(11)<<12

#define AD5933_OUTPUT_2V				0x0000   //(0)<<9
#define AD5933_OUTPUT_1V				0x0600   //(3)<<9
#define AD5933_OUTPUT_400mV			0x0400   //(2)<<9
#define AD5933_OUTPUT_200mV			0x0200   //(1)<<9

#define AD5933_Gain_1						0x0100   //(1)<<8
#define AD5933_Gain_5						0x0000   //(0)<<8

#define AD5933_IN_MCLK					0x0000   //(0)<<3
#define AD5933_OUT_MCLK					0x0004   //(1)<<3

#define AD5933_Reset						0x0010   //(1)<<4

#define AD5933 1
#define AD5933_MCLK 16.776  //=536870912/MCLK;

extern long realArr[3],imageArr[3];

//定义函数
void I2C_GPIO_INIT(void);
void GetACK(void);
void SendNACK(void);
void START(void);
void STOP(void);
void SendByte(u8 txd);	// 发送一个字节数据子函数 
u8 ReadByte(void);  //读一个字节数据
void Write_Byte(char nAddr,uint nValue);
void SetPointer(char nAddr);
int Rece_Byte(char nAddr);
void Delay_ms(unsigned long nValue);
u16 AD5933_Tempter(void);
float Scale_imp (u8 *SValue,u8 *IValue,u8 *NValue,u8 *CValue);
float Get_resistance(u16 num);
float AD5933_Sweep (float Fre_Begin,float Fre_UP,u16 UP_Num,u16 OUTPUT_Vatage,u16 Gain,u16 SWeep_Rep);
float DA5933_Get_Cap(void);
float DA5933_Get_L(void);
float DA5933_Get_Rs(void);

void GET_REG(void);

#endif

