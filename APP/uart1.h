/******************************************************************************************
*Copyright (C), 2017, Shanghai Eastsoft Microelectronics Co., Ltd.
*文件名:  uart0.h
*作  者:  Liut
*版  本:  V1.01
*日  期:  2017/06/29
*描  述:  UART0串口模块程序头文件
*备  注:  适用于HRSDK-GDB-8P506
          本软件仅供学习和演示使用，对用户直接引用代码所带来的风险或后果不承担任何法律责任。
********************************************************************************************/
#ifndef __uart1_H__
#define __uart1_H__

#include "uart1.h"

/***********************************************************************************************************************
Global functions
***********************************************************************************************************************/
#define DLTBASICLEN		12
#define DLTCNTADDR		9

#define RS485TIMEOUT	2
#define REDTIMEOUT	2

#define TRANBUFFLEN	162
#define WAIT485		50
#define WAITRED		10

#define FA_START1		0
#define FA_ADDR			1
#define FA_START2		7
#define FA_CONTROL		8
#define FA_LEN			9
#define FA_DATASTART	10

//2.4	ReadData
#define DLTCMD_READDATA		0X11

#define READDATA_DI		0X0A

//2.5	WriteData
#define DLTCMD_WRITEDATA	0X14
#define SLEN_WRITEDATA		0
#define WRITEDATA_DI		0X0A
#define WRITEDATA_PASS		0X0E
#define WRITEDATA_OP		0X12
#define WRITEDATA_DATA		0X16

#define DI_READDATA 	0XEEEF0101
#define RLEN_READDATA	4
#define SLEN_READDATA	52

#define DI_WRITEADDR 	0XEEEF0003
#define RLEN_WRITEADDR	18
#define SLEN_WRITEADDR	0

#define	DI_WRITETN	0XEEEF0002
#define RLEN_WRITETN	13
#define SLEN_WRITETN	0

#define	DI_WRITEPARA 0xEEEF0004
#define RLEN_WRITEPARA	16
#define SLEN_WRITEPARA	0

#define DI_CLEAR	0XEFFEAAAA
#define RLEN_CLEAR	13
#define SLEN_CLEAR	0

#define DI_WRITEFORCE	0XEEEF0007
#define RLEN_WRITEFORCE	13
#define SLEN_WRITEFORCE	0

#define DI_READTE	0X00000000
#define RLEN_READTE	4
#define SLEN_READTE	8

#define DI_READZXTE	0X00010000
#define RLEN_READZXTE	4
#define SLEN_READZXTE	8

#define DI_READDATA 	0XEEEF0101
#define RLEN_READDATA	4
#define SLEN_READDATA	52

#define DI_WRITEADDR 	0XEEEF0003
#define RLEN_WRITEADDR	18
#define SLEN_WRITEADDR	0

#define	DI_WRITETN	0XEEEF0002
#define RLEN_WRITETN	13
#define SLEN_WRITETN	0

#define	DI_WRITEPARA 0xEEEF0004
#define RLEN_WRITEPARA	16
#define SLEN_WRITEPARA	0

#define	DI_WRITESD 0xEEEF0101
#define RLEN_WRITESD	60
#define SLEN_WRITESD	60

#define DI_CLEAR	0XEFFEAAAA
#define RLEN_CLEAR	13
#define SLEN_CLEAR	0

#define DI_WRITEFORCE	0XEEEF0007
#define RLEN_WRITEFORCE	13
#define SLEN_WRITEFORCE	0

#define DI_READTE	0X00000000
#define RLEN_READTE	4
#define SLEN_READTE	8

#define BYTN	0XF0
#define BYUN	0XF1
#define DLT_OK	0

//2.6	ReadData
#define DLTCMD_READADDR		0X13


//2.7	WriteData
#define DLTCMD_WRITEADDR	0X15




#define DLTERR_NMBERR			0X01
#define DLTERR_ILLEGAL			0x03
#define DLTERR_BUYCOUNTERR		0X04
#define DLTERR_CODEERR			0X05
#define DLTERR_PSWBROKEN		0x06
#define DLTERR_PSWWRONG1		0x07
#define DLTERR_MONEYLIMERR		0X08
#define DLTERR_MONEYGETED		0x09
#define DLTERR_DNWRONG			0x10
#define DLTERR_AREAWRONG		0x11

#define DLTERR_MODE	0x31
#define DLTERR_PARA	0x32
#define DLTERR_PASS	0x33
#define DLTERR_WAY	0x34
#define DLTERR_LEN	0x35
#define DLTERR_DOOR	0x36
#define DLTERR_CMD	0x37
#define DLTERR_LOOP	0x38
#define DLTERR_NOTEXIST	0X39
extern unsigned char g_u8Met_Add[6];
 extern unsigned char g_u8Com1Timer01;
 extern unsigned short int g_u16Com1Lth01;
 extern unsigned short int g_u16Com1Cnt01;
 extern unsigned short int g_b1Com1Over01;
 extern unsigned char  g_b1Com1Ing01;
 extern unsigned char  g_u8Com1Buf01[301]; 
 extern unsigned short int g_u16Com1Lth10;
#define COM01_TIMER 		25		//单位4ms//CPU1与上位机485通信字节等待时间为40ms
unsigned char Process_485(unsigned char *Pt485);

#endif


