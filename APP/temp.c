
/*********************************************************
*Copyright (C), 2017, Shanghai Eastsoft Microelectronics Co., Ltd.
*文件名:  temp.h
*作  者:  Liut
*版  本:  V1.01
*日  期:  2017/06/28
*描  述:  临时变量模块程序头文件
*备  注:  适用于HRSDK-GDB-HR8P506
          本软件仅供学习和演示使用，对用户直接引用代码所带来的风险或后果不承担任何法律责任。
**********************************************************/
#include "temp.h"
#include "flash.h"
#include "userdefine.h"
#ifdef __T5557__
#include "T5557_Card.h"
#else
#include "sle4442.h"
#endif
#include "lcd.h"



unsigned char Remain_L;//剩余电量实时低字节值
extern unsigned char PtMEM[];
extern int32_t Remain;//带符号的剩余电量
extern uint32_t Total;//无符号的总用电量
extern unsigned char Lcdstate;
extern unsigned char PtDec[4];
extern unsigned char flag_FirstPowerSupply;
extern volatile uint16_t PlusCount;
extern volatile uint16_t PulseCountBak;

void ByteToBcd(unsigned char *p,unsigned char bt)
{
	p[0]=(unsigned char)(bt/100);
	bt=(unsigned char)(bt%100);
	p[1]=(unsigned char)(bt/10);
	bt=(unsigned char)(bt%10);
	p[1]=(unsigned char)((p[1]<<4)|bt);
}
void Uint32_tToBCD(uint32_t numb,unsigned char *p)
{
	unsigned char temph,templ;
	temph=(unsigned char)(numb/1000000000);
	numb =numb%1000000000;
	templ=(unsigned char)(numb/100000000);
	numb =numb%100000000;
	p[0]=(unsigned char)((temph<<4)|templ);
	temph=(unsigned char)(numb/10000000);
	numb =numb%10000000;
	templ=(unsigned char)(numb/1000000);
	numb =numb%1000000;
	p[1]=(unsigned char)((temph<<4)|templ);
	temph=(unsigned char)(numb/100000);
	numb =numb%100000;
	templ=(unsigned char)(numb/10000);
	numb =numb%10000;
	p[2]=(unsigned char)((temph<<4)|templ);
	temph=(unsigned char)(numb/1000);
	numb =numb%1000;
	templ=(unsigned char)(numb/100);
	numb =numb%100;
	p[3]=(unsigned char)((temph<<4)|templ);
	temph=(unsigned char)(numb/10);
	templ =(unsigned char)(numb%10);
	p[4]=(unsigned char)((temph<<4)|templ);
}

uint16_t Pt2ToInt(unsigned char *p)
{
	unsigned char *pt;
	uint16_t it;
	pt=(unsigned char*)&it;
	pt[1]=p[0];
	pt[0]=p[1];
	return(it);
}

void IntToPt2(uint16_t it,unsigned char *p)
{
	p[0]=(unsigned char)(it>>8);
	p[1]=(unsigned char)(it&0xff);
}

int32_t Pt3Toint32_t(unsigned char *p)
{
	unsigned char *pt;
	int32_t lng;
	pt=(unsigned char*)&lng;
	if((p[0]&0x80)!=0)pt[3]=0xff;
	else pt[3]=0;
	pt[2]=p[0];
	pt[1]=p[1];
	pt[0]=p[2];
	return(lng);
}
uint32_t Pt3ToLONG(unsigned char *p)
{
	unsigned char *pt;
	int32_t lng;
	pt=(unsigned char*)&lng;
	pt[3]=p[0];
	pt[2]=p[1];
	pt[1]=p[2];
	pt[0]=p[3];
	return(lng);
}

void LONGToPt3(uint32_t lng,unsigned char *p)
{
	unsigned char *pt;
	pt=(unsigned char*)&lng;
	p[3]=pt[0];
	p[2]=pt[1];
	p[1]=pt[2];
	p[0]=pt[3];
	
}

void int32_tToPt3(uint32_t lng,unsigned char *p)
{
	unsigned char *pt;
	pt=(unsigned char*)&lng;
	p[2]=pt[0];
	p[1]=pt[1];
	p[0]=pt[2];
	
}

uint16_t CalCrc16(unsigned char *p,unsigned char count)
{
	unsigned char i;
	unsigned char j;
	unsigned char lb;
	uint16_t crc16=0xffff;
	for(i=0;i<count;i++)
	{
		crc16^=p[i];
	  	for(j=0;j<8;j++)
		{
			crc16>>=1;
			lb=(unsigned char)(crc16&0x0001);
			if(lb!=0)crc16^=0XA001;
		}
	}
	return(crc16);
}

int32_t GetRemain(void)
{
	int32_t lng;
//	GetRemainDec(PtDec);
	lng=Pt2ToInt(PtMEM+MA_REMAIN);
	lng=lng*0x100;
	lng|=PtDec[0];
	if((lng&0x800000)!=0)
	{
		lng|=0xff000000;
	}
	return(lng);
}

