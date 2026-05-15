/*********************************************************************************************
*Copyright (C), 2017, Shanghai Eastsoft Microelectronics Co., Ltd.
*文件名:  Hardware.h
*作  者:  LJZ
*版  本:  V1.00
*日  期:  2017/06/29
*描  述:  硬件设置文件
*备  注:  适用于HRSDK-GDB-HR8P506 V1.0
          本软件仅供学习和演示使用，对用户直接引用代码所带来的风险或后果不承担任何法律责任。
******************************************************************************************/
#include "main.h"

#define ERR  0
#define OK  1

#define RS485_RE_EN    PORT_SetBit(PORTD, PIN4);  
#define RS485_SEND_EN  PORT_ClrBit(PORTD, PIN4);  

//void IRQ12_Handler(void) __attribute__((alias("uart1_send_IRQ_Handler")));


extern unsigned char g_plusdp;
extern unsigned char PtMEM[MA_COUNT];
extern int32_t Remain;//带符号的剩余电量
extern uint32_t Total;//无符号的总用电量
extern unsigned char PtDec[4];
extern unsigned char PtDecDp2[4];
unsigned char Flag_RelayOff;
extern unsigned char flag_disstate;
extern uint16_t PowerValue;
unsigned char Standard845;
  unsigned char TABLE_BROADCAST[6]={0X99,0X99,0X99,0X99,0X99,0X99};
  unsigned char TABLE_TP[6]={0XAA,0XAA,0XAA,0XAA,0XAA,0XAA};
 extern unsigned char ReadCardErrNo;
 extern unsigned char Flag_POver;
 extern unsigned char Lcdstate;
 extern unsigned char Beep_State;
 extern unsigned short int g_u16Com1Lth01;
 extern unsigned char relaystate;//继电器状态
 extern int32_t gb_gml;
	extern unsigned char flag_InsertingCard;

//void uart1_send_IRQ_Handler(void)
//{
//	  INTC_ClearPendingIRQ(ST1_IRQn);
//	  Uart1_SendInt();
//}
void delay1us(uint32_t u32Cnt)
{

		 unsigned char i;
    
    
    while(u32Cnt-- > 0)
    {
     for(i=1;i>0;i--);			
    }
}
void ClearPt(unsigned char *p,unsigned char cnt)// 按字节清变量(首地址，个数)
{
	unsigned char i;
	for(i=0;i<cnt;i++)
	{
		p[i] = 0;
	}
}
void UlongToBCD(unsigned long lng, unsigned char *p)
{
	signed char i,j;
	unsigned char cy,cy1;
	ClearPt(p,5);
	for(i=0;i<32;i++)
	{
		cy = (unsigned char)(lng>>31);
		lng = lng << 1;
		for(j = 0; j < 5;j ++)
		{
			cy1 = (unsigned char)(p[j] >> 7);
			p[j] = (unsigned char)(p[j] << 1);
			p[j] = (unsigned char)(p[j] | cy);
			cy = cy1;
		}
		if(i == 31) return;
		for(j = 0;j < 5;j ++)
		{
			cy = (unsigned char)(p[j]+0x03);
			if((cy&0x08) == 0x08)
			{
				p[j] = cy;
			}
			cy = (unsigned char)(p[j] + 0x30);
			if((cy&0x80) == 0x80)
			{
				p[j] = cy;
			}
		}
	}
}
signed long Pt4ToLong(unsigned char *p)
{
	signed long lng;
	lng = p[0];
	lng <<= 8;
	lng |= p[1];
	lng <<= 8;
	lng |= p[2];
	lng <<= 8;
	lng |= p[3];
	return(lng);
}
void PtCopy1(unsigned char *source,unsigned char *target,unsigned char start,unsigned char count)
{
	unsigned char i;
	for(i=0;i<count;i++)
		target[count-i-1]=source[start+i];
}
unsigned char ReadAddr(unsigned char *p)
{
	if(p[FA_LEN] != 0) return(DLTERR_LEN);
	p[FA_ADDR]=PtMEM[MA_DN+5];
	p[FA_ADDR+1]=PtMEM[MA_DN+4];
	p[FA_ADDR+2]=PtMEM[MA_DN+3];
  p[FA_ADDR+3]=PtMEM[MA_DN+2];
	p[FA_ADDR+4]=PtMEM[MA_DN+1];
	p[FA_ADDR+5]=PtMEM[MA_DN];
	p[FA_DATASTART]=PtMEM[MA_DN+5];
	p[FA_DATASTART+1]=PtMEM[MA_DN+4];
	p[FA_DATASTART+2]=PtMEM[MA_DN+3];
  p[FA_DATASTART+3]=PtMEM[MA_DN+2];
	p[FA_DATASTART+4]=PtMEM[MA_DN+1];
	p[FA_DATASTART+5]=PtMEM[MA_DN];

			return(DLT_OK);
}
unsigned char WriteAddr(unsigned char *p)
{
 	if(p[FA_LEN] != 6) return(DLTERR_LEN);
	PtMEM[MA_DN+5]=p[FA_DATASTART];
	PtMEM[MA_DN+4]=p[FA_DATASTART+1];
	PtMEM[MA_DN+3]=p[FA_DATASTART+2];
	PtMEM[MA_DN+2]=p[FA_DATASTART+3];
	PtMEM[MA_DN+1]=p[FA_DATASTART+4];
	PtMEM[MA_DN]=p[FA_DATASTART+5];
			CalCrcForPage(PtMEM);
			WriteMem_3BLOCK(PtMEM);
		return(DLT_OK);
	  
}

