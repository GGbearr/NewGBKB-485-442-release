 /*************************************************************************************************
*Copyright (C), 2017, Shanghai Eastsoft Microelectronics Co., Ltd.
*文件名:  T5557_Card.h
*作  者:  LJZ
*版  本:  V1.01
*日  期:  2018/04/26
*描  述:  T5557_Card模块程序
*备  注:  适用于HRSDK-GDB-HR8P506
          本软件仅供学习和演示使用，对用户直接引用代码所带来的风险或后果不承担任何法律责任。
*****************************************************************************************************/

#include "main.h"
extern unsigned char time,ptime;
//#define TIME16N2_ON  T16Nx_Enable(T16N2)
//#define TIME16N2_OFF T16Nx_Disable(T16N2)
#define TIME16N2_ON   TM8_Channel_Start(TM8_CHANNEL_0)
#define TIME16N2_OFF  TM8_Channel_Stop(TM8_CHANNEL_0)

#define IDENTIFY1   0x00      
#define IDENTIFY2   0x08 
#define IDENTIFY3   0x80 
#define IDENTIFY4   0xD8


/*************IC卡引脚位定义**************************/ 
/*
#define IO_OUT    Sle4442_CardIoPortInit(OUTPUT)//数据接口输出
#define IO_IN     Sle4442_CardIoPortInit(INPUT)//数据接口为输入状态
#define IO_OUT_1  PORT_SetBit(PORTD,PIN1) //数据接口输出高
#define IO_OUT_0  PORT_ClrBit(PORTD,PIN1) //数据接口输出低
#define IO_IN_V   PORT_GetBit(PORTD,PIN1)//数据接口的值

#define CARD_POWER_1  PORT_ClrBit(PORTC,PIN14)//卡供电
#define CARD_POWER_0  PORT_SetBit(PORTC,PIN14)//卡下电

#define RST_1  PORT_SetBit(PORTC,PIN13)//复位高
#define RST_0  PORT_ClrBit(PORTC,PIN13)//复位低

#define CLK_1  PORT_SetBit(PORTC,PIN0)//时钟高
#define CLK_0  PORT_ClrBit(PORTC,PIN0)//时钟低

#define SW_IN_V  PORT_GetBit(PORTC,PIN1)//开关检测
*/

//#define TESTCOUNT	0
unsigned char KaT5557State;
unsigned char ReadCardErrNo;
//unsigned char Flag_drawcard;
unsigned char T5557card_type;
unsigned char flag_disstate;


unsigned char password_ch[5]={0x00,0x4b,0x44,0x43,0x48};//计算密码用
//T5557卡里面的内容
unsigned char T5557_Block0[4];
unsigned char T5557_Block1[4];
unsigned char T5557_Block2[4];
unsigned char T5557_Block3[4];
unsigned char T5557_Block4[4];
unsigned char T5557_Block5[4];
unsigned char T5557_Block6[4];
unsigned char CopyT5557_Block2[4];//用于显示阶梯购水金额，因为在卡回写后，原购卡金额将被累计改写。
static unsigned char detect_4mscount=0;

unsigned char pr_count;
unsigned char TESTFLAG[]={0XAA,0XAA,0XAA,0XAA};

extern unsigned char flag_InsertingCard;
extern int32_t Remain;//带符号的剩余电量
extern uint32_t Total;//无符号的总用电量
extern unsigned char PtMEM[];
extern unsigned char Ptcard_Date[];
extern unsigned char PtDec[];
extern unsigned char PtDecDp2[];

extern unsigned char Remain_L;//剩余电量实时低字节值
extern unsigned char Lcdstate;
extern unsigned char relaystate;//继电器状态
extern unsigned char JDQSTATE;
extern unsigned char Flag_POver;
extern unsigned char flag_FirstPowerSupply;
extern unsigned char Light_State;
extern unsigned char Beep_State;
extern unsigned char discnt;
extern unsigned char screen;
extern unsigned char discnt1;
extern uint16_t g_plusdp;////////////////////////////////////////////////////////////////////////////////////////////////////////20230814


void T5557_125K_OnOff(unsigned char bit)
{
	if(bit==1)
	{
	
	//	T16Nx_Enable(T16N0);
		TM8_Channel_Start(TM8_CHANNEL_5);
	
	}
	else if(bit==0)
	{
	TM8_Channel_Stop(TM8_CHANNEL_5);
//		T16Nx_Disable(T16N0);
	
	}

}
void KaMT5557PortInit()
{
	/*
	  GPIO_InitSettingType w;
	  w.Signal = GPIO_Pin_Signal_Digital;
    w.Dir = GPIO_Direction_Input;
    w.Func = GPIO_Reuse_Func0;
    w.ODE = GPIO_ODE_Output_Disable;
    w.PUE = GPIO_PUE_Input_Enable;
    w.PDE = GPIO_PDE_Input_Disable;
    GPIO_Init(GPIO_Pin_B9, &w);
	
	*/
	
	PORT_Init( PORTC,PIN1,INPUT);
}

void KaMT5557VaribleInit()
{
	unsigned char i;
	KaT5557State=0;	
	T5557card_type=0;
	for(i=0;i<4;i++) {T5557_Block1[i]=0x00;}
}

void TM16N2_Init_x_2us(unsigned char x)
{
	uint16_t i;
	i=x*32;
	TIME16N2_OFF;
	//T16Nx_SetCNT0(T16N2,0);                             //设置T16N2初始值为0
	//T16Nx_SetMAT0(T16N2,i);                             //设置T16N2MAT0值为0
	//T16Nx_ClearITPendingBit(T16N2,T16Nx_IT_MAT0);       //清除中断标志位

	TM8_IntervalTimer(TM8_CHANNEL_0, i);
	//	INTC_ClearPendingIRQ(TM00_IRQn);
	TIME16N2_ON;
}
void TM16N2_Init_x_1us(unsigned char x)
{
	uint16_t i;
	i=x*16;
	TIME16N2_OFF;
	//T16Nx_SetCNT0(T16N2,0);                             //设置T16N2初始值为0
	//T16Nx_SetMAT0(T16N2,i);                             //设置T16N2MAT0值为0
	//T16Nx_ClearITPendingBit(T16N2,T16Nx_IT_MAT0);       //清除中断标志位

	TM8_IntervalTimer(TM8_CHANNEL_0, i);
	//	INTC_ClearPendingIRQ(TM00_IRQn);
	TIME16N2_ON;
}
void TM16N2_Init_x_4us(unsigned char x)
{
	uint16_t i;
	i=x*64;
	TIME16N2_OFF;
	//T16Nx_SetMAT0(T16N2,i);                             //设置T16N2MAT0值为0
	//T16Nx_SetCNT0(T16N2,0);                             //设置T16N2初始值为0

	//T16Nx_ClearITPendingBit(T16N2,T16Nx_IT_MAT0);       //清除中断标志位
	TM8_IntervalTimer(TM8_CHANNEL_0, i);
	//	INTC_ClearPendingIRQ(TM01_IRQn);
	TIME16N2_ON;

}
void TM16N2_Init_x_8us(unsigned char x)
{
	uint16_t i;
	i=x*128;
	TIME16N2_OFF;
	//T16Nx_SetMAT0(T16N2,i);                             //设置T16N2MAT0值为0
	//T16Nx_SetCNT0(T16N2,0);                             //设置T16N2初始值为0

	//T16Nx_ClearITPendingBit(T16N2,T16Nx_IT_MAT0);       //清除中断标志位
	TM8_IntervalTimer(TM8_CHANNEL_0, i);
	//	INTC_ClearPendingIRQ(TM01_IRQn);
	TIME16N2_ON;
}
void TM16N2_Init_1ms()
{
	TIME16N2_OFF;
	//T16Nx_SetCNT0(T16N2,0);                             //设置T16N2初始值为0
	//T16Nx_SetMAT0(T16N2,8000);                             //设置T16N2MAT0值为0
	//T16Nx_ClearITPendingBit(T16N2,T16Nx_IT_MAT0);       //清除中断标志位
	
	TM8_IntervalTimer(TM8_CHANNEL_0, 16000);
	//INTC_ClearPendingIRQ(TM01_IRQn);
	TIME16N2_ON;
}

