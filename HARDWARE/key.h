#ifndef __KEY_H
#define __KEY_H	 
#include "sys.h"
//////////////////////////////////////////////////////////////////////////////////	 
//本程序只供学习使用，未经作者许可，不得用于其它任何用途
//ALIENTEK战舰STM32开发板
//按键驱动代码	   
//正点原子@ALIENTEK
//技术论坛:www.openedv.com
//修改日期:2012/9/3
//版本：V1.0
//版权所有，盗版必究。
//Copyright(C) 广州市星翼电子科技有限公司 2009-2019
//All rights reserved									  
//////////////////////////////////////////////////////////////////////////////////   	 


//#define KEY0 PAin(0)  //PE0
//#define KEY1 PAin(1)	//PE1 
//#define KEY2 PAin(2)	//PE2

//#define KEY_START  GPIO_ReadInputDataBit(GPIOA,GPIO_Pin_0)//读取按键0
#define KEY_EXIT	  GPIO_ReadInputDataBit(GPIOB,GPIO_Pin_0)//读取按键1
//#define KEY_CH2	  GPIO_ReadInputDataBit(GPIOA,GPIO_Pin_2)//读取按键2

//#define KEY_Angle_Add	  GPIO_ReadInputDataBit(GPIOA,GPIO_Pin_5)//读取按键5
//#define KEY_Angle_Minus	  GPIO_ReadInputDataBit(GPIOA,GPIO_Pin_6)//读取按键6
 

//#define KEYStart_PRES 1	//KEY1按下
//#define KEYCH1_PRES 2	//KEY2按下
//#define KEYCH2_PRES 3	//KEY3按下
//#define KEYAngAdd_PRES 5	//KEY5按下
//#define KEYAngMinus_PRES 6	//KEY6按下



void KEY_Init(void);//IO初始化
u8 KEY_Scan(u8);  	//按键扫描函数	
u8 KEY_Scan_KEYAngle(u8 mode);
//void Matrix_ssKey_Pin_Init(void);
int KeyScan(void);
//int Matrix_Key_Scan(void);
#endif
