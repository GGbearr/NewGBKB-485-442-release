/*********************************************************
*Copyright (C), 2017, Shanghai Eastsoft Microelectronics Co., Ltd.
*文件名:  lcd.c
*作  者:  LJZ
*版  本:  V1.01
*日  期:  2017/06/29
*描  述:  LED模块程序
*备  注:  适用于HRSDK-GDB-8P506
          本软件仅供学习和演示使用，对用户直接引用代码所带来的风险或后果不承担任何法律责任。
**********************************************************/
#include "lcd.h"
#include "temp.h"
#include "flash.h"
#include "userdefine.h"
#ifdef __T5557__
#include "T5557_Card.h"
#else
#include "sle4442.h"
#endif 
#include "Hardware.h"
#include "relay.h"



#define  DP6_1  GPIO_WriteBit(GPIO_Pin_A22, 1)
#define  DP6_0  GPIO_WriteBit(GPIO_Pin_A22, 0)

#define  discnlongtime    20
#define  discntime        12

unsigned char Lcdstate=0;
unsigned char discnt=0;//显示时间延长
unsigned char discnt1=0;
unsigned char screen=0;//显示内容切换；
extern unsigned char PtMEM[];
extern unsigned char Ptcard_Date[];
extern int32_t Remain;//带符号的剩余电量
extern uint32_t Total;//无符号的总用电量
extern uint16_t  Power;
extern uint16_t PowerValue;
extern volatile uint16_t PlusCount;
extern unsigned char ReadCardErrNo;
extern unsigned char relaystate;//继电器状态
extern unsigned char JDQSTATE;
extern unsigned char flag_disstate;
extern unsigned char flag_FirstPowerSupply;
extern unsigned char PtDec[4];




const uint16_t LCD7Code[] = 
{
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
};


void delaylcd(unsigned int n)
{
	while(n--);
}

void LCDInit(void)
{
    GPIO_InitSettingType x;
    LCD_InitStruType y;

    x.Signal = GPIO_Pin_Signal_Analog;
    x.Dir = GPIO_Direction_Output;
    x.Func = GPIO_Reuse_Func0;
    x.ODE = GPIO_ODE_Output_Disable;
    x.DS = GPIO_DS_Output_Normal;
    x.PUE = GPIO_PUE_Input_Disable;
    x.PDE = GPIO_PDE_Input_Disable;

    GPIO_Init(GPIO_Pin_A10,&x);
    GPIO_Init(GPIO_Pin_A11,&x);
    GPIO_Init(GPIO_Pin_A12,&x);
    GPIO_Init(GPIO_Pin_A13,&x);
    GPIO_Init(GPIO_Pin_A14,&x);
    GPIO_Init(GPIO_Pin_A15,&x);
    GPIO_Init(GPIO_Pin_A16,&x);
    GPIO_Init(GPIO_Pin_A17,&x);
    GPIO_Init(GPIO_Pin_A18,&x);
    GPIO_Init(GPIO_Pin_A19,&x);
    GPIO_Init(GPIO_Pin_A20,&x);
    GPIO_Init(GPIO_Pin_A21,&x);
		GPIO_Init(GPIO_Pin_A22,&x);
		GPIO_Init(GPIO_Pin_A23,&x);
		GPIO_Init(GPIO_Pin_A24,&x);
		GPIO_Init(GPIO_Pin_A25,&x);

    y.LCD_COMS = LCD_COMS_4;
    y.LCD_SEG = 0x00000FFF;
    y.LCD_VLCD = LCD_VLCD_INSIDE;
    y.LCD_WFS = LCD_WFS_A;
    y.LCD_CLK = LCD_CLK_LRC;
    y.LCD_PRS = 10;
    y.LCD_BVS = LCD_BVS_30_30;
    y.LCD_BIAS = LCD_BIAS_1_3;
    y.LCD_RT = LCD_RT_1_4;
    y.LCD_RS = LCD_RS_60K;
    y.LCD_TON = 0;
    y.LCD_TOFF = 0 ;
    y.LCD_FLIK = LCD_FLIK_NO;
    LCD_Init(&y);

}
void Lcd_WriteAll(void)
{   

      LCD_PixelWriteHalfWord(LCD_Pixel_LCDD0, LCD_HalfWord_0, 0x0f0f);
	    LCD_PixelWriteHalfWord(LCD_Pixel_LCDD0, LCD_HalfWord_1, 0x0f0f);
	    LCD_PixelWriteHalfWord(LCD_Pixel_LCDD1, LCD_HalfWord_0, 0x0f0f);
	    LCD_PixelWriteHalfWord(LCD_Pixel_LCDD1, LCD_HalfWord_1, 0x0f0f);
	    LCD_PixelWriteHalfWord(LCD_Pixel_LCDD2, LCD_HalfWord_0, 0x0f0f);
	    LCD_PixelWriteHalfWord(LCD_Pixel_LCDD2, LCD_HalfWord_1, 0x0f0f);
}
void Lcd_ClearAll(void)
{   
    
      LCD_PixelWriteHalfWord(LCD_Pixel_LCDD0, LCD_HalfWord_0, 0x0000);
	    LCD_PixelWriteHalfWord(LCD_Pixel_LCDD0, LCD_HalfWord_1, 0x0000);
	    LCD_PixelWriteHalfWord(LCD_Pixel_LCDD1, LCD_HalfWord_0, 0x0000);
	    LCD_PixelWriteHalfWord(LCD_Pixel_LCDD1, LCD_HalfWord_1, 0x0000);
	    LCD_PixelWriteHalfWord(LCD_Pixel_LCDD2, LCD_HalfWord_0, 0x0000);
	    LCD_PixelWriteHalfWord(LCD_Pixel_LCDD2, LCD_HalfWord_1, 0x0000);
}
void Lcd_Dis1Digit(uint8_t pos,uint8_t dig,uint8_t dp)
{
	
	 if(dp==1)
	 {
	    	switch(pos)
			 {
				 case 1:	LCD_PixelWriteHalfWord(LCD_Pixel_LCDD0, LCD_HalfWord_0, LCD7Code[dig]|0x0800);break;
				 case 2:	LCD_PixelWriteHalfWord(LCD_Pixel_LCDD0, LCD_HalfWord_1, LCD7Code[dig]|0x0800);break;
				 case 3:	LCD_PixelWriteHalfWord(LCD_Pixel_LCDD1, LCD_HalfWord_0, LCD7Code[dig]|0x0800);break;
				 case 4:	LCD_PixelWriteHalfWord(LCD_Pixel_LCDD1, LCD_HalfWord_1, LCD7Code[dig]|0x0800);break;
				 case 5:	LCD_PixelWriteHalfWord(LCD_Pixel_LCDD2, LCD_HalfWord_0, LCD7Code[dig]|0x0800);break;
				 case 6:	LCD_PixelWriteHalfWord(LCD_Pixel_LCDD2, LCD_HalfWord_1, LCD7Code[dig]|0x0800);break;
				 default: break;	 
			 }

	 
	 }
	 else
	 {
			switch(pos)
			 {
				 case 1:	LCD_PixelWriteHalfWord(LCD_Pixel_LCDD0, LCD_HalfWord_0, LCD7Code[dig]);break;
				 case 2:	LCD_PixelWriteHalfWord(LCD_Pixel_LCDD0, LCD_HalfWord_1, LCD7Code[dig]);break;
				 case 3:	LCD_PixelWriteHalfWord(LCD_Pixel_LCDD1, LCD_HalfWord_0, LCD7Code[dig]);break;
				 case 4:	LCD_PixelWriteHalfWord(LCD_Pixel_LCDD1, LCD_HalfWord_1, LCD7Code[dig]);break;
				 case 5:	LCD_PixelWriteHalfWord(LCD_Pixel_LCDD2, LCD_HalfWord_0, LCD7Code[dig]);break;
				 case 6:	LCD_PixelWriteHalfWord(LCD_Pixel_LCDD2, LCD_HalfWord_1, LCD7Code[dig]);break;
				 default: break;	 
			 }
	 }
}
void Lcd_DisByte(uint8_t pos,uint8_t byt)
{
		uint8_t temp_h,temp_l;
	  uint16_t  led[2];
	  temp_h=byt>>4;
	  temp_l=byt&0x0f;
	  if(temp_h>=10)
		{
		 led[0]=LCD7Code[(byt>>4)+1];		
		}
		else
		{
		
		  led[0]=LCD7Code[byt>>4];
		
		}
	   if(temp_l>=10)
		 {
		 
		   led[1]=LCD7Code[(byt&0x0f)+1];
		 
		 }
	
	  else
		{
				led[1]=LCD7Code[byt&0x0f];
		
		}
	  
	   
	  
		         
	switch(pos)
	 {
		 case 1:	LCD_PixelWriteHalfWord(LCD_Pixel_LCDD0, LCD_HalfWord_0, led[0]);LCD_PixelWriteHalfWord(LCD_Pixel_LCDD0, LCD_HalfWord_1, led[1]);     break;
	   case 2:	LCD_PixelWriteHalfWord(LCD_Pixel_LCDD0, LCD_HalfWord_1, led[0]);LCD_PixelWriteHalfWord(LCD_Pixel_LCDD1, LCD_HalfWord_0, led[1]);     break;
		 case 3:	LCD_PixelWriteHalfWord(LCD_Pixel_LCDD1, LCD_HalfWord_0, led[0]);LCD_PixelWriteHalfWord(LCD_Pixel_LCDD1, LCD_HalfWord_1, led[1]);     break;
		 case 4:	LCD_PixelWriteHalfWord(LCD_Pixel_LCDD1, LCD_HalfWord_1, led[0]);LCD_PixelWriteHalfWord(LCD_Pixel_LCDD2, LCD_HalfWord_0, led[1]);     break;
	   case 5:	LCD_PixelWriteHalfWord(LCD_Pixel_LCDD2, LCD_HalfWord_0, led[0]);LCD_PixelWriteHalfWord(LCD_Pixel_LCDD2, LCD_HalfWord_1, led[1]);     break;
		 default: break;	 
	 }

}
void Lcd_Dis2Bcd(unsigned char pos,unsigned char byt,unsigned char dp)
{
	unsigned char p[2];
	unsigned char dig,dig1;
	ByteToBcd(p,byt);
	dig=(unsigned char)(p[1]>>4);
	dig1=(unsigned char)(p[1]&0x0f);
  Lcd_Dis1Digit(pos,dig,dp);
	pos++;
	Lcd_Dis1Digit(pos,dig1,0);

}
void Lcd_Dis3Bcd(unsigned char pos,unsigned char byt,unsigned char dp)
{
	unsigned char p[2];
	unsigned char dig,dig1,dig2;
	ByteToBcd(p,byt);
  dig=(unsigned char)p[0];
	dig1=(unsigned char)(p[1]>>4);
	dig2=(unsigned char)(p[1]&0x0f);
	Lcd_Dis1Digit(pos,dig,0);
	pos++;
	Lcd_Dis1Digit(pos,dig1,dp);
	pos++;
	Lcd_Dis1Digit(pos,dig2,0);

}