void TM16N2_Init_10ms()
{
	unsigned char i=0;
	unsigned char j;
  TM16N2_Init_1ms();
	while(1)
	{
		//beep_on;
	
		
		
		
		if(INTC_GetPendingIRQ(TM00_IRQn) != RESET)
		{
			//beep_off;
	
			//T16Nx_ClearITPendingBit(T16N2,T16Nx_IT_MAT0);
			INTC_ClearPendingIRQ(TM00_IRQn);
	
			i++;
			if(i>=10) break;
		}
	
	}
	TIME16N2_OFF;
}

void T5557Init(void)
{
 
	
	T16N0Init();
	KaMT5557PortInit();
	Timer_16N2Init();
	KaMT5557VaribleInit();
	T5557_125K_OnOff(1);
	TM16N2_Init_10ms();
	TM16N2_Init_10ms();
	
}

unsigned char T5557_Detect()
{
	 unsigned char i,flag;
	 for(i=0;i<5;i++)
	{
		flag=ReadBlock(T5557_Block0,0,0,password_ch);//读取块0
		if(flag) break;
	}
	if(flag==1)
	{
	  if ((T5557_Block0[0] == IDENTIFY1) && (T5557_Block0[1] == IDENTIFY2) &&   
        (T5557_Block0[2] == IDENTIFY3) && (T5557_Block0[3] == IDENTIFY4))   
    {      
        return 1;           //复位值正确,返回复位成功   
    }   
    else   
    {   
        return 0;           //复位值错误,返回复位失败   
    }     

	}
	else
	{
	
	     return 0;           //复位值错误,返回复位失败   
	
	}

}



void SendStartGap()
{
	  T5557_125K_OnOff(0);
	  TM16N2_Init_x_4us(56);
//	  GPIO_WriteBit(GPIO_Pin_B3, 0); 
	  while(INTC_GetPendingIRQ(TM00_IRQn) == RESET);
//	  GPIO_WriteBit(GPIO_Pin_B3, 1); 
	  T5557_125K_OnOff(1);
}
void SendWriteGap()
{
	T5557_125K_OnOff(0);
	TM16N2_Init_x_2us(69);
	while(INTC_GetPendingIRQ(TM00_IRQn) == RESET);
	T5557_125K_OnOff(1);
}
void Send1Bit(unsigned char b)
{
  	if(b!=0)
	{
    TM16N2_Init_x_4us(105);
		while(INTC_GetPendingIRQ(TM00_IRQn) == RESET);
	}
	else
	{
		TM16N2_Init_x_2us(66);
		while(INTC_GetPendingIRQ(TM00_IRQn) == RESET);
	}
	SendWriteGap();
}
void SendAddr(unsigned char addr)
{
	Send1Bit((addr>>2)&0x01);
	Send1Bit((addr>>1)&0x01);
	Send1Bit(addr&0x01);
}
void Send1Byte(unsigned char b)
{
	Send1Bit(b&0x80);
	Send1Bit(b&0x40);
	Send1Bit(b&0x20);
	Send1Bit(b&0x10);
	Send1Bit(b&0x08);
	Send1Bit(b&0x04);
	Send1Bit(b&0x02);
	Send1Bit(b&0x01);
}
unsigned char DetectST(unsigned char count)
{
 
	while(1)
	{

		
xxjj:	
		
		if(count--==0)
		{
			__NOP();
			return(0);
		}
		
		TM16N2_Init_x_4us(64);
		
		while(PORT_GetBit(PORTC,PIN1)==0)
		{
			if(INTC_GetPendingIRQ(TM00_IRQn) != RESET)
			  goto xxjj;
		}
		TM16N2_Init_x_4us(64);
		while(PORT_GetBit(PORTC,PIN1)>0)
		{
			if(INTC_GetPendingIRQ(TM00_IRQn) != RESET)
			  goto xxjj;
		}
		TM16N2_Init_x_4us(91);
		while(PORT_GetBit(PORTC,PIN1)==0)
		{
			//if(T16Nx_GetFlagStatus(T16N2,T16Nx_IT_MAT0 ) == SET)
			if(INTC_GetPendingIRQ(TM00_IRQn)  != RESET)
			{
			  	return(1);
			}
		}
	}

}
unsigned char Read32bitOnce(unsigned char *pr,unsigned char dk_time)
{
	uint32_t lng=0;
	unsigned char i;
	uint16_t laststat;
	//unsigned char qqqq=0;
//	GPIO_WriteBit(GPIO_Pin_B3, 1);
//	GPIO_WriteBit(GPIO_Pin_B3, 0);
	if(DetectST(36)==ERROR)
	{
		 __NOP();
		 return(ERROR);
	}

//	GPIO_WriteBit(GPIO_Pin_B3, 1);
	TM16N2_Init_x_2us(80);
	while(PORT_GetBit(PORTC,PIN1)==0)
	{
		if(INTC_GetPendingIRQ(TM00_IRQn)  != RESET)
		  return(ERROR);
	}	
//  GPIO_WriteBit(GPIO_Pin_B3, 0);	
	TM16N2_Init_x_2us(85);
	while(PORT_GetBit(PORTC,PIN1)>0)
	{
		  if(INTC_GetPendingIRQ(TM00_IRQn)  != RESET)
		  return(ERROR);
	}	
//	 GPIO_WriteBit(GPIO_Pin_B3, 1);	
 	TM16N2_Init_x_1us(dk_time); //时间不对
	
	while(INTC_GetPendingIRQ(TM00_IRQn)  == RESET){}
		INTC_ClearPendingIRQ(TM00_IRQn);
//  	GPIO_WriteBit(GPIO_Pin_B3, 0);	
  	TM16N2_Init_x_2us(64);

	for(i=0;i<32;i++)
	{
	  	lng<<=1;
		pr_count++;
		
		while(INTC_GetPendingIRQ(TM00_IRQn) == RESET);
			INTC_ClearPendingIRQ(TM00_IRQn);
		laststat=PORT_GetBit(PORTC,PIN1);
//		GPIO_WriteBit(GPIO_Pin_B3, 1);
		if(laststat!=PORT_GetBit(PORTC,PIN1))
		  return(ERROR);
		if(laststat!=PORT_GetBit(PORTC,PIN1))
		  return(ERROR);
		if(laststat!=PORT_GetBit(PORTC,PIN1))
		  return(ERROR);
		if(laststat!=PORT_GetBit(PORTC,PIN1))
		  return(ERROR);
//   GPIO_WriteBit(GPIO_Pin_B3, 0);

		
		while(INTC_GetPendingIRQ(TM00_IRQn)== RESET);
			INTC_ClearPendingIRQ(TM00_IRQn);
//	  GPIO_WriteBit(GPIO_Pin_B3, 1); 		
		if(laststat==PORT_GetBit(PORTC,PIN1))
		  return(ERROR);
		if(laststat==PORT_GetBit(PORTC,PIN1))
		  return(ERROR);
		if(laststat==PORT_GetBit(PORTC,PIN1))
		  return(ERROR);
		if(laststat==PORT_GetBit(PORTC,PIN1))
		  return(ERROR);
//   GPIO_WriteBit(GPIO_Pin_B3, 0);
		if(laststat==0)lng+=1;
	}
	while(INTC_GetPendingIRQ(TM00_IRQn) == RESET);
		INTC_ClearPendingIRQ(TM00_IRQn);
	if(PORT_GetBit(PORTC,PIN1)!=0)
	{
	  return(ERROR);
	}

	while(INTC_GetPendingIRQ(TM00_IRQn) == RESET);
		INTC_ClearPendingIRQ(TM00_IRQn);
	if(PORT_GetBit(PORTC,PIN1)==0)
	  return(ERROR);	
	while(PORT_GetBit(PORTC,PIN1)!=0)
	{
		if(INTC_GetPendingIRQ(TM00_IRQn) != RESET)
		  return(ERROR);
	}

	TM16N2_Init_x_4us(75);
	while(INTC_GetPendingIRQ(TM00_IRQn) == RESET)
	{
	  if(PORT_GetBit(PORTC,PIN1)!=0)
		return(ERROR);
	}
	pr[0]=(lng>>24);
	pr[1]=(lng>>16)&0xff;
	pr[2]=(lng>>8)&0xff;
	pr[3]=lng&0xff;
	ptime=dk_time;
	return(1);
}
unsigned char Read32bit(unsigned char *pr)
{
	//unsigned char i=2;
	unsigned char ret;
	//unsigned char time;
	//while(i--!=0)
	//{
		WDT_Restart();
	for(time=120;time<=125;time++)
		{
		ret=Read32bitOnce(pr,time);
			
		if(ret==1)return(1);
		}
	//}
	return(ERROR);
	
	
	
/*	
	
	unsigned char i=3;
	while(i--!=0)
	{
		pr_count = 0;
		if(Read32bitOnce(pr)==1)return(1);
//		WDT_Restart();
	}
	return(ERROR);
*/
}
unsigned char ReadBlock(unsigned char *pcar,unsigned char page,unsigned char addr,const unsigned char *password)
{
//	GPIO_WriteBit(GPIO_Pin_B3, 0); 
	SendStartGap();
//	GPIO_WriteBit(GPIO_Pin_B3, 1); 
	Send1Bit(1);
//	GPIO_WriteBit(GPIO_Pin_B3, 0); 
	Send1Bit(page);
//	GPIO_WriteBit(GPIO_Pin_B3, 1); 	
	if(password[0]==0)
	{
		Send1Byte(password[1]);
		Send1Byte(password[2]);
		Send1Byte(password[3]);
		Send1Byte(password[4]);
	}
	Send1Bit(0);
	SendAddr(addr);
	TM16N2_Init_x_4us(75);
	while(INTC_GetPendingIRQ(TM00_IRQn) == RESET);
	TM16N2_Init_x_4us(75);
	while(INTC_GetPendingIRQ(TM00_IRQn) == RESET);
	TM16N2_Init_10ms();
  WDT_Restart();
	
	
	if(Read32bit(pcar)==ERROR) return(ERROR);
	
	
	WDT_Restart();
	return(1);
}

