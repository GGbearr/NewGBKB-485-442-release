/******************************************************************************************
*Copyright (C), 2017, Shanghai Eastsoft Microelectronics Co., Ltd.
*文件名:  flash.h
*作  者:  Liut
*版  本:  V1.01
*日  期:  2017/06/28
*描  述:  flash模块程序头文件
*备  注:  适用于HRSDK-GDB-HR8P506
          本软件仅供学习和演示使用，对用户直接引用代码所带来的风险或后果不承担任何法律责任。
*******************************************************************************************/
#include "main.h"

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
		WDT_Clear();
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
		WDT_Clear();
		IAP_Read(pt, addr+(uint32_t)i*PAGESIZE,8);   //读出32个字节数据
//		R_FDL_Read(pt,(uint)block*BLOCK_SIZE+(uint)i*PAGESIZE,PAGESIZE);
   for(j=0;j<8;j++)
	{
	  p[j*4]=(unsigned char)((pt[j]&0xff000000)>>24);
		p[(j*4)+1]=(unsigned char)((pt[j]&0x00ff0000)>>16);
		p[(j*4)+2]=(unsigned char)((pt[j]&0x0000ff00)>>8);
    p[(j*4)+3]=(unsigned char)((pt[j]&0x0000ff));
	}
			
		if(CheckPageData(p)==SUCCESS)break;
		WDT_Clear();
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
		WDT_Clear();
	}
	return(page);
	
} 

unsigned char WriteMem_3BLOCK_Once(uint32_t *p,unsigned char *page)
{
	
	unsigned char i;
	unsigned char ret;
	uint32_t addr=0,addr1=0;
	unsigned char nc=0;
	if(*page>PAGECOUNT)
	{
		return(ERROR);
	}
	else if(*page==PAGECOUNT) //1k的空间已写满
	{
		*page=0;
		nc=1;
	}
//	R_FDL_Init();   
	for(i=0;i<3;i++)
	{
//		if(nc!=0)
//		{
//			IAP_PageErase(BLOCK0_addr);
//			IAP_PageErase(BLOCK1_addr);
//			IAP_PageErase(BLOCK2_addr);
////			R_FDL_Erase(i);    //页擦除
//		}
		switch(i)
	  {
		case 0:   addr1=BLOCK0_addr; break;
		case 1:   addr1=BLOCK1_addr; break;
		case 2:   addr1=BLOCK2_addr; break;
	  }
		if(nc!=0)
		{
			IAP_PageErase(addr1);
//			R_FDL_Erase(i);    //页擦除
		}
		
		
		addr=addr1+(uint32_t)*page*PAGESIZE;
//		addr=(uint)i*BLOCK_SIZE+(uint)*page*PAGESIZE;
//		ret=R_FDL_ExecuteWrite(p,addr,PAGESIZE);		
		ret=IAP_PageProgram(addr,p,PAGESIZE,0);//写入32个字节数据
		if(ret!=SUCCESS)
		{	
//      PFDL_Close();  			
			return(ERROR);
		}

	}
//	PFDL_Close();  
	return(SUCCESS);
}

void WriteMem_3BLOCK(unsigned char *p)
{
	unsigned char ret;
	unsigned char page[1];
	PtmemTOLong(p);
	page[0]=FindEmptyPage_3Block();
	while(1)
	{
		ret=WriteMem_3BLOCK_Once(COPYPTMEM,page);
		if(ret==SUCCESS)
		{
			return;
		}
		page[0]++;  //如果写入页为成功，进入下页继续写。
		WDT_Clear();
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
	unsigned char i,j;
	uint32_t addr;
//	R_FDL_Init();   
	for(i=0;i<3;i++)
	{
		WDT_Clear();
		pl[i].numb=i;
		pl[i].page=FindLastDataOkPage(BLOCK[i]);
	}
	OrderPl(pl,3);
	if(pl[0].page>=0)
	{
		WDT_Clear();
		addr=BLOCK0_addr+(uint32_t)PAGESIZE*pl[0].page;
//		addr=(uint)BLOCK_SIZE*pl[0].numb+(uint)PAGESIZE*pl[0].page;
//		R_FDL_Read(p,addr,PAGESIZE);
		IAP_Read(ptemp, addr,8);
		
	for(j=0;j<8;j++)
	{
	  p[j*4]=(unsigned char)((ptemp[j]&0xff000000)>>24);
		p[(j*4)+1]=(unsigned char)((ptemp[j]&0x00ff0000)>>16);
		p[(j*4)+2]=(unsigned char)((ptemp[j]&0x0000ff00)>>8);
    p[(j*4)+3]=(unsigned char)((ptemp[j]&0x0000ff));
	}
	
		
		if(CheckPageData(p)==SUCCESS)
		{
//			PFDL_Close();
			return(SUCCESS);
		}
	}
//	PFDL_Close();    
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
		WDT_Clear();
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
		WDT_Clear();
	}
//	PFDL_Close(); 
	p[0]=0;
	p[1]=0xff;
	p[2]=0;
	p[3]=0xff;
	return(ERROR);
}
unsigned char WriteRemainDec(unsigned char *p)
{
	
	signed int i;
	unsigned char j=3;
	unsigned char ret;
	uint32_t temp1;
	temp1=Pt3ToLONG(p);
//	R_FDL_Init();  
	for(i=255;i>=0;i--)
	{
		ret=R_FDL_BlankCheck(BLOCK3_addr+i*4,4);
		if(ret!=SUCCESS)break;
		WDT_Clear();
	}
	i++;
	while(j--)
	{
		while(i<256)
		{
//			ret=R_FDL_ExecuteWrite(p,0xc00+i*4,4);
			ret=IAP_WordProgram(BLOCK3_addr+i*4, temp1);
			if(ret==SUCCESS)
			{
//				PFDL_Close(); 
				return(SUCCESS);
			}
//			PFDL_Close(); 
//			R_FDL_Init();  
			i++;
			WDT_Clear();
		}
		i=0;
		IAP_PageErase(BLOCK3_addr);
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


