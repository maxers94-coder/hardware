#include "stm32f10x.h"
#include "key.h"
#include "sys.h" 
#include "delay.h"
#include "lcd_init.h"
#include "lcd.h"
#include "AD5933.h"
#include "stm32f10x_tim.h" 

u32 STEP_VALUE =1;//0.25V
u8 Yiwei=1;
extern u32 Frequency;


//按键初始化函数
void KEY_Init(void) //IO初始化
{ 
 	GPIO_InitTypeDef GPIO_InitStructure;
 
 	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOC,ENABLE);//使能PORTA,PORTE时钟

	GPIO_InitStructure.GPIO_Pin  = GPIO_Pin_0|GPIO_Pin_1|GPIO_Pin_2|GPIO_Pin_3|GPIO_Pin_9;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU; //设置成上拉输入
 	GPIO_Init(GPIOC, &GPIO_InitStructure);//初始化GPIOE2,3,4
}

u8 KEY_Scan(u8 mode)
{	 
	static u8 key_up=1;//按键按松开标志
	
	if(mode)key_up=1;  //支持连按	
	
	if(key_up&&(KEY1==0||KEY2==0||KEY3==0||KEY4==0||KEY5==0))
	{
		delay_ms(10);//去抖动 
		key_up=0;
		if(KEY1==0)return KEY1_PRES;
		else if(KEY2==0)return KEY2_PRES;
		else if(KEY3==0)return KEY3_PRES;
		else if(KEY4==0)return KEY4_PRES;
		else if(KEY5==0)return KEY5_PRES;	
	}
	
	else if(KEY1==1 && KEY2==1 && KEY3==1 && KEY4==1 && KEY5==1)  key_up=1; 
	
 	return 0;// 无按键按下
}
u8 key_value=0,key_flag=0;

void key_Function(void)
{
	
	
	//key_value=KEY_Scan(0);
	  
	if(key_value)
	{
			switch(key_value)
			{
				case KEY1_PRES:
					if(key_flag==0)
					{
						Frequency+=STEP_VALUE;
						if(Frequency>200000)Frequency=200000;
						LCD_ShowInt_Yiwei(10,24,Frequency,6,RED,YELLOW,24,Yiwei);
						key_flag=1;
					}
					break;
				
				case KEY2_PRES:
					if(key_flag==0)
					{
						Frequency-=STEP_VALUE;
						if(Frequency<0)Frequency=0;
						LCD_ShowInt_Yiwei(10,24,Frequency,6,RED,YELLOW,24,Yiwei);
						key_flag=1;
					}
					break;
				 
				case KEY3_PRES:
					if(key_flag==0)
					{
						 Yiwei++;
						 STEP_VALUE*=10;
						 if(STEP_VALUE>100000)STEP_VALUE=1;
						 if(Yiwei>6)Yiwei=1;
						 LCD_ShowInt_Yiwei(10,24,Frequency,6,RED,YELLOW,24,Yiwei);
						 key_flag=1;
					}
					 break;
				case KEY4_PRES:

					break;
				case KEY5_PRES:

					break;
			}
	}
}

void TIM3_Int_Init(u16 arr,u16 psc)
{
    TIM_TimeBaseInitTypeDef  TIM_TimeBaseStructure;
	NVIC_InitTypeDef NVIC_InitStructure;

	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM3, ENABLE); //时钟使能
	
	//定时器TIM3初始化
	TIM_TimeBaseStructure.TIM_Period = arr; //设置在下一个更新事件装入活动的自动重装载寄存器周期的值	
	TIM_TimeBaseStructure.TIM_Prescaler =psc; //设置用来作为TIMx时钟频率除数的预分频值
	TIM_TimeBaseStructure.TIM_ClockDivision = TIM_CKD_DIV1; //设置时钟分割:TDTS = Tck_tim
	TIM_TimeBaseStructure.TIM_CounterMode = TIM_CounterMode_Up;  //TIM向上计数模式
	TIM_TimeBaseInit(TIM3, &TIM_TimeBaseStructure); //根据指定的参数初始化TIMx的时间基数单位
 
	TIM_ITConfig(TIM3,TIM_IT_Update,ENABLE ); //使能指定的TIM3中断,允许更新中断

	//中断优先级NVIC设置
	NVIC_InitStructure.NVIC_IRQChannel = TIM3_IRQn;  //TIM3中断
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0;  //先占优先级0级
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 3;  //从优先级3级
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE; //IRQ通道被使能
	NVIC_Init(&NVIC_InitStructure);  //初始化NVIC寄存器

	TIM_Cmd(TIM3, ENABLE);  //使能TIMx					 
}
//定时器3中断服务程序
u8 flag;
void TIM3_IRQHandler(void)   //TIM3中断
{
	if (TIM_GetITStatus(TIM3, TIM_IT_Update) != RESET)  //检查TIM3更新中断发生与否
		{
			
		}
		TIM_ClearITPendingBit(TIM3, TIM_IT_Update  );  //清除TIMx更新中断标志 
}

