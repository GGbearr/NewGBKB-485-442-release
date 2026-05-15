/*******************************************************************************************
*Copyright (C), 2017, Shanghai Eastsoft Microelectronics Co., Ltd.
*文件名:  sle4442.H
*作  者:  Liut
*版  本:  V1.01
*日  期:  2017/06/28
*描  述:  ADC模块程序头文件
*备  注:  适用于HRSDK-GDB-8P506
          本软件仅供学习和演示使用，对用户直接引用代码所带来的风险或后果不承担任何法律责任。
*******************************************************************************************/
#ifndef __sle4442_H__
#define __sle4442_H__

//#include "lib_config.h"





#define CARD_COUNT					0X14        //卡的存储字节个数
/*卡操作定义错误代码*/
#define	CARDSTAT_OK			      0x55
#define CARDSTAT_NMBERR			  0X01
#define CARDSTAT_ILLEGAL		  0x03
#define CARDSTAT_BUYCOUNTERR	0X04
#define CARDSTAT_CODEERR		  0X05
#define CARDSTAT_PSWBROKEN		0x06
#define CARDSTAT_PSWWRONG1		0x07
#define CARDSTAT_MONEYLIMERR	0X08
#define CARDSTAT_MONEYGETED		0x09
#define CARDSTAT_LOCK			    0X0F
#define CARDSTAT_ReadFail		  0x27
#define CARDSTAT_WRITEFail		0x28 
#define CARDSTAT_DAMAGE		    0x29  //复位错误，卡损坏 
/*卡密码校验定义错误代码*/
#define	CARDCHECKPSW_OK			     0x13
//#define	CARDCHECKPSW_ERR	       0x11 
//#define	CARDCHECKPSW_FAIL	       0x12 


//SLE4442状态定义
#define Sle4442IDLE  0X00  //t5557处于空闲状态
#define Sle4442XIAODOUSTA 0x01 //如果检测到卡插入,延时40MS,然后再检测一遍
#define Sle4442READ  0x02  //T5557处于读取卡数据状态
#define Sle4442FENXI 0x03  //T5557分析状态，处理不同的卡
#define Sle4442WAIT  0x04  //T5557处于等待状态，等待5557的某项操作完成
#define Sle4442WRITE 0X05  //T5557处于写入卡数据状态
#define Sle4442DONOTHING  0x06 //对T5557卡不进行任何操作
#define Sle4442XIAODOUSTA1 0x07 //如果检测到卡插入,延时28MS,然后再检测一遍





#define CARDTYPE_NEW			      0X01
#define CARDTYPE2_OWN			      0X10
#define CARDTYPE2_LOCK			    0X11
#define CARDTYPE2_RELAYTEST		  0X12
#define CARDTYPE2_CHANGECARD	  0x13
#define CARDTYPE2_CLOSEACCOUNT	0X14
#define CARDTYPE2_FORCE			    0X15

#define CARDPLUGIN			1
#define CARDUNPLUGIN			0

#define CARDBLOCK_WRITE			0X30



#define CU_USER				      0X00   //用户号
#define CU_PULSECONSTANT		0X02   //脉冲常数
#define CU_DEPT				      0X03   //单位号
#define CU_BUY				      0X04   //购买电量
#define CU_BUYCOUNT			    0X06   //购买次数
#define CU_DISALARM			    0X07   //常显报警量
#define CU_ALARM			      0X08   //拉闸报警量
#define CU_PFLAG			      0X09
#define CU_POWER			      0X0A   //限定功率
#define CU_USERNOPASS			  0X0B   //用户号密文
#define CU_SUMPASS			    0X0C   //总密文
#define CU_BUYVALPASS			  0X0E   //电量密文

#define CC_USER				      0X00
#define CC_PULSECONSTANT		0X02
#define CC_DEPT				      0X03
#define CC_REMAIN			      0X04
#define CC_BUYCOUNT			    0X06
#define CC_DISALARM			    0X07
#define CC_ALARM			      0X08
#define CC_OWN				      0X09
#define CC_TOTALBUY		     	0X0A
#define CC_POWER			      0X0C
#define CC_STAT				      0X0D
#define CC_NEGATIVEVAL			0X0E

#define CF_DEPTPASS		0X03
#define CF_PARA				0X04
#define CF_PARA2			0X0F

#define PLUGEFLAG			  0XB6
#define PLAGEFLAGV			0X49



void Sle4442_Init(void);
unsigned char IsTestMode(void);
unsigned char IsClearMode(void);
void KaSle4442Process(void); 



#endif


