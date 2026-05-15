/***********************************************************************************************************************
* Copyright (C) All rights reserved.
***********************************************************************************************************************/

/***********************************************************************************************************************
* @file    flash.h
* @brief   This file implements device driver for FMC module.
* @version 1.0.0
* @date    2022/8/24
***********************************************************************************************************************/
#ifndef FLASH_H
#define FLASH_H

#include "userdefine.h"
/***********************************************************************************************************************
Macro definitions (Register bit)
***********************************************************************************************************************/

#define START_ADDR0  0x0000EC00
#define START_ADDR1  0x0000F000
#define START_ADDR2  0x0000F400
#define START_ADDR3  0x0000F800
#define START_ADDR4  0x0000FC00
#define PAGE_ADDR   35//(START_ADDR / 512)

/*
#define START_ADDR0  0x00500200
#define START_ADDR1  0x00500480
#define START_ADDR2  0x00500700
#define START_ADDR3  0x00500980
#define PAGE_ADDR   35//(START_ADDR / 512)
*/


#define MA_START					       0
#define MA_COUNT					      32									//pt数组的个数
#define MA_CLEARCOUNT_USER			16
#define MA_CLEARCOUNT_SUPER			20
#define MA_DEPT					0X00									//单位号
#define MA_USER					0X01                  //用户号
#define MA_BUYCOUNT			0X03								  //购买次数
#define MA_BUY					0X04								 //总购电量
#define MA_ALARM				0X07								 //拉闸提醒报警值
#define MA_POWER				0X08                 //限定功率
#define MA_OWN					0X09								 //赊欠值
#define MA_ALARMSTAT		0X0A							   //报警状态
#define MA_REMAIN				0X0B								 //剩余电量H M 字节
#define MA_SLALARM			0X0D                 //声光报警值
#define MA_TOTAL				0X10								 //总用电量H M字节
#define MA_LOCKTIME			0X16               //锁表标志
#define MA_TN						0X17 							 //通讯编号1个字节 		
#define MA_DN						0X18               //表号6个字节
#define MA_CRC					0X1e               //存储CRC校验2个字节
#define MA_REMAIN_L     0X20               //剩余电量的L字节
#define MA_TOTAL_L      0X21               //总用电量L字节
#define MA_VERSION      0X22						 	//版本号
#define MA_METERTYPE    0X23              //表型


#define ASMASK_TESTCOUNT	0X07            //测试次数        
#define ASMASK_USERCARD		0X08					  //用户卡
#define ASMASK_NOCHANGE		0X0F					  //
#define ASMASK_FORCEON		0X10
#define ASMASK_FORCEOFF		0X20
#define ASMASK_SLALARMHAPPEN	0X40
#define ASMASK_ALARMHAPPEN	  0X80



#define BLOCK_SIZE			1024
#define BLOCK0				0
#define BLOCK1				1
#define BLOCK2				2
#define BLOCKDEC			3

#define BLOCK0_addr				    START_ADDR0
#define BLOCK1_addr				    START_ADDR1
#define BLOCK2_addr				    START_ADDR2
#define BLOCK3_addr				    START_ADDR3
#define BLOCK4_addr				    START_ADDR4
#define PAGECOUNT			32
#define PAGESIZE			32




void PtmemTOLong(unsigned char *p);
void LongTOPtmem(unsigned char *p);
void CalCrcForPage(unsigned char *p);
void WriteMem_3BLOCK(unsigned char *p);
void ReadMem_3BLOCK_Reset(unsigned char *p);
unsigned char ReadMem_3BLOCK(unsigned char *p);
unsigned char GetRemainDec(unsigned char *p);
unsigned char WriteRemainDec(unsigned char *p);
unsigned char GetRemainDecDp2(unsigned char *p);
unsigned char WriteRemainDecDp2(unsigned char *p);
unsigned char CheckReadMem(void);

#define ERRFLAG			0X59      //读块错误标识



void ByteToBcd(unsigned char *p,unsigned char bt);
void Uint32_tToBCD(uint32_t numb,unsigned char *p);
uint16_t Pt2ToInt(unsigned char *p);
void IntToPt2(uint16_t it,unsigned char *p);
int32_t Pt3Toint32_t(unsigned char *p);
uint32_t Pt3ToLONG(unsigned char *p);
void int32_tToPt3(uint32_t lng,unsigned char *p);
void LONGToPt3(uint32_t lng,unsigned char *p);


uint16_t CalCrc16(unsigned char *p,unsigned char count);
int32_t GetRemain(void);
uint32_t GetTE(void);
//void ClearPtMEM(unsigned char *p);
void ClearPtMEM(unsigned char *p,unsigned char mode_SuperClear);
void ClearP(unsigned char *p,unsigned char count);
void PtCopy(unsigned char *source,unsigned char *target,unsigned char start,unsigned char count);
unsigned char IsPEqu(unsigned char *left,unsigned char *right,unsigned char count);
unsigned char CalPtCrc(unsigned char *p,unsigned char count);
void WriteForce(unsigned char cmd);
void Write_TotalPtmem(int32_t temp);



unsigned char CheckPageData(unsigned char *p);
unsigned char GetRealPowerLim(unsigned char pl);


/***********************************************************************************************************************
Macro definitions
***********************************************************************************************************************/

/***********************************************************************************************************************
Typedef definitions
***********************************************************************************************************************/

/***********************************************************************************************************************
Global functions
***********************************************************************************************************************/
int EraseChip (uint32_t adr);
int EraseSector (uint32_t adr);
int ProgramPage (uint32_t adr, uint32_t sz, uint8_t *buf);
MD_STATUS flash_write(uint32_t adr, uint32_t sz, uint8_t *buf);
/* Start user code for function. Do not edit comment generated here */
/* End user code. Do not edit comment generated here */
#endif