void Lcd_Dis3Byte(unsigned char *p,unsigned char dp_dig)	
{
	  unsigned char flag_dp1,flag_dp2,flag_dp3,flag_dp4,flag_dp5,flag_dp6;
	  if(dp_dig)
		{
			flag_dp1=dp_dig&0x01;
			flag_dp2=(dp_dig>>1)&0x01;
			flag_dp3=(dp_dig>>2)&0x01;
			flag_dp4=(dp_dig>>3)&0x01;
			flag_dp5=(dp_dig>>4)&0x01;
			flag_dp6=(dp_dig>>5)&0x01;
			
			Lcd_Dis1Digit(1,p[0]>>4,flag_dp1);	
			Lcd_Dis1Digit(2,p[0]&0x0f,flag_dp2);				            
		  Lcd_Dis1Digit(3,p[1]>>4,flag_dp3);
			Lcd_Dis1Digit(4,p[1]&0x0f,flag_dp4);
			Lcd_Dis1Digit(5,p[2]>>4,flag_dp5);
			Lcd_Dis1Digit(6,p[2]&0x0f,flag_dp6);

		}		
		else
    {
		
		  Lcd_Dis1Digit(1,p[0]>>4,0);	
			Lcd_Dis1Digit(2,p[0]&0x0f,0);				            
			Lcd_Dis1Digit(3,p[1]>>4,0);
			Lcd_Dis1Digit(4,p[1]&0x0f,0);
			Lcd_Dis1Digit(5,p[2]>>4,0);
			Lcd_Dis1Digit(6,p[2]&0x0f,0);		
		}			


}