/*
unsigned char IsPEqu(unsigned char *pe,unsigned char *pecard,unsigned char n)
{
	unsigned char i;
	for(i=0;i<n;i++)
	{
		if(pe[i]!=pecard[i]) return(0); //比对卡中数据块的前3字节
	}
	return(1);
}
*/
//unsigned char IsPEqu(unsigned char *left,unsigned char *right,unsigned char count)
//{
//	unsigned char i;
//	for(i=0;i<count;i++)
//	{
//		if(left[i]!=right[i])
//		{
//			if(left[i]>right[i])return(LEFTBIG);
//			else return(RIGHTBIG);
//		}
//	}
//	return(LREQU);
//}


unsigned char WriteBlockOnce(unsigned char *pcard,unsigned char page,unsigned char addr,const unsigned char *password)
{
	unsigned char pr[4],ret;
  SendStartGap();
	Send1Bit(1);
	Send1Bit(page);
	if(password[0]==0)
	{
		Send1Byte(password[1]);
		Send1Byte(password[2]);
		Send1Byte(password[3]);
		Send1Byte(password[4]);
	}
	WDT_Restart();
	Send1Bit(0);
	Send1Byte(pcard[0]);
	Send1Byte(pcard[1]);
	Send1Byte(pcard[2]);
	Send1Byte(pcard[3]);
	SendAddr(addr);
	TM16N2_Init_x_4us(75);
	while(INTC_GetPendingIRQ(TM00_IRQn)== RESET);
	TM16N2_Init_x_4us(75);
	while(INTC_GetPendingIRQ(TM00_IRQn) == RESET);
	TM16N2_Init_10ms();
		WDT_Restart();
	ret=Read32bit(pr);
	if(ret==0) return(ret);
	
	if(IsPEqu(pr,pcard,4)!=LREQU)return(T5557_ERR_WRITEVERYFAIL);
	return(SUCCESS);
}

unsigned char WriteBlock(unsigned char *pcard,unsigned char page,unsigned char addr,const unsigned char *password)
{
	unsigned char i=10;
	unsigned char ret=0;
	while(i--!=0)
	{
		 ret=WriteBlockOnce(pcard,page,addr,password);
		 if(ret==SUCCESS)return(SUCCESS); 
		 	WDT_Restart();
	}
	WDT_Restart();
	return(ret);
}

unsigned char CipherTextCompare(unsigned char Cycle_Times,unsigned char *ReadCardBlock)
{
	  unsigned char i,j;
	  unsigned char Data_Buffer[32];
	  unsigned char Ciphertext;
	  unsigned char BufferL;
	  unsigned char BufferH;
	  uint16_t  Buffer;
	  Buffer = 0xffff;
	  for(i=0;i<Cycle_Times;i++)
	  {
		Data_Buffer[i]=ReadCardBlock[i];
	  }
	  for(i=0;i<Cycle_Times;i++)
	  {
	     BufferH = (unsigned char)((Buffer>>8)&0xff);
	     BufferL = (unsigned char)(Buffer&0xff);
	     BufferL ^= Data_Buffer[i];
	     Buffer = BufferH;
	     Buffer <<= 8;
	     Buffer |= BufferL;
	     for(j=0;j<8;j++)
	     {  
			Buffer = Buffer >> 1;
			if(Buffer&0x0001)
		 	{
		    	Buffer ^= 0x0a001;
		 	}
	     } 
	  }  
	  BufferH = (unsigned char)((Buffer>>8)&0xff);
	  BufferL = (unsigned char)(Buffer&0xff);
	  Ciphertext = (unsigned char)(BufferH^BufferL);
	  //Ciphertext &= 0x7f;
	  Ciphertext &= 0xff;
	  return Ciphertext; 	
}
unsigned char ChongZhiCipherTextCompare(unsigned char Cycle_Times,unsigned char *ReadCardBlock)
{
	  unsigned char i,j;
	  unsigned char Data_Buffer[32];
	  unsigned char Ciphertext;
	  unsigned char BufferL;
	  unsigned char BufferH;
	  uint16_t  Buffer;
	  Buffer = 0xffff;
	  for(i=0;i<Cycle_Times;i++)
	  {
		Data_Buffer[i]=ReadCardBlock[i];
	  }
	  for(i=0;i<Cycle_Times;i++)
	  {
	     BufferH = (unsigned char)((Buffer>>8)&0xff);
	     BufferL = (unsigned char)(Buffer&0xff);
	     BufferL ^= Data_Buffer[i];
	     Buffer = BufferH;
	     Buffer <<= 8;
	     Buffer |= BufferL;
	     for(j=0;j<8;j++)
	     {  
			Buffer = Buffer >> 1;
			if(Buffer&0x0001)
		 	{
		    	Buffer ^= 0x0a001;
		 	}
	     } 
	  }  
	  BufferH = (unsigned char)((Buffer>>8)&0xff);
	  BufferL = (unsigned char)(Buffer&0xff);
	  Ciphertext = (unsigned char)(BufferH^BufferL);
	  Ciphertext &= 0x7f;
	  return Ciphertext; 	
}
void T5557_DetectDeal(void)
{
	unsigned char flag=0;
//	unsigned char i;
//	static unsigned char detect_count1=0;
	if(KaT5557State!=T5557IDLE) NVIC_SystemReset();
	T5557_125K_OnOff(0);
	T16N0Init();
  TIME16N2_OFF;
	detect_4mscount++;
	if(detect_4mscount<50) {KaT5557State=T5557IDLE;return;}//160ms处理一次卡检测
	detect_4mscount=0;
			WDT_Restart();
	flag_InsertingCard=0;
	flag=T5557_Detect();
					WDT_Restart();
			if(flag){	KaT5557State=T5557READ;flag_InsertingCard=1;Light_State=LIGHTOPEN;}
		else    {	KaT5557State=T5557IDLE;flag_InsertingCard=0;}
				
				

}

