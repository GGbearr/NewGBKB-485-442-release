/*********************************************************
*Copyright (C), 2017, Shanghai Eastsoft Microelectronics Co., Ltd.
*文件名: Hardware.h
*作  者:  LJZ
*版  本:  V1.00
*日  期:  2017/06/29
*描  述:  WDT模块函数头文件
*备  注:  适用于HRSDK-GDB-HR8P506 V1.0
          本软件仅供学习和演示使用，对用户直接引用代码所带来的风险或后果不承担任何法律责任。
**********************************************************/
#ifndef __Hardware_H__
#define __Hardware_H__

#include "main.h"


void PortB2Init(void);
void PortB1Init(void);
void PortA29Init(void);
	
void WdtInit(void);
void T16N0Init(void);
void T16N1Init(void);
void Timer_16N2Init(void);
//void T16N3CAP_Init(void);
void RTCInit(void);
void BeepInit(void);
void BeepOn(void);
//void LVDInit(void);
void NotUserPinInit(void);

#endif