void Lcd_DisUint32_t(uint32_t numb,unsigned char dp_dig,unsigned char flag_hidden)
{ 
			
	unsigned char p[5],p1[6];
	unsigned char i;
	Uint32_tToBCD(numb,p);	
	p1[0]=p[2]>>4;
	p1[1]=p[2]&0x0f;
	p1[2]=p[3]>>4;
	p1[3]=p[3]&0x0f;
	p1[4]=p[4]>>4;
	p1[5]=p[4]&0x0f;
	
	 if(flag_hidden==1)
	 {
	 
					for(i=0;i<6;i++)
		      {					
						 if(p1[i]!=0)
						 {
						 
							 break;
						 
						 }															
					}
					switch(i)
					{ 
						case 0: 	break;
						
					  case 1:   p[2]=(0xa0)|(p[2]&0x0f);break;
						
						case 2:   p[2]=0xAA;break;
						
						case 3:   p[2]=0xAA;p[3]=(0xa0)|(p[3]&0x0f);break;
						
						case 4:   p[2]=0xAA;p[3]=0xAA;break;
						
						case 5:   p[2]=0xAA;p[3]=0xAA;break;
						
						case 6:   p[2]=0xAA;p[3]=0xAA;break;
											
					
					}
	 
	 }
	 if(flag_hidden==2)
	 {
	 
					for(i=0;i<6;i++)
		      {					
						 if(p1[i]!=0)
						 {
						 
							 break;
						 
						 }															
					}
					switch(i)
					{ 
						case 0: 	break;
						
					  case 1:   p[2]=(0xa0)|(p[2]&0x0f);break;
						
						case 2:   p[2]=0xAA;break;
						
						case 3:   p[2]=0xAA;p[3]=(0xa0)|(p[3]&0x0f);break;
						
						case 4:   p[2]=0xAA;p[3]=0xAA;break;
						
						case 5:   p[2]=0xAA;p[3]=0xAA;p[4]=(0xa0)|(p[4]&0x0f);break;
						
						case 6:   p[2]=0xAA;p[3]=0xAA;p[4]=(0xa0)|(p[4]&0x0f);break;
											
					
					}
	 
	  }
	 
	 Lcd_Dis3Byte((p+2),dp_dig);
	
}
void Dis_TestCount(void)
{
	Lcd_Dis1Digit(1,CHAR_L,0);
	Lcd_Dis1Digit(2,CHAR_LINE,0);
	Lcd_Dis1Digit(3,CHAR_HIDDEN,0);
	Lcd_Dis3Bcd(4,(unsigned char)(PtMEM[MA_ALARMSTAT]&ASMASK_TESTCOUNT),0);
}
void Dis_Dept(void)
{
	Lcd_Dis1Digit(1,CHAR_D,0);
	Lcd_Dis1Digit(2,CHAR_LINE,0);
	Lcd_Dis1Digit(3,CHAR_HIDDEN,0);
	Lcd_Dis3Bcd(4,PtMEM[MA_DEPT],0);	
}
void Dis_User(void)
{
	Lcd_DisUint32_t(Pt2ToInt(PtMEM+MA_USER),0,0);
	Lcd_Dis1Digit(1,CHAR_U,0);
}
void Dis_Bhh(void)
{
	Lcd_Dis3Byte(PtMEM+MA_DN,0);
}
void Dis_Bhl(void)
{
	Lcd_Dis3Byte(PtMEM+MA_DN+3,0);
}

void Dis_BuyCount(void)
{
	Lcd_Dis1Digit(1,CHAR_B,0);
	Lcd_Dis1Digit(2,CHAR_LINE,0);
	Lcd_Dis1Digit(3,CHAR_HIDDEN,0);
	Lcd_Dis3Bcd(4,PtMEM[MA_BUYCOUNT],0);	
}
void Dis_Buy(void)
{
	Lcd_DisUint32_t(Pt3Toint32_t(PtMEM+MA_BUY),0,1);	
}
void Dis_CurrentBuy()
{
	Lcd_DisUint32_t((uint32_t)Pt2ToInt(Ptcard_Date+CU_BUY),CHAR_READCARDSUCCESS,2);	
}

void Dis_Alarm(void)
{	
	Lcd_Dis1Digit(1,CHAR_A,0);
	Lcd_Dis1Digit(2,CHAR_LINE,0);
	Lcd_Dis1Digit(3,CHAR_HIDDEN,0);
	Lcd_Dis3Bcd(4,PtMEM[MA_ALARM],0);	
}
void Dis_SLAlarm(void)
{	
	Lcd_Dis1Digit(1,CHAR_S,0);
	Lcd_Dis1Digit(2,CHAR_L,0);
	Lcd_Dis1Digit(3,CHAR_LINE,0);
	Lcd_Dis3Bcd(4,PtMEM[MA_SLALARM],0);	
}
void Dis_SlAlarm(void)
{	
	Lcd_Dis1Digit(1,CHAR_S,0);
	Lcd_Dis1Digit(2,CHAR_L,0);
	Lcd_Dis1Digit(3,CHAR_LINE,0);
	Lcd_Dis3Bcd(4,PtMEM[MA_SLALARM],0);	

}
void Dis_PowerLim(void)
{
	unsigned char pl;
	  	#ifdef __POSTPAYMODE__
	pl=PtMEM[MA_POWER];
	#else
  pl=GetRealPowerLim(PtMEM[MA_POWER]);
	#endif 	
//	pl=GetRealPowerLim(PtMEM[MA_POWER]);
	Lcd_Dis1Digit(1,CHAR_P,0);
	Lcd_Dis1Digit(2,CHAR_L,0);
	Lcd_Dis1Digit(3,CHAR_LINE,0);
	Lcd_Dis3Bcd(4,pl,1);	

}
void Dis_LockTime(void)
{
	Lcd_Dis1Digit(1,CHAR_L,0);
	Lcd_Dis1Digit(2,CHAR_C,0);
	Lcd_Dis1Digit(3,CHAR_LINE,0);
	Lcd_Dis3Bcd(4,PtMEM[MA_LOCKTIME],0);
}