void T5557XiaoDouDeal(void)
{
	unsigned char flag=0;
////	unsigned char i;
//	unsigned char flag_count=0;
	if(KaT5557State!=T5557XIAODOUSTA) NVIC_SystemReset();
	detect_4mscount++;
	if(detect_4mscount>15)
	{
		detect_4mscount=0;
		flag=T5557_Detect();
		if(flag){	KaT5557State=T5557READ;flag_InsertingCard=1;Light_State=LIGHTOPEN;}
		else    {	KaT5557State=T5557IDLE;flag_InsertingCard=0;}
	}
}

void Read5557(void)
{
	unsigned char i,flag;
	if(KaT5557State!=T5557READ) NVIC_SystemReset();
//	ReadCardErrNo=0;
	Lcd_ClearAll();
  ReadMem_3BLOCK(PtMEM);
	T5557_Block1[1]=0;T5557_Block1[2]=0;T5557_Block1[3]=0;
	for(i=0;i<24;i++)
	{
	
	  Ptcard_Date[i]=0;
	
	}
	for(i=0;i<4;i++)
	{
	
	  T5557_Block2[i]=0;
	
	}
	for(i=0;i<4;i++)
	{
	
	  T5557_Block3[i]=0;
	
	}
	for(i=0;i<4;i++)
	{
	
	  T5557_Block4[i]=0;
	
	}
	for(i=0;i<4;i++)
	{
	
	  T5557_Block5[i]=0;
	
	}
		for(i=0;i<4;i++)
	{
	
	  T5557_Block6[i]=0;
	
	}
	
	
	for(i=0;i<5;i++)
	{
		flag=ReadBlock(T5557_Block1,0,1,password_ch);//读取块1
		if(flag) break;
		if(i==4) {KaT5557State=T5557IDLE;ReadCardErrNo=READ1AREA_ERR;Lcdstate=LCD_CARDERR;return;}//显示读卡失败
	}
			WDT_Restart();

	for(i=0;i<5;i++)
	{
		flag=ReadBlock(T5557_Block2,0,2,password_ch);//读取块2-为电表，不读取
		if(flag) break;
		if(i==4) {KaT5557State=T5557IDLE;ReadCardErrNo=READ2AREA_ERR;Lcdstate=LCD_CARDERR;return;}//显示读卡失败
	}
			WDT_Restart();
	
	T5557card_type=CARDBZ_TYPE; //提取卡类型标志
	if((T5557card_type==SETPARACARD)||(T5557card_type==EXCHANGECARD)||(T5557card_type==SETPARACARD)||(T5557card_type==SETOWNCARD)||(T5557card_type==SETFORCECARD)||(T5557card_type==SETCOLSECARD)||(T5557card_type==SETLOCKCARD))
	{
	
			for(i=0;i<5;i++)
			{
				flag=ReadBlock(T5557_Block3,0,3,password_ch);//读取块3
				if(flag) break;
				if(i==4) {KaT5557State=T5557IDLE;ReadCardErrNo=READ3AREA_ERR;Lcdstate=LCD_CARDERR;return;}//显示读卡失败
			}
					WDT_Restart();
	}
	if((T5557card_type==EXCHANGECARD)||(T5557card_type==SETPARACARD)||(T5557card_type==SETOWNCARD)||(T5557card_type==SETFORCECARD)||(T5557card_type==SETCOLSECARD)||(T5557card_type==SETLOCKCARD))
	{
	
			for(i=0;i<5;i++)
			{
				flag=ReadBlock(T5557_Block4,0,4,password_ch);//读取块4
				if(flag) break;
				if(i==4) {KaT5557State=T5557IDLE;ReadCardErrNo=READ4AREA_ERR;Lcdstate=LCD_CARDERR;return;}//显示读卡失败
			}
					WDT_Restart();
			for(i=0;i<5;i++)
			{
				flag=ReadBlock(T5557_Block5,0,5,password_ch);//读取块5
				if(flag) break;
				if(i==4) {KaT5557State=T5557IDLE;ReadCardErrNo=READ5AREA_ERR;Lcdstate=LCD_CARDERR;return;}//显示读卡失败
			}
					WDT_Restart();
			for(i=0;i<5;i++)
			{
				flag=ReadBlock(T5557_Block6,0,6,password_ch);//读取块6
				if(flag) break;
				if(i==4) {KaT5557State=T5557IDLE;ReadCardErrNo=READ6AREA_ERR;return;}//显示读卡失败
			}
				WDT_Restart();
	}
	
	for(i=0;i<4;i++)
	{
			Ptcard_Date[i]=T5557_Block1[i];		
	}
	for(i=4;i<8;i++)
	{
			Ptcard_Date[i]=T5557_Block2[i-4];		
	}
	for(i=8;i<12;i++)
	{
			Ptcard_Date[i]=T5557_Block3[i-8];		
	}
	for(i=12;i<16;i++)
	{
			Ptcard_Date[i]=T5557_Block4[i-12];		
	}
	for(i=16;i<20;i++)
	{
			Ptcard_Date[i]=T5557_Block5[i-16];		
	}
	for(i=20;i<24;i++)
	{
			Ptcard_Date[i]=T5557_Block6[i-20];		
	}
	
	
	
	KaT5557State=T5557FENXI;
}


unsigned char WriteCardMem(unsigned char *p,unsigned char staddr,unsigned char count)
{
	unsigned char stblock;
	unsigned char endblock;
	unsigned char i;
	unsigned char ret;
	stblock=(unsigned char)(staddr/4);
	endblock=(unsigned char)((staddr+count-1)/4);
	for(i=stblock;i<=endblock;i++)
	{
				WDT_Restart();
		ret=WriteBlock(p+i*4,0,(unsigned char)(i+1),password_ch);
		if(ret!=SUCCESS)return(ret);
	}
	return(SUCCESS);
}

unsigned char CheckCode(unsigned char *p,unsigned char count)
{
	uint16_t crc16;
	crc16=CalCrc16(p,(unsigned char)(count-1));
	crc16=(crc16>>8)^(crc16&0xff);
	crc16&=0x7f;
	if(crc16!=(p[count-1]&0x7f))return(ERROR);
	return(SUCCESS);
	
}
#ifdef __OEM__
unsigned char CheckCode_NOT(unsigned char *p,unsigned char count)
{
	uint16_t crc16;
	crc16=CalCrc16(p,(unsigned char)(count-1));
	crc16=(crc16>>8)^(crc16&0xff);
	crc16=~crc16;
	crc16&=0x7f;
	if(crc16!=(p[count-1]&0x7f))return(ERROR);
	return(SUCCESS);
	
}
#endif

unsigned char IsTestMode(void)
{
	if(PtMEM[MA_DEPT]!=0XAA)return(ERROR);	
	if(PtMEM[MA_DEPT+1]!=0XAA)return(ERROR);	
	if(PtMEM[MA_DEPT+2]!=0XAA)return(ERROR);
	return(SUCCESS);
}

unsigned char IsClearMode(void)
{
	if(PtMEM[MA_DEPT]!=0X00)return(ERROR);	
	if(PtMEM[MA_DEPT+1]!=0X00)return(ERROR);	
	if(PtMEM[MA_DEPT+2]!=0X00)return(ERROR);
	return(SUCCESS);
}

