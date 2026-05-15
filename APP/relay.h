/**********************************************************************************************
*Copyright (C), 2017, Shanghai Eastsoft Microelectronics Co., Ltd.
*文件名:  relay.h
*作  者:  LJZ
*版  本:  V1.01
*日  期:  2018/04/26
*描  述:  继电器驱动模块程序头文件
*备  注:  适用于HRSDK-GDB-HR8P506
**********************************************************************************************/
#ifndef __relay_H__
#define __relay_H__

//#include "lib_config.h"

#define RELAYSTATE_IDLE   0
#define RELAYSTATE_ON     1
#define RELAYSTATE_OFF    2
#define RELAYSTATE_TEST    3

#define JDQ_ON   1
#define JDQ_OFF  2

void DriveRelay(void);
void Relay_PortInit(void);
void relay_process(void);


#endif
