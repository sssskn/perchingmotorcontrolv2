#include "timer.h"
#include "led.h"
#include "delay.h"
#include "exti.h"

//通用定时器3中断初始化
//这里时钟选择为APB1的2倍，而APB1为36M
//arr：自动重装值。
//psc：时钟预分频数
//这里使用的是定时器3!
//void TIM3_Int_Init(u16 arr,u16 psc)//自动重载寄存器(TIMx_ARR)是用于存放一个与计数器作比较的值,PSC预分频寄存器，控制计数器累加速度
//{
//    TIM_TimeBaseInitTypeDef  TIM_TimeBaseStructure;
//		NVIC_InitTypeDef NVIC_InitStructure;

//		RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM3, ENABLE); //时钟使能
//		
//		//定时器TIM3初始化
//		TIM_TimeBaseStructure.TIM_Period = arr; //设置在下一个更新事件装入活动的自动重装载寄存器周期的值	
//		TIM_TimeBaseStructure.TIM_Prescaler =psc; //设置用来作为TIMx时钟频率除数的预分频值
//		TIM_TimeBaseStructure.TIM_ClockDivision = TIM_CKD_DIV1; //设置时钟分割:TDTS = Tck_tim
//		TIM_TimeBaseStructure.TIM_CounterMode = TIM_CounterMode_Up;  //TIM向上计数模式
//		TIM_TimeBaseInit(TIM3, &TIM_TimeBaseStructure); //根据指定的参数初始化TIMx的时间基数单位
//	 
//		TIM_ITConfig(TIM3,TIM_IT_Update,ENABLE ); //使能指定的TIM3中断,允许更新中断

//		//中断优先级NVIC设置
//		NVIC_InitStructure.NVIC_IRQChannel = TIM3_IRQn;  //TIM3中断
//		NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0;  //先占优先级0级
//		NVIC_InitStructure.NVIC_IRQChannelSubPriority = 3;  //从优先级3级
//		NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE; //IRQ通道被使能
//		NVIC_Init(&NVIC_InitStructure);  //初始化NVIC寄存器


//		TIM_Cmd(TIM3, ENABLE);  //使能TIMx					 
//}
////定时器3中断服务程序
//void TIM3_IRQHandler(void)   //TIM3中断
//{
//	if (TIM_GetITStatus(TIM3, TIM_IT_Update) != RESET)  //检查TIM3更新中断发生与否
//		{
//			TIM_ClearITPendingBit(TIM3, TIM_IT_Update  );  //清除TIMx更新中断标志 
//			LED=!LED;
//			delay_ms(3000);
//		}
//}

//PWM初始化函数
//void TIM3_PWM_Init(u16 arr, u16 psc)
//{
//	GPIO_InitTypeDef GPIO_InitStructure;//GPIO初始化结构体
//	TIM_TimeBaseInitTypeDef  TIM_TimeBaseStructure;
//	TIM_OCInitTypeDef TIM_OCInitSture;
//	
//	//使能定时器3的时钟和相关IO口时钟
//	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM3, ENABLE);//使能定时器3的时钟；
//	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA | RCC_APB2Periph_AFIO,ENABLE);//使能GPIO的时钟和AFIO复用功能模块的时钟
//	
//	//设置输出TIM3 CH1的PWM脉冲波形PA6	
//	GPIO_InitStructure.GPIO_Mode=GPIO_Mode_AF_PP;////复用推挽输出
//	GPIO_InitStructure.GPIO_Pin=GPIO_Pin_6;//指定IO口//TIM3通道1对应PA6
//	GPIO_InitStructure.GPIO_Speed=GPIO_Speed_50MHz;	//设置速度
//	GPIO_Init(GPIOA,&GPIO_InitStructure);//初始化GPIO
//	
//		
//	//定时器TIM3初始化
//	TIM_TimeBaseStructure.TIM_Period = arr; //设置在下一个更新事件装入活动的自动重装载寄存器周期的值	
//	TIM_TimeBaseStructure.TIM_Prescaler =psc; //设置用来作为TIMx时钟频率除数的预分频值
//	TIM_TimeBaseStructure.TIM_ClockDivision = TIM_CKD_DIV1; //设置时钟分割:TDTS = Tck_tim
//	TIM_TimeBaseStructure.TIM_CounterMode = TIM_CounterMode_Up;  //TIM向上计数模式
//	TIM_TimeBaseInit(TIM3, &TIM_TimeBaseStructure); //根据指定的参数初始化TIMx的时间基数单位，初始化定时器：ARR，PSC
//	
//	//初始化TIM3 Channel1 PWM模式	
//	TIM_OCInitSture.TIM_OCMode=TIM_OCMode_PWM2;//PWM模式2，捕获/比较模式寄存器，共有八种，110和111位PWM模式
//	TIM_OCInitSture.TIM_OCNPolarity=TIM_OCPolarity_High;//有效的极性为高
//	TIM_OCInitSture.TIM_OutputState=TIM_OutputState_Enable;//捕获/比较使能寄存器
//	TIM_OCInitSture.TIM_Pulse=arr/2;//比较值，写入CCRX，捕获/比较寄存器
//	TIM_OC1Init(TIM3,&TIM_OCInitSture);//初始化输出比较参数
//	
//	TIM_OC1PreloadConfig(TIM3,TIM_OCPreload_Enable);//使能预装载寄存器
//	
//	TIM_Cmd(TIM3,ENABLE);//使能定时器
//}
 