unsigned char UserCardFenXi(unsigned char *ptcard)
{
	int32_t lng;
	uint32_t lng1;
	int rm;
	if(PtMEM[MA_LOCKTIME]==0x80)       return(CARDSTAT_LOCK);	//电表现在为锁表状态，错误返回
	
	#ifdef __OEM__																							//贴牌厂家
	if(CheckCode_NOT(ptcard,8)==ERROR) return(CARDSTAT_CODEERR); //卡密文不对。
	#else
	if(CheckCode(ptcard,8)==ERROR)     return(CARDSTAT_CODEERR);
	#endif 
	Remain=GetRemain();
	if(IsTestMode()==SUCCESS)           //电表为调试状态
	{
		if((ptcard[CU_PASS]&0X80)!=0)return(CARDSTAT_ILLEGAL);
		if(ptcard[CU_BUYCOUNT]!=1)return(CARDSTAT_ILLEGAL);
		ClearPtMEM(PtMEM,1);																			
		PtMEM[MA_DEPT]=ptcard[CU_DEPT];                         
		PtMEM[MA_USER]=ptcard[CU_USER];
		PtMEM[MA_USER+1]=ptcard[CU_USER+1];
		Remain=0;																							 
		Total=0;
		PtDec[2]=0x00;
		PtDec[3]=0xff;
	}
	if(IsClearMode()==SUCCESS)	       //电表为清零状态       
	{
		PtMEM[MA_DEPT]=ptcard[CU_DEPT];											
		PtMEM[MA_USER]=ptcard[CU_USER];                      //把限定功率/报警值/赊欠值为默认
		PtMEM[MA_USER+1]=ptcard[CU_USER+1];	
		PtMEM[MA_ALARM]=AL_DEFAULT;
//	  PtMEM[MA_POWER]=PL_DEFAULT;
	  PtMEM[MA_OWN]=ON_DEFAULT;
	}
	if(IsPEqu(ptcard+CU_DEPT,PtMEM+MA_DEPT,3)!=LREQU)return(CARDSTAT_NMBERR); // 电表存储的单位号区域与卡内的单位号区域是否一致
	
	if(PtMEM[MA_LOCKTIME]==0x80)return(CARDSTAT_LOCK);
	if((unsigned char)(PtMEM[MA_BUYCOUNT]+1)==ptcard[CU_BUYCOUNT])            
	{
		if((ptcard[CU_PASS]&0X80)!=0)return(CARDSTAT_MONEYGETED);             
		lng=Pt2ToInt(ptcard+CU_BUY);																					 
		if(lng>50000)return(CARDSTAT_MONEYLIMERR);                             
		lng*=10;																															
		lng+=Remain;																												
		if(lng>500000)return(CARDSTAT_MONEYLIMERR);                          
		rm=(int)(((uint32_t)(lng))/0x100);
		IntToPt2(rm,PtMEM+MA_REMAIN);
		
		rm=(int)(((uint32_t)(lng))%0x100);
		
		PtDec[0]=(unsigned char)rm;
		PtDec[1]=(unsigned char)(~PtDec[0]);
		WriteRemainDec(PtDec);
		
//		Remain_L=(unsigned char)rm;
//		PtMEM[MA_REMAIN_L]=Remain_L;
//		WriteRemainDec(Remain_L);			
  			WDT_Restart();
		PtMEM[MA_BUYCOUNT]=ptcard[CU_BUYCOUNT];                            
		lng1=Pt3Toint32_t(PtMEM+MA_BUY);																			
		if(lng1>0xffffff)
		{
			lng1=0;
			int32_tToPt3(lng1,PtMEM+MA_BUY);			
		}		
		lng=Pt3Toint32_t(PtMEM+MA_BUY);																			//购买电量
		lng+=Pt2ToInt(ptcard+CU_BUY);							
		int32_tToPt3(lng,PtMEM+MA_BUY);																			//总购电量。
		PtMEM[MA_ALARMSTAT]&=(unsigned char)(~ASMASK_ALARMHAPPEN);
		PtMEM[MA_ALARMSTAT]&=(unsigned char)(~ASMASK_SLALARMHAPPEN);      
		PtMEM[MA_ALARMSTAT]|=ASMASK_USERCARD;
		if((PtMEM[MA_OWN]&0X80)==0)PtMEM[MA_OWN]=0;
				WDT_Restart();
		CalCrcForPage(PtMEM);                                           //算ptmem校验值
		WriteMem_3BLOCK(PtMEM);
  			WDT_Restart();
		ptcard[CU_PASS]|=0X80;
		WriteCardMem(ptcard,CU_PASS,1);
		
		return(CARDSTAT_OK);
	}
	else if((PtMEM[MA_BUYCOUNT])==ptcard[CU_BUYCOUNT])
	{
		ptcard[CU_PASS]|=0X80;
		WriteCardMem(ptcard,CU_PASS,1);
				WDT_Restart();
		return(CARDSTAT_MONEYGETED);
	}
	else
	{
		return(CARDSTAT_BUYCOUNTERR);	
	}
}
unsigned char UserCard(unsigned char *pcard)
{
	unsigned char ret;
	ret=UserCardFenXi(pcard);
	switch(ret)
	{
		case CARDSTAT_OK:             Lcdstate=LCD_BUY; Flag_POver=0;Beep_State=BEEPOPEN; break;
		
		case CARDSTAT_MONEYGETED:     Lcdstate=LCD_BUY0; Flag_POver=0;Beep_State=BEEPOPEN; break;

		default:                      ReadCardErrNo=ret; Lcdstate=LCD_USERCARDERR;break;
	
	}
	 
	KaT5557State=T5557WAIT;
	relaystate=RELAYSTATE_IDLE;
	return(ret);
}

unsigned char TestCardPro(unsigned char *ptcard)
{
	int32_t lng;
	int rm;
	if(PtMEM[MA_LOCKTIME]==0x80)return(CARDSTAT_LOCK);	                      //锁表
	if(CheckCode(ptcard,8)==ERROR)return(CARDSTAT_CODEERR);                   //核对卡的密文
	
	if(IsPEqu(ptcard+CU_DEPT,TESTFLAG,3)!=LREQU) return(CARDSTAT_NMBERR);     //核对调试卡区域与用户号
	
	if(ptcard[CU_BUYCOUNT]!=0)return(CARDSTAT_BUYCOUNTERR);                   //调试卡购电次数一直为0，否则购电次数错误
	
	if(((IsClearMode()==ERROR)&&(IsTestMode()==ERROR))||(PtMEM[MA_ALARMSTAT]&ASMASK_USERCARD)!=0)return(CARDSTAT_NMBERR); //电表已过开户，卡类型错误
	
	if((PtMEM[MA_ALARMSTAT]&ASMASK_USERCARD)==0) 															//若一直没有开过户，则有次数限制
	{
		if((PtMEM[MA_ALARMSTAT]&ASMASK_TESTCOUNT)>=TESTCOUNT)return(CARDSTAT_ILLEGAL);
		PtMEM[MA_ALARMSTAT]++;
	}

	#ifdef __TESTCARDADD__ //调试卡电量连加
	Remain=GetRemain();
	#else
	ClearPtMEM(PtMEM,1);    //清除存储的所有数据，默认值添加
	Remain=0;
	#endif
	PtMEM[MA_DEPT]=0XAA;
	PtMEM[MA_USER]=0XAA;
	PtMEM[MA_USER+1]=0XAA;	
	if((PtMEM[MA_OWN]&0X80)==0)PtMEM[MA_OWN]=0;
	lng=Pt2ToInt(ptcard+CU_BUY);
	lng*=10;
	lng+=Remain;
	if(lng>TestCardlimit)return(CARDSTAT_MONEYLIMERR);	//500000 把这个限额由500000改为250如果超过调试卡就报CS-08
	rm=(int)(((uint32_t)(lng))/0x100);
	IntToPt2(rm,PtMEM+MA_REMAIN);
		
	rm=(int)(((uint32_t)(lng))%0x100);
	PtDec[0]=(unsigned char)rm;
	PtDec[1]=(unsigned char)(~PtDec[0]);
	WriteRemainDec(PtDec);	
//	Remain_L=(unsigned char)(rm);
//	PtMEM[MA_REMAIN_L]=Remain_L;

	#ifdef __TESTCARDADD__
	lng=Pt3Toint32_t(PtMEM+MA_BUY);//总购买的电量累加
	#else
	lng=0;                      //总购买量一直是当前的购买量
	#endif
	lng+=Pt2ToInt(ptcard+CU_BUY);
	int32_tToPt3(lng,PtMEM+MA_BUY);
	
			WDT_Restart();
	CalCrcForPage(PtMEM);      //计算存储的CRC
	WriteMem_3BLOCK(PtMEM);   
  		WDT_Restart();
	return(CARDSTAT_OK);
}

unsigned char TestCard(unsigned char *ptcard)
{
	unsigned char ret;
	ret=TestCardPro(ptcard);
	if(ret==CARDSTAT_OK)
	{
		 Lcdstate=LCD_BUY;
		 Beep_State=BEEPOPEN;
	}
	else
	{
		
		ReadCardErrNo=ret; 
		Lcdstate=LCD_TESTCARDERR;
	}

	KaT5557State=T5557WAIT;
	relaystate=RELAYSTATE_IDLE;
	return(ret);
}

