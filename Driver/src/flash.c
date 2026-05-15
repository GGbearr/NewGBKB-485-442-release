/***********************************************************************************************************************
* Copyright (C) All rights reserved.
***********************************************************************************************************************/

/***********************************************************************************************************************
* @file    flash.c
* @brief   This file implements flash sector erase and program.
* @version 1.0.0
* @date    2022/8/24
***********************************************************************************************************************/

/***********************************************************************************************************************
Includes
***********************************************************************************************************************/
#include "main.h"
extern unsigned char PtDecDp2[4];
extern volatile uint16_t PlusCount;
extern uint16_t g_plusdp;
#if defined (__CC_ARM)
#pragma arm section code = "ram_fetch_code"   // Arm Compiler 5
#elif defined (__ARMCC_VERSION) && (__ARMCC_VERSION > 6010050)
#pragma clang section text = "ram_fetch_code" // Arm Compiler 6
#endif
/***********************************************************************************************************************
* Function Name: EraseChip
* @brief  Chip Erase Flash
* @param  adr - Any address of user code flash 
* @return None
***********************************************************************************************************************/
int EraseChip (uint32_t adr)
{
    FMC->FLSECPR = 0x08;
    FMC->FLPROT = 0xF1;
    FMC->FLOPMD1 = 0x55;
    FMC->FLOPMD2 = 0xAA;  
    // Write data to start address of sector to trigger Erase Operation
    *(uint32_t *) adr = 0xFFFFFFFF;
    
    // polling OVER Flag
    while((FMC->FLSTS & FMC_FLSTS_OVF_Msk) == 0);
    FMC->FLSTS |= FMC_FLSTS_OVF_Msk;
    FMC->FLERMD = 0x00;

    return(0);
}

/***********************************************************************************************************************
* Function Name: EraseSector
* @brief  Sector Erase Flash
* @param  adr - sector address of user code flash
* @return status: 0 - OK, 1 - Failed
***********************************************************************************************************************/
int EraseSector (uint32_t adr)
{
    FMC->FLERMD = 0x10;
    FMC->FLPROT = 0xF1;
    FMC->FLOPMD1 = 0x55;
    FMC->FLOPMD2 = 0xAA;  
    // Write data to start address of sector to trigger Erase Operation
    *(uint32_t *) adr = 0xFFFFFFFF;
    
    // polling Erase Over Flag
    while((FMC->FLSTS & FMC_FLSTS_OVF_Msk) == 0);
    FMC->FLSTS |= FMC_FLSTS_OVF_Msk;
    FMC->FLERMD = 0x00;
    FMC->FLPROT = 0x00;

    return(0);  /* User neet to verify sector erase completed or not by software. */
}

/***********************************************************************************************************************
* Function Name: ProgramPage
* @brief  Write data to Flash
* @param  adr - Page Start Address 
* @param  sz - Page Size 
* @param  buf - Page Data 
* @return None
***********************************************************************************************************************/
int ProgramPage (uint32_t adr, uint32_t sz, uint8_t *buf)
{
    uint32_t i;
    uint8_t *ptr;
    
    ptr = (uint8_t *) adr;
    
    FMC->FLPROT = 0xF1;
    
    for(i=0; i<sz; i++) 
    {
        FMC->FLOPMD1 = 0xAA;
        FMC->FLOPMD2 = 0x55;  
        *ptr++ = *buf++;    
        // polling OVER Flag
        while((FMC->FLSTS & FMC_FLSTS_OVF_Msk) == 0);
        FMC->FLSTS |= FMC_FLSTS_OVF_Msk;
    }

    FMC->FLPROT = 0x00;
    
    return (0);  /* User neet to verify page program completed or not by software. */
}




uint32_t COPYPTMEM[8];
extern unsigned char PtMEM[];
extern unsigned char flag_FirstPowerSupply;
extern unsigned char ReadCardErrNo;
extern unsigned char Lcdstate;
extern unsigned char PtDec[];
const unsigned char BLOCK[3]={BLOCK0,BLOCK1,BLOCK2};

typedef struct{
				unsigned char numb;
				signed char page;
				} pfdl_pagelist; 
void PtmemTOLong(unsigned char *p)
{  
	 unsigned char i;
	for(i=0;i<8;i++)
	{
	
    COPYPTMEM[i]=(p[i*4]<<24)|(p[(i*4)+1]<<16)|(p[(i*4)+2]<<8)|(p[(i*4)+3]);
	}
}

