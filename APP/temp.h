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
#ifndef __temp_H__
#define __temp_H__

#include "stdint.h"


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
#endif



