#include "stepmotor.h"
#include "stm32f10x.h"
#include "timer.h"
#include "key.h"
#include "led.h"
#include "delay.h"
#include "oled.h"


STEP_MOTOR step_motor;
u32 Cycle_Num;

float ratio=2.7;//电机与线轮之间的减速比

float ANGLE_Timely;/*记录电机的运行角度，只有当电机运行完定时器3产生中断后才能计算出当前的值，不准确，不稳定，
											如果外部中断产生则无法获取最后一次角度实际值，需配合实际的TIM3计数值CNT计算角度值。*/
//u32 CurrentPulse_CH1=0;//获取当前的脉冲值，用于获取实时的角度值，可用于复位和实时位置显示
//u32 CurrentPulse_CH2=0;//获取当前的脉冲值，用于获取实时的角度值，可用于复位和实时位置显示
int8_t flag_DIR=1;//电机角度正负记录标志
u8 Start_flag=0;//设置标志，避免用按键操作时角度值达到主函数中的判断区间转而执行主程序使按键失效，避免冲突
float CurrentSpeed=0;//当前电机运行的速度/设定待运行的速度
u8 ExitNVIC_Execute=1;//中断执行标志，以用于中断后展开无效，仅收拢
u8 KeyFlex;//用于中断后，仅收拢操作可用的标志，收拢操作为1，其他为0，因为按键不能一直保持，程序运行完就不能继续识别为收拢按下，将中断使电机抖动





void step_motor_Init()//步进电机初始化，共阳，电机电源控制
{
	GPIO_InitTypeDef GPIO_InitStructure;//GPIO初始化结构体
	
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA,ENABLE);//使能GPIOA时钟	
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB | RCC_APB2Periph_AFIO,ENABLE);//使能GPIO的时钟和AFIO复用功能模块的时钟
	GPIO_PinRemapConfig(GPIO_Remap_SWJ_JTAGDisable,ENABLE);//重映射；这句表示关闭jtag，使能swd。 //PB4主要功能为用作JTAG/SWD仿真器的调试接口，重映射配置只用PB4可为普通IO口:
	
	GPIO_InitStructure.GPIO_Mode=GPIO_Mode_Out_PP;//推挽输出
	GPIO_InitStructure.GPIO_Pin=GPIO_Pin_9;//指定IO口
	GPIO_InitStructure.GPIO_Speed=GPIO_Speed_50MHz;	//设置速度脱机使能
	GPIO_Init(GPIOB,&GPIO_InitStructure);//初始化PBout(9);	有效是低电平，驱动器将自动切断电机绕组电流，电机处于自由状态
	
	GPIO_InitStructure.GPIO_Mode=GPIO_Mode_Out_PP;//推挽输出
	GPIO_InitStructure.GPIO_Pin=GPIO_Pin_8;//指定IO口
	GPIO_InitStructure.GPIO_Speed=GPIO_Speed_50MHz;	//设置速度
	GPIO_Init(GPIOB,&GPIO_InitStructure);//初始化PBout(8);低电平正转
	
//	GPIO_InitStructure.GPIO_Mode=GPIO_Mode_Out_PP;//推挽输出
//	GPIO_InitStructure.GPIO_Pin=GPIO_Pin_7;//指定IO口
//	GPIO_InitStructure.GPIO_Speed=GPIO_Speed_50MHz;	//设置速度
//	GPIO_Init(GPIOA,&GPIO_InitStructure);//初始化PAout(7);	
	
	//通道1  PWM    PB6-对应电机1-M1输出接口
  //通道2  PWM    PB7-对应电机2-M2输出接口
	GPIO_SetBits(GPIOB,GPIO_Pin_9);//初始化设置高电平，脱机使能，对EAN-是无效电平，无效能转
	GPIO_SetBits(GPIOB,GPIO_Pin_8);//电机方向控制IO-M2接口，初始化设置高电平
	
}

