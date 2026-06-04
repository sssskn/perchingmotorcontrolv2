#include "stm32f10x.h"
#include "led.h"
#include "delay.h"
#include "exti.h"
#include "key.h"
#include "timer.h"
#include "stepmotor.h"
#include "oled.h"
#include "bmp.h"

int main(void)
{  
	int key=-10;
	TIM4_CH2_flag=1;//定时器4通道2关闭标志0
	step_motor.PWM_PSC=1;//1/72000000，固定不变
	delay_init();//延时函数初始化
	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);//设置NVIC中断分组2：2位抢占优先级，2位响应优先级
	EXTIX_Init();
	LED_Init();//LED端口初始化
	KEY_Init();//按键初始化
	OLED_Init();//OLED初始化
	step_motor_Init();//初始化电机使能和方向IO口
	ANGLE_Timely=0;//电机实时角度记录初始化
	CurrentSpeed=0;//当前电机运行的速度/设定待运行的速度
	KeyFlex=0;
	
	OLED_ColorTurn(0);//0正常显示，1 反色显示
  OLED_DisplayTurn(0);//0正常显示 1 屏幕翻转显示
	OLED_ShowChinese(2,24,0,16,1);//北，横坐标，纵坐标，汉字序号，显示汉字的大小，正常显示与反色显示
	OLED_ShowChinese(18,24,1,16,1);//京
	OLED_ShowChinese(34,24,2,16,1);//航
	OLED_ShowChinese(50,24,3,16,1);//空
	OLED_ShowChinese(66,24,2,16,1);//航
	OLED_ShowChinese(82,24,4,16,1);//天
	OLED_ShowChinese(98,24,5,16,1);//大
	OLED_ShowChinese(114,24,6,16,1);//学
  OLED_Refresh();
	delay_ms(1000);	
	OLED_Clear();

	
	while(1)
	{
		//判断限位开关是否到位，用于一端达到限位位置，另一端未达到时，第二次启动避免达到限位的电机继续运动
//		if(KEY_EXIT==0 && TIM4_CH2_flag==1)//中断开关启动时就按下，且中断未执行过。由于中断是下降沿触发，如果中断在上电之前一直处于低电平状态则不会触发，因此该处既判断中断是否处于低电平，并且中断未执行过
//		{
//			delay_ms(10);
//			if(KEY_EXIT==0)
//				Close_PWM();//关闭PWM
//		}
		
		key = KeyScan();
		if(key==-3 && KEY_EXIT==1)//开始按键，中断没有被按下，对应矩阵键盘C，开启连续展开，PWM输出通道开启
		{
			ANGLE_Timely=0;
			CurrentSpeed=2;//设置连续展开的初始速度
			MOTOR_Position(360*2*ratio,CurrentSpeed*ratio);//Angle，Speed//电机轴：6rpm,6圈,1min，（360*圈数*外部齿轮减速比，设置的速度*齿轮减速比）
			LED=0;
			Start_flag=1;//连续展开标志，避免用按键对角度进行微调操作时角度值达到主函数中的判断区间转而执行主程序使按键失效，避免冲突，此处赋1表示后面的程序只能在开始按键按下后才能执行，位置调节程序的角度对主程序判断区间无影响
		}
			
		if(ANGLE_Timely==360*(2)*ratio && Start_flag==1)
		{
			CurrentSpeed=3;//3
			LED=1;
			MOTOR_Position(360*3*ratio,CurrentSpeed*ratio);//电机轴：9rpm,9圈,1min
		}
		
		if(ANGLE_Timely==(360*(2+3))*ratio && Start_flag==1)
		{
			CurrentSpeed=4;//4
			LED=0;
			MOTOR_Position(360*4*ratio,CurrentSpeed*ratio);//电机轴：12rpm,12圈,1min
		}
		if(ANGLE_Timely==(360*(2+3+4))*ratio && Start_flag==1)
		{
			CurrentSpeed=5;//5
			LED=1;
			MOTOR_Position(360*5*ratio,CurrentSpeed*ratio);//电机轴：15rpm,15圈,1min
		}
		if(ANGLE_Timely==(360*(2+3+4+5))*ratio && Start_flag==1)
		{
			CurrentSpeed=6;//6
			LED=0;
			MOTOR_Position(360*6*ratio,CurrentSpeed*ratio);//电机轴：18rpm,18圈,1min
		}
		if(ANGLE_Timely==(360*(2+3+4+5+6))*ratio && Start_flag==1)
		{
			CurrentSpeed=7;//7
			LED=1;
			MOTOR_Position(360*7*ratio,CurrentSpeed*ratio);//电机轴：21rpm,21圈,1min
		}
		if(ANGLE_Timely==(360*(2+3+4+5+6+7))*ratio && Start_flag==1)
		{
			CurrentSpeed=8;//8
			LED=0;
			MOTOR_Position(360*10*ratio,CurrentSpeed*ratio);//电机轴：24rpm,48圈,2min
		}
//		if(ANGLE_Timely==(360*Count_CurrentSpeed)*ratio && Start_flag==1)
//		{
//			CurrentSpeed=0;//9
//			Count_CurrentSpeed+=CurrentSpeed;//2+3+4+5+6+7+8+9
//			LED=1;
//			MOTOR_Position(360*9*ratio,CurrentSpeed*ratio);
//			CurrentSpeed=0;
//		}
		if(ANGLE_Timely==(360*(2+3+4+5+6+7+10))*ratio && Start_flag==1)
		{
			LED=1;
			Start_flag=0;
			CurrentSpeed=0;//避免将连续展开的速度作为手动操作时的速度
		}
		Angle_KeyOperation();//按键控制角度
		OLED_SpeedShow();
		OLED_ShowCurrentSpeed(CurrentSpeed);//在第一栏显示当前速度的实时值
	}
}




