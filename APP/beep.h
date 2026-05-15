/*********************************************************
*Copyright (C), 2017, Shanghai Eastsoft Microelectronics Co., Ltd.
*文件名:  beep.h
*作  者:  Liut
*版  本:  V1.01
*日  期:  2017/06/29
*描  述:  LCD模块程序头文件
*备  注:  适用于HRSDK-GDB-8P506
          本软件仅供学习和演示使用，对用户直接引用代码所带来的风险或后果不承担任何法律责任。
**********************************************************/
#ifndef __beep_H__
#define __beep_H__

//#include "lib_config.h"

#define BEEPIDLE 0x00
#define BEEPOPEN 0x01
#define BEEPFLICKLER 0x02

void BeepInit(void);
void BeepProtess(void);

#define beep_off  PORT_ClrBit(PORTA, PIN4); 
#define beep_on   PORT_SetBit(PORTA, PIN4); 


#endif


