/*********************************************************
*Copyright (C), 2017, Shanghai Eastsoft Microelectronics Co., Ltd.
*文件名:  lcd.h
*作  者:  Liut
*版  本:  V1.01
*日  期:  2017/06/29
*描  述:  LCD模块程序头文件
*备  注:  适用于HRSDK-GDB-8P506
          本软件仅供学习和演示使用，对用户直接引用代码所带来的风险或后果不承担任何法律责任。
**********************************************************/
#ifndef __LCD_H__
#define __LCD_H__

//#include "lib_config.h"
//#include "lib_gpio.h"
//#include "lib_led.h"


//特殊字符代码宏定义
#define CHAR_HIDDEN  10
#define CHAR_A       11
#define CHAR_B       12
#define CHAR_C       13
#define CHAR_D       14
#define CHAR_E       15
#define CHAR_F       16

#define CHAR_H       17
#define CHAR_J       18
#define CHAR_L       19
#define CHAR_N       20
#define CHAR_O       21
#define CHAR_P       22
#define CHAR_Q       23
#define CHAR_R       24
#define CHAR_S       25
#define CHAR_T       26
#define CHAR_U       27
#define CHAR_Y       28
#define CHAR_LINE    29

#define CHAR_OFF    0X01
#define CHAR_READCARDSUCCESS    0X02
#define CHAR_READCARDfAIL       0X04
#define CHAR_TOTAL              0X08
#define CHAR_DP                 0X10
#define CHAR_REMAIN             0X20



#define LCD_IDLE	      0                
#define LCD_DEPTNMB     1
#define LCD_USERNMB	    2
#define LCD_BUYCOUNT    3
#define LCD_BUY_TOTAL   4
#define LCD_ALARM       5
#define LCD_POWERLIM    6
#define LCD_REMAIN	    7   			
#define LCD_TOTALUSE		8
#define LCD_REV					9
#define LCD_POVER				10
#define LCD_POWERDIS		11
#define LCD_CHECKDIS		12	
#define LCD_CLEAR				13
#define LCD_ALLDIS			14
#define LCD_SHUTALARM		15
#define LCD_OWN					16
#define LCD_MEMERR			17
#define LCD_CARDERR			18
#define LCD_FORCEOFF		19	
#define LCD_FORCEON			20	
#define LCD_LOCK				21
#define LCD_LOCKTIME		22

#define LCD_CHECK		       23
#define LCD_BUY		         24
#define LCD_BUY0		       25
#define LCD_USERCARDERR    26
#define LCD_TESTCARDERR    27
#define LCD_CLEARCARD      28 
#define LCD_CLEARCARDERR   29 
#define LCD_CHECKCARD   	 30 
#define LCD_CHECKCARDERR   31 
#define LCD_CHANGCARD      32 
#define LCD_CHANGCARDERR   33 
#define LCD_JDQCARD        34 
#define LCD_JDQCARDERR     35
#define LCD_PARACARD       36 
#define LCD_PARACARDERR    37
#define LCD_OWNCARDERR     38
#define LCD_LOCKCARDERR    39
#define LCD_CLOSECARD      40 
#define LCD_CLOSECARDERR   41 
#define LCD_FORCECARDERR   42 
#define LCD_FORCERET			 43
#define LCD_UNKNOWCARDERR	 44
#define LCD_LOCKTIMEOUT	   45
#define LCD_OWNALARM			 46

#define LCD_JDQSTATON       1
#define LCD_JDQSTATOFF      2

void LCDInit(void);     //LCD显示初始化子程序
void Lcd_WriteAll(void);
void Lcd_ClearAll(void);
//void Led_Dis1Digit(uint8_t pos,uint8_t dig,uint8_t dp);
//void Led_DisByte(uint8_t pos,uint8_t byt);
//void Led_Dis2Bcd(unsigned char pos,unsigned char byt);
//void Led_Dis3Bcd(unsigned char pos,unsigned char byt);
//void Led_DisUint32_t(uint32_t numb,unsigned char dp_dig,unsigned char flag_hidden);
//void Dis_TestCount(void);
//void Dis_Dept(void);
//void Dis_User(void);
//void Dis_BuyCount(void);
//void Dis_Buy(void);
//void Dis_Alarm(void);
//void Dis_PowerLim(void);
//void Dis_Own(void);
//void Dis_Remain(void);
//void Dis_TotalUse(void);
//void Dis_Rev(void);
//void Dis_PowerDis(void);
//void Dis_Err(unsigned char en);
//void Dis_Fn(unsigned char fn);
//void Dis_ForceOn(void);
//void Dis_ForceOff(void);
void LcdTest(void);
void DisplayProcess(void);
#endif

