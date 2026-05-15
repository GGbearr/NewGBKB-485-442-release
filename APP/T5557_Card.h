/*********************************************************
*Copyright (C), 2017, Shanghai Eastsoft Microelectronics Co., Ltd.
*文件名:  T5557_Card.H
*作  者:  Liut
*版  本:  V1.01
*日  期:  2017/06/28
*描  述:  ADC模块程序头文件
*备  注:  适用于HRSDK-GDB-8P506
          本软件仅供学习和演示使用，对用户直接引用代码所带来的风险或后果不承担任何法律责任。
**********************************************************/
#ifndef __T5557_Card_H__
#define __T5557_Card_H__

//#include "lib_config.h"



#define CARD_COUNT					0X18        //卡的存储字节个数

//电表卡内存储内容宏定义
#define CU_CARDTYPE					0X00        //卡类型区
#define CU_DEPT							0X01        //单位号存储区
#define CU_USER							0X02        //用户号存储区
#define CU_BUYCOUNT					0X04        //用户购买次数
#define CU_BUY							0X05        //购买电量
#define CU_PASS							0X07        //CRC密文校验

//检测卡内存储区域宏定义
#define CC_CARDTYPE				0X00    //换表卡的标志
#define CC_DEPT0					0X01		//换表卡的区域号
#define CC_PASS						0X02		//换表卡的CRC
#define CC_SN							0X03    //表序号
#define CC_DEPT1					0X04    //区域号
#define CC_USER						0X05    //用户号
#define CC_ALARM					0X07		//报警量
#define CC_POWER					0X08		//限定功率
#define CC_OWN						0X09    //赊欠电量
#define CC_LOCK						0X0A    //锁表
#define CC_BUYCOUNT				0X0B    //购买次数
#define CC_REMAIN					0X0C    //剩余量
#define CC_BUY						0X10    //购买总电量
#define CC_SLALARM				0X13    //倍率
#define CC_TE							0X14    //总用电量
#define CC_CRC						0X17

//参数设置卡内存储区域宏定义
#define CP_SN				      0X03
#define CP_ALARM			    0X05
#define CP_SLALARM			  0X06
#define CP_OWN				    0X07
#define CP_POWER			    0X08
#define CP_CRC				    0X17
//赊欠卡内存储区域宏定义
#define CO_ST				      0X03
#define CO_OWN				    0X04
#define CO_CRC				    0X17

//T5557卡类型宏定义
#define USEERCARD    0x13   //用户卡
#define DEBUGCARD    0x14		//调试卡
#define CLEARCARD    0x16  //清零卡
#define DETECTCARD   0x19  //检测卡
#define EXCHANGECARD 0x1a  //换表卡
#define TESTCARD     0x18  //测试卡
#define DIMACARD     0x20  //底码卡
#define SETPARACARD  0x21  //参数设置卡
#define SETOWNCARD   0x22  //赊欠卡
#define SETLOCKCARD  0x23  //锁表卡
#define SETCOLSECARD  0x24 //销户卡
#define SETFORCECARD  0x25 //强制通断电卡

//T5557状态定义
#define T5557IDLE  0X00  //t5557处于空闲状态
#define T5557XIAODOUSTA 0x01 //如果检测到卡插入,延时40MS,然后再检测一遍
#define T5557READ  0x02  //T5557处于读取卡数据状态
#define T5557FENXI 0x03  //T5557分析状态，处理不同的卡
#define T5557WAIT  0x04  //T5557处于等待状态，等待5557的某项操作完成
#define T5557WRITE 0X05  //T5557处于写入卡数据状态
#define T5557DONOTHING  0x06 //对T5557卡不进行任何操作
#define T5557XIAODOUSTA1 0x07 //如果检测到卡插入,延时28MS,然后再检测一遍

//错误码
#define	CARDSTAT_OK						0x55
#define READ1AREA_ERR         0X01     //读公共区块1错误
#define READ2AREA_ERR         0X02     //读公共区块2错误
#define READ3AREA_ERR         0x03     //用户卡读第3块错误
#define READ4AREA_ERR         0x04     //用户卡读第4块错误
#define READ5AREA_ERR         0x05     //用户卡读第5块错误
#define READ6AREA_ERR         0x06     //用户卡读第6块错误
#define USERPASSWORD_ERR      0X08     //用户卡密文校验错误


//电表卡错误状态宏定义

#define CARDSTAT_NMBERR					0X01    //本用户卡与表不对应（不是此表的用户卡）
#define CARDSTAT_ILLEGAL				0x03   //卡不符合要求
#define CARDSTAT_BUYCOUNTERR		0X04   //卡内购电次数与电表购电次数不对应
#define CARDSTAT_CODEERR				0X05   //卡密文校验错误
#define CARDSTAT_MONEYLIMERR		0X08   //购买电量超限（不能超过50000）剩余量+充值量不能超过50000度电
#define CARDSTAT_MONEYGETED			0x09   //卡值已输入
#define CARDSTAT_LOCK						0X0F   //卡锁表状态

#define USERCARD_AREACODE0    0X22     //未开户，卡内区域号为0
#define USERCARD_USERCODE0    0X24     //未开户，卡内用户号为0


#define CARDBZ_TYPE     (T5557_Block1[0])//卡标志类型
#define CARD_AREACODE   (T5557_Block1[1])//卡区域号
#define CARD_USERCODE1  (T5557_Block1[2])//卡用户编号1
#define CARD_USERCODE2  (T5557_Block1[3])//卡用户编号2


#define T5557_OK	0
#define T5557_ERR_FINDST 	1
#define T5557_ERR_FINDST1	2
#define T5557_ERR_TIMINGERR	3
#define T5557_ERR_SAMP1FAIL	4
#define T5557_ERR_SAMP2FAIL	5
#define T5557_ERR_SAMPNCH	6
#define T5557_ERR_WRITEVERYFAIL	7


void T5557Init(void);
void KaT5557Process(void);
void TM16N2_Init_x_1us(unsigned char x);
void TM16N2_Init_x_2us(unsigned char x);
void T5557_125K_OnOff(unsigned char bit);
void TM16N2_Init_x_4us(unsigned char x);
//void TM16N2_Init_1ms();
//void TM16N2_Init_10ms();
unsigned char IsTestMode(void);
unsigned char IsClearMode(void);
unsigned char ReadBlock(unsigned char *pcar,unsigned char page,unsigned char addr,const unsigned char *password);
void Read5557(void);
#endif



