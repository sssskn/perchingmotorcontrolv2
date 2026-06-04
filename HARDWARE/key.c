#include "stm32f10x.h"
#include "key.h"
#include "sys.h" 
#include "delay.h"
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
								    
//按键初始化函数
void KEY_Init(void) //IO初始化
{ 
 	GPIO_InitTypeDef GPIO_InitStructure;
 
 	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB,ENABLE);//使能PORTA,PORTE时钟

	GPIO_InitStructure.GPIO_Pin  = GPIO_Pin_0;//中断，KEY-CH0
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU; //设置成上拉输入，低电平触发
 	GPIO_Init(GPIOB, &GPIO_InitStructure);//初始化GPIOB.0
}
//按键处理函数
//返回按键值
//mode:0,不支持连续按;1,支持连续按;
//0，没有任何按键按下
//1，KEY0按下
//2，KEY1按下
//3，KEY2按下 
//注意此函数有响应优先级,KEY0>KEY1>KEY2>KEY3!!KEYAngAdd_PRES 4	//KEY3按下#define KEYAngMinus_PRES 5
//u8 KEY_Scan(u8 mode)
//{	 
//	static u8 key_up=1;//按键按松开标志
//	if(mode)key_up=1;  //支持连按		  
//	if(key_up&&(KEY_START==0))
//	{
//		delay_ms(10);//去抖动 
//		key_up=0;
//		if(KEY_START==0)return KEYStart_PRES;
//	}else if(KEY_START==1)key_up=1; 	    
// 	return 0;// 无按键按下
//}



//u8 KEY_Scan_KEYAngle(u8 mode)
//{	 
//	static u8 key_up=1;//按键按松开标志
//	if(mode)key_up=1;  //支持连按		  
//	if(key_up&&(KEY_Angle_Add==0 || KEY_Angle_Minus==0))
//	{
//		delay_ms(10);//去抖动 
//		key_up=0;
//		if(KEY_Angle_Add==0)return KEYAngAdd_PRES;
//		else if(KEY_Angle_Minus==0)return KEYAngMinus_PRES;
//	}else if(KEY_Angle_Add==1 && KEY_Angle_Minus==1)key_up=1; 	    
// 	return 0;// 无按键按下
//}


//矩阵键盘
void KEY1_Init(void)
{
   GPIO_InitTypeDef GPIO_InitStructure;
   RCC_APB2PeriphClockCmd (RCC_APB2Periph_GPIOA|RCC_APB2Periph_GPIOB,ENABLE);//使能GPIOA、B
	
   GPIO_InitStructure.GPIO_Mode=GPIO_Mode_IPU;//上拉输入  
   GPIO_InitStructure.GPIO_Pin=GPIO_Pin_15|GPIO_Pin_14|GPIO_Pin_13|GPIO_Pin_12;//列
   GPIO_Init(GPIOB,&GPIO_InitStructure); 
	
   GPIO_InitStructure.GPIO_Mode=GPIO_Mode_Out_PP;        //推挽输出
   GPIO_InitStructure.GPIO_Speed=GPIO_Speed_50MHz;      
   GPIO_InitStructure.GPIO_Pin=GPIO_Pin_11|GPIO_Pin_10|GPIO_Pin_9|GPIO_Pin_8;//行
   GPIO_Init(GPIOA,&GPIO_InitStructure);
	
   GPIO_ResetBits(GPIOA,GPIO_Pin_11|GPIO_Pin_10|GPIO_Pin_9|GPIO_Pin_8); //行输出低电平，扫描列
}

