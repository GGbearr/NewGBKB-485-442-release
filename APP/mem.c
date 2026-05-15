/**********************************************************************************************
*Copyright (C), 2017, Shanghai Eastsoft Microelectronics Co., Ltd.
*文件名:  MEM.h
*作  者:  Liut
*版  本:  V1.01
*日  期:  2017/06/28
*描  述:  存储数据处理模块程序头文件
*备  注:  适用于HRSDK-GDB-HR8P506
          本软件仅供学习和演示使用，对用户直接引用代码所带来的风险或后果不承担任何法律责任。
**********************************************************************************************/
#include "main.h"

unsigned char Flag_POver;
unsigned char flag_AlarmHappen;
unsigned char flag_SlAlarmHappen;

extern volatile uint16_t PlusCount;
extern volatile uint16_t PulseCountBak;
extern uint16_t Power_PlusCount;
extern int32_t Remain;//带符号的剩余电量
extern uint32_t Total;//无符号的总用电量
extern unsigned char PtMEM[];
extern unsigned char relaystate;//继电器状态
extern unsigned char JDQSTATE;
extern uint16_t PowerValue;
extern unsigned char Lcdstate;
extern unsigned char flag_FirstPowerSupply;
extern unsigned char PtDec[4];
extern unsigned char PtDecDp2[4];
extern unsigned char ReadCardErrNo;
extern unsigned char Flag_PowerNot;
extern unsigned char Light_State;
extern unsigned char Beep_State;
extern uint16_t g_plusdp;
void power_measurement(void)
{
	if(Flag_PowerNot==0)
	{
		Power_PlusCount=0;
	}
	else if(Flag_PowerNot==1) //测试开始
	{
		Power_PlusCount++;
		if(Power_PlusCount>=PULSEINTERMAX)	//脉冲间隔时间超过12S.
		{
			Flag_PowerNot=0;
			Power_PlusCount=0;
			PowerValue=0;
		}
	}
}
uint16_t CalP(uint16_t pi)
{
	uint16_t po;
	long ces;	
	ces=POWERGENE/PULSERATE;
	po=(uint16_t)(ces/(pi*REFRATE));
  if(po>=0xffff)
	{
	
	  po=0;
	
	}		
	return(po);
}

#ifdef __POSTPAYMODE__
void CheckPover(void)
{
	uint16_t powerlim;
	static unsigned char povertime;
//	static unsigned char jdqfaultcnt=0;
	powerlim=PtMEM[MA_POWER];//费控后附费模式写入的实际功率值
	if(Flag_PowerNot==2)//采样结束，计算功率值
	{
  	PowerValue=CalP(Power_PlusCount);//读取功率值	
	}
	else
	{
	  PowerValue=0;
	}
	Power_PlusCount=0;
	Flag_PowerNot=0;   //重新开始采样脉冲
	WDT_Restart();	
//	if((IsTestMode()==TRUE)||(IsClearMode()==TRUE))powerlim=0;
	#ifdef __SX__
		powerlim*=3;
	#endif 	
	if(((PtMEM[MA_ALARMSTAT]&ASMASK_FORCEON)!=0)||((PtMEM[MA_ALARMSTAT]&ASMASK_FORCEOFF)!=0))
	return;
	
	if((PowerValue>=powerlim)&&(powerlim!=0))
	{
		 Flag_POver=1;  
     Lcdstate=LCD_POVER;		
	}
	else
	{
		  if(Flag_POver==1)     
			{
				  Lcdstate=LCD_POVER;
					povertime++;
				  if(povertime>=18) /
					{		
						
						 povertime=0;
						 Flag_POver=0;   /
						 Lcdstate=LCD_IDLE;
					}

			}
			else
			{
	       
	       Flag_POver=0;
         povertime=0;				
			}
	
	}
	  
}