void Dis_Own(void)
{
  char val;
	val=PtMEM[MA_OWN];
	if((val&0x80)!=0)
	{
		val&=0x7f;
	}
	Lcd_Dis1Digit(1,CHAR_O,0);
	Lcd_Dis1Digit(2,CHAR_D,0);
	Lcd_Dis1Digit(3,CHAR_LINE,0);
	Lcd_Dis3Bcd(4,val,0);	
}
void Dis_Remain(void)
{
//	Remain=99999;
	int32_t lng;
	unsigned char hid;
  volatile	unsigned char flag_minus;
	static unsigned char lazhacnt=0;
	if((IsTestMode()==TRUE)||(IsClearMode()==TRUE))
	{
	   hid=0;	
	}
	else
	{
	   hid=1;	
	
	}
	if(JDQSTATE==JDQ_OFF)
	{
	
	  lazhacnt++;
	
	}
	else
	{
	  lazhacnt=0;	
	}
	lng=GetRemain();
	if(lng<0)
	{
			lng=-lng;
			flag_minus=1;	
			if(lng<=99999)
			{   if(lazhacnt%2)
				  {
					
					 Lcd_DisUint32_t(lng,CHAR_REMAIN|CHAR_DP|CHAR_OFF,hid);
					 Lcd_Dis1Digit(1,CHAR_LINE,1);		
					
					}
					else
					{
					 Lcd_DisUint32_t(lng,CHAR_REMAIN|CHAR_DP,hid);
					 Lcd_Dis1Digit(1,CHAR_LINE,0);			
					}	
			}
			else 
			{
					lng=lng/10;
				  if(lazhacnt%2)
					{
					  Lcd_DisUint32_t(lng,CHAR_REMAIN|CHAR_OFF,0);
					  Lcd_Dis1Digit(1,CHAR_LINE,1);		
					}
					else
					{
					  Lcd_DisUint32_t(lng,CHAR_REMAIN,0);
						Lcd_Dis1Digit(1,CHAR_LINE,0);		
					}	
			}
//			else if((lng>999999)&&(lng<=9999999))
//			{
//					lng=lng/100;
//				  if(lazhacnt%2)
//					{
//					  Lcd_DisUint32_t(lng,CHAR_REMAIN|CHAR_OFF,1);
//					}
//					else
//					{
//					 Lcd_DisUint32_t(lng,CHAR_REMAIN,1);
//					}
//					Lcd_Dis1Digit(1,CHAR_LINE,0);		
//			}
//			
//			else
//			{
//					lng=lng/1000;
//				  if(lazhacnt%2)
//					{
//					  Lcd_DisUint32_t(lng,CHAR_REMAIN|CHAR_OFF,1);
//					}
//					else
//					{
//					   Lcd_DisUint32_t(lng,CHAR_REMAIN,1);
//					}
//					Lcd_Dis1Digit(1,CHAR_LINE,0);		
//				
//			}
	}
	else
	{
		    flag_minus=0;
				if(lng<=999999)
				{
					if(lazhacnt%2)
					{
					   Lcd_DisUint32_t(lng,CHAR_REMAIN|CHAR_DP|CHAR_OFF,hid);
					
					}
					else
					{
					  Lcd_DisUint32_t(lng,CHAR_REMAIN|CHAR_DP,hid);
					}
			
				}
				else
				{
					lng/=10;
					if(lazhacnt%2)
					{
					  Lcd_DisUint32_t(lng,CHAR_REMAIN|CHAR_OFF,0);
					
					}
					else
					{
					 Lcd_DisUint32_t(lng,CHAR_REMAIN,0);
					}
				}					
  }
}
void Dis_TotalUse(void)
{
	uint32_t bc;
	unsigned char hid;
	static unsigned char lazhacnt=0;
	if((IsTestMode()==TRUE)||(IsClearMode()==TRUE))
	{
	   hid=0;	
	}
	else
	{
	   hid=1;	
	
	}
	
	if(JDQSTATE==JDQ_OFF)
	{
	
	  lazhacnt++;
	
	}
	else
	{
	  lazhacnt=0;	
	}
  bc=GetTE();
	if(bc<=999999)
	{
		if(lazhacnt%2)
		{
		  Lcd_DisUint32_t(bc,CHAR_TOTAL|CHAR_DP|CHAR_OFF,hid);	
		}
		else
		{
		   Lcd_DisUint32_t(bc,CHAR_TOTAL|CHAR_DP,hid);	
    }			
	}
	else 
	{
		bc/=10;
		if(lazhacnt%2)
		{
		  Lcd_DisUint32_t(bc,CHAR_TOTAL|CHAR_OFF,0);
		
		}
		else
		{
		  Lcd_DisUint32_t(bc,CHAR_TOTAL,0);
		}
	
	}
//	else if((bc>9999999)&&(bc<=99999999))
//	{
//		bc/=100;
//		if(lazhacnt%2)
//		{
//		 Lcd_DisUint32_t(bc,CHAR_TOTAL|CHAR_OFF,1);			
//		}
//		else
//		{
//		  Lcd_DisUint32_t(bc,CHAR_TOTAL,1);	
//		}
//	}
//	else
//	{
//	  		bc/=1000;
//		    if(lazhacnt%2)
//				{
//				  Lcd_DisUint32_t(bc,CHAR_TOTAL|CHAR_OFF,1);
//				
//				}
//				else
//				{
//				  Lcd_DisUint32_t(bc,CHAR_TOTAL,1);
//				}
//	}
	
}
void Dis_Rev(void)
{
		#ifdef __T5557__
	Lcd_Dis1Digit(1,CHAR_T,0);
	#else
		#ifdef __POSTPAYMODE__
	  Lcd_Dis1Digit(1,CHAR_H,0);	
		#else
		Lcd_Dis1Digit(1,CHAR_J,0);	
	  #endif 
	#endif 	
#ifdef __DLT645__
#ifdef __DLT645_RED__
	Lcd_Dis1Digit(2,6,0);
#else
	#ifdef __KELIN__
	Lcd_Dis1Digit(2,7,0);
	#else
	Lcd_Dis1Digit(2,4,0);
	#endif
#endif
#else
	Lcd_Dis1Digit(2,CHAR_H,0);
#endif
#ifdef __SX__
	Lcd_Dis1Digit(3,4,0);
#else
	Lcd_Dis1Digit(3,1,0);
#endif
	Lcd_Dis1Digit(4,0,0);
#ifdef  __ISOLDCOP__
	Lcd_Dis1Digit(4,2,0);
#endif
#ifdef  __ISSANLONG__
	Lcd_Dis1Digit(4,1,0);
#endif
#ifdef  __ISSHANXIAN__
	Lcd_Dis1Digit(4,3,0);
#endif
#ifdef  __ISYANGLOU__
	Lcd_Dis1Digit(4,4,0);
#endif
#ifdef  __ISJIUGANG
	Lcd_Dis1Digit(4,5,0);
#endif
#ifdef __OEM__
	Lcd_Dis1Digit(4,6,0);
#endif	
	Lcd_DisByte(5,REV);
}
void Dis_PowerDis(void)
{
	Lcd_DisUint32_t(PowerValue,CHAR_DP,1);
	Lcd_Dis1Digit(1,CHAR_P,0);
}
void Dis_PulseDis(void)
{
	Lcd_DisUint32_t(PlusCount,CHAR_DP,0);
//	Lcd_Dis1Digit(1,CHAR_P,0);
}
void Dis_Fn(unsigned char fn)
{
	Lcd_Dis1Digit(1,CHAR_HIDDEN ,0);	
	Lcd_Dis1Digit(2,CHAR_F ,0);	
	Lcd_Dis1Digit(3,CHAR_LINE,0);	
	Lcd_Dis1Digit(4,fn ,0);	
	Lcd_Dis1Digit(5,CHAR_HIDDEN ,0);
	Lcd_Dis1Digit(6,CHAR_HIDDEN ,0);
}

void Dis_Err(unsigned char en)
{
	Lcd_Dis1Digit(1,CHAR_HIDDEN ,0);	
	Lcd_Dis1Digit(2,CHAR_E ,0);	
	Lcd_Dis1Digit(3,CHAR_LINE ,1);	
	Lcd_DisByte(4,en);
	Lcd_Dis1Digit(6,CHAR_HIDDEN ,0);	
}
void UserCard_Err(unsigned char en)
{
	    Lcd_Dis1Digit(1,CHAR_HIDDEN ,0);	
			Lcd_Dis1Digit(2,CHAR_Y,0);	
    	Lcd_Dis1Digit(3,CHAR_H ,1);	
	    Lcd_Dis1Digit(4,CHAR_LINE ,0);	
	    Lcd_DisByte(5,en);
}

