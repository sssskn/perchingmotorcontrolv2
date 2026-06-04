#ifndef __TIMER_H
#define __TIMER_H
#include "sys.h"
#include "stepmotor.h"
//////////////////////////////////////////////////////////////////////////////////	 
//本程序只供学习使用，未经作者许可，不得用于其它任何用途
//ALIENTEK战舰STM32开发板
//定时器 驱动代码	   
//正点原子@ALIENTEK
//技术论坛:www.openedv.com
//修改日期:2012/9/3
//版本：V1.0
//版权所有，盗版必究。
//Copyright(C) 广州市星翼电子科技有限公司 2009-2019
//All rights reserved									  
//////////////////////////////////////////////////////////////////////////////////   


//u32 Cycle_Num;//电机转动90度的数量，定时器脉冲一次最大计数值为90*40*32/1.8
//STEP_MOTOR step_motor;

//extern u8 TIM4_CH1_flag;//定时器4通道1关闭标志0
extern u8 TIM4_CH2_flag;//定时器4通道2关闭标志0

//void TIM3_Int_Init(u16 arr,u16 psc);
//void TIM3_PWM_Init(u16 arr, u16 psc);
void TIM4_Master_PWMInit(u32 PWM_arr, u32 PWM_psc);//定时器4初始化，主定时器
void TIM3_Slave_PulsenumInit(u32 PulseNum);//定时器中断，定时器3，从定时器
void Position_output(u32 PWM_arr, u32 PWM_psc, u32 PulseNum);//执行上两个定时器函数调用与使能，执行PWM输出。
void Close_PWM(void);//关闭PWM输出
//void GetCurrentPulseNum(u32 CurrentPulse);//获取当前的脉冲值，以计算实时位置



//void TIM4_CH1_Close(void);//外部中断调用定时器通道1关闭函数
//void TIM4_CH2_Close(void);//外部中断调用定时器通道2关闭函数
// 
#endif