uint32_t GetTE(void)
{
	uint32_t bc;
//	GetRemainDec(PtDec);
	bc=Pt2ToInt(PtMEM+MA_TOTAL);
	bc=bc*0x100;
	bc|=PtDec[2];
	if(bc>0xffffff)
	{
		bc=0;
		IntToPt2(0,PtMEM+MA_TOTAL);
		PtDec[2]=0;
		PtDec[3]=~PtDec[2];
		WriteRemainDec(PtDec);
		WDT_Clear();
		CalCrcForPage(PtMEM);
		WriteMem_3BLOCK(PtMEM);
		WDT_Clear();
	}
	return(bc);
}

void ClearP(unsigned char *p,unsigned char count)
{
	unsigned char i;
	for(i=0;i<count;i++)
	{
		//p[i]=i;
		p[i]=0x0;
	}
}

#ifdef __T5557__
void ClearPtMEM(unsigned char *p,unsigned char mode_SuperClear)
{
	unsigned char testcount;
	unsigned char locktime;
		PlusCount=0;
	PulseCountBak=0xffff;
	testcount=p[MA_ALARMSTAT]&ASMASK_NOCHANGE;
	locktime=p[MA_LOCKTIME];
  ClearP(p,MA_CLEARCOUNT_USER);
	PtDec[0]=0;
	PtDec[1]=0xff;	
	if(mode_SuperClear!=0)
	{
		PtDec[2]=0;
		PtDec[3]=0xff;		
		ClearP(p,MA_CLEARCOUNT_SUPER);
	}
	p[MA_ALARM]=AL_DEFAULT;
//	p[MA_POWER]=PL_DEFAULT;
	p[MA_OWN]=ON_DEFAULT;
	p[MA_SLALARM]=BLAL_DEFAULT;
	if(locktime==0xff) p[MA_LOCKTIME]=0;
	else p[MA_LOCKTIME]=locktime;
	if(testcount==0xff)p[MA_ALARMSTAT]=0;
	else p[MA_ALARMSTAT]=(unsigned char)(testcount);	
	
/*	
	
	unsigned char testcount;
	unsigned char locktime;
	unsigned char txbh;
	uint32_t userbh_h,userbh_l;
	testcount=p[MA_ALARMSTAT];
	locktime=p[MA_LOCKTIME];
	txbh=p[MA_TN];
	userbh_h=Pt3Toint32_t(p+MA_DN);
	userbh_l=Pt3Toint32_t(p+MA_DN+3);

	if(mode_SuperClear!=0)
	{
		PtDec[2]=0;
		PtDec[3]=0xff;		
		ClearP(p,MA_CLEARCOUNT_SUPER);
	}
	else ClearP(p,MA_CLEARCOUNT_USER);
	p[MA_ALARM]=AL_DEFAULT;
	p[MA_POWER]=PL_DEFAULT;
	p[MA_OWN]=ON_DEFAULT;
	p[MA_SLALARM]=BLAL_DEFAULT;
	p[MA_TN]=txbh;
	int32_tToPt3(userbh_h,p+MA_DN);
	int32_tToPt3(userbh_l,p+MA_DN+3);
	if(locktime==0xff) p[MA_LOCKTIME]=0;
	else p[MA_LOCKTIME]=locktime;
	if(testcount==0xff)p[MA_ALARMSTAT]=0;
	else p[MA_ALARMSTAT]=(unsigned char)(testcount&0x0f);
*/
}
#else