//u8 TIM4_CH1_flag;//定时器4通道1关闭标志，0关闭，1开启
u8 TIM4_CH2_flag;//定时器4通道2关闭标志，0关闭，1开启

//定时器4主模式,定时器3从模式
//PWM输出
void TIM4_Master_PWMInit(u32 PWM_arr, u32 PWM_psc)
{
    GPIO_InitTypeDef GPIO_InitStructure;//GPIO设置，创建结构体
    TIM_TimeBaseInitTypeDef  TIM_TimeBaseStructure;//定时器设置结构体
    TIM_OCInitTypeDef  TIM_OCInitStructure; //pwm波对应设置结构体
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM4, ENABLE); //开启时钟
		RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB | RCC_APB2Periph_AFIO,ENABLE);//使能GPIO的时钟和AFIO复用功能模块的时钟
 
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_7; //TIM4_CH1 PB6和TTIM4_CH2 PB7
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;             //复用推挽输出
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOB, &GPIO_InitStructure);
 
    TIM_TimeBaseStructure.TIM_Period = PWM_arr-1;                                                   
    TIM_TimeBaseStructure.TIM_Prescaler =PWM_psc-1;                    //设置用来作为TIMx时钟频率除数的预分频值                                                     
    TIM_TimeBaseStructure.TIM_ClockDivision = TIM_CKD_DIV1;     //设置时钟分割：TDTS= Tck_tim            
    TIM_TimeBaseStructure.TIM_CounterMode = TIM_CounterMode_Up; //TIM向上计数模式
		TIM_TimeBaseStructure.TIM_RepetitionCounter=0;							//重复计数
    TIM_TimeBaseInit(TIM4, &TIM_TimeBaseStructure);                                       
 
    TIM_OCInitStructure.TIM_OCMode = TIM_OCMode_PWM1;          //选择定时器模式：TIM脉冲宽度调制模式1       
    TIM_OCInitStructure.TIM_OutputState = TIM_OutputState_Enable; //比较输出使能
    TIM_OCInitStructure.TIM_Pulse = PWM_arr/2-1;                    //设置待装入捕获寄存器的脉冲值                                   
    TIM_OCInitStructure.TIM_OCPolarity = TIM_OCPolarity_Low;      //输出极性       
    TIM_OC2Init(TIM4, &TIM_OCInitStructure);   //通道2      PB7-对应电机1-M1输出接口
    
    /*定时器4主模式设置*/
    TIM_SelectMasterSlaveMode(TIM4, TIM_MasterSlaveMode_Enable);
    //设置或者重置 TIMx 主/从模式
    //TIMx： x 可以是 2， 3 或者 4，来选择 TIM 外设
    //TIM_MasterSlaveMode：定时器主/从模式，TIM 主/从模式使能
    
    TIM_SelectOutputTrigger(TIM4, TIM_TRGOSource_Update);
    //选择 TIMx 触发输出模式
    //TIMx： x 可以是 2， 3 或者 4，来选择 TIM 外设
    //TIM_TRGOSource：触发输出模式
    //TIM_TRGOSource_Update：使用更新事件作为触发输出（TRG
        
    /*定时器3从模式设置*/
    //TIM_SelectInputTrigger(TIM3, TIM_TS_ITR2);//TIM3主连接TIM4,TIM_TS_ITR2
    //TIM_SelectSlaveMode(TIM3,TIM_SlaveMode_External1);// 等同 TIM2->SMCR|=0x07 //设置从模式寄存器 
    //   TIM2->SMCR|=0x07;        