/*位置模式*/
void MOTOR_Position(float Angle, float Speed)//Speed为减速器轴输出的速度，减速比为40，单位为RPM
{
	float f;
	step_motor.Speed=Speed;//外部变量，用于定时器3中断函数TIM3_IRQHandler(void) 回调函数MOTOR_Position(step_motor.Angle,step_motor.Speed)的速度赋值
	//角度正负值转换成方向，正负号交给方向控制
	if(Angle>=0)
	{
		flag_DIR=1;//电机正角度记录标志
		DIR_Minus=0;//电机1方向控制
	}	
	else
	{
		flag_DIR=-1;//电机负角度记录标志
		DIR_Minus=1;//电机1方向控制
		Angle=-Angle;
	}
	
	//每90度执行一次Position_output()，否则角度值太大，脉冲数非常大，超过所定义的脉冲数变量的范围
	Cycle_Num=Angle/90;//90度的倍数
	if(Cycle_Num>=1)//超过90度的角度取整，多次执行该函数以达到期望角度
	{
		step_motor.PulseNum = 90 * (40 * 32 / 1.8);   //32细分，1.8°步距角；旋转角度=脉冲数*电机步距角/细分数
		Angle-=90;//剩余的角度
		step_motor.Angle=Angle*flag_DIR;//用于中断函数赋值剩余的角度，flag_DIR用于确保下次转动方向与设定一致
	}	
	if(Cycle_Num <1)//小于90度，90度整数倍后的余数度数
	{
		step_motor.PulseNum = Angle * (40 * 32 / 1.8);   //32细分，1.8°步距角；旋转角度=脉冲数*电机步距角/细分数，一度约711.1111个脉冲
		step_motor.Angle=Angle*flag_DIR;
	}
	f=(Speed*40)*6400/60;//一圈6400脉冲，Speed*40/60*6400=f，40为减速比，除60为RPM转换成RPS，最终的单位为一秒多少个脉冲，脉冲/秒，即频率
	step_motor.PWM_ARR =(72000000 / step_motor.PWM_PSC) / f;//ARR的数越大，一个数对应的脉冲数越少，转动精度越高
	Position_output(step_motor.PWM_ARR, step_motor.PWM_PSC, step_motor.PulseNum);		
}


//位置按键操作
//void Angle_KeyOperation(void)
//{
//	u8 key=0;
//	key = KEY_Scan_KEYAngle(1);//连续识别，按着不动就一直执行
//	if(key==KEYAngAdd_PRES)
//	{
//		MOTOR_Position(1*i,2*i);
//		Start_flag=0;//设置标志，避免用按键操作时角度值达到主函数中的判断区间转而执行主程序使按键失效，避免冲突
//	}
//	if(key==KEYAngMinus_PRES)
//	{
//		//正向运动达到极限，负向运动不受影响，重新开启电源、开启PWM
//		TIM4_CH1_flag=1;//开启PWM输出通道的使能标志，使得在PWM输出初始化函数TIM4_Master_PWMInit()中重新配置PWM通道
////		TIM4_CH2_flag=1;

////		ExitNVIC2_Execute=0;//外部中断2执行完成标志，重新设置为未执行
////		ExitNVIC1_Execute=0;//外部中断1执行完成标志，重新设置为未执行
////		Motor_Power=0;//打开电源		
//				
//		MOTOR_Position(-1*i,2*i);
//		Start_flag=0;//设置标志，避免用按键操作时角度值达到主函数中的判断区间转而执行主程序使按键失效，避免冲突
//	}
//}