#else
void CheckPover(void)
{
	uint16_t powerlim;
	static unsigned char povertime;
//	static unsigned char jdqfaultcnt=0;
	powerlim=GetRealPowerLim(PtMEM[MA_POWER]);
	if(Flag_PowerNot==2)//采样结束，计算功率值
	{
  	PowerValue=CalP(Power_PlusCount);//读取功率值	
	}
	else
	{
	  PowerValue=0;
	}
	Power_PlusCount=0;
	Flag_PowerNot=0;   //重新开始采样脉冲
	WDT_Restart();	
	if((IsTestMode()==TRUE)||(IsClearMode()==TRUE))powerlim=0;
	#ifdef __SX__
		powerlim*=3;
	#endif 	
	if(((PtMEM[MA_ALARMSTAT]&ASMASK_FORCEON)!=0)||((PtMEM[MA_ALARMSTAT]&ASMASK_FORCEOFF)!=0))
		return;
	
	if((PowerValue>=powerlim)&&(powerlim!=0))
	{
		 Flag_POver=1;  
     Lcdstate=LCD_POVER;		
	}
	else
	{
		  if(Flag_POver==1)      //如果功率降，发生过超限功率事件
			{
				  Lcdstate=LCD_POVER;
					povertime++;
				  if(povertime>=18) 
					{		
						
						 povertime=0;
						 Flag_POver=0;   //清除过压标志
						 Lcdstate=LCD_IDLE;
					}

			}
			else
			{
	       
	       Flag_POver=0;
         povertime=0;				
			}
	
	}
	  
}
#endif
#ifdef __POSTPAYMODE__
void Pulse_process(void)
{
//    unsigned char old_pluscount;
	  unsigned char flag_memory=0;
	  uint16_t Pulsebase1;
	  int16_t own;
	  Pulsebase1=PULSEBASECOUNT;
		own=PtMEM[MA_OWN]&0x7f;
		own*=10;
		own=-own;
	  flag_memory=0;
	  
	  Remain=GetRemain();
	  Total=GetTE();
	  if(PlusCount>=(Pulsebase1*2))
		{
			PlusCount=0;
			PulseCountBak=0xffff;	
		}
	  if(PlusCount>=PULSEBASECOUNT)
		{
		  PlusCount=(PlusCount%Pulsebase1);
			PulseCountBak=(~PlusCount);
			Remain--;
			Total++;
			if(Total>0xffffff)
			{
				  Total=0;
			}
			if(Remain<0)
			{
			  IntToPt2((Remain>>8),PtMEM+MA_REMAIN);
			}

			  CheckReadMem();
	    	PtDec[0]=Remain%0X100;
		    PtDec[1]=(unsigned char)(~PtDec[0]);
			  PtDec[2]=Total%0X100;
		    PtDec[3]=(unsigned char)(~PtDec[2]);
		    WriteRemainDec(PtDec);
 	

     if((PtDec[0]==255)&&(flag_FirstPowerSupply==0))// 存储剩余与总用
		{
			
			IntToPt2((Remain>>8),PtMEM+MA_REMAIN);
//			PtMEM[MA_REMAIN_L]=Remain%0X100;			
			CalCrcForPage(PtMEM);
			WDT_Restart();
			flag_memory=1;
		}
		if((PtDec[2]==0)&&(flag_FirstPowerSupply==0))// 存储剩余与总用
		{
		
		   IntToPt2((Total>>8),PtMEM+MA_TOTAL);
		   CalCrcForPage(PtMEM);
			 WDT_Restart();
			 flag_memory=1;
		}
		
		if(flag_memory!=0)
			{
				WDT_Restart();
			  WriteMem_3BLOCK(PtMEM);
				WDT_Restart();
      }			

			
		}

		
}
#else
void Pulse_process(void)
{
//    unsigned char old_pluscount;
	  unsigned char flag_memory=0;
	  uint16_t Pulsebase1;
	  unsigned char tempdp2[2];
	  unsigned short tempdatadp2;
	  int16_t own,remain;
	  Pulsebase1=PULSEBASECOUNT;
		own=PtMEM[MA_OWN]&0x7f;
		own*=10;
		own=-own;
	  flag_memory=0;
	  
	  Remain=GetRemain();
	  Total=GetTE();
	  if(PlusCount>=(Pulsebase1*2))
		{
			PlusCount=0;
			PulseCountBak=0xffff;	
		}
	  if(PlusCount>=PULSEBASECOUNT)
		{
		  PlusCount=(PlusCount%Pulsebase1);
		
			PulseCountBak=(~PlusCount);
			Remain--;
			Total++;
			if(Total>0xffffff)
			{
				  Total=0;
			}
			if(Remain<0)
			{
			  IntToPt2((Remain>>8),PtMEM+MA_REMAIN);
			}

			  CheckReadMem();
	    	PtDec[0]=Remain%0X100;
		    PtDec[1]=(unsigned char)(~PtDec[0]);
			  PtDec[2]=Total%0X100;
		    PtDec[3]=(unsigned char)(~PtDec[2]);
		    WriteRemainDec(PtDec);
 	

     if((PtDec[0]==255)&&(flag_FirstPowerSupply==0))// 存储剩余与总用
		{
			
			IntToPt2((Remain>>8),PtMEM+MA_REMAIN);
			IntToPt2((Total>>8),PtMEM+MA_TOTAL);
//			PtMEM[MA_REMAIN_L]=Remain%0X100;			
			CalCrcForPage(PtMEM);
			WDT_Restart();
			flag_memory=1;
		}
		if((PtDec[2]==0)&&(flag_FirstPowerSupply==0))// 存储剩余与总用
		{
		   IntToPt2((Remain>>8),PtMEM+MA_REMAIN);
		   IntToPt2((Total>>8),PtMEM+MA_TOTAL);
		   CalCrcForPage(PtMEM);
			 WDT_Restart();
			 flag_memory=1;
		}
		
		if(flag_memory!=0)
			{
				WDT_Restart();
			  WriteMem_3BLOCK(PtMEM);
				WDT_Restart();
      }			

			
		}
		 tempdatadp2=PlusCount;
		if((tempdatadp2*10/PULSEBASECOUNT != g_plusdp*10/PULSEBASECOUNT)&&(tempdatadp2<PULSEBASECOUNT)&&(tempdatadp2>0))
		{
		 g_plusdp=tempdatadp2;
			
//		tempdp2[0]=PlusCount&0xff;//////////////////////////////////////////////////////////////////////////////////////////////////////////////////20230814
//		tempdp2[1]=PlusCount>>8;
//			PtDecDp2[0]=tempdp2[0];
//			PtDecDp2[1]=tempdp2[1];
//			PtDecDp2[2]=~tempdp2[0];
//			PtDecDp2[3]=~tempdp2[1];
//		WriteRemainDecDp2(PtDecDp2);
			
			
		WDT_Restart();
			
		}

				
				
		if(((PtMEM[MA_ALARMSTAT]&ASMASK_FORCEON)==0)&&((PtMEM[MA_ALARMSTAT]&ASMASK_FORCEOFF)==0)&&(relaystate!=RELAYSTATE_TEST))
		{
			if(Remain<=own) relaystate=RELAYSTATE_OFF;
			
			if((PtMEM[MA_ALARM]!=0)&&(IsTestMode()==FALSE))
      {			
           remain=(uint16_t)PtMEM[MA_ALARM]*10;
				   if(Remain>remain)
						{
							flag_AlarmHappen=0;				
						}
					if((Remain==remain)&&(flag_AlarmHappen==0))
					{
						PtMEM[MA_ALARMSTAT]|=ASMASK_ALARMHAPPEN;
    				PtMEM[MA_ALARMSTAT]|=ASMASK_SLALARMHAPPEN;
						flag_AlarmHappen=1;
							WDT_Restart();
							CalCrcForPage(PtMEM);
							WriteMem_3BLOCK(PtMEM);
							WDT_Restart();
							relaystate=RELAYSTATE_OFF;
							Lcdstate=LCD_SHUTALARM;
					}
					remain=(uint16_t)PtMEM[MA_SLALARM]*10;
          if(Remain>remain)
					{
							flag_SlAlarmHappen=0;				
					}
		
					if((Remain==remain)&&(flag_SlAlarmHappen==0))
					{
						PtMEM[MA_ALARMSTAT]|=ASMASK_SLALARMHAPPEN;
						flag_SlAlarmHappen=1;
						WDT_Restart();
						CalCrcForPage(PtMEM);
						WriteMem_3BLOCK(PtMEM);
						WDT_Restart();	
            Light_State=LIGHTFLICKLER;
            Beep_State=BEEPFLICKLER;						
					}
									
			}
		}
		
}
#endif