//		if(TIM4_CH1_flag==1)//CH1没有被中断
//		{
//			TIM_OC1PreloadConfig(TIM4, TIM_OCPreload_Enable); //通道1使能 
//		}
//		if(TIM4_CH1_flag==0)//CH1被中断，避免重新启动通道输出PWM
//		{
//			TIM_OC1PreloadConfig(TIM4, TIM_OCPreload_Disable); //通道1不使能
//			TIM_SetCompare1(TIM4,PWM_arr-1);		/* 修改比较值控制占空比，使CH1不输出脉冲 */			
//		}
//		if(TIM4_CH2_flag==1)//CH2没有被中断
//		{
		TIM_OC2PreloadConfig(TIM4, TIM_OCPreload_Enable); //通道2使能 
//		}
//		if(TIM4_CH2_flag==0)//CH2被中断，避免重新启动通道输出PWM
//		{
//			TIM_OC2PreloadConfig(TIM4, TIM_OCPreload_Disable); //通道2不使能
//			TIM_SetCompare2(TIM4,PWM_arr-1);		/* 修改比较值控制占空比，使CH2不输出脉冲  */			
//		}
    TIM_ARRPreloadConfig(TIM4, ENABLE);  //使能或者失能 TIMx 在 ARR 上的预装载寄存器                                                        
}
 
/***定时器3从模式--定时器中断***/
void TIM3_Slave_PulsenumInit(u32 PulseNum)
{
    TIM_TimeBaseInitTypeDef  TIM_TimeBaseStructure;
    NVIC_InitTypeDef NVIC_InitStructure; 
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM3, ENABLE);
 
    TIM_TimeBaseStructure.TIM_Period = PulseNum-1; //设置自动重装载周期值
    TIM_TimeBaseStructure.TIM_Prescaler =0;    //设置用来作为TIMx时钟频率除数的预分频值
    TIM_TimeBaseStructure.TIM_ClockDivision = TIM_CKD_DIV1;     //设置时钟分割:TDTS = Tck_tim
    TIM_TimeBaseStructure.TIM_CounterMode = TIM_CounterMode_Up;    //TIM向上计数模式
    TIM_TimeBaseInit(TIM3, &TIM_TimeBaseStructure);  
    
    TIM_SelectInputTrigger(TIM3, TIM_TS_ITR3);//TIM4主连接TIM3,TIM_TS_ITR3
    TIM_SelectSlaveMode(TIM3,TIM_SlaveMode_External1);// 等同 TIM3->SMCR|=0x07 //设置从模式寄存器 
    //   TIM3->SMCR|=0x07;        
    
    TIM_ITConfig(TIM3,TIM_IT_Update,DISABLE);//使能指定的TIM3中断,允许更新中断
 
    //NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);//设置NVIC中断分组2：2位抢占优先级，2位响应优先级
    NVIC_InitStructure.NVIC_IRQChannel = TIM3_IRQn;  //全局中断
		//中断优先级NVIC设置	    
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 2;//抢占优先级2，低于外部中断优先级1
    NVIC_InitStructure.NVIC_IRQChannelSubPriority = 2;     //响应优先级2级
    NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE; //IRQ通道被使能
    NVIC_Init(&NVIC_InitStructure);
}


void Position_output(u32 PWM_arr, u32 PWM_psc, u32 PulseNum)//含开启PWM输出的语句
{
    TIM3_Slave_PulsenumInit(PulseNum);//装载周期值--脉冲数
    TIM_Cmd(TIM3, ENABLE);//使能定时器3
    TIM_ClearITPendingBit(TIM3,TIM_IT_Update);//清除更新中断请求
    TIM_ITConfig(TIM3,TIM_IT_Update,ENABLE);//使能指定的TIM3中断,允许更新中断
    TIM4_Master_PWMInit(PWM_arr, PWM_psc);//装载周期值--脉冲频率
    TIM_Cmd(TIM4, ENABLE);//使能定时器4		
		TIM4_CH2_flag=1;//定时器4通道2开启标志
}

