/**********************************************************************************************
*Copyright (C), 2017, Shanghai Eastsoft Microelectronics Co., Ltd.
*文件名:  relay.c
*作  者:  LJZ
*版  本:  V1.01
*日  期:  2018/04/26
*描  述:  继电器驱动模块程序
*备  注:  适用于HRSDK-GDB-HR8P506
**********************************************************************************************/

#include "main.h"

#define relay_on     PORT_SetBit(PORTA,PIN5);PORT_ClrBit(PORTA,PIN6)
#define relay_off    PORT_ClrBit(PORTA,PIN5);PORT_SetBit(PORTA,PIN6)
#define relay_init   PORT_ClrBit(PORTA,PIN5);PORT_ClrBit(PORTA,PIN6)



unsigned char relaystate;//继电器状态
unsigned char JDQSTATE;
extern unsigned char PtMEM[];
extern int32_t Remain;//带符号的剩余电量
extern unsigned char Flag_POver;
extern unsigned char flag_disstate;
extern unsigned char Lcdstate;
extern unsigned char flag_FirstPowerSupply;
//extern volatile uint16_t PulseTimer;
void delayJdq(unsigned int n)
{
	while(n--);
}
void Relay_PortInit(void)
{

	PORT_Init( PORTA,PIN5,OUTPUT);//relay
	PORT_Init( PORTA,PIN6,OUTPUT);//relay
	  PORT_ClrBit(PORTA,PIN5);
   	PORT_ClrBit(PORTA,PIN6);
	  relaystate=0;
	  JDQSTATE=0;
}

void DriveRelay(void)
{
	if(JDQSTATE==JDQ_OFF)
	{
		relay_off;
		WDT_Restart();
	  delayJdq(0x21888);
		WDT_Restart();
		relay_init;
	}
	if(JDQSTATE==JDQ_ON)
	{
			relay_on;
		  WDT_Restart();
			delayJdq(0x21888);
		  WDT_Restart();
			relay_init;
		
	}

}
void ShutDownRelay(void)
{
	if(relaystate!=RELAYSTATE_OFF) NVIC_SystemReset();
	if(JDQSTATE!=JDQ_OFF)
	{
		relay_off;
		WDT_Restart();
	  delayJdq(0x21888);
		WDT_Restart();
		relay_init;
		JDQSTATE=JDQ_OFF;
		flag_disstate=LCD_JDQSTATOFF;
	}
	relaystate=RELAYSTATE_IDLE;

}
void TurnOnRelay(void)
{
	if(relaystate!=RELAYSTATE_ON) NVIC_SystemReset();
	if(JDQSTATE!=JDQ_ON)
	{
			relay_on;
		  WDT_Restart();
			delayJdq(0x21888);
		  WDT_Restart();
			relay_init;
			JDQSTATE=JDQ_ON;
		  flag_disstate=LCD_JDQSTATON;
//		  PulseTimer=0;	
	}
	relaystate=RELAYSTATE_IDLE;

}

#ifdef __POSTPAYMODE__
void DriverRelay(void)
{
	int own;
	static unsigned char  detect_180mscount;
	if(relaystate!=RELAYSTATE_IDLE) NVIC_SystemReset();
	own=PtMEM[MA_OWN]&0x7f;
	own*=10;
	own=-own;
	Remain=GetRemain();
	detect_180mscount++;
	if(detect_180mscount<2) {relaystate=RELAYSTATE_IDLE;return;}//720ms处理一次卡检测
	detect_180mscount=0;
 if(flag_FirstPowerSupply==1)                  //显示存储错误，只识别高清卡
		{
	      relaystate=RELAYSTATE_OFF;
		}	
	else if((PtMEM[MA_ALARMSTAT]&ASMASK_FORCEON)!=0)
	{
		relaystate=RELAYSTATE_ON;
	}
	else if((PtMEM[MA_ALARMSTAT]&ASMASK_FORCEOFF)!=0)
	{
		relaystate=RELAYSTATE_OFF;
		
	}
	else if(Flag_POver==1)
	{
		relaystate=RELAYSTATE_OFF;	
	}
	else
	{
		relaystate=RELAYSTATE_ON;	
	}
}

#else


void DriverRelay(void)
{
	int own;
	static unsigned char  detect_180mscount;
	if(relaystate!=RELAYSTATE_IDLE) NVIC_SystemReset();
	own=PtMEM[MA_OWN]&0x7f;
	own*=10;
	own=-own;
	Remain=GetRemain();
	detect_180mscount++;
	if(detect_180mscount<2) {relaystate=RELAYSTATE_IDLE;return;}//720ms处理一次卡检测
	detect_180mscount=0;
 if(flag_FirstPowerSupply==1)                  //显示存储错误，只识别高清卡
		{
	      relaystate=RELAYSTATE_OFF;
		}	
	else if((PtMEM[MA_ALARMSTAT]&ASMASK_FORCEON)!=0)
	{
		relaystate=RELAYSTATE_ON;
	}
	else if((PtMEM[MA_ALARMSTAT]&ASMASK_FORCEOFF)!=0)
	{
		relaystate=RELAYSTATE_OFF;
		
	}
	else if(Remain<=own)
	{
		
		relaystate=RELAYSTATE_OFF;
	}
	else if((IsClearMode()==TRUE)&&(Remain<=own))
	{
		relaystate=RELAYSTATE_OFF;
	}
	else if((PtMEM[MA_ALARMSTAT]&ASMASK_ALARMHAPPEN)!=0)
	{
		relaystate=RELAYSTATE_OFF;	
	}
	else if(Flag_POver==1)
	{
		relaystate=RELAYSTATE_OFF;	
	}
	else
	{
		relaystate=RELAYSTATE_ON;	
	}
}

#endif

void RelayTest()
{
	static unsigned char  detect_180mscount1,relay_count;
	if(relaystate!=RELAYSTATE_TEST) NVIC_SystemReset();
	detect_180mscount1++;
	if(detect_180mscount1<15) {relaystate=RELAYSTATE_TEST;return;}//720ms处理一次卡检测
	detect_180mscount1=0;
	relay_count++;		
	
	if(JDQSTATE==JDQ_OFF)
	{
		relay_on;
		WDT_Restart();
	  delayJdq(0x21888);
		WDT_Restart();
		relay_init;
		JDQSTATE=JDQ_ON;
		flag_disstate=LCD_JDQSTATON; 
	}

	else
	{
	
	  relay_off;
		WDT_Restart();
	  delayJdq(0x21888);
		WDT_Restart();
		relay_init;
		JDQSTATE=JDQ_OFF;
		flag_disstate=LCD_JDQSTATOFF; 
	}
	if(relay_count>=20)
	{
	  relay_count=0;
	  relaystate=RELAYSTATE_IDLE;
	  Lcdstate=LCD_IDLE;
	
	}

}
void relay_process(void)
{
	switch(relaystate)
	{
		case RELAYSTATE_IDLE:  DriverRelay(); break;
		case RELAYSTATE_ON:    TurnOnRelay(); break;
		case RELAYSTATE_OFF:   ShutDownRelay(); break;
		case RELAYSTATE_TEST:  RelayTest();break;
		default:				       NVIC_SystemReset();break; 
	}

}