void LongTOPtmem(unsigned char *p)
{  
	 unsigned char i;
	for(i=0;i<8;i++)
	{
	  p[i*4]=(unsigned char)((COPYPTMEM[i]&0xff000000)>>24);
		p[(i*4)+1]=(unsigned char)((COPYPTMEM[i]&0x00ff0000)>>16);
		p[(i*4)+2]=(unsigned char)((COPYPTMEM[i]&0x0000ff00)>>8);
    p[(i*4)+3]=(unsigned char)((COPYPTMEM[i]&0x0000ff));
	}
}

void CalCrcForPage(unsigned char *p)
{
	uint16_t crc=0;
	unsigned char i;
	for(i=0;i<30;i++)
	{
		crc+=p[i];
	}
	crc+=0xa55a;
	IntToPt2(crc,p+30);
}

unsigned char R_FDL_BlankCheck(uint32_t address,unsigned char size)
{
	uint32_t p[8];
	unsigned char i,j=0;
	unsigned char tempcount;
	if(size==4)
	{
	   tempcount=1;
	}
	else
	{
	   tempcount=8;
	
	}		
	IAP_Read(p,address,tempcount);   //读出32个或者4个字节数据
	for(i=0;i<tempcount;i++)
	{
	
	  if(p[i]==0xffffffff)
    {
		
		}
		else
		{	
			j=1;  //否则不为空数据
		  break;
		}
	}
	if(j==1)
	{
	  return(ERROR);	
	}
	else
	{
	  return(SUCCESS);
	}
	
   
}

signed char FindLastUsedPage(unsigned char block)
{
	
	signed char i;
	unsigned char ret;
	uint32_t addr=0;
	switch(block)
	{
		case 0:   addr=BLOCK0_addr; break;
		case 1:   addr=BLOCK1_addr; break;
		case 2:   addr=BLOCK2_addr; break;
	}
	for(i=PAGECOUNT-1;i>=0;i--)  //i为页，从最后一页31页开始查询32个字节是否为空
	{
		ret=R_FDL_BlankCheck((uint32_t)addr+(uint32_t)i*PAGESIZE,PAGESIZE);
		if(ret==ERROR)break; //如果此页的数据不为空，跳出
		WDT_Restart();
	}
	return(i);
} 

signed char FindLastDataOkPage(unsigned char block)
{
	signed char i;
	unsigned char j;
	unsigned char p[PAGESIZE];
	uint32_t pt[8];
	uint32_t addr=0;
	switch(block)
	{
		case 0:   addr=BLOCK0_addr; break;
		case 1:   addr=BLOCK1_addr; break;
		case 2:   addr=BLOCK2_addr; break;
	}
	for(i=PAGECOUNT-1;i>=0;i--)
	{
		WDT_Restart();
		IAP_Read(pt, addr+(uint32_t)i*PAGESIZE,8);   //读出32个字节数据

   for(j=0;j<8;j++)
	{
	  p[(j*4)+3]=(unsigned char)((pt[j]&0xff000000)>>24);
		p[(j*4)+2]=(unsigned char)((pt[j]&0x00ff0000)>>16);
		p[(j*4)+1]=(unsigned char)((pt[j]&0x0000ff00)>>8);
    p[j*4]=(unsigned char)((pt[j]&0x0000ff));
	}
			
		if(CheckPageData(p)==SUCCESS)break;
		WDT_Restart();
	}
	return(i);
}

signed char FindEmptyPage_3Block(void)
{
	 
	signed char page=0;
	unsigned char i;
	signed char temp;
	for(i=0;i<3;i++)
	{
		temp=FindLastUsedPage(i);
		temp++;
		if(page<temp)page=temp;
		WDT_Restart();
	}
	return(page);
	
} 

unsigned char WriteMem_3BLOCK_Once(uint8_t *p,unsigned char *page)
{
	
	unsigned char i,j,tempdata[32];
	unsigned char ret;
	uint32_t addr=0,addr1=0;
	unsigned char nc=0;
	uint32_t tempbuf[8];
	if(*page>PAGECOUNT)
	{
		return(ERROR);
	}
	else if(*page==PAGECOUNT) //1k的空间已写满
	{
		*page=0;
		nc=1;
	}
   
	for(i=0;i<3;i++)
	{

		switch(i)
	  {
		case 0:   addr1=BLOCK0_addr; break;
		case 1:   addr1=BLOCK1_addr; break;
		case 2:   addr1=BLOCK2_addr; break;
	  }
		if(nc!=0)
		{
			EraseSector(addr1);//页擦除
	    EraseSector(addr1+512);//页擦除
		}
		
		
		addr=addr1+(uint32_t)*page*PAGESIZE;

		//ret= flash_write(addr,PAGESIZE,p);//写入32个字节数据 
		ret= ProgramPage(addr,PAGESIZE,p);//写入32个字节数据
		if(ret!=0)
		{	
 			
			return(ERROR);
		}

	}
  
	return(SUCCESS);
}