/*定时器3中断*/
//达到指定脉冲数后中断停止PWM输出
void TIM3_IRQHandler(void) 
{ 
    if (TIM_GetITStatus(TIM3, TIM_IT_Update) != RESET)     // TIM_IT_CC1
    { 				
			if(Cycle_Num >= 1)//角度等于大于90度时，每次转90度中断一次，如果未达到期望角度，继续转动剩余角度
			{
				if(step_motor.Angle==0)//当设定角度值为90的整数倍时，最后一次执行完后中断结束PWM输出，不再回调MOTOR_Position函数
				{
					TIM_ClearITPendingBit(TIM3, TIM_IT_Update); // 清除中断标志位 
					TIM_CtrlPWMOutputs(TIM3, DISABLE);  //主输出使能
					TIM_Cmd(TIM4, DISABLE); // 关闭定时器 
					TIM_Cmd(TIM3, DISABLE); // 关闭定时器 
					TIM_ITConfig(TIM3, TIM_IT_Update, DISABLE);//关闭更新中断
				}
				else
				{
					MOTOR_Position(step_motor.Angle,step_motor.Speed);//Angle，Speed，继续调用角度控制函数，执行未执行完的剩余角度。
				}
				ANGLE_Timely+=(90*flag_DIR);//记录实时角度		//如果在这里产生外部中断，这里记录了90度，但实际上没有执行完90度		
			}
			if(Cycle_Num < 1)//角度小于90度时，执行完达到期望位置，中断结束PWM输出
			{
        TIM_ClearITPendingBit(TIM3, TIM_IT_Update); // 清除中断标志位 
        TIM_CtrlPWMOutputs(TIM3, DISABLE);  //主输出使能
        TIM_Cmd(TIM4, DISABLE); // 关闭定时器 
        TIM_Cmd(TIM3, DISABLE); // 关闭定时器 
        TIM_ITConfig(TIM3, TIM_IT_Update, DISABLE);//关闭更新中断
				ANGLE_Timely+=step_motor.Angle;//记录实时角度，此时的step_motor.Angle为小于90度的角度，带有正反转符号
			}
    } 
}


//void GetCurrentPulseNum(u32 CurrentPulse)
//{
//	CurrentPulse=TIM_GetCounter(TIM3);//获取当前的脉冲计数值
//}


//void TIM4_CH1_Close(void)//关闭定时器4PWM通道1
//{
//	TIM4_CH1_flag=0;//用于TIM4_Master_PWMInit(u32 PWM_arr, u32 PWM_psc)中判断是否使能通道1，避免下一次调用的时候重新使能通道1，及捕获寄存器的值重新赋值，导致通道1继续输出PWM
//	TIM_OC1PreloadConfig(TIM4, TIM_OCPreload_Disable); //通道2关闭使能
////	CurrentPulse_CH1=TIM_GetCounter(TIM3);//保存当前CH1的脉冲数，用于复位
//	TIM_SetCompare1(TIM4,step_motor.PWM_ARR-1);		/* 修改比较值控制占空比 */
//}

//void TIM4_CH2_Close(void)//关闭定时器4PWM通道2
//{
//	TIM4_CH2_flag=0;//用于TIM4_Master_PWMInit(u32 PWM_arr, u32 PWM_psc)中判断是否使能通道2，避免下一次调用的时候重新使能通道2，及捕获寄存器的值重新赋值，导致通道2继续输出PWM
//	TIM_OC2PreloadConfig(TIM4, TIM_OCPreload_Disable); //通道2关闭使能
////	CurrentPulse_CH2=TIM_GetCounter(TIM3);//保存当前CH2的脉冲数，用于复位
//	TIM_SetCompare2(TIM4,step_motor.PWM_ARR-1);		/* 修改比较值控制占空比 */	
//}

void Close_PWM(void)
{
	TIM4_CH2_flag=0;//用于TIM4_Master_PWMInit(u32 PWM_arr, u32 PWM_psc)中判断是否使能通道2，避免下一次调用的时候重新使能通道2，及捕获寄存器的值重新赋值，导致通道2继续输出PWM
	TIM_ClearITPendingBit(TIM3, TIM_IT_Update); // 清除中断标志位 
	TIM_CtrlPWMOutputs(TIM3, DISABLE);  //主输出使能
	TIM_Cmd(TIM4, DISABLE); // 关闭定时器 
	TIM_Cmd(TIM3, DISABLE); // 关闭定时器 
	TIM_ITConfig(TIM3, TIM_IT_Update, DISABLE);//关闭更新中断
}