void KEY2_Init(void)
{
   GPIO_InitTypeDef GPIO_InitStructure;
   RCC_APB2PeriphClockCmd (RCC_APB2Periph_GPIOA,ENABLE);

	
   GPIO_InitStructure.GPIO_Mode=GPIO_Mode_Out_PP;        //推挽输出
   GPIO_InitStructure.GPIO_Speed=GPIO_Speed_50MHz;
   GPIO_InitStructure.GPIO_Pin=GPIO_Pin_15|GPIO_Pin_14|GPIO_Pin_13|GPIO_Pin_12;
   GPIO_Init(GPIOB,&GPIO_InitStructure);
	
   GPIO_SetBits(GPIOB,GPIO_Pin_15|GPIO_Pin_14|GPIO_Pin_13|GPIO_Pin_12);  //列输出高电平,扫描行
	
   GPIO_InitStructure.GPIO_Mode=GPIO_Mode_IPD;   //下拉输入
   GPIO_InitStructure.GPIO_Pin=GPIO_Pin_11|GPIO_Pin_10|GPIO_Pin_9|GPIO_Pin_8;
   GPIO_Init(GPIOA,&GPIO_InitStructure);	 
}
int KeyScan(void)
{
	int column=0,KeyValue=-10;
  KEY1_Init();    //行输入低电平，扫描列
	
	if(PBin(12)==0)
	{
		delay_ms(10);
		if(PBin(12)==0)
		{
			column=1;        //第一列
		}
	}
	if(PBin(13)==0)
	{
		delay_ms(10);
		if(PBin(13)==0)
		{
			column=2;        //第二列
		}
	}
	if(PBin(14)==0)
	{
		delay_ms(10);
		if(PBin(14)==0)
		{
			column=3;        //第三列
		}
	}
	if(PBin(15)==0)
	{
		delay_ms(10);
		if(PBin(15)==0)
		{
			column=4;        //第四列
		}
	}
	
	if(column==1)
	{	//第一列按下
		KEY2_Init();
		if(PAin(8)==1) //第一列第一行
		{
			KeyValue=1;					
		} 
		else if(PAin(9)==1) //第一列第二行
		{
			KeyValue=4;
		}
		else if(PAin(10)==1) //第一列第三行
		{
			KeyValue=7;
		}
		else if(PAin(11)==1) //第一列第四行
		{
			KeyValue=10;
		}
	}
	else if(column==2)
	{				//第二列按下
		KEY2_Init();
		if(PAin(8)==1)
		{
			KeyValue=2;
		}
		else if(PAin(9)==1)
		{
			KeyValue=5;
		}
		else if(PAin(10)==1)
		{
			KeyValue=8;
		}
		else if(PAin(11)==1)
		{
			KeyValue=0;
		}
	}
	else if(column==3)
	{				//第三列按下 
		KEY2_Init();				
		if(PAin(8)==1)
		{
			KeyValue=3;
		}
		else if(PAin(9)==1)
		{
			KeyValue=6;
		}
		else if(PAin(10)==1)
		{
			KeyValue=9;
		}
		else if(PAin(11)==1)
		{
			KeyValue=11;
		}
	}
	else if(column==4)
	{				//第四列按下
		KEY2_Init();
		if(PAin(8)==1)
		{
			KeyValue=-1;
		}
		else if(PAin(9)==1)
		{
			KeyValue=-2;
		}
		else if(PAin(10)==1)
		{
			KeyValue=-3;
		}
		else if(PAin(11)==1)
		{
			KeyValue=-4;
		}
	}
	int a=0;
	if((column==4)&&(PAin(8)==1||PAin(9)==1))
	{
		while((a<1)&&((PAin(8)==1)||(PAin(9)==1)))	 //检测按键松手检测
		{
//			delay_us(1);
			a++;
		}
	}
	else
	{
		while((a<100)&&((PAin(8)==1)||(PAin(9)==1)||(PAin(10)==1)||((PAin(11)==1))))	 //检测按键松手检测
		{
			delay_us(1000);
			a++;
		}
	}
	
  return KeyValue;
}

//int KeyScan(void)
//{
//	int column=0,KeyValue=-10;
//  KEY1_Init();    //行输入低电平，扫描列
//	
//	if(PAin(7)==0)
//	{
//		delay_ms(10);
//		if(PAin(7)==0)
//		{
//			column=1;        //第一列
//		}
//	}
//	if(PAin(6)==0)
//	{
//		delay_ms(10);
//		if(PAin(6)==0)
//		{
//			column=2;        //第二列
//		}
//	}
//	if(PAin(5)==0)
//	{
//		delay_ms(10);
//		if(PAin(5)==0)
//		{
//			column=3;        //第三列
//		}
//	}
//	if(PAin(4)==0)
//	{
//		delay_ms(10);
//		if(PAin(4)==0)
//		{
//			column=4;        //第四列
//		}
//	}
//	if(column!=0)
//	{
//		switch(column)
//		{
//			case(1):	//第一列按下
//					KEY2_Init(); 
//					if(PAin(3)==1) //第一列第一行
//					{
//						KeyValue=1;
//						break;   
//					} 
//					if(PAin(2)==1) //第一列第二行
//					{
//						KeyValue=4;
//						break;   
//					}
//					if(PAin(1)==1) //第一列第三行
//					{
//						KeyValue=5;
//						break;   
//					}
//					if(PAin(0)==1) //第一列第四行
//					{
//						KeyValue=10;
//						break;   
//					}
//			case(2):	//第二列按下
//					KEY2_Init(); 
//					if(PAin(3)==1)
//					{
//						KeyValue=2;
//						break;   
//					}
//					if(PAin(2)==1)
//					{
//						KeyValue=2;
//						break;  
//					}
//					if(PAin(1)==1)
//					{
//						KeyValue=8;
//						break; 
//					}
//					if(PAin(0)==1)
//					{
//						KeyValue=0;
//						break;  
//					}
//			case(3):  //第三列按下
//					KEY2_Init();    			           
//					if(PAin(3)==1)
//					{
//						KeyValue=3;
//						break;   
//					}
//					if(PAin(2)==1)
//					{
//						KeyValue=6;
//						break;   
//					}
//					if(PAin(1)==1)
//					{
//						KeyValue=9;
//						break;   
//					}
//					if(PAin(0)==1)
//					{
//						KeyValue=11;
//						break;   
//					}
//			case(4):	//第四列按下
//					KEY2_Init();             
//					if(PAin(3)==1)
//					{
//						KeyValue=-1;
//						break;  
//					}
//					if(PAin(2)==1)
//					{
//						KeyValue=-2;
//						break;   
//					}
//					if(PAin(1)==1)
//					{
//						KeyValue=-3;
//						break;   
//					}
//					if(PAin(0)==1)
//					{
//						KeyValue=-4;
//						break;   
//					}
//			default:KeyValue=-10;break; 			
//		}
//	}	
//   return KeyValue;
//}