//**********************************************************************//
//功能描述: 通过串口发送数据
//函数描述: 
//*********************************************************************//
void SendDataByUSART1(unsigned char *pSendData,unsigned short int u16Length)
{
	unsigned short int i;
	unsigned char ctime_send_wait;
   INTC_ClearPendingIRQ(ST1_IRQn);
	RS485_SEND_EN;
  UART1_Send(pSendData,u16Length);
	ctime_send_wait = 250;
			while(ctime_send_wait--)
			{
				if(g_uart1_tx_count != 0)
				{
					delay1us(9000);
				}
				else
				{
					break;
				}
			}
//  for(i=0;i<u16Length;i++)
//	{
//	    SCI1->TXD1 =pSendData;
//	
//    while (SCI1->SSR10 & (_0040_SCI_UNDER_EXECUTE | _0020_SCI_VALID_STORED))
//    {
//        
//    };
////		    while (INTC_GetPendingIRQ(ST1_IRQn)==0)
////    {
////        
////    };
////		delay1us(200);
////		 INTC_ClearPendingIRQ(ST1_IRQn);
//	}
		RS485_RE_EN;
	delay1us(200);
	
	
}

unsigned char Dlt_SendData_485(unsigned char *p)
{
	unsigned char i;
	unsigned char crc;
	unsigned char end,ctime_send_wait;
	crc=0;
	for(i=0;i<p[FA_LEN];i++)
	{
		p[FA_DATASTART+i]+=0x33;	
	}
	end=(unsigned char)(p[FA_LEN]+10);
	for(i=0;i<end;i++)
		crc+=p[i];
	p[end]=crc;
	p[end+1]=0x16;
//	SendDataByUSART1(p,p[FA_LEN]+12);
  UART1_Start();
  RS485_SEND_EN;
  UART1_Send(p,p[FA_LEN]+12);
	ctime_send_wait = 250;
			while(ctime_send_wait--)
			{
				if(g_uart1_tx_count != 0)
				{
					delay1us(9000);
				}
				else
				{
					break;
				}
			}
	RS485_RE_EN	
	return(OK);
}
unsigned char CheckDltCrc(unsigned char *p)
{
	unsigned char i;
	unsigned char crc;
	unsigned char end;
	crc=0;
	end=(unsigned char)(p[FA_LEN]+10);
	for(i=0;i<end;i++)
		crc+=p[i];
	if(p[end]!=crc)return(ERR);
	if(p[end+1]!=0x16)return(ERR);
	for(i=0;i<p[FA_LEN];i++)
	{
		p[FA_DATASTART+i]-=0x33;	
	}
	return(OK);
}
//void RealClearCardPro(void)
//{
//	unsigned char j;
//		WDT_Restart();	
//	Remain=0;
//	Total=0;
//  Flag_POver=0;
// 	WDT_Restart();
//		EraseSector(BLOCK0_addr);
//		EraseSector(BLOCK0_addr+512);
//		EraseSector(BLOCK1_addr);
//		EraseSector(BLOCK1_addr+512);
//		EraseSector(BLOCK2_addr);
//		EraseSector(BLOCK2_addr+512);
//		EraseSector(BLOCK3_addr);
//		EraseSector(BLOCK3_addr+512);
//		EraseSector(BLOCK4_addr);
//		EraseSector(BLOCK4_addr+512);
//	PtDec[0]=0;
//	PtDec[1]=0xff;
//	PtDec[2]=0;
//	PtDec[3]=0xff;
//	WriteRemainDec(PtDec);
//	WDT_Restart();
//		g_plusdp=0;////////////////////////////////////////////////////////////////////////////////////////////////////////20230814
//		PtDecDp2[0]=0;
//	  PtDecDp2[1]=0;
//		PtDecDp2[2]=0xff;
//	  PtDecDp2[3]=0xff;
//	WriteRemainDecDp2(PtDecDp2);
//	WDT_Restart();
//	CalCrcForPage(PtMEM);
//	WriteMem_3BLOCK(PtMEM);
//		WDT_Restart();
//	ReadCardErrNo=0;
//}
unsigned char WriteData(unsigned char *p)
{
	unsigned char page,addr,cnt;
	unsigned char door,loop;
	//long lng;
	unsigned char ret;
			int32_t lng;
	uint32_t lng1;
	int rm;
	lng=Pt4ToLong(p+FA_DATASTART);
	switch(lng)
	{
		case DI_WRITEADDR:
			if(p[FA_LEN]!=18)return(DLTERR_LEN);
		  if(flag_InsertingCard==1)//判断插卡
			{
			PtCopy(p+WRITEDATA_DATA,PtMEM+MA_DN,0,6);
			CalCrcForPage(PtMEM);
			WriteMem_3BLOCK(PtMEM);
			}
		break;
		case DI_WRITEPARA:
			if(p[FA_LEN]!=16)return(DLTERR_LEN);
			PtMEM[MA_POWER]=p[WRITEDATA_DATA];
			CalCrcForPage(PtMEM);
			WriteMem_3BLOCK(PtMEM);
				break;
		#ifdef __DLT645_RED__
		case DI_WRITETN:
			if(p[FA_LEN]!=13)return(DLTERR_LEN);
			PtCopy(p+WRITEDATA_DATA,PtMEM+MA_TN,0,1);
			CalCrcForPage(PtMEM);
			WriteMem_3BLOCK(PtMEM);		
		break;
		#endif
		case DI_WRITEFORCE:
			if(p[FA_LEN]!=13)return(DLTERR_LEN);
			WriteForce(p[WRITEDATA_DATA]);
			if((IsClearMode()==TRUE)||(IsTestMode()==TRUE))
			{
				PtMEM[MA_DEPT]=0XFF;
				PtMEM[MA_USER]=0XFF;
				PtMEM[MA_USER+1]=0XFF;
			}
			CalCrcForPage(PtMEM);
			WriteMem_3BLOCK(PtMEM);
		break;
		case DI_CLEAR:
			if(p[FA_LEN]!=13)return(DLTERR_LEN);
			if(p[WRITEDATA_DATA]==0X96)
			{
				ClearPtMEM(PtMEM,1);
				RealClearCardPro();
				Remain=0;
			}
		break;
		default:
			return(DLTERR_PARA);
	}
	
	return(DLT_OK);
}
unsigned char Dlt_WriteData_485(unsigned char *p)
{
	unsigned char ret;
	ret=WriteData(p);
	if(ret==DLT_OK)
	{
		p[FA_CONTROL]|=0X80;
		p[FA_LEN]=0;
		Dlt_SendData_485(p);
		return(OK);
	}
	return(ERR);
}
unsigned char ReadData(unsigned char *p)
{
	unsigned long  di;
	unsigned long bc;
	unsigned char tmp;
	unsigned char addrlen;
	unsigned char minus;
	unsigned char pb[5];
	di=Pt4ToLong(p+FA_DATASTART);
	switch(di)
	{
		case DI_READDATA:
			ClearP(p+FA_DATASTART,SLEN_READDATA);
			if(p[FA_LEN]!=RLEN_READDATA)return(DLTERR_LEN);
			PtCopy(PtMEM,p+FA_DATASTART+4,0,MA_COUNT);
			p[FA_DATASTART+36]=PtDec[0];
			p[FA_DATASTART+37]=PtDec[2];
			p[FA_DATASTART+38]=REV;
			#ifdef __SX__
				#ifdef __T5557__
				p[FA_DATASTART+39]=0X11;
				#else
				p[FA_DATASTART+39]=0X01;
				#endif
			#else
				#ifdef __T5557__
				p[FA_DATASTART+39]=0X10;
				#else
				p[FA_DATASTART+39]=0X00;
				#endif			
			#endif
	  	Flag_RelayOff=flag_disstate-1;
			p[FA_DATASTART+39]+=(Flag_RelayOff*0X80);
			IntToPt2(PowerValue,p+FA_DATASTART+40);
			p[FA_LEN]=SLEN_READDATA;
			p[FA_CONTROL]|=0X80;
			return(DLT_OK);
		break;
		case DI_READTE:
			ClearP(p+FA_DATASTART,SLEN_READTE);
			if(p[FA_LEN]!=RLEN_READTE)return(DLTERR_LEN);
			if(Standard845==0)
		{
			p[14]=0x00;//总用电量
			p[15]=PtMEM[MA_TOTAL];
			p[16]=PtMEM[MA_TOTAL+1];
			p[17]=PtDec[2];
		}
			else
			{
			bc=GetTE();
			bc*=10;
			UlongToBCD(bc,pb);
			PtCopy(pb,p+FA_DATASTART+4,0,4);
			}
			p[FA_LEN]=SLEN_READTE;
			p[FA_CONTROL]|=0X80;
			return(DLT_OK);	
		break;
		case DI_READZXTE:
			ClearP(p+FA_DATASTART,SLEN_READZXTE);
			if(p[FA_LEN]!=RLEN_READZXTE)return(DLTERR_LEN);
			if(Standard845==0)
		{
			p[14]=0x00;//总用电量
			p[15]=PtMEM[MA_TOTAL];
			p[16]=PtMEM[MA_TOTAL+1];
			p[17]=PtDec[2];
		}
			else
			{
			bc=GetTE();
			bc*=10;
			UlongToBCD(bc,pb);
			PtCopy(pb,p+FA_DATASTART+4,0,4);
			}
			p[FA_LEN]=SLEN_READZXTE;
			p[FA_CONTROL]|=0X80;
			return(DLT_OK);	
		break;
		default:return(DLTERR_PARA);
	}
}
unsigned char Dlt_ReadData_485(unsigned char *p)
{
	unsigned char ret;
	ret=ReadData(p);
	if(ret==DLT_OK)
	{
		Dlt_SendData_485(p);
		return(OK);
	}
	return(ERR);
}
unsigned char CheckAddr(unsigned char *p)
{
	unsigned char i;
	unsigned char pdec[5];
	UlongToBCD(Pt2ToInt(PtMEM+MA_USER),pdec);
	i=p[0];
	if(i==BYTN)
	{
		if(p[5]==PtMEM[MA_TN])return(TRUE);
		return(FALSE);
	}
	if(i==BYUN)
	{
		if(IsPEqu(p+3,PtMEM+MA_DEPT,3)==LREQU)return(TRUE);
		return(FALSE);
	}
	if(IsPEqu(p,TABLE_TP,6)==LREQU)return(TRUE);
	for(i=0;i<6;i++)
	{
		if((p[i]!=0xaa)&&(p[i]!=PtMEM[MA_DN+i]))
			break;
	}
	if(i==6)
	{
		Standard845=0;
		return(TRUE);
	}
	else
	{
		for(i=0;i<6;i++)
		{
			if((p[6-i-1]!=0xaa)&&(p[6-i-1]!=PtMEM[MA_DN+i]))break;
		}
		if(i==6)
		{
				Standard845=1;
				return(TRUE);			
		}
		else
		{
			return(FALSE);
		}
	}

	return(TRUE);
}
//void Com0_Manage01(void)
//{
//	unsigned char  u8ErrType=0x00;
//	
//	unsigned char i;
//  unsigned char ret;
//	if(g_u8Com1Buf01[0]==0x68)
//	{    
//		if((g_u8Com1Buf01[8]&0x80)==0x80)//其他从站应答帧，不进行处理//
//		{
//			return;
//		}
//	}
//	Wdt_Feed();
//	if((g_u8Com1Buf01[0]==0x68)&&
//	(
//		(
//			(g_u8Com1Buf01[2]==g_u8Met_Add[0])&&(g_u8Com1Buf01[3]==g_u8Met_Add[1])&&(g_u8Com1Buf01[4]==g_u8Met_Add[2])&&(g_u8Com1Buf01[5]==g_u8Met_Add[3])&&(g_u8Com1Buf01[6]==g_u8Met_Add[4])
//		) 
//		||
//		(
//			(g_u8Com1Buf01[2]==0x99)&&(g_u8Com1Buf01[3]==0x99)&&(g_u8Com1Buf01[4]==0x99)&&(g_u8Com1Buf01[5]==0x99)&&(g_u8Com1Buf01[6]==0x99)
//		)
//	)
//	
//	)//地址是否对应,必须由0x68开始计数
//	{
//			u8ErrType=Com0_CEK();	
//	    if(u8ErrType==0x00)//正确//
//	    {

