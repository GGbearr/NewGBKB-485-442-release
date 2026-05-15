/*********************************************************
*Copyright (C), 2017, Shanghai Eastsoft Microelectronics Co., Ltd.
*文件名:  beep.c
*作  者:  LJZ
*版  本:  V1.01
*日  期:  2017/06/29
*描  述:  背光模块程序
*备  注:  适用于HRSDK-GDB-8P506
          本软件仅供学习和演示使用，对用户直接引用代码所带来的风险或后果不承担任何法律责任。
**********************************************************/
#include "main.h"

unsigned char Beep_State;
#define beep_off  PORT_ClrBit(PORTA, PIN4); 
#define beep_on   PORT_SetBit(PORTA, PIN4); 


void delayFmq(unsigned int n)
{
	while(n--);
}

void BeepInit(void)
{
	/*
    GPIO_InitSettingType y;
    y.Signal = GPIO_Pin_Signal_Digital;
    y.Dir = GPIO_Direction_Output;
    y.Func = GPIO_Reuse_Func2;
    y.ODE = GPIO_ODE_Output_Disable;
    y.DS = GPIO_DS_Output_Normal;
    y.PUE = GPIO_PUE_Input_Disable;
    y.PDE = GPIO_PDE_Input_Disable;
    GPIO_Init(GPIO_Pin_B13, &y);                 //配置PB13蜂鸣器管脚输出
	*/
PORT_Init( PORTA,PIN4,OUTPUT);//BEEP
//   GPIO->BUZC.Word = 0x001f3f00;

}
void BeepSound(void)
{  /*
	  WDT_Restart();
   GPIO->BUZC.Word = 0x000f9f01;
	 delayFmq(0x2ffff);
	 GPIO->BUZC.Word = 0x000f9f00;
	 delayFmq(0x2ffff);
	  WDT_Restart();
	  GPIO->BUZC.Word = 0x000f9f01;
	 delayFmq(0x2ffff);
	 GPIO->BUZC.Word = 0x000f9f00;
   WDT_Restart();
	*/
	beep_on;
}

void BeepOn(void)
{
   BeepSound();
	 Beep_State=BEEPIDLE;
	
}
void BeepAlarm(void)
{
  static unsigned char discnt=0;//显示时间延长
	discnt++;
	if(discnt%2)
	{
	  
	
	}
  else
	{
	  BeepSound();
	}	

}

void BeepProtess(void)
{
	switch(Beep_State)
	{
		case BEEPIDLE:       beep_off;break;
		case BEEPOPEN:       BeepOn();break;
		case BEEPFLICKLER:   BeepAlarm();break;
		default:             Beep_State=BEEPIDLE;break;
	}
}

