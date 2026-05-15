/*********************************************************
*Copyright (C), 2017, Shanghai Eastsoft Microelectronics Co., Ltd.
*文件名:  wdt.h
*作  者:  Liut
*版  本:  V1.00
*日  期:  2017/06/29
*描  述:  WDT模块函数头文件
*备  注:  适用于HRSDK-GDB-HR8P506 V1.0
          本软件仅供学习和演示使用，对用户直接引用代码所带来的风险或后果不承担任何法律责任。
**********************************************************/
#ifndef __userdefine_H__
#define __userdefine_H__


#define REV  0X5e//版本序列号

#define __DLT645__       //DLT645-485
//#define __DLT645_RED__   //DLT645-红外

//#define __POSTPAYMODE__    //后附费模式,不带继电器
//#define __OEM__	             //贴牌厂家
//#define __SX__               //三相表
//#define __TESTCARDADD__     //调试卡电量连加
//#define __DOUBLEDIS__       //双显
 #define __lim50000

//#define __ANTIQIAN__    //防潜动
//#define __ISOLDCOP__
//#define __ISSANLONG__
//#define __ISSHANXIAN__
//#define __ISYANGLOU__
//#define __ISJIUGANG
//#define __KELIN__
//#define __T5557__
                                
#ifdef __T5557__
#define PL_DEFAULT	132        //初始限定功率
#define AL_DEFAULT	10         //拉闸报警值
#define ON_DEFAULT	0          //赊欠电量值
#define BLAL_DEFAULT	20       //声光报警量  
#define WAIT_UARTRECTIME  10    //等待接收数据完成后处理的时间
#else

#define PL_DEFAULT	99        //初始限定功率
#define AL_DEFAULT	10         //拉闸报警值
#define ON_DEFAULT	0          //赊欠电量值
#define BLAL_DEFAULT	20       //声光报警量 
#define WAIT_UARTRECTIME  10   //等待接收数据完成后处理的时间
#endif 


#ifdef __SX__
#define PULSERATE		80					//*100
#define PULSEBASECOUNT   80             //减0.1度，脉冲个数
#else
#define PULSERATE		320					//*100
#define PULSEBASECOUNT   320
#endif

#define REFRATE					4
#define POWERGENE				3600000
#define PULSEINTERMAX			3000  //4ms*3000 12s
#define PULSETIMER	480

#define LEFTBIG		2
#define RIGHTBIG 	1
#define LREQU		  0

#define TESTCOUNT	0 

#endif