//				for(i=10;i<=(g_u16Com1Lth01-3);i++)//接收数据域数据减33H，不改变校验码，校验码在以下处理中不再核对//	
//				{
//					g_u8Com1Buf01[i]=g_u8Com1Buf01[i]-0x33;
//				}
//	
//			
//				Wdt_Feed();	
//					if(g_u8Com1Buf01[11]==0X11)
//				{
//					ret=Dlt_ReadData(g_u8Com1Buf01);
//				//	return(ret);
//				}
//				else if(g_u8Com1Buf01[11]==0X04)
//				{	
//					ret=Dlt_WriteData(g_u8Com1Buf01);
//				//	return(ret);
//				}
//				
//			}
//	    else //错误//
//	    {            
//				delay1us(10000);	
//				Wdt_Feed();		
//				Com0SendBackCmd(u8ErrType,0x0000);
//	    }	 
//   }
//   else //地址不正确则返回//
//   {
//		return;
//   }
//}

unsigned char Process_485(unsigned char *Pt485)
{
	unsigned char *p;
	unsigned char BroadCast;
	unsigned char ret;
	p=Pt485;
	if(p[FA_START1]!=0X68)return(ERR);
	if(p[FA_START2]!=0X68)return(ERR);
	if (g_u8Com1Buf01[0]!=0x68)
	{
		return(ERR);  //数据不完整//
	}
			if ( g_u16Com1Lth01!=(Pt485[9]+12)) //比较长度//
	{
		return(ERR);  //长度不正确，数据不完整//
	}

	if ((Pt485[g_u16Com1Lth01-1]!=0x16))//结尾//
	{
		return(ERR);  //数据不完整//
	}
	if(CheckDltCrc(p)==ERR)return(ERR);
	if((p[FA_CONTROL]&0XE0)!=0)return(ERR);
	if(IsPEqu(p+FA_ADDR,TABLE_BROADCAST,6)==LREQU)BroadCast=TRUE;
	else if(CheckAddr(p+FA_ADDR)==TRUE)BroadCast=FALSE;
	else return(FALSE);
	//Led_WriteAll(0);
	if(Standard845==1)
	{
		PtCopy1(PtMEM+MA_DN,p+FA_ADDR,0,6);
	}
	else
	{
		PtCopy(PtMEM+MA_DN,p+FA_ADDR,0,6);
	}

	if(p[FA_CONTROL]==DLTCMD_READDATA)
	{
		ret=Dlt_ReadData_485(p);
		return(ret);
	}
	else if(p[FA_CONTROL]==DLTCMD_WRITEDATA)
	{	
		ret=Dlt_WriteData_485(p);
		return(ret);
	}
			else if(p[FA_CONTROL]==DLTCMD_READADDR)
	{	
		ret=ReadAddr(p);
			if(ret==DLT_OK)
	{
		p[FA_CONTROL]|=0x80;
		p[FA_LEN]=0;
		Dlt_SendData_485(p);
	}
		return(ret);
	}
		else if(p[FA_CONTROL]==DLTCMD_WRITEADDR)
	{	
		ret=WriteAddr(p);
		if(ret==DLT_OK)
	{
		p[FA_CONTROL]|=0x80;
		p[FA_LEN]=6;
		Dlt_SendData_485(p);
	}
		return(ret);
	}
	else return(ERR);
}