void WriteMem_3BLOCK(unsigned char *p)
{
	unsigned char ret;
	unsigned char page[1];
	//PtmemTOLong(p);
	page[0]=FindEmptyPage_3Block();
//	page[0]=0;
	while(1)
	{
		ret=WriteMem_3BLOCK_Once(p,page);
		if(ret==SUCCESS)
		{
			return;
		}
		page[0]++;  //如果写入页为成功，进入下页继续写。
		WDT_Restart();
	}

}

void OrderPl(pfdl_pagelist *pl,unsigned char count)
{
	signed char page=-1,num=-1;
	unsigned char i,j;
	unsigned char imax;
	for(j=0;j<(unsigned char)(count-1);j++)
	{
		page=-1;
		num=-1;
		imax=0;
		for(i=j;i<count;i++)
		{
			if(page<pl[i].page)
			{
				num=pl[i].numb;
				page=pl[i].page;
				imax=i;
			}
		}
		if(num==-1)return;
		pl[imax].page=pl[j].page;
		pl[imax].numb=pl[j].numb;
		pl[j].page=page;
		pl[j].numb=num;
	}
}

unsigned char ReadMem_3BLOCK(unsigned char *p)
{
	pfdl_pagelist pl[3];
	uint32_t ptemp[8];
  unsigned char ptemp1[32];
	unsigned char i,j;
	uint32_t addr;
  
	for(i=0;i<3;i++)
	{
		WDT_Restart();
		pl[i].numb=i;
		pl[i].page=FindLastDataOkPage(BLOCK[i]);
	//	pl[i].page=0;
	}
	OrderPl(pl,3);
	if(pl[0].page>=0)
	{
		WDT_Restart();
		addr=BLOCK0_addr+(uint32_t)PAGESIZE*pl[0].page;
		IAP_Read(ptemp, addr,8);
		
	for(j=0;j<8;j++)
	{
	  p[(j*4)+3]=(unsigned char)((ptemp[j]&0xff000000)>>24);
		p[(j*4)+2]=(unsigned char)((ptemp[j]&0x00ff0000)>>16);
		p[(j*4)+1]=(unsigned char)((ptemp[j]&0x0000ff00)>>8);
    p[j*4]=(unsigned char)((ptemp[j]&0x0000ff));
	}
	
		
		if(CheckPageData(PtMEM)==SUCCESS)
		{

			return(SUCCESS);
		}
	}
 
	return(ERROR);
}
void ReadMem_3BLOCK_Reset(unsigned char *p)
{
	if(ReadMem_3BLOCK(p)==ERROR)
	{
	      ReadCardErrNo=2;
			  Lcdstate=LCD_MEMERR;
			  flag_FirstPowerSupply=1;
	}
}


unsigned char GetRemainDec(unsigned char *p)
{
	signed int i;
	unsigned char ret;
	uint32_t temp1;
//	R_FDL_Init();  
	for(i=255;i>=0;i--)
	{
		ret=R_FDL_BlankCheck(BLOCK3_addr+i*4,4);
//		ret=R_FDL_BlankCheck(0xc00+i*4,4);
		if(ret!=SUCCESS)
			break;
		WDT_Restart();
	}
	while(i>=0)
	{
		IAP_Read(&temp1, BLOCK3_addr+i*4, 1);
//		R_FDL_Read(p,0xc00+i*4,4);
		LONGToPt3(temp1,p);
		if((p[0]==(unsigned char)(~p[1]))&&(p[2]==(unsigned char)(~p[3])))
		{
//			PFDL_Close(); 
			return(SUCCESS);
		}
		i--;
		WDT_Restart();
	}
//	PFDL_Close(); 
	p[0]=0;
	p[1]=0xff;
	p[2]=0;
	p[3]=0xff;
	return(ERROR);
}

