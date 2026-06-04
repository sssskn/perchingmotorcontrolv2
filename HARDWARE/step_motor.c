#include "step_motor.h"
#include "stm32f10x.h"

void step_motor_Init()//步进电机初始化，共阳
{
	GPIO_InitTypeDef GPIO_InitStructure;//GPIO初始化结构体

	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA,ENABLE);//使能GPIOA时钟
	
	GPIO_InitStructure.GPIO_Mode=GPIO_Mode_Out_PP;//推挽输出
	GPIO_InitStructure.GPIO_Pin=GPIO_Pin_5;//指定IO口
	GPIO_InitStructure.GPIO_Speed=GPIO_Speed_50MHz;	//设置速度
	GPIO_Init(GPIOA,&GPIO_InitStructure);//初始化PA5 ENA_Plus PAout(5);	有效是驱动器将自动切断电机绕组电流，电机处于自由状态
	
	GPIO_InitStructure.GPIO_Mode=GPIO_Mode_Out_PP;//推挽输出
	GPIO_InitStructure.GPIO_Pin=GPIO_Pin_7;//指定IO口
	GPIO_InitStructure.GPIO_Speed=GPIO_Speed_50MHz;	//设置速度
	GPIO_Init(GPIOA,&GPIO_InitStructure);//初始化PA7 DIR_Plus PAout(7);

	GPIO_SetBits(GPIOA,GPIO_Pin_5);//初始化设置高电平，脱机使能，对EAN-是无效电平
	GPIO_SetBits(GPIOA,GPIO_Pin_7);//初始化设置高电平
}

void  step_motor_DIR(u8 dir)//改变方向电平
{
	DIR_Plus=1;

}