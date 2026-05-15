/*********************************************************
*Copyright (C), 2017, Shanghai Eastsoft Microelectronics Co., Ltd.
*文件名:  mem.h
*作  者:  Liut
*版  本:  V1.00
*日  期:  2017/06/29
*描  述:  WDT模块函数头文件
*备  注:  适用于HRSDK-GDB-HR8P506 V1.0
          本软件仅供学习和演示使用，对用户直接引用代码所带来的风险或后果不承担任何法律责任。
**********************************************************/
#ifndef __mem_H__
#define __mem_H__

#include "stdint.h"

//uint16_t power_measurement(void);
void power_measurement(void);
void Pulse_process(void);
void CheckPover(void);
void CloseAlarm(void);
//unsigned char CheckPtDec(void);

#endif