unsigned char ClearCardPro(unsigned char *ptcard)
{
	if(PtMEM[MA_LOCKTIME]==0x80)return(CARDSTAT_LOCK);	       //锁表
	if(CheckCode(ptcard,3)==ERROR)return(CARDSTAT_CODEERR);
	if(ptcard[1]==0)
	{
		 ClearPtMEM(PtMEM,1);
	}
	else                                                     //用户清零卡
	{
		if((IsTestMode()==ERROR)&&(IsClearMode()==ERROR))
		{
			if(ptcard[1]!=PtMEM[MA_DEPT])return(CARDSTAT_NMBERR);
		}
		if(IsTestMode()==TRUE)  ClearPtMEM(PtMEM,1);
		else   ClearPtMEM(PtMEM,0);
	}
//	ClearPtMEM(PtMEM,1);
	Remain=0;
	Total=0;
//	Pover_Timer=0;
    Flag_POver=0;
//	FEEDDOG
//	R_FDL_Erase(0);
//	R_FDL_Erase(1);
//	R_FDL_Erase(2);
//	R_FDL_Erase(3);
	
	/*
	IAP_PageErase(BLOCK0_addr);
	IAP_PageErase(BLOCK1_addr);
	IAP_PageErase(BLOCK2_addr);
	IAP_PageErase(BLOCK3_addr);
	PtDec[0]=0;
	PtDec[1]=0XFF;
//	if(flag_userclear==1)                     //如果是用户清零卡，总用电量不清零。
//	{

//	}
//	else
//	{
//		PtDec[2]=0;
//		PtDec[3]=0XFF;
//	}
	WriteRemainDec(PtDec);
	WDT_Restart();
	
	*/
	
	
	
	WDT_Restart();
		EraseSector(BLOCK0_addr);
		EraseSector(BLOCK0_addr+512);
		EraseSector(BLOCK1_addr);
		EraseSector(BLOCK1_addr+512);
		EraseSector(BLOCK2_addr);
		EraseSector(BLOCK2_addr+512);
		EraseSector(BLOCK3_addr);
		EraseSector(BLOCK3_addr+512);
		EraseSector(BLOCK4_addr);
		EraseSector(BLOCK4_addr+512);
	PtDec[0]=0;
	PtDec[1]=0xff;
	PtDec[2]=0;
	PtDec[3]=0xff;
	WriteRemainDec(PtDec);
	WDT_Restart();
	  
		g_plusdp=0;////////////////////////////////////////////////////////////////////////////////////////////////////////20230814
		PtDecDp2[0]=0;
	  PtDecDp2[1]=0;
		PtDecDp2[2]=0xff;
	  PtDecDp2[3]=0xff;
	WriteRemainDecDp2(PtDecDp2);
	WDT_Restart();
	CalCrcForPage(PtMEM);
	WriteMem_3BLOCK(PtMEM);
		WDT_Restart();
//	ErrFlag=0;
	return(CARDSTAT_OK);
	

	
}
unsigned char ClearCard(unsigned char *ptcard)
{
	unsigned char ret;
	ret=ClearCardPro(ptcard);
	if(ret==CARDSTAT_OK)
	{
    flag_FirstPowerSupply=0;
		Lcdstate=LCD_CLEARCARD;
		Beep_State=BEEPOPEN;
		
	}
	else
	{
		ReadCardErrNo=ret;
    Lcdstate=LCD_CLEARCARDERR;
	}
	KaT5557State=T5557WAIT;
	relaystate=RELAYSTATE_IDLE;
	return(ret);
}
unsigned char CheckCardPro(unsigned char *ptcard)
{
	unsigned char ret;
	ClearP(ptcard+3,21);           //清除卡内数据
	ptcard[CC_SN]=0XB0;
	ptcard[CC_DEPT1]=PtMEM[MA_DEPT];
	ptcard[CC_USER]=PtMEM[MA_USER];
	ptcard[CC_USER+1]=PtMEM[MA_USER+1];
	ptcard[CC_ALARM]=PtMEM[MA_ALARM];
	ptcard[CC_POWER]=PtMEM[MA_POWER];
	ptcard[CC_OWN]=PtMEM[MA_OWN];
	ptcard[CC_BUYCOUNT]=PtMEM[MA_BUYCOUNT];
	int32_tToPt3(GetRemain(),ptcard+CC_REMAIN);
	PtCopy(PtMEM+MA_BUY,ptcard+CC_BUY,0,3);
	ptcard[CC_LOCK]=PtMEM[MA_LOCKTIME];
	ptcard[CC_SLALARM]=PtMEM[MA_SLALARM];
	ptcard[CC_CRC]=CalPtCrc(ptcard+CC_SN,20);
	ret=WriteCardMem(ptcard,0,24);
	if(ret==SUCCESS)return(CARDSTAT_OK);
			WDT_Restart();
	return(0x20+ret);
}

unsigned char CheckCard(unsigned char *ptcard)
{
	unsigned char ret;
	ret=CheckCardPro(ptcard);
	if(ret==CARDSTAT_OK)
	{
		Lcdstate=LCD_CHECKCARD;
		Beep_State=BEEPOPEN;
		
	}
	else
	{
		ReadCardErrNo=ret;
    Lcdstate=LCD_CHECKCARDERR;
	}
	KaT5557State=T5557WAIT;
	relaystate=RELAYSTATE_IDLE;
	return(ret);
}