void TestCard_Err(unsigned char en)
{
	    Lcd_Dis1Digit(1,CHAR_HIDDEN ,0);	
			Lcd_Dis1Digit(2,CHAR_C ,0);	
    	Lcd_Dis1Digit(3,CHAR_S ,1);	
	    Lcd_Dis1Digit(4,CHAR_LINE ,0);	
	    Lcd_DisByte(5,en);
}

void ClearCard_Err(unsigned char en)
{
	    Lcd_Dis1Digit(1,CHAR_HIDDEN ,0);	
			Lcd_Dis1Digit(2,CHAR_Q ,0);	
    	Lcd_Dis1Digit(3,CHAR_L ,1);	
	    Lcd_Dis1Digit(4,CHAR_LINE ,0);	
	    Lcd_DisByte(5,en);
}

void CheckCard_Err(unsigned char en)
{
			Lcd_Dis1Digit(1,CHAR_HIDDEN ,0);	
			Lcd_Dis1Digit(2,CHAR_J,0);	
    	Lcd_Dis1Digit(3,CHAR_C ,1);	
	    Lcd_Dis1Digit(4,CHAR_LINE ,0);	
	    Lcd_DisByte(5,en);
}

void ChangCard_Err(unsigned char en)
{     
		  Lcd_Dis1Digit(1,CHAR_HIDDEN ,0);	
			Lcd_Dis1Digit(2,CHAR_H ,0);	
    	Lcd_Dis1Digit(3,CHAR_B ,1);	
	    Lcd_Dis1Digit(4,CHAR_LINE ,0);	
	    Lcd_DisByte(5,en);
}
void JDQCard_Err(unsigned char en)
{	
	    Lcd_Dis1Digit(1,CHAR_HIDDEN ,0);	
			Lcd_Dis1Digit(2,CHAR_J ,0);	
    	Lcd_Dis1Digit(3,CHAR_D ,1);	
	    Lcd_Dis1Digit(4,CHAR_LINE ,0);	
	    Lcd_DisByte(5,en);
}
void ParaCard_Err(unsigned char en)
{
	    Lcd_Dis1Digit(1,CHAR_HIDDEN ,0);	
			Lcd_Dis1Digit(2,CHAR_P,0);	
    	Lcd_Dis1Digit(3,CHAR_A ,1);	
	    Lcd_Dis1Digit(4,CHAR_LINE ,0);	
	    Lcd_DisByte(5,en);
}

void OwnCard_Err(unsigned char en)
{
	    Lcd_Dis1Digit(1,CHAR_HIDDEN ,0);	
			Lcd_Dis1Digit(2,CHAR_S ,0);	
    	Lcd_Dis1Digit(3,CHAR_Q ,1);	
	    Lcd_Dis1Digit(4,CHAR_LINE ,0);	
	    Lcd_DisByte(5,en);
}

void LockCard_Err(unsigned char en)
{
	    Lcd_Dis1Digit(1,CHAR_HIDDEN ,0);	
			Lcd_Dis1Digit(2,CHAR_S ,0);	
    	Lcd_Dis1Digit(3,CHAR_B ,0);	
	    Lcd_Dis1Digit(4,CHAR_LINE ,0);	
	    Lcd_DisByte(5,en);
}

void CloseCard_Err(unsigned char en)
{
	    Lcd_Dis1Digit(1,CHAR_HIDDEN ,0);	
			Lcd_Dis1Digit(2,CHAR_C ,0);	
    	Lcd_Dis1Digit(3,CHAR_A ,1);	
	    Lcd_Dis1Digit(4,CHAR_LINE ,0);	
	    Lcd_DisByte(5,en);
}

void ForceCard_Err(unsigned char en)
{
	
	    Lcd_Dis1Digit(1,CHAR_HIDDEN ,0);	
			Lcd_Dis1Digit(2,CHAR_F ,0);	
    	Lcd_Dis1Digit(3,CHAR_E ,1);	
	    Lcd_Dis1Digit(4,CHAR_LINE ,0);	
	    Lcd_DisByte(5,en);
	
}

void UnknowCard_Err(unsigned char en)
{
	    Lcd_Dis1Digit(1,CHAR_HIDDEN ,0);	
			Lcd_Dis1Digit(2,CHAR_U ,0);	
    	Lcd_Dis1Digit(3,CHAR_N ,1);	
	    Lcd_Dis1Digit(4,CHAR_LINE ,0);	
	    Lcd_DisByte(5,en);
}

void Dis_ForceOn(void)
{
	    Lcd_Dis1Digit(1,CHAR_HIDDEN ,0);	
			Lcd_Dis1Digit(2,CHAR_F ,0);	
    	Lcd_Dis1Digit(3,CHAR_C ,0);	
	    Lcd_Dis1Digit(4,CHAR_LINE ,0);	
	    Lcd_Dis1Digit(5,CHAR_O ,0);	
	    Lcd_Dis1Digit(6,CHAR_N ,0);	
}
void Dis_ForceOff(void)
{
	    Lcd_Dis1Digit(1,CHAR_HIDDEN ,0);	
			Lcd_Dis1Digit(2,CHAR_F ,0);	
    	Lcd_Dis1Digit(3,CHAR_C ,0);	
	    Lcd_Dis1Digit(4,CHAR_LINE ,0);	
	    Lcd_Dis1Digit(5,CHAR_O ,0);	
	    Lcd_Dis1Digit(6,CHAR_F,0);			
}
void Dis_ForceRet(void)
{
	    Lcd_Dis1Digit(1,CHAR_HIDDEN ,0);	
			Lcd_Dis1Digit(2,CHAR_F ,0);	
    	Lcd_Dis1Digit(3,CHAR_C ,0);	
	    Lcd_Dis1Digit(4,CHAR_LINE ,0);	
	    Lcd_Dis1Digit(5,CHAR_R ,0);	
	    Lcd_Dis1Digit(6,CHAR_E ,0);		
}
void Dis_CheckNum(unsigned char num)
{
	Lcd_Dis1Digit(1,CHAR_LINE ,0);	
	Lcd_Dis1Digit(2,CHAR_LINE ,0);
	Lcd_Dis2Bcd(3,num,0);
  Lcd_Dis1Digit(5,CHAR_LINE ,0);
	Lcd_Dis1Digit(6,CHAR_LINE ,0);
}

void Dis_ErrNum(uint16_t en)
{
	static unsigned char lazhacnt=0;
	if(JDQSTATE==JDQ_OFF)
	{
	
	  lazhacnt++;
	
	}
	else
	{
	  lazhacnt=0;	
	}	
	if(lazhacnt%2)
	{
		  Lcd_Dis1Digit(1,CHAR_E ,1);	
	}
	else
	{
		  Lcd_Dis1Digit(1,CHAR_E ,0);	
  }		
//	Lcd_Dis1Digit(1,CHAR_E ,0);	
	Lcd_Dis1Digit(2,CHAR_R ,0);	
	Lcd_Dis1Digit(3,CHAR_R ,0);	
	Lcd_Dis1Digit(4,CHAR_LINE ,0);
	Lcd_DisByte(5,en);
}

