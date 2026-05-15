/******************************************************************************************
*Copyright (C), 2017, Shanghai Eastsoft Microelectronics Co., Ltd.
*文件名:  hw.h
*作  者:  Liut
*版  本:  V1.01
*日  期:  2017/06/29
*描  述:  UART0串口模块程序头文件
*备  注:  适用于HRSDK-GDB-8P506
          本软件仅供学习和演示使用，对用户直接引用代码所带来的风险或后果不承担任何法律责任。
********************************************************************************************/
#ifndef __hw_H__
#define __hw_H__

#include "lib_config.h"

#define MaxHwBufferU0R     84

//UART0状态
#define HWSTA_IDLE    0X00
#define HWRECINGDATA  0X01
#define HWRECFINISH   0X02
#define HWFENXIDATA   0X03
#define HWFSSTA       0x04
#define HWFSERR       0x05
#define HW_REINIT     0x06

//#define DL645MeterIdReadData      0x00900200  //红外抄表器抄表ID


void  HwInit(void);
unsigned char HwReceiveData(unsigned char *prdata);
void HwProcess(void);


#endif




