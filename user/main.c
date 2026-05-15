/***********************************************************************************************************************
* Copyright (C) . All rights reserved.
***********************************************************************************************************************/

/***********************************************************************************************************************
* File Name    : main.c
* Version      :  
* Device(s)    : BAT32G127
* Tool-Chain   : MDK(armcc)
* Description  : This file is a template.
* Creation Date: 2022/8/24
***********************************************************************************************************************/

/***********************************************************************************************************************
Macro Definitions
***********************************************************************************************************************/

/***********************************************************************************************************************
Includes
***********************************************************************************************************************/

#include "main.h"
/***********************************************************************************************************************
Global variables and functions
***********************************************************************************************************************/
volatile uint32_t g_ticks;
volatile unsigned char time,ptime;
unsigned char disp_buf[8] = {8, 8, 8, 8, 8, 8, 8, 8,};
char buf[128];
uint32_t Year=0x22,Month=0x01,Day=0x01,Week=0x01,Hour=0x00,Minute=0x00,Second=0x00; 

LCD_InitTypeDef LCD_InitStruct = {0};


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
unsigned char PtDecDp2[4];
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

unsigned char g_u8Met_Add[6];
unsigned char g_u8Com1Timer01;
unsigned short int g_u16Com1Lth01;
unsigned short int g_u16Com1Cnt01;
unsigned short int g_b1Com1Over01;
unsigned char  g_b1Com1Ing01;
unsigned char  g_u8Com1Buf01[301]; 
unsigned short int g_u16Com1Lth10;

uint16_t Voltage_sampling_value[10];//////////////////////////////////////////////////////////////////////////////////////////////////////////////////20230814
uint32_t flag_CheckLocktime;