void LcdDisplaySystemIdle()
{	

#ifdef  __DOUBLEDIS__  
	    Dis_Remain();
#else	
     #ifdef __POSTPAYMODE__
	     Dis_TotalUse();	
     #else	

	   discnt++;
	  if(discnt>discnlongtime)
		{
			discnt=0;
		  screen++;
			Lcd_ClearAll();
		}			
	  if(screen%2)
		{
		
		  Dis_TotalUse();		
		}
		else
		{
		
		  Dis_Remain();
			
		}
		#endif
#endif

/*
	static unsigned char screendate;
	screendate=screen%3;

#ifdef  __DOUBLEDIS__  
	    Dis_Remain();
#else	
     #ifdef __POSTPAYMODE__
	     Dis_TotalUse();	
     #else	

	   discnt++;
	  if(discnt>discnlongtime)
		{
			discnt=0;
		  screen++;
			Lcd_ClearAll();
		}		
   switch(screendate)
	{
	  case 0:  Dis_Remain();;	break;
	  case 1:  Dis_TotalUse();	break;
	  case 2:  Dis_PulseDis();	break;
	  default:  screendate=0;   break;
	
	}
		

		#endif
#endif
 */  
}

void LcdDisplayCheckCardDate()
{
	  discnt1++;
    if(discnt1>8)
		{
			discnt1=0;
		  screen++;
			Lcd_ClearAll();
			if((IsTestMode()==TRUE)||(IsClearMode()==TRUE))
			{
			   	if(screen>=8)
			   { 
				  screen=0;
					Lcdstate=0;
				  return;			
			   }

			}
			
			else
			{
			
					if(screen>=28)
					{ 
							screen=0;
							Lcdstate=0;
							return;			
					}
			}
		}
   if((IsTestMode()==TRUE)||(IsClearMode()==TRUE))
	 {
		 
				 switch(screen)
				{
					case 0: Dis_CheckNum(1); 		break;
					case 1: Lcd_WriteAll();     break;  //总购电量
					case 2: Dis_CheckNum(2); 		break; 
					case 3: Dis_Rev();  		    break;  //购电次数
					case 4: Dis_CheckNum(3);		break;
					case 5: Dis_TestCount();  	break;
					case 6: Dis_CheckNum(4); 		break;
					case 7: Dis_PowerDis();    	break;	
				}
	 
	 }

	else
	{
    switch(screen)
		{
			case 0: Dis_CheckNum(1); 		break;
			case 1: Dis_Buy();       		break;  //总购电量
			case 2: Dis_CheckNum(2); 		break; 
			case 3: Dis_BuyCount();  		break;  //购电次数
			case 4: Dis_CheckNum(3);		break;
			case 5: Dis_SLAlarm();  		break;
			case 6: Dis_CheckNum(4); 		break;
			case 7: Dis_Alarm();     		break;
			case 8: Dis_CheckNum(5); 		break;
			case 9: Dis_User();      		break;
			case 10: Dis_CheckNum(6); 	break;
			case 11: Dis_Bhh();         break;
		  case 12: Dis_CheckNum(7);   break;
			case 13: Dis_Bhl();         break;
			case 14: Dis_CheckNum(8);   break;
			case 15: Dis_Dept();        break;
		  case 16: Dis_CheckNum(9);   break;
			case 17: Dis_PowerLim();    break;
			case 18: Dis_CheckNum(10);  break;
			case 19: Dis_Own();         break;
		  case 20: Dis_CheckNum(11);  break;
		  case 21: Dis_LockTime();    break;
			case 22: Dis_CheckNum(12); 	break;
			case 23: Dis_Rev(); 				break;
		  case 24: Dis_CheckNum(13); 	break;
			case 25: Dis_TestCount();   break;
			case 26: Dis_CheckNum(14); 	break;
			case 27: Dis_PowerDis();    break;
		
		
		
		}
	}
}
void LcdDisplayPoverAlarm()
{
	static unsigned char screendate;
	screendate=screen%3;
	  discnt++;
    if(discnt>discntime)
		{
			discnt=0;
		  screen++;
			Lcd_ClearAll();
		}	

  switch(screendate)
	{
	  case 0:  Dis_Fn(2);	break;
	  case 1:  Dis_Remain();	break;
	  case 2:  Dis_PowerDis();	break;
	  default:  screendate=0;   break;
	
	}

//		
//	  if(screen%2)
//		{
//		  Dis_Remain();		  	
//		}
//		else
//		{	  
//			
//			
//		}
}

void LcdDisplayShutAlarm()
{

	discnt++;
    if(discnt>discntime)
		{
			discnt=0;
		  screen++;
			Lcd_ClearAll();
		}		


		
	  if(screen%2)
		{
		  Dis_Remain();		  	
		}
		else
		{	  
			Dis_Fn(1);	
			
		}
}
void LcdDisplayOwnCard()
{
	discnt++;
	if(discnt>discntime)
	{
			discnt=0;
		  Lcdstate=LCD_OWNALARM;
			Lcd_ClearAll();
	}
	else
	{
	
	  Dis_Own();
	
	}
}
void LcdDisplayOwnAlarm()
{

	static unsigned char screendate;
	screendate=screen%3;
	  discnt1++;
    if(discnt1>discntime)
		{
			discnt1=0;
		  screen++;
			Lcd_ClearAll();
		}	

  switch(screendate)
	{
	  case 0:  Dis_TotalUse();	break;
	  case 1:  Dis_Remain();	break;
	  case 2:  Dis_Own();	break;
	  default:  screendate=0;   break;
	
	}
	
	
}

void LcdDisplayForceOffCard()
{
	

	  discnt++;
    if(discnt>discntime)
		{
			discnt=0;
		  screen++;
			Lcd_ClearAll();
		}			
	  if(screen%2)
		{
		  Dis_TotalUse();	  	
		}
		else
		{	  
			Dis_ForceOff();	
			
		}
	
}

void LcdDisplayForceOnCard()
{
	  discnt++;
    if(discnt>discntime)
		{
			discnt=0;
		  screen++;
			Lcd_ClearAll();
		}			
	  if(screen%2)
		{
		  Dis_TotalUse();	  	
		}
		else
		{
		  Dis_ForceOn();	
		}
	
}
void LcdDisplayForceRetCard()
{
	discnt++;
	if(discnt>discntime)
	{
			discnt=0;
		  Lcdstate=LCD_IDLE;
			Lcd_ClearAll();
	}
	else
	{
	
	  Dis_ForceRet();
	
	}
}

void LcdDisplayLockCard()
{
	discnt++;
	if(discnt>discntime)
	{
			discnt=0;
		  Lcdstate=LCD_IDLE;
			Lcd_ClearAll();
	}
	else
	{
		Dis_LockTime();
	}
	
	
}