void CloseAlarm(void)
{
	if((PtMEM[MA_ALARMSTAT]&ASMASK_ALARMHAPPEN)!=0)
	{
		PtMEM[MA_ALARMSTAT]&=(unsigned char)(~ASMASK_ALARMHAPPEN);
		WDT_Restart();
		CalCrcForPage(PtMEM);
		WriteMem_3BLOCK(PtMEM);
		WDT_Restart();
	}
	if((PtMEM[MA_ALARMSTAT]&ASMASK_SLALARMHAPPEN)!=0)
	{
		PtMEM[MA_ALARMSTAT]&=(unsigned char)(~ASMASK_SLALARMHAPPEN);
		WDT_Restart();
		CalCrcForPage(PtMEM);
		WriteMem_3BLOCK(PtMEM);
		WDT_Restart();
	}	
	//Pover_Timer=0;
	//Flag_POver=0;
}  


unsigned char CheckPtDec(void)
{
	if((PtDec[0]!=(unsigned char)(~PtDec[1]))||(PtDec[2]!=(unsigned char)(~PtDec[3])))
		return(ERROR);
	return(SUCCESS);
}

void CheckRam(void)
{
	if(CheckPageData(PtMEM)==ERROR)
	{
			  ReadCardErrNo=3;
			  Lcdstate=LCD_MEMERR;
			  flag_FirstPowerSupply=1;
       
	}
	if(CheckPtDec()==ERROR)
	{
			  ReadCardErrNo=5;
			  Lcdstate=LCD_MEMERR;
			  flag_FirstPowerSupply=1;
	}
}


