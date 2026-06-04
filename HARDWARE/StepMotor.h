#ifndef __STEPMOTOR_H
#define __STEPMOTOR_H

#include "sys.h"

//#define DIR1_Minus PBout(4)//电机方向控制IO-M1接口
//#define ENA1 PBout(5)//CH1电机脱机使能控制IO-M1接口
//通道1  PWM    PB6-对应电机1-M1输出接口

//通道2  PWM    PB7-对应电机2-M2输出接口
#define ENA PBout(9)//CH2电机脱机使能控制IO-M2接口
#define DIR_Minus PBout(8)//电机方向控制IO-M2接口


//extern u32  ARR;//6400为一圈的脉冲数
//extern 	u32  PSC;//

extern float ratio;//电机与线轮之间的减速比

typedef struct
{
	float Angle;//电机待转动的剩余角度，带方向，step_motor.Angle=输入角度值-转动90度的整数倍，用于定时器3中断函数TIM3_IRQHandler(void) 回调函数MOTOR_Position(step_motor.Angle,step_motor.Speed)的角度赋值
	float Speed;//输入电机的速度，用于定时器3中断函数TIM3_IRQHandler(void) 回调函数MOTOR_Position(step_motor.Angle,step_motor.Speed)的速度赋值
	u32 PulseNum;//输入电机的脉冲个数*/
	u32 PWM_PSC;
	u32 PWM_ARR;
}STEP_MOTOR;

extern STEP_MOTOR step_motor;
extern u32 Cycle_Num;//电机转动90度的剩余数量，定时器脉冲一次最大计数值为90*40*32/1.8
extern float ANGLE_Timely;//实时电机角度记录，相当于增量编码器，缺点是外部中断产生会打乱该值，需配合TIM3的实时CNT计算脉冲
//extern u32 CurrentPulse_CH1;//获取当前的脉冲值CNT，用于获取实时的角度值，可用于复位和实时位置显示，最终角度值为Cycle_Num*90+CurrentPulse_CH1/(40 * 32 / 1.8)
//extern u32 CurrentPulse_CH2;//获取当前的脉冲值CNT，用于获取实时的角度值，可用于复位和实时位置显示
extern int8_t flag_DIR;//电机角度正负记录标志
	
extern u8 Start_flag;//设置标志，避免main函数中正常工作状态下记录的角度，判断的角度达到设定值与按键控制的角度冲突
extern u8 ExitNVIC_Execute;//中断执行标志，以用于中断后展开无效，仅收拢
extern u8 KeyFlex;//用于中断后，仅收拢操作可用的标志，收拢操作为1，其他为0，因为按键不能一直保持，程序运行完就不能继续识别为收拢按下，将中断使电机抖动

extern float CurrentSpeed;//当前电机运行的速度/设定待运行的速度


//extern u8 ExitNVIC1_Execute;//外部中断1执行开始标志，用于判断是否断开电机电源
//extern u8 ExitNVIC2_Execute;//外部中断2执行完成标志，用于判断是否断开电机电源


void Angle_KeyOperation(void);
void step_motor_Init(void);
void MOTOR_Position(float Angle, float Speed);


#endif