void LcdDisplayLockTimeOut()
{
	  discnt++;
    if(discnt>discntime)
		{
			discnt=0;
		  screen++;
			Lcd_ClearAll();
		}			
	  if(screen%2)
		{
		  Dis_Remain(); 	
		}
		else
		{	  
			Dis_Fn(9);
			
		}
	
}
void LcdDisplayCurrentBuy()
{
	discnt++;
	if(discnt>discntime)
	{
			discnt=0;
		  Lcdstate=LCD_IDLE;
			Lcd_ClearAll();
	}
	else
	{
	
	  Dis_CurrentBuy();
	
	}
}
void LcdDisplayCurrentBuy0()
{
	discnt++;
	if(discnt>discntime)
	{
			discnt=0;
		  Lcdstate=LCD_CHECK;
			Lcd_ClearAll();
	}
	else
	{
	  Lcd_DisUint32_t(0,CHAR_DP|CHAR_READCARDSUCCESS,1);		
	}
}
void LcdDisplayClearCard()
{
	discnt++;
	if(discnt>discntime)
	{
			discnt=0;
		  Lcdstate=LCD_IDLE;;
			Lcd_ClearAll();
	}
	else
	{
	    Lcd_Dis1Digit(1,CHAR_HIDDEN,0);	
	  	Lcd_Dis1Digit(2,CHAR_HIDDEN,1);	
	    Lcd_Dis1Digit(3,CHAR_Q ,0);	
	    Lcd_Dis1Digit(4,CHAR_L ,0);	
		  Lcd_Dis1Digit(5,CHAR_HIDDEN,0);	
		  Lcd_Dis1Digit(6,CHAR_HIDDEN,0);	
	
	}
}
void LcdDisplayCheckCard()
{
	discnt++;
	if(discnt>discntime)
	{
			discnt=0;
		  Lcdstate=LCD_CHECK;
			Lcd_ClearAll();
	}
	else
	{
	
	  	Lcd_Dis1Digit(1,CHAR_HIDDEN,0);	
	  	Lcd_Dis1Digit(2,CHAR_HIDDEN,1);	
	    Lcd_Dis1Digit(3,CHAR_J ,0);	
	    Lcd_Dis1Digit(4,CHAR_C ,0);	
		  Lcd_Dis1Digit(5,CHAR_HIDDEN,0);	
		  Lcd_Dis1Digit(6,CHAR_HIDDEN,0);	
	
	}
}
void LcdDisplayChangCard()
{
	discnt++;
	if(discnt>discntime)
	{
			discnt=0;
		  Lcdstate=LCD_IDLE;
			Lcd_ClearAll();
	}
	else
	{
	
		  Lcd_Dis1Digit(1,CHAR_HIDDEN,0);	
	  	Lcd_Dis1Digit(2,CHAR_HIDDEN,1);	
	    Lcd_Dis1Digit(3,CHAR_H ,0);	
	    Lcd_Dis1Digit(4,CHAR_B ,0);	
		  Lcd_Dis1Digit(5,CHAR_HIDDEN,0);	
		  Lcd_Dis1Digit(6,CHAR_HIDDEN,0);			
	}
}

void LcdDisplayJDQCard()
{

		  if(flag_disstate==LCD_JDQSTATON)
			{
				Lcd_Dis1Digit(1,CHAR_HIDDEN,0);	
				Lcd_Dis1Digit(2,CHAR_HIDDEN,0);	
				Lcd_Dis1Digit(3,CHAR_O ,0);	
				Lcd_Dis1Digit(4,CHAR_N ,0);	
				Lcd_Dis1Digit(5,CHAR_HIDDEN,0);	
				Lcd_Dis1Digit(6,CHAR_HIDDEN,0);	
			}
			else
			{
				Lcd_Dis1Digit(1,CHAR_HIDDEN,0);	
				Lcd_Dis1Digit(2,CHAR_HIDDEN,0);	
				Lcd_Dis1Digit(3,CHAR_O ,0);	
				Lcd_Dis1Digit(4,CHAR_F ,0);	
				Lcd_Dis1Digit(5,CHAR_F,0);	
				Lcd_Dis1Digit(6,CHAR_HIDDEN,0);	
			}

}

void LcdDisplayParaCard()
{
	discnt++;
	if(discnt>discntime)
	{
			discnt=0;
		  Lcdstate=LCD_IDLE;
			Lcd_ClearAll();
	}
	else
	{
		   Lcd_Dis1Digit(1,CHAR_HIDDEN,0);	
		   Lcd_Dis1Digit(2,CHAR_HIDDEN,1);	
	     Lcd_Dis1Digit(3,CHAR_P ,0);	
	     Lcd_Dis1Digit(4,CHAR_A ,0);	
		   Lcd_Dis1Digit(5,CHAR_HIDDEN,0);	
		   Lcd_Dis1Digit(6,CHAR_HIDDEN,0);	

	}
}

void LcdDisplayCloseCard()
{
			 Lcd_Dis1Digit(1,CHAR_HIDDEN,0);	
		   Lcd_Dis1Digit(2,CHAR_HIDDEN,1);	
	     Lcd_Dis1Digit(3,CHAR_C ,0);	
	     Lcd_Dis1Digit(4,CHAR_A ,0);	
		   Lcd_Dis1Digit(5,CHAR_HIDDEN,0);	
		   Lcd_Dis1Digit(6,CHAR_HIDDEN,0);	

}
void LcdDisplayUserCardErr(unsigned char en)
{
	discnt++;
	if(discnt>discntime)
	{
			discnt=0;
		  Lcdstate=LCD_IDLE;
			Lcd_ClearAll();
	}
	else
	{
	
	  UserCard_Err(en);	
	
	}
}
void LcdDisplayTestCardErr(unsigned char en)
{
	discnt++;
	if(discnt>discntime)
	{
			discnt=0;
		  Lcdstate=LCD_IDLE;
			Lcd_ClearAll();
	}
	else
	{
	
	  TestCard_Err(en);	
	
	}
}
void LcdDisplayClearCardErr(unsigned char en)
{
	discnt++;
	if(discnt>discntime)
	{
			discnt=0;
		  Lcdstate=LCD_IDLE;
			Lcd_ClearAll();
	}
	else
	{
		ClearCard_Err(en);
	
	}
}
void LcdDisplayCheckCardErr(unsigned char en)
{
	discnt++;
	if(discnt>2)
	{
			discnt=0;
		  Lcdstate=LCD_IDLE;
			Lcd_ClearAll();
	}
	else
	{
		CheckCard_Err(en);
	
	}
}
void LcdDisplayChangCardErr(unsigned char en)
{
	discnt++;
	if(discnt>discntime)
	{
			discnt=0;
		  Lcdstate=LCD_IDLE;
			Lcd_ClearAll();
	}
	else
	{
		ChangCard_Err(en);
	
	}
}
void LcdDisplayJDQCardErr(unsigned char en)
{
	discnt++;
	if(discnt>discntime)
	{
			discnt=0;
		  Lcdstate=LCD_IDLE;
			Lcd_ClearAll();
	}
	else
	{
		JDQCard_Err(en);
	
	}
}