/**************************************************************/
/*********************以下为LCD移位主要代码*****************************************/
//#include "stm32f10x_tim.h"   //如定时器相关代码报错，添加头文件
//#include "stm32f10x_rcc.h"


void TIM5_Int_Init(u16 arr,u16 psc)
{
    TIM_TimeBaseInitTypeDef  TIM_TimeBaseStructure;
	NVIC_InitTypeDef NVIC_InitStructure;

	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM5, ENABLE); //时钟使能
	
	//定时器TIM3初始化
	TIM_TimeBaseStructure.TIM_Period = arr; //设置在下一个更新事件装入活动的自动重装载寄存器周期的值	
	TIM_TimeBaseStructure.TIM_Prescaler =psc; //设置用来作为TIMx时钟频率除数的预分频值
	TIM_TimeBaseStructure.TIM_ClockDivision = TIM_CKD_DIV1; //设置时钟分割:TDTS = Tck_tim
	TIM_TimeBaseStructure.TIM_CounterMode = TIM_CounterMode_Up;  //TIM向上计数模式
	TIM_TimeBaseInit(TIM5, &TIM_TimeBaseStructure); //根据指定的参数初始化TIMx的时间基数单位
 
	TIM_ITConfig(TIM5,TIM_IT_Update,ENABLE ); //使能指定的TIM3中断,允许更新中断

	//中断优先级NVIC设置
	NVIC_InitStructure.NVIC_IRQChannel = TIM5_IRQn;  //TIM3中断
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0;  //先占优先级0级
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 3;  //从优先级3级
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE; //IRQ通道被使能
	NVIC_Init(&NVIC_InitStructure);  //初始化NVIC寄存器


	TIM_Cmd(TIM5, ENABLE);  //使能TIMx					 
}
//定时器3中断服务程序
u8 flag;
void TIM5_IRQHandler(void)   //TIM3中断
{
	if (TIM_GetITStatus(TIM5, TIM_IT_Update) != RESET)  //检查TIM3更新中断发生与否
		{
			flag=1;
		}
		TIM_ClearITPendingBit(TIM5, TIM_IT_Update  );  //清除TIMx更新中断标志 
}

void LCD_ShowInt_Yiwei(u16 x,u16 y,u32 num,u8 len,u16 fc,u16 bc,u8 sizey,u8 yiwei)
{	
	u8 t,temp,sizex;
	u32 i=1;//i为取各个数位时需要除的10  例：qianwan=data1/10000000%10;

	sizex=sizey/2;
	for(t=0;t<len;t++)    //刷各个位
	{
	  if(yiwei==t+1)      //选中的位，改变颜色
	  {
		  if(flag==0)
		  {
		      LCD_ShowIntNum(x+(len-t)*sizex,y,(num/i%10),1,BLUE,bc,sizey);
			  flag=0;
		  }
		  else
		      LCD_ShowString(x+(len-t)*sizex,y," ",BLUE,bc,sizey,0); //闪烁
	  }
	  else
	      LCD_ShowIntNum(x+(len-t)*sizex,y,(num/i%10),1,fc,bc,sizey); 
	  i*=10;
	}
}
void LCD_ShowFloat_Yiwei(u16 x,u16 y,double num,u8 len,u16 fc,u16 bc,u8 sizey,u8 yiwei)
{	
	u8 t,temp,sizex;
	u32 i=1;//i为取各个数位时需要除的10  例：qianwan=data1/10000000%10;
	u32 num1;   
	num1=(u32)(num*1000);         //取整数
	
	sizex=sizey/2;
	LCD_ShowChar(x+(len-2)*sizex,y,'.',fc,bc,sizey,0);  //小数点位置 3位小数为 len-2
	//len+=1;
	for(t=0;t<len;t++)    //刷各个位
	{
	  if(t<3)//刷小数点后的
	  {
		  if(yiwei==t+1)      //选中的位，改变颜色
		  {
			  if(flag)
			  {
				  LCD_ShowIntNum(x+(len-t+1)*sizex,y,(num1/i%10),1,RED,bc,sizey);
				  flag=0;
			  }
			  else
				  LCD_ShowString(x+(len-t+1)*sizex,y," ",RED,bc,sizey,0); //闪烁
		  }
		  else
			  LCD_ShowIntNum(x+(len-t+1)*sizex,y,(num1/i%10),1,fc,bc,sizey);
	  }
	  else if(t>=3) //刷小数点前的
	  {
		  if(yiwei==t+1)      //选中的位，改变颜色
		  {
			  if(flag)
			  {
				  LCD_ShowIntNum(x+(len-t)*sizex,y,(num1/i%10),1,RED,bc,sizey);
				  flag=0;
			  }
			  else
				  LCD_ShowString(x+(len-t)*sizex,y," ",RED,bc,sizey,0); //闪烁
		  }
		  else
			  LCD_ShowIntNum(x+(len-t)*sizex,y,(num1/i%10),1,fc,bc,sizey);  
	  }
	  i*=10;
	}
}