unsigned char ReadChangeCardPro(unsigned char *ptcard)
{
	int32_t remain;
	if(CalPtCrc(ptcard+CC_SN,20)!=ptcard[CC_CRC])return(CARDSTAT_CODEERR);
	if(ptcard[CC_SN]!=0XB0)return(CARDSTAT_ILLEGAL);//数据未提取
	PtMEM[MA_DEPT]=ptcard[CC_DEPT1];
	PtMEM[MA_USER]=ptcard[CC_USER];
	PtMEM[MA_USER+1]=ptcard[CC_USER+1];
	PtMEM[MA_ALARM]=ptcard[CC_ALARM];
	PtMEM[MA_POWER]=ptcard[CC_POWER];
	PtMEM[MA_OWN]=ptcard[CC_OWN];
	PtMEM[MA_BUYCOUNT]=ptcard[CC_BUYCOUNT];
	PtMEM[MA_LOCKTIME]=ptcard[CC_LOCK];
	PtMEM[MA_SLALARM]=ptcard[CC_SLALARM];
	remain=Pt3Toint32_t(ptcard+CC_REMAIN);
	remain&=0xffffff;
	IntToPt2((int)(remain/0x100),PtMEM+MA_REMAIN);
	PtDec[0]=(unsigned char)(remain%0x100);
	PtDec[1]=(unsigned char)(~PtDec[0]); 
//	Remain_L=(unsigned char)(remain%0x100);
//	PtMEM[MA_REMAIN_L]=Remain_L;
  		WDT_Restart();
	PtCopy(ptcard+CC_BUY,PtMEM+MA_BUY,0,3);	
	Write_TotalPtmem(remain);//写入总购电量	
	WriteRemainDec(PtDec);
			WDT_Restart();
	CalCrcForPage(PtMEM);
	WriteMem_3BLOCK(PtMEM);
 		WDT_Restart();
	ptcard[CC_SN]=0;
	WriteCardMem(ptcard,CC_SN,1);
	return(CARDSTAT_OK);
}
unsigned char ChangeCardPro(unsigned char *ptcard)
{
	unsigned char ret;
	if(PtMEM[MA_LOCKTIME]==0x80)return(CARDSTAT_LOCK);	       //锁表
	if(CheckCode(ptcard,3)==ERROR)return(CARDSTAT_CODEERR);
	if((IsClearMode()==SUCCESS)||(IsTestMode()==SUCCESS))      //直接把卡内的数据写入表内
	{
		return(ReadChangeCardPro(ptcard));
	}
	else//提取开户表的数据并清零
	{
		if((PtMEM[MA_DEPT]!=ptcard[CC_DEPT0])&&(ptcard[CC_DEPT0]!=0))return(CARDSTAT_NMBERR);// 表开户但是区域号为零，错误
		if(ptcard[CC_SN]!=0)return(CARDSTAT_ILLEGAL);      //换表卡已写入数据，又插入另一个开户表内。错误
		ret=CheckCardPro(ptcard);
		if(ret==CARDSTAT_OK)
		{
			Flag_POver=0;
//			R_FDL_Erase(0);
//			R_FDL_Erase(1);
//			R_FDL_Erase(2);
//			R_FDL_Erase(3);
			/*
		 IAP_PageErase(BLOCK0_addr);
	   IAP_PageErase(BLOCK1_addr);
	   IAP_PageErase(BLOCK2_addr);
	   IAP_PageErase(BLOCK3_addr);
			PtDec[0]=0;
			PtDec[1]=0xff;
			PtDec[2]=0;
			PtDec[3]=0xff;
			WriteRemainDec(PtDec);
			WDT_Restart();
			
			*/
			
			
			
WDT_Restart();
		EraseSector(BLOCK0_addr);
		EraseSector(BLOCK0_addr+512);
		EraseSector(BLOCK1_addr);
			EraseSector(BLOCK1_addr+512);
		EraseSector(BLOCK2_addr);
			EraseSector(BLOCK2_addr+512);
		EraseSector(BLOCK3_addr);
			EraseSector(BLOCK3_addr+512);
		EraseSector(BLOCK4_addr);
			EraseSector(BLOCK4_addr+512);
	PtDec[0]=0;
	PtDec[1]=0xff;
	WriteRemainDec(PtDec);
	WDT_Restart();
	
		PtDecDp2[0]=0;
	  PtDecDp2[1]=0;
		PtDecDp2[2]=0xff;
	  PtDecDp2[3]=0xff;
	WriteRemainDecDp2(PtDecDp2);
	WDT_Restart();
	CalCrcForPage(PtMEM);
	WriteMem_3BLOCK(PtMEM);
		WDT_Restart();	
		}
		return(ret);
	}
}
unsigned char ChangeCard(unsigned char *ptcard)
{
	unsigned char ret;
	ret=ChangeCardPro(ptcard);
	if(ret==CARDSTAT_OK)
	{
			Lcdstate=LCD_CHANGCARD;
		  Beep_State=BEEPOPEN;
	}
	else
	{
		ReadCardErrNo=ret;
    Lcdstate=LCD_CHANGCARDERR;
	}
	KaT5557State=T5557WAIT;
	relaystate=RELAYSTATE_IDLE;
	return(ret);	
}
unsigned char RelayTestCardPro(unsigned char *ptcard)
{
	if(CheckCode(ptcard,3)==ERROR)return(CARDSTAT_CODEERR);
	if((IsTestMode()==FALSE)&&(IsClearMode()==FALSE))
	{
		if((PtMEM[MA_DEPT]!=ptcard[CC_DEPT0])&&(ptcard[CC_DEPT0]!=0))return(CARDSTAT_NMBERR);
	}
	return(CARDSTAT_OK);
}
unsigned char RelayTestCard(unsigned char *ptcard)
{
	unsigned char ret;
	ret=RelayTestCardPro(ptcard);
	if(ret==CARDSTAT_OK)
	{
		
			  relaystate=RELAYSTATE_TEST;			  
		    Lcdstate=LCD_JDQCARD;
		    Beep_State=BEEPOPEN;
  }
	else
	{
	   		ReadCardErrNo=ret;
        Lcdstate=LCD_JDQCARDERR;
	}
 KaT5557State=T5557WAIT;
	return(ret);
}
unsigned char ParaCardPro(unsigned char *ptcard)
{
	if(PtMEM[MA_LOCKTIME]==0x80)return(CARDSTAT_LOCK);	
	if(CheckCode(ptcard,3)==ERROR)return(CARDSTAT_CODEERR);
	if(CalPtCrc(ptcard+CP_SN,20)!=ptcard[CP_CRC])return(CARDSTAT_CODEERR);
	if((IsTestMode()==FALSE)&&(IsClearMode()==FALSE))
	{
		if((PtMEM[MA_DEPT]!=ptcard[CC_DEPT0])&&(ptcard[CC_DEPT0]!=0))return(CARDSTAT_NMBERR);
	}
	if(ptcard[CC_SN]!=0XB0)return(CARDSTAT_ILLEGAL);
	PtMEM[MA_POWER]=ptcard[CP_POWER];
	PtMEM[MA_ALARM]=ptcard[CP_ALARM];
	PtMEM[MA_SLALARM]=ptcard[CP_SLALARM];
	PtMEM[MA_OWN]=ptcard[CP_OWN];
	if(PtMEM[MA_OWN]>=0X80)PtMEM[MA_OWN]=0;
	if(PtMEM[MA_OWN]!=0X00)PtMEM[MA_OWN]&=0X7f;
		WDT_Restart();
	CalCrcForPage(PtMEM);
	WriteMem_3BLOCK(PtMEM);
			WDT_Restart();
	return(CARDSTAT_OK);
}
unsigned char ParaCard(unsigned char *ptcard)
{
	unsigned char ret;
	ret=ParaCardPro(ptcard);
	if(ret==CARDSTAT_OK)
	{

		  Lcdstate=LCD_PARACARD;
		  Beep_State=BEEPOPEN;
	}
	else
	{
     	  ReadCardErrNo=ret;
        Lcdstate=LCD_PARACARDERR;
	}
	KaT5557State=T5557WAIT;
	relaystate=RELAYSTATE_IDLE;
	return(ret);
}
unsigned char OwnCardPro(unsigned char *ptcard)
{
	if(PtMEM[MA_LOCKTIME]==0x80)return(CARDSTAT_LOCK);	
	if(CheckCode(ptcard,3)==ERROR)return(CARDSTAT_CODEERR);
	if(CalPtCrc(ptcard+CO_ST,20)!=ptcard[CO_CRC])return(CARDSTAT_CODEERR);
	if((IsTestMode()==FALSE)&&(IsClearMode()==FALSE))//开户模式
	{
		if((PtMEM[MA_DEPT]!=ptcard[CC_DEPT0])&&(ptcard[CC_DEPT0]!=0)&&(PtMEM[MA_DEPT]!=0))return(CARDSTAT_NMBERR);
	}
	if(((PtMEM[MA_ALARMSTAT]&ASMASK_USERCARD)==0))return(CARDSTAT_ILLEGAL);//从来没有开户（刷过用户卡）则赊欠卡不能用
	
//	if(((PtMEM[MA_ALARMSTAT]&ASMASK_USERCARD)!=0)&&(IsClearMode()==TRUE))//开户后，电表清零
//	{
//		if((PtMEM[MA_ALARMSTAT]&ASMASK_TESTCOUNT)>=TESTCOUNT)return(CARDSTAT_BUYCOUNTERR);
//		PtMEM[MA_ALARMSTAT]++;
//	}	
	if(ptcard[CO_OWN]>0x7f)
			{
	 		  return(CARDSTAT_ILLEGAL);
			}
	if(((PtMEM[MA_OWN]&0X80)!=0)&&((PtMEM[MA_OWN]&0X7F)!=0))return(CARDSTAT_ILLEGAL);//表内存储的赊欠值不为0
	
	if(IsTestMode()==TRUE)
	{
		ClearPtMEM(PtMEM,1);		
		Remain=0;
		PtDec[0]=0;
		PtDec[1]=0xff;
		PtDec[2]=0;
		PtDec[3]=0xff;		
		WriteRemainDec(PtDec);

	}
	PtMEM[MA_OWN]=ptcard[CO_OWN];
	if(PtMEM[MA_OWN]==0X80)PtMEM[MA_OWN]=0;
			WDT_Restart();
	CalCrcForPage(PtMEM);
	WriteMem_3BLOCK(PtMEM);
			WDT_Restart();
	return(CARDSTAT_OK);	
}
unsigned char OwnCard(unsigned char *ptcard)
{
	unsigned char ret;
	ret=OwnCardPro(ptcard);
	if(ret==CARDSTAT_OK)
	{
		Lcdstate=LCD_OWN;	
		Beep_State=BEEPOPEN;
	}
	else
	{
        ReadCardErrNo=ret;
        Lcdstate=LCD_OWNCARDERR;
	}
	KaT5557State=T5557WAIT;
	relaystate=RELAYSTATE_IDLE;
	return(ret);
	
}
unsigned char LockCardPro(unsigned char *ptcard)
{
	unsigned char ret;
	if(CheckCode(ptcard,3)==ERROR)return(CARDSTAT_CODEERR);
	if(CalPtCrc(ptcard+CO_ST,20)!=ptcard[CO_CRC])return(CARDSTAT_CODEERR);
	if((PtMEM[MA_DEPT]!=ptcard[CC_DEPT0])&&(ptcard[CC_DEPT0]!=0))return(CARDSTAT_NMBERR);
	if(ptcard[5]==0)return(CARDSTAT_ILLEGAL);
	ptcard[5]--;                                 //锁表卡使用次数
	ptcard[CC_CRC]=CalPtCrc(ptcard+CC_SN,20);    
	ret=WriteCardMem(ptcard,0,24);
	if(ret!=SUCCESS)return(0x20+ret);
	PtMEM[MA_LOCKTIME]=ptcard[4];               //锁表时间天为单位
			WDT_Restart();
	CalCrcForPage(PtMEM);
	WriteMem_3BLOCK(PtMEM);
		WDT_Restart();
	return(CARDSTAT_OK);
}
unsigned char LockCard(unsigned char *ptcard)
{
	unsigned char ret;
	ret=LockCardPro(ptcard);
	if(ret==CARDSTAT_OK)
	{
	 
		Lcdstate=LCD_CHECK;
		Beep_State=BEEPOPEN;
	}
	else
	{
	      ReadCardErrNo=ret;
        Lcdstate=LCD_LOCKCARDERR;

	}
	KaT5557State=T5557WAIT;
	relaystate=RELAYSTATE_IDLE;
	 return(ret);
}
unsigned char CloseCardPro(unsigned char *ptcard)
{
	unsigned char ret;
	if(CheckCode(ptcard,3)==ERROR)return(CARDSTAT_CODEERR);
	if(CalPtCrc(ptcard+CO_ST,20)!=ptcard[CO_CRC])return(CARDSTAT_CODEERR);
	if(PtMEM[MA_LOCKTIME]==0x80)return(CARDSTAT_LOCK);
	if((IsTestMode()==TRUE)||(IsClearMode()==TRUE))return(CARDSTAT_ILLEGAL);
	if(ptcard[3]!=0XB0)return(CARDSTAT_ILLEGAL);
	if(IsPEqu(ptcard+4,PtMEM+MA_DEPT,3)!=LREQU)return(CARDSTAT_NMBERR);
	ret=CheckCardPro(ptcard);
	if(ret!=CARDSTAT_OK)return(ret);

	ClearPtMEM(PtMEM,0);
  WDT_Restart();
//	Pover_Timer=0;
	Flag_POver=0;
	PtDec[0]=0;
	PtDec[1]=0xff;
	PtDec[2]=0;
	PtDec[3]=0xff;		
	WriteRemainDec(PtDec);
	CalCrcForPage(PtMEM);
	WriteMem_3BLOCK(PtMEM);
	WDT_Restart();
	return(CARDSTAT_OK);
}
unsigned char CloseCard(unsigned char *ptcard)
{
	unsigned char ret;
	ret=CloseCardPro(ptcard);
	if(ret==CARDSTAT_OK)
	{
	 
		  Lcdstate=LCD_CLOSECARD;
		  Beep_State=BEEPOPEN;
	}
	else
	{
	      ReadCardErrNo=ret;
        Lcdstate=LCD_CLOSECARDERR;

	}
	KaT5557State=T5557WAIT;
	relaystate=RELAYSTATE_IDLE;
	return(ret);
}