void LcdDisplayParaCardErr(unsigned char en)
{
	discnt++;
	if(discnt>discntime)
	{
			discnt=0;
		  Lcdstate=LCD_IDLE;
			Lcd_ClearAll();
	}
	else
	{
		ParaCard_Err(en);
	
	}
}
void LcdDisplayOwnCardErr(unsigned char en)
{
	discnt++;
	if(discnt>discntime)
	{
			discnt=0;
		  Lcdstate=LCD_IDLE;
			Lcd_ClearAll();
	}
	else
	{
		OwnCard_Err(en);
	
	}
}

void LcdDisplayLockCardErr(unsigned char en)
{
	discnt++;
	if(discnt>discntime)
	{
			discnt=0;
		  Lcdstate=LCD_IDLE;
			Lcd_ClearAll();
	}
	else
	{
		LockCard_Err(en);
	
	}
}

void LcdDisplayCloseCardErr(unsigned char en)
{
	discnt++;
	if(discnt>discntime)
	{
			discnt=0;
		  Lcdstate=LCD_IDLE;
			Lcd_ClearAll();
	}
	else
	{
		CloseCard_Err(en);
	
	}
}

void LcdDisplayForceCardErr(unsigned char en)
{
	discnt++;
	if(discnt>discntime)
	{
			discnt=0;
		  Lcdstate=LCD_IDLE;
			Lcd_ClearAll();
	}
	else
	{
		ForceCard_Err(en);
	
	}
}

void LcdDisplayUnknowCardErr(unsigned char en)
{
	discnt++;
	if(discnt>discntime)
	{
			discnt=0;
		  Lcdstate=LCD_IDLE;
			Lcd_ClearAll();
	}
	else
	{
		UnknowCard_Err(en);
	
	}
}

void LcdDisplayCardBlockErr(unsigned char en)
{
	discnt++;
	if(discnt>discntime)
	{
			discnt=0;
		  Lcdstate=LCD_IDLE;
			Lcd_ClearAll();
	}
	else
	{
		Dis_Err(en);
	
	}
}

void LcdTest()
{
	unsigned char i;
	Lcd_WriteAll(); 
	for(i=0;i<20;i++)
	{
		WDT_Clear();
		delaylcd(0xDfff);
		WDT_Clear();
	}
	Lcd_ClearAll();
	Dis_Rev();//LCD显示版本号
	for(i=0;i<20;i++)
	{
		delaylcd(0x9fff);
		WDT_Clear();
	}      
}
void LcdDisplayMeterNumber()
{
	  discnt++;
	  if(discnt>discntime)
		{
			discnt=0;
		  screen++;
			Lcd_ClearAll();
		}			
		if(screen>=2)
		{
			  screen=0;
			  Lcdstate=LCD_IDLE;
				Lcd_ClearAll();	
		}
		else
		{
		   	  if(screen%2)
					{
					
						Dis_Bhl(); 	
					}
					else
					{
					
						Dis_Bhh(); 
					}
			
		}
			


}

void DisplayProcess(void)
{
	 if(flag_FirstPowerSupply==1)                  //显示存储错误，只识别高清卡
		{
			  CheckReadMem();
	      Lcdstate=LCD_MEMERR;
		}	
	
	switch(Lcdstate)
	{
		case LCD_IDLE:	                LcdDisplaySystemIdle();   break;//显示空闲状态
		case LCD_CHECK:                 LcdDisplayCheckCardDate();break;  
		case LCD_DEPTNMB:
		case LCD_USERNMB:	              LcdDisplayMeterNumber();  break;//显示表号
		case LCD_BUYCOUNT:
		case LCD_BUY_TOTAL:
		case LCD_ALARM:
		case LCD_POWERLIM:
    case LCD_REMAIN:	    			
		case LCD_TOTALUSE:
		case LCD_REV:
		case LCD_POVER: 							 LcdDisplayPoverAlarm();break;
		case LCD_POWERDIS:             Dis_PowerDis();        break;
    case LCD_CHECKDIS:			
		case LCD_CLEAR:
		case LCD_ALLDIS:
		case LCD_SHUTALARM:            LcdDisplayShutAlarm();                break;
		case LCD_OWN:                  LcdDisplayOwnCard();                  break; 
    case LCD_OWNALARM:             LcdDisplayOwnAlarm();                 break;    
    case LCD_MEMERR:			         Dis_ErrNum(ReadCardErrNo);            break;
		case LCD_CARDERR:              LcdDisplayCardBlockErr(ReadCardErrNo);break;
		case LCD_FORCEOFF:						 LcdDisplayForceOffCard();             break;
		case LCD_FORCEON:              LcdDisplayForceOnCard();              break;
		case LCD_FORCERET:             LcdDisplayForceRetCard();             break;
		case LCD_LOCK:                 LcdDisplayLockCard();                 break;
		case LCD_LOCKTIMEOUT:          LcdDisplayLockTimeOut();              break;
		case LCD_BUY:                  LcdDisplayCurrentBuy();               break;
		case LCD_BUY0:                 LcdDisplayCurrentBuy0();              break;
		case LCD_CLEARCARD:            LcdDisplayClearCard();                break;
		case LCD_CHECKCARD:						 LcdDisplayCheckCard();                break;
		case LCD_CHANGCARD:	 					 LcdDisplayChangCard();                break;
		case LCD_JDQCARD:							 LcdDisplayJDQCard();		               break;
		case LCD_PARACARD:						 LcdDisplayParaCard();	               break;
		case LCD_CLOSECARD:            LcdDisplayCloseCard();                break;
		
		
		case LCD_USERCARDERR:          LcdDisplayUserCardErr(ReadCardErrNo);    break; 
		case LCD_TESTCARDERR:          LcdDisplayTestCardErr(ReadCardErrNo);    break;
		case LCD_CLEARCARDERR:         LcdDisplayClearCardErr(ReadCardErrNo);   break;
		case LCD_CHECKCARDERR:         LcdDisplayCheckCardErr(ReadCardErrNo);   break;
		case LCD_CHANGCARDERR:				 LcdDisplayChangCardErr(ReadCardErrNo);   break;
		case LCD_JDQCARDERR:           LcdDisplayJDQCardErr(ReadCardErrNo);     break;
		case LCD_PARACARDERR:          LcdDisplayParaCardErr(ReadCardErrNo);    break;
		case LCD_OWNCARDERR:           LcdDisplayOwnCardErr(ReadCardErrNo);     break;
		case LCD_LOCKCARDERR:          LcdDisplayLockCardErr(ReadCardErrNo);    break;
		case LCD_CLOSECARDERR:				 LcdDisplayCloseCardErr(ReadCardErrNo);   break;
		case LCD_FORCECARDERR:				 LcdDisplayForceCardErr(ReadCardErrNo);   break;
		case LCD_UNKNOWCARDERR:        LcdDisplayUnknowCardErr(ReadCardErrNo);  break;

	}

}