void Angle_KeyOperation(void)//按键操作，将按键输入的值与功能对应
{
	int static input_num=0;//输入的数字或小数点位数，最多四位
	int static input_bit_1=0;//显示框输入的第1位数据0-9
	int static input_bit_2=0;//显示框输入的第2位数据0-9
	int static input_bit_3=0;//显示框输入的第3位数据0-9
	int static input_bit_4=0;//显示框输入的第4位数据0-9
	float static input_speed=0;//计算的最终输入速度值
	int static input_pointbit=0;//记录小数点出现在第几次输入
	int key=-10;
	key = KeyScan();
	if(key==0)
	{
		input_num++;
		if(input_num==1)
		{
			OLED_CLCLine2_Num();//重新输入时清除输入的值
			OLED_ShowNum(80,24,0,1,16,1);
			input_bit_1=0;//显示框输入的第1位
		}
		else if(input_num==2)
		{
			OLED_ShowNum(88,24,0,1,16,1);
			input_bit_2=0;
		}
		else if(input_num==3)
		{
			OLED_ShowNum(96,24,0,1,16,1);
			input_bit_3=0;
		}
		else if(input_num==4)
		{
			OLED_ShowNum(104,24,0,1,16,1);
			input_bit_4=0;
		}
		OLED_Refresh();
		//Start_flag=0;//连续展开标志，避免用按键操作时角度值达到主函数中的判断区间转而执行主程序使按键失效，避免冲突
	}
	
	if(key==1)
	{
		input_num++;
		if(input_num==1)
		{
			OLED_CLCLine2_Num();//重新输入时清除输入的值
			OLED_ShowNum(80,24,1,1,16,1);
			input_bit_1=1;
		}
		else if(input_num==2)
		{
			OLED_ShowNum(88,24,1,1,16,1);
			input_bit_2=1;
		}
		else if(input_num==3)
		{
			OLED_ShowNum(96,24,1,1,16,1);
			input_bit_3=1;
		}
		else if(input_num==4)
		{
			OLED_ShowNum(104,24,1,1,16,1);
			input_bit_4=1;
		}
		OLED_Refresh();
		//Start_flag=0;//连续展开标志，避免用按键操作时角度值达到主函数中的判断区间转而执行主程序使按键失效，避免冲突
	}
	
	if(key==2)
	{
		input_num++;
		if(input_num==1)
		{
			OLED_CLCLine2_Num();//重新输入时清除输入的值
			OLED_ShowNum(80,24,2,1,16,1);
			input_bit_1=2;
		}
		else if(input_num==2)
		{
			OLED_ShowNum(88,24,2,1,16,1);
			input_bit_2=2;
		}
		else if(input_num==3)
		{
			OLED_ShowNum(96,24,2,1,16,1);
			input_bit_3=2;
		}
		else if(input_num==4)
		{
			OLED_ShowNum(104,24,2,1,16,1);
			input_bit_4=2;
		}
		OLED_Refresh();
		//Start_flag=0;//连续展开标志，避免用按键操作时角度值达到主函数中的判断区间转而执行主程序使按键失效，避免冲突
	}
	
	if(key==3)
	{
		input_num++;
		if(input_num==1)
		{
			OLED_CLCLine2_Num();//重新输入时清除输入的值
			OLED_ShowNum(80,24,3,1,16,1);
			input_bit_1=3;
		}
		else if(input_num==2)
		{
			OLED_ShowNum(88,24,3,1,16,1);
			input_bit_2=3;
		}
		else if(input_num==3)
		{
			OLED_ShowNum(96,24,3,1,16,1);
			input_bit_3=3;
		}
		else if(input_num==4)
		{
			OLED_ShowNum(104,24,3,1,16,1);
			input_bit_4=3;
		}
		OLED_Refresh();
		//Start_flag=0;//连续展开标志，避免用按键操作时角度值达到主函数中的判断区间转而执行主程序使按键失效，避免冲突
	}
	
	if(key==4)
	{
		input_num++;
		if(input_num==1)
		{
			OLED_CLCLine2_Num();//重新输入时清除输入的值
			OLED_ShowNum(80,24,4,1,16,1);
			input_bit_1=4;
		}
		else if(input_num==2)
		{
			OLED_ShowNum(88,24,4,1,16,1);
			input_bit_2=4;
		}
		else if(input_num==3)
		{
			OLED_ShowNum(96,24,4,1,16,1);
			input_bit_3=4;
		}
		else if(input_num==4)
		{
			OLED_ShowNum(104,24,4,1,16,1);
			input_bit_4=4;
		}
		OLED_Refresh();
		//Start_flag=0;//连续展开标志，避免用按键操作时角度值达到主函数中的判断区间转而执行主程序使按键失效，避免冲突
	}
	
	if(key==5)
	{
		input_num++;
		if(input_num==1)
		{
			OLED_CLCLine2_Num();//重新输入时清除输入的值
			OLED_ShowNum(80,24,5,1,16,1);
			input_bit_1=5;
		}
		else if(input_num==2)
		{
			OLED_ShowNum(88,24,5,1,16,1);
			input_bit_2=5;
		}
		else if(input_num==3)
		{
			OLED_ShowNum(96,24,5,1,16,1);
			input_bit_3=5;
		}
		else if(input_num==4)
		{
			OLED_ShowNum(104,24,5,1,16,1);
			input_bit_4=5;
		}
		OLED_Refresh();
		//Start_flag=0;//连续展开标志，避免用按键操作时角度值达到主函数中的判断区间转而执行主程序使按键失效，避免冲突
	}
	
	if(key==6)
	{
		input_num++;
		if(input_num==1)
		{
			OLED_CLCLine2_Num();//重新输入时清除输入的值
			OLED_ShowNum(80,24,6,1,16,1);
			input_bit_1=6;
		}
		else if(input_num==2)
		{
			OLED_ShowNum(88,24,6,1,16,1);
			input_bit_2=6;
		}
		else if(input_num==3)
		{
			OLED_ShowNum(96,24,6,1,16,1);
			input_bit_3=6;
		}
		else if(input_num==4)
		{
			OLED_ShowNum(104,24,6,1,16,1);
			input_bit_4=6;
		}
		OLED_Refresh();
		//Start_flag=0;//连续展开标志，避免用按键操作时角度值达到主函数中的判断区间转而执行主程序使按键失效，避免冲突
	}
	
	if(key==7)
	{
		input_num++;
		if(input_num==1)
		{
			OLED_CLCLine2_Num();//重新输入时清除输入的值
			OLED_ShowNum(80,24,7,1,16,1);
			input_bit_1=7;
		}
		else if(input_num==2)
		{
			OLED_ShowNum(88,24,7,1,16,1);
			input_bit_2=7;
		}
		else if(input_num==3)
		{
			OLED_ShowNum(96,24,7,1,16,1);
			input_bit_3=7;
		}
		else if(input_num==4)
		{
			OLED_ShowNum(104,24,7,1,16,1);
			input_bit_4=7;
		}
		OLED_Refresh();
		//Start_flag=0;//连续展开标志，避免用按键操作时角度值达到主函数中的判断区间转而执行主程序使按键失效，避免冲突
	}
	
	if(key==8)
	{
		input_num++;
		if(input_num==1)
		{
			OLED_CLCLine2_Num();//重新输入时清除输入的值
			OLED_ShowNum(80,24,8,1,16,1);
			input_bit_1=8;
		}
		else if(input_num==2)
		{
			OLED_ShowNum(88,24,8,1,16,1);
			input_bit_2=8;
		}
		else if(input_num==3)
		{
			OLED_ShowNum(96,24,8,1,16,1);
			input_bit_3=8;
		}
		else if(input_num==4)
		{
			OLED_ShowNum(104,24,8,1,16,1);
			input_bit_4=8;
		}
		OLED_Refresh();
		//Start_flag=0;//连续展开标志，避免用按键操作时角度值达到主函数中的判断区间转而执行主程序使按键失效，避免冲突
	}
	
	if(key==9)
	{
		input_num++;
		if(input_num==1)
		{
			OLED_CLCLine2_Num();//重新输入时清除输入的值
			OLED_ShowNum(80,24,9,1,16,1);
			input_bit_1=9;
		}
		else if(input_num==2)
		{
			OLED_ShowNum(88,24,9,1,16,1);
			input_bit_2=9;
		}
		else if(input_num==3)
		{
			OLED_ShowNum(96,24,9,1,16,1);
			input_bit_3=9;
		}
		else if(input_num==4)
		{
			OLED_ShowNum(104,24,9,1,16,1);
			input_bit_4=9;
		}
		OLED_Refresh();
		//Start_flag=0;//连续展开标志，避免用按键操作时角度值达到主函数中的判断区间转而执行主程序使按键失效，避免冲突
	}
	
	if(key==10)//*/小数点
	{
		input_num++;
		if(input_num==1)
		{
			OLED_CLCLine2_Num();//重新输入时清除输入的值
			OLED_ShowChar(80,24,'.',16,1);
			input_bit_1=-1;
			input_pointbit=1;//小数点的位置
		}
		else if(input_num==2)
		{
			OLED_ShowChar(88,24,'.',16,1);
			input_bit_2=-1;
			input_pointbit=2;
		}
		else if(input_num==3)
		{
			OLED_ShowChar(96,24,'.',16,1);
			input_bit_3=-1;
			input_pointbit=3;
		}
		else if(input_num==4)
		{
			OLED_ShowChar(104,24,'.',16,1);
			input_bit_4=-1;
			input_pointbit=4;
		}
		OLED_Refresh();
		//Start_flag=0;//连续展开标志，避免用按键操作时角度值达到主函数中的判断区间转而执行主程序使按键失效，避免冲突
	}
	
	if(key==11)//确定，将输入的值存入速度值
	{
		if(input_pointbit==0)
		{
			if(input_num==1)
			{
				input_speed=input_bit_1;
			}
			else if(input_num==2)
			{
				input_speed=input_bit_1*10+input_bit_2;
			}
			else if(input_num==3)
			{
				input_speed=input_bit_1*100+input_bit_2*10+input_bit_3;
			}
			else if(input_num==4)
			{
				input_speed=input_bit_1*1000+input_bit_2*100+input_bit_3*10+input_bit_4;
			}
		}
		else if(input_pointbit==1)//第一位为小数点
		{
			if(input_num==1)
			{
				input_speed=0.0;
			}
			else if(input_num==2)
			{
				input_speed=input_bit_1*0.0+input_bit_2*0.1;
			}
			else if(input_num==3)
			{
				input_speed=input_bit_1*0.0+input_bit_2*0.1+input_bit_3*0.01;
			}
			else if(input_num==4)
			{
				input_speed=input_bit_1*0.0+input_bit_2*0.1+input_bit_3*0.01+input_bit_4*0.001;
			}
		}
		else if(input_pointbit==2)//第二位为小数点
		{
//			if(input_num==1)//第一位赋正常数字
//			{
//				input_speed=input_bit_1;
//			}
			if(input_num==2)
			{
				input_speed=input_bit_1+0.0;
			}
			else if(input_num==3)
			{
				input_speed=input_bit_1+input_bit_3*0.1;
			}
			else if(input_num==4)
			{
				input_speed=input_bit_1+input_bit_3*0.1+input_bit_4*0.01;
			}
		}
		else if(input_pointbit==3)//第三位为小数点
		{
//			if(input_num==1)//第一位赋正常数字
//			{
//				input_speed=input_bit_1+0.0;
//			}
//			else if(input_num==2)
//			{
//				input_speed=input_bit_1*10+input_bit_2;
//			}
			if(input_num==3)
			{
				input_speed=input_bit_1*10+input_bit_2+input_bit_4*0.1;
			}
			else if(input_num==4)
			{
				input_speed=input_bit_1*10+input_bit_2+input_bit_4*0.1;
			}
		}
		else if(input_pointbit==4)//第四位为小数点
		{
//			if(input_num==1)//第一位赋正常数字
//			{
//				input_speed=input_bit_1;
//			}
//			else if(input_num==2)
//			{
//				input_speed=input_bit_1*10+input_bit_2;
//			}
//			else if(input_num==3)
//			{
//				input_speed=input_bit_1*100+input_bit_2*10+input_bit_3;
//			}
			if(input_num==4)
			{
				input_speed=input_bit_1*100+input_bit_2*10+input_bit_3;
			}
		}
		/*确定输入是否正确，判断执行*/
		if(input_speed>=0&&input_speed<=8&&Start_flag!=1)//经减速后的线轮速度范围，非电机;电机最高速度22.5RPM，减速比40，外部齿轮减速比2.7，线轮最高速度8.3
		{
			//将输入正确的值赋给电机转速变量
			CurrentSpeed=input_speed;
		}
		else if(input_speed<0)//当输入小数点不正确的情况下输出为负数
		{
			OLED_ShowString(80,24,(uint8_t *)"InpErr",16,1);
			OLED_Refresh();
		}
		else if(input_speed>8)//速度超过电机最高速度
		{
			OLED_ShowString(80,24,(uint8_t *)"<=8RPM",16,1);
			OLED_Refresh();
		}		 
		
		OLED_ShowChinese(48,24,34,16,1);//确
		OLED_ShowChinese(64,24,35,16,1);//定	
		input_pointbit=0;//清除小数点出现的位置
		input_num=0;//清除输入数据的个数
	}
	
	if(key==-1&&KEY_EXIT==1)//A/展开，按键按下，并且中断未触发
	{
		KeyFlex=0;//用于中断后，仅收拢操作可用的标志，收拢操作为1，其他为0，因为按键不能一直保持，程序运行完就不能继续识别为收拢按下，将中断使电机抖动
		MOTOR_Position(4*ratio,CurrentSpeed*ratio);//电机正转
		OLED_CLCLine3_Char();
		OLED_ShowChinese(48,48,16,16,1);//展
		OLED_ShowChinese(64,48,17,16,1);//开		
    OLED_Refresh();
		Start_flag=0;//连续展开标志，避免用按键操作时角度值达到主函数中的判断区间转而执行主程序使按键失效，避免冲突
	}
	
	if(key==-2)//B/收拢
	{		
		//正向运动达到极限，负向运动不受影响
		KeyFlex=1;//用于中断后，仅收拢操作可用的标志，收拢操作为1，其他为0，因为按键不能一直保持，程序运行完就不能继续识别为收拢按下，将中断使电机抖动		
		MOTOR_Position(-4*ratio,CurrentSpeed*ratio);//电机反转   MOTOR_Position(-1*ratio,input_speed*ratio);//电机反转
		OLED_CLCLine3_Char();
		OLED_ShowChinese(48,48,18,16,1);//收
		OLED_ShowChinese(64,48,19,16,1);//拢		
    OLED_Refresh();
		Start_flag=0;//连续展开标志，避免用按键操作时角度值达到主函数中的判断区间转而执行主程序使按键失效，避免冲突
	}
	
	if(key==-3&&KEY_EXIT==1)//C/连续收拢，按键按下，并且中断未触发，此处仅显示状态，具体执行在主函数
	{
		KeyFlex=0;//用于中断后，仅收拢操作可用的标志，收拢操作为1，其他为0，因为按键不能一直保持，程序运行完就不能继续识别为收拢按下，将中断使电机抖动
		OLED_CLCLine3_Char();
		OLED_ShowChinese(48,48,20,16,1);//连
		OLED_ShowChinese(64,48,21,16,1);//续
		OLED_ShowChinese(80,48,16,16,1);//展
		OLED_ShowChinese(96,48,17,16,1);//开	
    OLED_Refresh();
	}
	
	if(key==-4)//D/清除设定速度值
	{
		input_bit_1=0;//显示框输入的第1位数据0-9
	  input_bit_2=0;//显示框输入的第2位数据0-9
	  input_bit_3=0;//显示框输入的第3位数据0-9
	  input_bit_4=0;//显示框输入的第4位数据0-9
		OLED_CLCLine2_Num();//清除设定速度的显示值
		OLED_ShowChinese(48,48,32,16,1);//清
		OLED_ShowChinese(64,48,33,16,1);//除
		OLED_Refresh();
		input_num=0;//输入数据的位数清零
		input_pointbit=0;//小数点位数记录清零
		//Start_flag=0;//连续展开标志，避免用按键操作时角度值达到主函数中的判断区间转而执行主程序使按键失效，避免冲突
	}
	/*无按键按下操作*/
	if(key==-10&&Start_flag==0)//无按键按下且非连续展开状态
	{
		//OLED_CLCLine3_Char();
		OLED_ShowChinese(48,48,22,16,1);//停，横坐标，纵坐标，汉字序号，显示汉字的大小，正常显示与反色显示
		OLED_ShowChinese(64,48,23,16,1);//止，横坐标，纵坐标，汉字序号，显示汉字的大小，正常显示与反色显示	
		OLED_ShowChinese(80,48,31,16,1);//空格，横坐标，纵坐标，汉字序号，显示汉字的大小，正常显示与反色显示	
		OLED_ShowChinese(96,48,31,16,1);//空格，横坐标，纵坐标，汉字序号，显示汉字的大小，正常显示与反色显示	
    OLED_Refresh();
	}
	if(key==-10&&Start_flag==1)//按键按下，处于连续展开状态，持续显示状态：连续展开
	{
		OLED_CLCLine3_Char();
		OLED_ShowChinese(48,48,20,16,1);//连，横坐标，纵坐标，汉字序号，显示汉字的大小，正常显示与反色显示
		OLED_ShowChinese(64,48,21,16,1);//续，横坐标，纵坐标，汉字序号，显示汉字的大小，正常显示与反色显示	
		OLED_ShowChinese(80,48,16,16,1);//展，横坐标，纵坐标，汉字序号，显示汉字的大小，正常显示与反色显示
		OLED_ShowChinese(96,48,17,16,1);//开，横坐标，纵坐标，汉字序号，显示汉字的大小，正常显示与反色显示			
    OLED_Refresh();
	}
}