unsigned char GetRemainDecDp2(unsigned char *p)
{
	signed int i;
	unsigned char ret;
	uint32_t temp1;
//	R_FDL_Init();  
	for(i=255;i>=0;i--)
	{
		ret=R_FDL_BlankCheck(BLOCK4_addr+i*4,4);
			IAP_Read(&temp1, BLOCK4_addr+i*4, 1);
//		ret=R_FDL_BlankCheck(0xc00+i*4,4);
 		if(ret!=SUCCESS)
			break;
		WDT_Restart();
	}
	while(i>=0)
	{
		IAP_Read(&temp1, BLOCK4_addr+i*4, 1);
//		R_FDL_Read(p,0xc00+i*4,4);
		LONGToPt3(temp1,p);
		if((p[0]==(unsigned char)(~p[2]))&&(p[1]==(unsigned char)(~p[3])))
		{
			g_plusdp=p[1];
			
			g_plusdp=g_plusdp<<8;
			g_plusdp|=p[0];
			PlusCount=g_plusdp;
//			PFDL_Close(); 
			return(SUCCESS);
		}
		i--;
		WDT_Restart();
	}
//	PFDL_Close(); 
	p[0]=0;
	p[1]=0;
	p[2]=0xff;
	p[3]=0xff;
	return(ERROR);
}
unsigned char WriteRemainDec(unsigned char *p)
{
	
	signed int i;
	unsigned char j=3;
	unsigned char ret;
	//uint32_t temp1;
	//temp1=Pt3ToLONG(p);
//	R_FDL_Init();  
	for(i=255;i>=0;i--)
	{
		ret=R_FDL_BlankCheck(BLOCK3_addr+i*4,4);
		if(ret!=SUCCESS)break;
		WDT_Restart();
	}
	i++;
	while(j--)
	{
		while(i<256)
		{
//			ret=R_FDL_ExecuteWrite(p,0xc00+i*4,4);
			//ret=flash_write(BLOCK3_addr+i*4,4,p);
			ret=ProgramPage(BLOCK3_addr+i*4,4,p);
			if(ret==0)
			{
//				PFDL_Close(); 
				return(SUCCESS);
			}
//			PFDL_Close(); 
//			R_FDL_Init();  
			i++;
			WDT_Restart();
		}
		i=0;
		EraseSector(BLOCK3_addr);
		EraseSector(BLOCK3_addr+512);
//		R_FDL_Erase(BLOCKDEC);
	  }
//	PFDL_Close(); 
	return(ERROR);
	
} 
unsigned char WriteRemainDecDp2(unsigned char *p)
{
	
	signed int i;
	unsigned char j=3;
	unsigned char ret;
	uint32_t temp1;
	//temp1=Pt3ToLONG(p);
//	R_FDL_Init();  
	for(i=255;i>=0;i--)
	{
		ret=R_FDL_BlankCheck(BLOCK4_addr+i*4,4);
		if(ret!=SUCCESS)break;
		WDT_Restart();
	}
	i++;
	while(j--)
	{
		while(i<256)
		{
//			ret=R_FDL_ExecuteWrite(p,0xc00+i*4,4);
			ret=ProgramPage(BLOCK4_addr+i*4,4,p);
				
			if(ret==0)
			{
//				PFDL_Close(); 
				return(SUCCESS);
			}
//			PFDL_Close(); 
//			R_FDL_Init();  
			i++;
			WDT_Restart();
		}
		i=0;
		EraseSector(BLOCK4_addr);
		EraseSector(BLOCK4_addr+512);
//		R_FDL_Erase(BLOCKDEC);
	  }
//	PFDL_Close(); 
	return(ERROR);
	
} 
unsigned char CheckReadMem(void)
{
  if(ReadMem_3BLOCK(PtMEM)==ERROR)
	{
		ClearP(PtMEM,MA_COUNT);
		CalCrcForPage(PtMEM);
    ReadCardErrNo=2;
		Lcdstate=LCD_MEMERR;
	  flag_FirstPowerSupply=1;
		return (ERROR);
	}
	if(GetRemainDec(PtDec)==ERROR)
	{     
			  ReadCardErrNo=5;
			  Lcdstate=LCD_MEMERR;
			  flag_FirstPowerSupply=1;
		    return (ERROR);
	}
	else
	{
	   flag_FirstPowerSupply=0;
	
	}
	
		
	return (SUCCESS);

}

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
	p[3]=pt[3];
	p[2]=pt[2];
	p[1]=pt[1];
	p[0]=pt[0];
	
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
		WDT_Restart();
		CalCrcForPage(PtMEM);
		WriteMem_3BLOCK(PtMEM);
		WDT_Restart();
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
	WDT_Restart();
	CalCrcForPage(PtMEM);
	WriteMem_3BLOCK(PtMEM);
	WDT_Restart();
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
	unsigned char i,j[2];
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



#if defined (__CC_ARM)
#pragma arm section code        // Arm Compiler 5
#elif defined (__ARMCC_VERSION) && (__ARMCC_VERSION > 6010050)
#pragma clang section text = "" // Arm Compiler 6
#endif