void ClearPtMEM(unsigned char *p,unsigned char mode_SuperClear)
{
		unsigned char testcount;
	unsigned char own;
	unsigned char alarm;
	unsigned char slalarm;
	unsigned char pllim;
			PlusCount=0;
	PulseCountBak=0xffff;
	testcount=p[MA_ALARMSTAT]&ASMASK_NOCHANGE;
	if((p[MA_OWN]&0X80)==0)p[MA_OWN]=0;
	alarm=p[MA_ALARM];
	pllim=p[MA_POWER];
	slalarm=p[MA_SLALARM];
	own=p[MA_OWN];
	ClearP(p,MA_CLEARCOUNT_USER);
	PtDec[0]=0;
	PtDec[1]=0xff;
	if(mode_SuperClear!=0)
	{
		PtDec[2]=0;
		PtDec[3]=0xff;		
		ClearP(p,MA_CLEARCOUNT_SUPER);
	}
	if(flag_FirstPowerSupply==1)
	{
		p[MA_ALARM]=AL_DEFAULT;
				#ifdef __POSTPAYMODE__
		p[MA_POWER]=0;
		#else
		p[MA_POWER]=PL_DEFAULT;
		#endif	
//		p[MA_POWER]=PL_DEFAULT;
		p[MA_OWN]=ON_DEFAULT;
		p[MA_SLALARM]=BLAL_DEFAULT;
	}
	else
	{
		p[MA_ALARM]=alarm;
		p[MA_POWER]=pllim;
		p[MA_SLALARM]=slalarm;
		p[MA_OWN]=own;
	}

	p[MA_ALARMSTAT]=testcount;
	
	
/*	
	unsigned char testcount;
	unsigned char own;
	unsigned char alarm;
	unsigned char slalarm;
	unsigned char pllim;
	unsigned char txbh;
	uint32_t userbh_h,userbh_l;
	txbh=p[MA_TN];
	userbh_h=Pt3Toint32_t(p+MA_DN);
	userbh_l=Pt3Toint32_t(p+MA_DN+3);
	
	testcount=p[MA_ALARMSTAT]&ASMASK_NOCHANGE;
	if((p[MA_OWN]&0X80)==0)p[MA_OWN]=0;
	alarm=p[MA_ALARM];
	pllim=p[MA_POWER];
	slalarm=p[MA_SLALARM];
	own=p[MA_OWN];
	ClearP(p,MA_CLEARCOUNT_USER);
	PtDec[0]=0;
	PtDec[1]=0xff;
	if(mode_SuperClear!=0)
	{
		PtDec[2]=0;
		PtDec[3]=0xff;		
		ClearP(p,MA_CLEARCOUNT_SUPER);
	}
	if(flag_FirstPowerSupply==1)
	{
		p[MA_ALARM]=AL_DEFAULT;
		p[MA_POWER]=PL_DEFAULT;
		p[MA_OWN]=ON_DEFAULT;
		p[MA_SLALARM]=BLAL_DEFAULT;
	}
	else
	{
		p[MA_ALARM]=alarm;
		p[MA_POWER]=pllim;
		p[MA_SLALARM]=slalarm;
		p[MA_OWN]=own;
		p[MA_TN]=txbh;
	 int32_tToPt3(userbh_h,p+MA_DN);
	 int32_tToPt3(userbh_l,p+MA_DN+3);
	}

	p[MA_ALARMSTAT]=testcount;
*/
}

#endif


void PtCopy(unsigned char *source,unsigned char *target,unsigned char start,unsigned char count)
{
	unsigned char i;
	for(i=0;i<count;i++)
		target[i]=source[start+i];
}
unsigned char CalPtCrc(unsigned char *p,unsigned char count)
{
	unsigned char i;
	unsigned char crc=0;
	for(i=0;i<count;i++)
	{
		crc+=p[i];
	}
	return(crc);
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
unsigned char IsPEqu(unsigned char *left,unsigned char *right,unsigned char count)
{
	unsigned char i;
	for(i=0;i<count;i++)
	{
		if(left[i]!=right[i])
		{
			if(left[i]>right[i])return(LEFTBIG);
			else return(RIGHTBIG);
		}
	}
	return(LREQU);
}

void WriteForce(unsigned char cmd)
{
	if(cmd==0X55)
	{
		PtMEM[MA_ALARMSTAT]|=ASMASK_FORCEON;
		PtMEM[MA_ALARMSTAT]&=~ASMASK_FORCEOFF;
		Lcdstate=LCD_FORCEON;
		
	}
	else if(cmd==0X99)
	{
		PtMEM[MA_ALARMSTAT]|=ASMASK_FORCEOFF;
		PtMEM[MA_ALARMSTAT]&=~ASMASK_FORCEON;
		Lcdstate=LCD_FORCEOFF;
	}
	else
	{
		PtMEM[MA_ALARMSTAT]&=~ASMASK_FORCEON;
		PtMEM[MA_ALARMSTAT]&=~ASMASK_FORCEOFF;
		Lcdstate=LCD_FORCERET;
	}
	WDT_Clear();
	CalCrcForPage(PtMEM);
	WriteMem_3BLOCK(PtMEM);
	WDT_Clear();
//	Count=DISCIRCLE;
}
void Write_TotalPtmem(int32_t temp)
{
	 uint16_t temptotalh;
	 unsigned char temptotall;
	 uint32_t totaltemp,buytemp;
	 buytemp=Pt3Toint32_t(PtMEM+MA_BUY);
	 if((temp&0x800000)!=0)
	{
		temp|=0xff000000;
	}
	 if(temp<0)
	 {
	    temp=-temp;
		  totaltemp=(buytemp*10)+temp;
	 }
	 else
	 {
	 
	    totaltemp=(buytemp*10)-temp; 
	 }
   
   	temptotalh=totaltemp/0x100;
	  temptotall=(unsigned char)(totaltemp%0x100);
	 	IntToPt2(temptotalh,PtMEM+MA_TOTAL);
	  PtDec[2]=temptotall;
	  PtDec[3]=~(PtDec[2]);
}

unsigned char CheckPageData(unsigned char *p)
{
	uint16_t crc=0;
	unsigned char i;
	for(i=0;i<30;i++)
	{
		crc+=p[i];
	}
	crc+=0xA55A;
	if(Pt2ToInt(p+30)!=crc)return(ERROR);
	return(SUCCESS);
	
}

#ifdef __T5557__
unsigned char GetRealPowerLim(unsigned char pl)
{
	return(pl);
}
#else
unsigned char GetRealPowerLim(unsigned char pl)
{
	uint16_t i;
	i=(uint16_t)pl*22;
	i=i/20;
	return(i);
}
#endif


