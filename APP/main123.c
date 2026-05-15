/**********************************************************************************************
*Copyright (C), 2015, Shanghai Eastsoft Microelectronics Co., Ltd
*文件名:  main.c
*作  者:  LJZ
*版  本:  V1.00
*日  期:  2018/4/26
*描  述:  工程模板
*备  注:  适用于HR8P286 
********************************************************************************************/
#include "main.h"


unsigned char Flag_4msEn;
volatile uint16_t PlusCount;
volatile uint16_t PulseCountBak;
volatile uint16_t PulseTimer;
uint16_t Power_PlusCount;
uint16_t PowerValue;
unsigned char PtMEM[MA_COUNT];
unsigned char Ptcard_Date[CARD_COUNT];
unsigned char flag_FirstPowerSupply;
unsigned char PtDec[4];
unsigned char Flag_PowerNot;
unsigned char flag_InsertingCard;

int32_t Remain;//带符号的剩余电量
uint32_t Total;//无符号的总用电量


static unsigned char count4ms;
static unsigned char count12ms;
static unsigned char count60ms;
static unsigned char count180ms;
static unsigned char count540ms;
static unsigned char count2s;
static unsigned char count10s;
static uint16_t  count_2m;

static unsigned char Flag_12msEn;
static unsigned char Flag_60msEn;
static unsigned char Flag_180msEn;
static unsigned char Flag_540msEn;
static unsigned char Flag_2sEn;
static unsigned char Flag_10sEn;
static unsigned char Flag_2minute;

extern unsigned char Lcdstate;
extern unsigned char ReadCardErrNo;
extern unsigned char Lcdstate;
extern uint32_t COPYPTMEM[];
extern unsigned char Light_State;
extern unsigned char Flag_POver;
void M_4msProcess(void)
{
	if(Flag_4msEn)
	{
		Flag_4msEn=0;
		Pulse_process();
		#ifdef __T5557__
    KaT5557Process();
    #else
    KaSle4442Process();
    #endif 
    Uart0Process();	
    HwProcess();		
		count4ms++;
		if(count4ms>=3)
		{
			count4ms=0;
			Flag_12msEn=1;
		}
		
	}
}

void M_12msProcess(void)
{
	if(Flag_12msEn)
	{
		Flag_12msEn=0;
		count12ms++;

		
		if(count12ms>=5)
		{
			count12ms=0;
			Flag_60msEn=1;
		}
	}
}
void M_60msProcess(void)
{
	if(Flag_60msEn)
	{
		Flag_60msEn=0;
		WDT_Clear();
		count60ms++;
		relay_process();
		if(count60ms>=3)
		{
			count60ms=0;
			Flag_180msEn=1;
		}
	}
}
void M_180msProcess(void)
{
	if(Flag_180msEn)
	{
		Flag_180msEn=0;
		count180ms++;
//    relay_process();
			DisplayProcess();
		if(count180ms>=3)
		{
			count180ms=0;
			Flag_540msEn=0x01;
		}
	}
}
void M_540msProcess(void)
{
	 if(Flag_540msEn)
	 {	
		 Flag_540msEn=0;
		 count540ms++;
//	DisplayProcess();
		 LightProtess();
		 BeepProtess();
			if(count540ms>=4)
			{
				count540ms=0;
				Flag_2sEn=1;
			}
	}
		
}
void M_2sProcess()
{
	if(Flag_2sEn)
	{
		Flag_2sEn=0;
		if(Light_State==LIGHTIDLE)
		{
				if(GPIO_ReadBit(GPIO_Pin_A29)==0)
				{
					 Light_State=LIGHTSLOWFLICKLER;		
				}
				else
				{
				
					 Light_State=LIGHTIDLE;	
				
				}
		}
		count2s++;
		if(count2s>=30)
		{
			count2s=0;
			Flag_2minute=1;
//			Flag_10sEn=1;
		}
	}
}
void M_10sProcess()
{
	if(Flag_10sEn)
	{
		Flag_10sEn=0;
		count10s++;
//		CheckPover();
		if(count10s>=2)
		{
			count10s=0;
			Flag_2minute=1;

		}
	}
}
void H_2MinutesProtess()
{
	if(Flag_2minute)
	{
		Flag_2minute=0;
		count_2m++;
		DriveRelay();
		if(count_2m>2)//540X2
		{
			count_2m=0;
		}
	}
}

int main(void)
{
   SystemInit();
	DeviceClockAllEnable();	
	Flag_PowerNot=0;
	Flag_POver=0;
	Power_PlusCount=0;
	PowerValue=0;
	PlusCount=0;
	PulseCountBak=0xffff;
//  WdtInit();
	#ifdef __SX__
  PortB1Init();
	#else
	PortB2Init();
	#endif	
	LCDInit();
	LightInit();
	BeepInit();
	Relay_PortInit();
	NotUserPinInit();
	T16N1Init();
	#ifdef __T5557__
  T5557Init();
  #else
  Sle4442_Init();	
  #endif 
	PortA29Init();
	RTCInit();
	EUARTInit();
	HwInit();
  LcdTest();
	CheckReadMem();
	if(flag_FirstPowerSupply!=1)
	{
		if(PtMEM[MA_LOCKTIME]==0x80)
		{		
		   Lcdstate=LCD_LOCKTIMEOUT;	
		
		}
		
		
		else if((PtMEM[MA_ALARMSTAT]&ASMASK_FORCEON)!=0)
		{
			 
			Lcdstate=LCD_FORCEON;
		
		}
		else if((PtMEM[MA_ALARMSTAT]&ASMASK_FORCEOFF)!=0)
		{
			 
			Lcdstate=LCD_FORCEOFF;
		
		}
		else
		{
			 Lcdstate=0;	
		}
	}
	
	Remain=GetRemain();
	Total=GetTE();

	while (1)
	{			 		
		  M_4msProcess();
			M_12msProcess();
			M_60msProcess();
 			M_180msProcess();
			M_540msProcess();
			M_2sProcess();
		  H_2MinutesProtess();
			
	}
}




