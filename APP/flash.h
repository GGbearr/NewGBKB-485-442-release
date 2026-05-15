/*********************************************************
*Copyright (C), 2017, Shanghai Eastsoft Microelectronics Co., Ltd.
*文件名:  24LC02_H
*作  者:  Liut
*版  本:  V1.01
*日  期:  2017/06/28
*描  述:  24lc02模块程序头文件
*备  注:  适用于HRSDK-GDB-8P506
          本软件仅供学习和演示使用，对用户直接引用代码所带来的风险或后果不承担任何法律责任。
**********************************************************/
#ifndef __flash_H__
#define __flash_H__


#define START_ADDR0  0x00008000
#define START_ADDR1  0x00008400
#define START_ADDR2  0x00008800
#define START_ADDR3  0x00008C00
#define PAGE_ADDR   35//(START_ADDR / 1024)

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
#define ASMASK_USERCARD		0X08					 // 用户卡
#define ASMASK_NOCHANGE		0X0F					 //
#define ASMASK_FORCEON		0X10
#define ASMASK_FORCEOFF		0X20
#define ASMASK_SLALARMHAPPEN	0X40
#define ASMASK_ALARMHAPPEN	0X80



#define BLOCK_SIZE			1024
#define BLOCK0				0
#define BLOCK1				1
#define BLOCK2				2
#define BLOCKDEC			3

#define BLOCK0_addr				    START_ADDR0
#define BLOCK1_addr				    START_ADDR1
#define BLOCK2_addr				    START_ADDR2
#define BLOCK3_addr				    START_ADDR3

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
unsigned char CheckReadMem(void);





#endif