unsigned char ForceCardPro(unsigned char *ptcard)
{
	if(PtMEM[MA_LOCKTIME]==0x80)return(CARDSTAT_LOCK);
	if(CheckCode(ptcard,3)==ERROR)return(CARDSTAT_CODEERR);
	if(CalPtCrc(ptcard+CO_ST,20)!=ptcard[CO_CRC])return(CARDSTAT_CODEERR);
	if((PtMEM[MA_DEPT]!=ptcard[CC_DEPT0])&&(ptcard[CC_DEPT0]!=0))return(CARDSTAT_NMBERR);
	WriteForce(ptcard[CO_OWN]);
	return(CARDSTAT_OK);	
}
unsigned char ForceCard(unsigned char *ptcard)
{
	unsigned char ret;
	ret=ForceCardPro(ptcard);
	if(ret==CARDSTAT_OK)
	{
		Beep_State=BEEPOPEN;
	}
	else
	{
     	  ReadCardErrNo=ret;
        Lcdstate=LCD_FORCECARDERR;
	}
	KaT5557State=T5557WAIT;
	relaystate=RELAYSTATE_IDLE;
	return(ret);
}

void FenXiT5557Card()
{	
	  if(KaT5557State!=T5557FENXI) NVIC_SystemReset();
	   if(flag_FirstPowerSupply==1)                  //显示存储错误，只识别高清卡
		{
		   if(T5557card_type!=CLEARCARD)
			 {
			     T5557_125K_OnOff(0);	
				   Lcdstate=LCD_MEMERR;
				   ReadCardErrNo=2;
				   KaT5557State=T5557WAIT;
				   return;		 
			 }		
		}
 

		switch(T5557card_type)
		{
			case USEERCARD:      UserCard(Ptcard_Date);break;//用户卡
			case DEBUGCARD:      TestCard(Ptcard_Date);break;//调试卡
			case CLEARCARD:      ClearCard(Ptcard_Date);break;//清零卡
			case DETECTCARD:     CheckCard(Ptcard_Date);break;//检测卡
			case EXCHANGECARD:   ChangeCard(Ptcard_Date);break;//换表卡
			case TESTCARD:       RelayTestCard(Ptcard_Date);break;//测试卡
//			case DIMACARD:       //DiMaCardFenXi();break;//底码卡
			case SETPARACARD:    ParaCard(Ptcard_Date);break;//参数设置卡
			case SETOWNCARD:     OwnCard(Ptcard_Date);break;//赊欠设置卡
			case SETLOCKCARD:    LockCard(Ptcard_Date);break;//锁表卡                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                         rdFenXi();break;//设置锁表卡
			case SETCOLSECARD:   CloseCard(Ptcard_Date);break;//销户卡
			case SETFORCECARD:   ForceCard(Ptcard_Date);break;//强制通断电卡	
			default:             break;
			
		}
		  KaT5557State=T5557WAIT;
		discnt=0;//显示时间延长
		discnt1=0;
		screen=0;
//	relaystate=RELAYSTATE_IDLE;
		Total=GetTE();
		Remain=GetRemain();
		CloseAlarm();

}

void WaitCarddDealOk()
{
	unsigned char flag;
	static unsigned char waitcnt4ms=0;
	if(KaT5557State!=T5557WAIT)  NVIC_SystemReset();
	waitcnt4ms++;
	if(waitcnt4ms<40) return;
	waitcnt4ms=0;
	flag=T5557_Detect();
	if(flag==1)
	{
	
	  KaT5557State=T5557WAIT;
		WDT_Restart();
	}
	else//卡已拿掉
	{
		flag_InsertingCard=0;
		KaT5557State=T5557IDLE;
    T5557_125K_OnOff(0);		
	}

}
	
void KaT5557Process(void)
{
	switch(KaT5557State)
	{
		case T5557IDLE:       T5557_DetectDeal(); break;
		case T5557XIAODOUSTA: T5557XiaoDouDeal(); break;
		case T5557READ:       Read5557();         break;//读取5557卡
		case T5557FENXI:      FenXiT5557Card();   break;//分析T5557卡，分类处理
		case T5557WAIT:       WaitCarddDealOk();  break;
		default:              NVIC_SystemReset(); break;
	}
}





