#include "exti.h"
#include "led.h"
#include "key.h"
#include "delay.h"
#include "usart.h"
#include "timer.h"
#include "stepmotor.h"
//#include "beep.h"

/////////////////////////////////////////////////////////////////////////////////   
//外部中断1、2服务程序

void EXTIX_Init(void)
{
		EXTI_InitTypeDef EXTI_InitStrue;
		NVIC_InitTypeDef NVIC_InitStrue;
	
    KEY_Init();	 //	按键端口初始化为输入
		RCC_APB2PeriphClockCmd(RCC_APB2Periph_AFIO,ENABLE);//开启时钟,AFIO复用功能模块的时钟
		GPIO_EXTILineConfig(GPIO_PortSourceGPIOB,GPIO_PinSource0);//使能AFIO复用功能模块的时钟
	
	  //GPIOB.0	  中断线以及中断初始化配置 下降沿触发 //KEY0
		EXTI_InitStrue.EXTI_Line=EXTI_Line0;
		EXTI_InitStrue.EXTI_LineCmd=ENABLE;
		EXTI_InitStrue.EXTI_Mode=EXTI_Mode_Interrupt;
		EXTI_InitStrue.EXTI_Trigger=EXTI_Trigger_Falling;	//下降沿触发  EXTI_Trigger_Falling
		EXTI_Init(&EXTI_InitStrue);//外部中断1，初始化中断线，触发方式等
	
		NVIC_InitStrue.NVIC_IRQChannel=EXTI0_IRQn;
		NVIC_InitStrue.NVIC_IRQChannelCmd=ENABLE;
		NVIC_InitStrue.NVIC_IRQChannelPreemptionPriority=1;	//抢占优先级为1，高于定时器的抢占优先级2
		NVIC_InitStrue.NVIC_IRQChannelSubPriority=1;	//响应优先级为1
		NVIC_Init(&NVIC_InitStrue);//配置中断分组（NVIC），并使能中断
	
//	  //GPIOA.2	  中断线以及中断初始化配置 下降沿触发 //KEY2
//		EXTI_InitStrue.EXTI_Line=EXTI_Line2;
//		EXTI_InitStrue.EXTI_LineCmd=ENABLE;
//		EXTI_InitStrue.EXTI_Mode=EXTI_Mode_Interrupt;
//		EXTI_InitStrue.EXTI_Trigger=EXTI_Trigger_Falling;	//下降沿触发
//		EXTI_Init(&EXTI_InitStrue);//外部中断2，初始化中断线，触发方式等
//		
//		NVIC_InitStrue.NVIC_IRQChannel=EXTI2_IRQn;
//		NVIC_InitStrue.NVIC_IRQChannelCmd=ENABLE;
//		NVIC_InitStrue.NVIC_IRQChannelPreemptionPriority=1; //抢占优先级为1，高于定时器的抢占优先级2
//		NVIC_InitStrue.NVIC_IRQChannelSubPriority=2;	//响应优先级为2
//		NVIC_Init(&NVIC_InitStrue);//配置中断分组（NVIC），并使能中断
}



//中断服务函数
void EXTI0_IRQHandler(void)
{
	delay_ms(10);//消抖
	if(KEY_EXIT==0&&KeyFlex==0)//收拢操作KeyFlex为1，其他KeyFlex为0
	{
		Close_PWM();//关闭PWM
	}
	Start_flag=0;//连续展开标志，避免用按键操作时角度值达到主函数中的判断区间转而执行主程序使按键失效，避免冲突
	EXTI_ClearITPendingBit(EXTI_Line0);	//清除LINE0上的中断标志位
}


////中断服务函数，PA2
//void EXTI2_IRQHandler(void)
//{
//	delay_ms(10);//消抖
//	if(KEY_CH2==0)
//	{
//		TIM4_CH2_Close();//关闭定时器4PWM通道1	
//		ExitNVIC2_Execute=1;//外部中断2执行完成标志
//	}
//	if(ExitNVIC1_Execute==1)//外部中断1执行完成，关闭电源
//	{
//		Motor_Power=1;//close power
//		Close_PWM();
//	}
//	EXTI_ClearITPendingBit(EXTI_Line2);	//清除LINE2上的中断标志位
//}






 
