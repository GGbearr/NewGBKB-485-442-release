/*********************************************************
*Copyright (C), 2017, Shanghai Eastsoft Microelectronics Co., Ltd.
*文件名:  light.c
*作  者:  LJZ
*版  本:  V1.01
*日  期:  2017/06/29
*描  述:  背光模块程序
*备  注:  适用于HRSDK-GDB-8P506
          本软件仅供学习和演示使用，对用户直接引用代码所带来的风险或后果不承担任何法律责任。
**********************************************************/
#include "main.h"

unsigned char Light_State;
#define light_off  PORT_ClrBit(PORTD, PIN0); 
#define light_on   PORT_SetBit(PORTD, PIN0); 

void LightInit(void)
{
	
	/*
    GPIO_InitSettingType x;

    x.Signal = GPIO_Pin_Signal_Digital;
    x.Dir = GPIO_Direction_Output;
    x.Func = GPIO_Reuse_Func0;
    x.ODE = GPIO_ODE_Output_Disable;
    x.DS = GPIO_DS_Output_Strong;
    x.PUE = GPIO_PUE_Input_Disable;
    x.PDE = GPIO_PDE_Input_Disable;

    GPIO_Init(GPIO_Pin_B6,&x);
    GPIO_WriteBit(GPIO_Pin_B6, 1);
	*/
//	  PORT->PMD |=1 ;//PD00
//    PORT->PMCD &= ~(1);
//    PORT->PUD |= 1;
//	  Light_State=0;
	 PORT_Init( PORTD,PIN0,OUTPUT);//
	light_on;
}

void LightOn(void)
{
  static unsigned char discnt=0;//显示时间延长
	discnt++;
	if(discnt>20)
	{
			discnt=0;
		  Light_State=LIGHTIDLE;
	}
	else
	{
	
	  light_on;
	
	}
}

void LightAlarm(void)
{
  static unsigned char discnt=0;//显示时间延长
	discnt++;
	if(discnt%2)
	{
	  light_off;
	
	}
  else
	{
	  light_on;
	}	

}
void LightPowerReverseAlarm(void)
{
	static unsigned char discnt=0;//显示时间延长
	discnt++;
	if(discnt%4)
	{
	  light_off;
	
	}
  else
	{
	  light_on;
	}	




}
void LightProtess(void)
{
	switch(Light_State)
	{
		case LIGHTIDLE:          light_off;break;
		case LIGHTOPEN:          LightOn();break;
		case LIGHTFLICKLER:      LightAlarm();break;
		case LIGHTSLOWFLICKLER:  LightPowerReverseAlarm();break;
		
		default:              Light_State=LIGHTIDLE;break;
	}
}