extern unsigned char Lcdstate;
extern unsigned char ReadCardErrNo;
extern unsigned char Lcdstate;
extern uint32_t COPYPTMEM[];
extern unsigned char Light_State;
extern unsigned char Flag_POver;
uint16_t g_plusdp;
unsigned char g_ddjcflag;
void LVD_inint(void);
void LVD_chuli(void);
extern unsigned char Process_485(unsigned char *Pt485);
void M_4msProcess(void)
{
	if(Flag_4msEn)
	{
		Flag_4msEn=0;
		Pulse_process();
		LVD_chuli();//////////////////////////////////////////////////////////////////////////////////////////////////////////////////20230814
		count4ms++;
		if(g_b1Com1Over01>0x00)		
		{
			WDT_Restart();
			Process_485(g_u8Com1Buf01);//485
			WDT_Restart();	
			g_b1Com1Over01=0;
			memset(g_u8Com1Buf01,0,30);
		}	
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
		
		#ifdef __T5557__
    KaT5557Process();
    #else
    KaSle4442Process();
    #endif 
		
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
		WDT_Restart();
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
		 
//		 PlusCount=PlusCount+32;//////////////////一定得注释掉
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
//				if(PORT_GetBit(PORTD,PIN5)==0)
//				{
//					 Light_State=LIGHTSLOWFLICKLER;		
//				}
//				else
//				{
				
					 Light_State=LIGHTIDLE;	
				
//				}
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

/***********************************************************************************************************************
Macro definitions
***********************************************************************************************************************/
#define LED1_PIN 4
#define LED2_PIN 5

#define LCD_SEGA 0x01
#define LCD_SEGB 0x02
#define LCD_SEGC 0x04
#define LCD_SEGD 0x08
#define LCD_SEGE 0x80
#define LCD_SEGF 0x20
#define LCD_SEGG 0x40
#define LCD_SEGXY 0x00//消隐

uint8_t dig_table[]=
{
	
	/*
	  0x070d,           //0
    0x0600,           //1
    0x030E,           //2
    0x070A,           //3
    0x0603,						//4
    0x050B,						//5
    0x050F,    				//6
    0x0700,           //7
    0x070F,           //8 
    0x070B,           //9
	  0x0000,           //消隐
	  0x0707,           //A
	  0x040F,           //B
	  0x010D,           //C
	  0x060E,           //D
	  0x010F,           //E
	  0x0107,           //F
	  0x0607,           //H
	  0x060C,           //J
	  0x000D,           //L
	  0x0705,           //N
		0x040E,           //O
		0x0307,           //P
		0x0703,           //Q
		0x0006,           //R
		0x050B,						//S
		0x000F,						//T
		0x060D,						//U
		0x060B,						//Y
		0x0002						//-
	*/
	LCD_SEGA+LCD_SEGB+LCD_SEGC+LCD_SEGD+LCD_SEGE+LCD_SEGF,//0
	LCD_SEGB+LCD_SEGC,//1
	LCD_SEGA+LCD_SEGB+LCD_SEGD+LCD_SEGE+LCD_SEGG,//2
	LCD_SEGA+LCD_SEGB+LCD_SEGC+LCD_SEGD+LCD_SEGG,//3
	LCD_SEGB+LCD_SEGC+LCD_SEGF+LCD_SEGG,//4
	LCD_SEGA+LCD_SEGC+LCD_SEGD+LCD_SEGF+LCD_SEGG,//5
	LCD_SEGA+LCD_SEGC+LCD_SEGD+LCD_SEGE+LCD_SEGF+LCD_SEGG,//6
	LCD_SEGA+LCD_SEGB+LCD_SEGC,//7
	LCD_SEGA+LCD_SEGB+LCD_SEGC+LCD_SEGD+LCD_SEGE+LCD_SEGF+LCD_SEGG,//8
	LCD_SEGA+LCD_SEGB+LCD_SEGC+LCD_SEGD+LCD_SEGF+LCD_SEGG,//9
	LCD_SEGXY, //消隐
	LCD_SEGA+LCD_SEGB+LCD_SEGC+LCD_SEGE+LCD_SEGF+LCD_SEGG,//A
	LCD_SEGC+LCD_SEGD+LCD_SEGE+LCD_SEGF+LCD_SEGG,//B
	LCD_SEGA+LCD_SEGD+LCD_SEGE+LCD_SEGF,//C
	LCD_SEGB+LCD_SEGC+LCD_SEGD+LCD_SEGE+LCD_SEGG,//D
	LCD_SEGA+LCD_SEGD+LCD_SEGE+LCD_SEGF+LCD_SEGG,//E
	LCD_SEGA+LCD_SEGE+LCD_SEGF+LCD_SEGG,//F
	LCD_SEGB+LCD_SEGC+LCD_SEGE+LCD_SEGF+LCD_SEGG,           //H
	LCD_SEGB+LCD_SEGC+LCD_SEGD,           //J
	LCD_SEGE+LCD_SEGF+LCD_SEGD,           //L
	LCD_SEGA+LCD_SEGB+LCD_SEGC+LCD_SEGE+LCD_SEGF,           //N
  LCD_SEGA+LCD_SEGE+LCD_SEGF+LCD_SEGB+LCD_SEGC+LCD_SEGD,           //O
	LCD_SEGA+LCD_SEGB+LCD_SEGE+LCD_SEGF+LCD_SEGG,           //P
	LCD_SEGA+LCD_SEGB+LCD_SEGC+LCD_SEGF+LCD_SEGG,           //Q
	LCD_SEGE+LCD_SEGF+LCD_SEGG,           //R
	LCD_SEGA+LCD_SEGC+LCD_SEGD+LCD_SEGF+LCD_SEGG,						//S
	LCD_SEGD+LCD_SEGE+LCD_SEGF+LCD_SEGG,						//T
	LCD_SEGB+LCD_SEGC+LCD_SEGD+LCD_SEGE+LCD_SEGF,						//U
	LCD_SEGB+LCD_SEGE+LCD_SEGF+LCD_SEGG,						//Y
  LCD_SEGG						  //-
	
	
	
};
/***********************************************************************************************************************
* Function Name: Display_Clock
* @brief  This function display clock.
* @param  None
* @return None
***********************************************************************************************************************/
void Display_Clock(void)
{
	uint8_t u8temp1,u8temp2;
	
	RTC_Get_CounterValue(&date_time);

	u8temp1 = date_time.hour;
	u8temp2 = dig_table[u8temp1>>4];
	LCD->SEG15 = (u8temp2&0x0f);
	LCD->SEG16 = u8temp2>>4;
	u8temp2 = dig_table[u8temp1&0x0f];
	LCD->SEG13 = u8temp2&0x0f;
	LCD->SEG14 = u8temp2>>4;
			
	u8temp1 = date_time.min;
	u8temp2 = dig_table[u8temp1>>4];
	LCD->SEG11 = (u8temp2&0x0f);
	LCD->SEG12 = u8temp2>>4;
	u8temp2 = dig_table[u8temp1&0x0f];
	LCD->SEG9 = (u8temp2&0x0f);
	LCD->SEG10 = (u8temp2>>4);
	
		u8temp1 = date_time.sec;
	u8temp2 = dig_table[u8temp1>>4];
	LCD->SEG7 = (u8temp2&0x0f);
	LCD->SEG8 = u8temp2>>4;
	u8temp2 = dig_table[u8temp1&0x0f];
	LCD->SEG5 = (u8temp2&0x0f);
	LCD->SEG6 = (u8temp2>>4);
}

void delayMS(uint32_t n)
{
    g_ticks = n;
    while(g_ticks);
}
/***********************************************************************************************************************
main function
***********************************************************************************************************************/
int main()
{
    uint32_t msCnt; 	// count value of 1ms
    uint32_t i; 	// count value of 1ms
    uint8_t* pLcdseg;
    uint32_t stopdelay;
    
     CLK_Osc_Setting(OSC_PORT, OSC_PORT); /* OSC enable */
		 CLK_Fclk_Select(MAINCLK_FIH);
		 CGC->HOCODIV =0x01;
//-----------------------------------------------------------------------
// Systick setting 
//-----------------------------------------------------------------------
   // g_ticks = 1000; 	// 4ms
    SystemCoreClockUpdate();
    msCnt = SystemCoreClock / 250;
    SysTick_Config(msCnt);
		
//    UART1_Init(SystemCoreClock, 4800);
//	  UART2_Init(SystemCoreClock, 2400);
	  // delayMS(500);
//-----------------------------------------------------------------------
// RTC Constant Period Interrupt Demo (1 minute)
//-----------------------------------------------------------------------
    
    RTC_Init(RTC_FIL);
    RTC_Start();
    date_time.year  = Year;
    date_time.month = Month;
    date_time.week  = Week;
    date_time.day   = Day;
    date_time.hour  = Hour;
    date_time.min   = Minute;
    date_time.sec   = Second;
    RTC_Set_CounterValue(&date_time);
    RTC_Set_ConstPeriodInterruptOn(ONESEC);
//-----------------------------------------------------------------------
// LCD Initialize
//-----------------------------------------------------------------------
    LCD_InitStruct.mode = _80_LCD_VOLTAGE_MODE_CAPACITOR;
    LCD_InitStruct.clocksource = _05_LCD_CLOCK_FSUB_FIL_6;//_06_LCD_CLOCK_FSUB_FIL_7;
    LCD_InitStruct.pattern = _00_LCD_DISPLAY_PATTERN_A;
    LCD_InitStruct.waveform = _00_LCD_DISPLAY_WAVEFORM_A;
    LCD_InitStruct.displaymode = _0D_LCD_DISPLAY_MODE1;
    //LCD_InitStruct.boostvoltage = _05_LCD_BOOST_VOLTAGE_110V;
    LCD_InitStruct.segen0 = 0x00ff;
    LCD_InitStruct.segen1 = 0xfff0;
    LCD_InitStruct.segen2 = 0x0001;
    LCD_InitStruct.segen3 = 0x007f;

    LCD_Init(&LCD_InitStruct);
    LCD_Start();
		IT_Init(RTC_FIL, 100);
	  IT_Start();

//-----------------------------------------------------------------------
// INTP Initialize
//-----------------------------------------------------------------------		
/*			
    PORT->PMA = (1<<3) + (1<<13) + (1<<14);//SWD Port:PA13 PA14; KEY:PA03
    PORT->PMCA &= ~((1<<3) + (1<<LED1_PIN) + (1<<LED2_PIN));
    PORT->PUA |= 1<<3;
	*/
		PORT->INTP5PCFG=0x00;
    INTP_Init(1<<5, INTP_FALLING);
    INTP_Start(1<<5);	
		

	SystemInit();
	//DeviceClockAllEnable();	
	Flag_PowerNot=0;
	Flag_POver=0;
	Power_PlusCount=0;
	PowerValue=0;
	PlusCount=0;
	g_plusdp=0;
	g_ddjcflag=0;
	flag_CheckLocktime=0;
	PulseCountBak=0xffff;
//  WdtInit();
	#ifdef __SX__
  PortB1Init();
	#else
	PortB2Init();
	#endif	
	//LCDInit();
		LVD_inint();
	LightInit();
	BeepInit();
	Relay_PortInit();
	PORT_Init( PORTD,PIN4,OUTPUT);//485EN
  PORT_SetBit(PORTD, PIN4);
	UART1_Init(SystemCoreClock, 2400);
//	NotUserPinInit();
	//T16N1Init();
	#ifdef __T5557__
  T5557Init();
	
  #else
  Sle4442_Init();	
  #endif 
	PortA29Init();
	//RTCInit();
 // EUARTInit();
	//HwInit();
  LcdTest();
  ADC_Init();//ADC初始化//////////////////////////////////////////////////////////////////////////////////////////////////////////////////20230814
	
	/*
	ClearPtMEM(PtMEM,1);
	PtMEM[30]=0xA5;
  PtMEM[31]=0x5A;
	WriteMem_3BLOCK(PtMEM);
	*/
	CheckReadMem();
	if(GetRemainDecDp2(PtDecDp2)==ERROR)
	{   


       g_plusdp=0;
      PlusCount=0;		
			 // ReadCardErrNo=5;
			 // Lcdstate=LCD_MEMERR;
			//  flag_FirstPowerSupply=1;
		   // return (ERROR);
	}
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
		
			WDT_Restart();
		//	  WriteMem_3BLOCK(PtMEM);
				WDT_Restart();
		
    while(1)
    {
 
				WDT_Restart(); 
				M_4msProcess();
				M_12msProcess();
				M_60msProcess();
				M_180msProcess();
				M_540msProcess();
				M_2sProcess();
				H_2MinutesProtess();		
    }
}

/***********************************************************************************************************************
* Function Name: SysTick Handler
* Description  : Decreament the g_ticks value
* Arguments    : None
* Return Value : None
***********************************************************************************************************************/
void SysTick_Handler(void)
{
		power_measurement();
		Flag_4msEn=1;    //使能4ms事件处理
	if(g_b1Com1Ing01>0)//串口1通讯//
				{
					if(g_u8Com1Timer01>0x00){g_u8Com1Timer01--;}	
					if(g_u8Com1Timer01==0x00)
					{
						g_b1Com1Ing01=0;  
						g_b1Com1Over01=1;
						g_u16Com1Lth01=g_u16Com1Cnt01;//g_u16Com1Lth01通讯接收长度
						g_u16Com1Cnt01=0x00;			
					}		
				}
	
}

// void lvi_interrupt(void)
//{
//	unsigned char tempdp2[2];
//	
//	INTC_ClearPendingIRQ(LVI_IRQn);
//	
//	
//	tempdp2[0]=g_plusdp&0xff;
//	tempdp2[1]=g_plusdp>>8;
//	
//		PtDecDp2[0]=tempdp2[0];
//	  PtDecDp2[1]=tempdp2[1];
//		PtDecDp2[2]=~tempdp2[0];
//	  PtDecDp2[3]=~tempdp2[1];
//	WriteRemainDecDp2(PtDecDp2);
//	WDT_Restart();
//	
//	
//	
//}

//void IRQ00_Handler(void)
//{
//		if(INTC_GetPendingIRQ(LVI_IRQn))
//		{
//			lvi_interrupt();
//		}
//}
/*
void T16N2_IRQHandler(void)
{
  unsigned int  i;
	i++;
	if(i>10000)
	{
	i=0;
	}
}
*/

void LVD_inint(void)
{
	
   //PORT_Init( PORTB,PIN9,INPUT);//LVD//////////////////////////////////////////////////////////////////////////////////////////////////////////////////20230814
		
}
void LVD_chuli(void)
{
	unsigned char tempdp3[2];

		if(ADC_Converse(ADC_CHANNEL_25, 10, Voltage_sampling_value)>=0x0ad1)//////////////////////////////////////////////////////////////////////////////////////////////////////////////////20230814
    { 
			
				 g_ddjcflag=1;
		}
    if(ADC_Converse(ADC_CHANNEL_25, 10, Voltage_sampling_value)<0x09ee)//////////////////////////////////////////////////////////////////////////////////////////////////////////////////20230814
    {   
       if(g_ddjcflag==1)
			 {

			  if(flag_FirstPowerSupply==1)
		  	{ 
					 return;
				}
			 else
					{
						g_ddjcflag=0;
						CalCrcForPage(PtMEM);
						WriteMem_3BLOCK(PtMEM);
						WDT_Restart();
							
				
						tempdp3[0]=PlusCount&0xff;
						tempdp3[1]=PlusCount>>8;

						PtDecDp2[0]=tempdp3[0];
						PtDecDp2[1]=tempdp3[1];
						PtDecDp2[2]=~tempdp3[0];
						PtDecDp2[3]=~tempdp3[1];
						WriteRemainDecDp2(PtDecDp2);
						WDT_Restart();
					}
	
    }
	}	
		
}
