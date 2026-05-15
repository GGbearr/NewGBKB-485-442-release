/************************************************************************************************
*Copyright (C), 2015, Shanghai Eastsoft Microelectronics Co., Ltd.
*文件名:  main.h
*作  者:  ESM Application Team 
*版  本:  V1.00
*日  期:  2015/1/22
*描  述:  工程模板
*备  注:  适用于HR8P286 
          本软件仅供学习和演示使用，对用户直接引用代码所带来的风险或后果不承担任何法律责任。
**********************************************************************************************/
#ifndef __MAIN_H__
#define __MAIN_H__
typedef enum {Disable = 0x0, Enable = 0x1} TYPE_FUNCEN;
typedef enum {DISABLE = 0, ENABLE = !DISABLE} FuncState;
typedef enum {RESET = 0, SET = !RESET} FlagStatus, ITStatus, PinStatus;
typedef enum {ERROR = 0, SUCCESS = !ERROR} ErrorStatus;
typedef enum {FALSE = 0, TRUE = !FALSE} ReadStatus;



//#include "lib_config.h"
#include <stdio.h>
#include "BAT32G127.h"
#include "userdefine.h"
#include "lcd_user.h"
#include "lcd.h"
#include "sci.h"
#include "clk.h"
#include "rtc.h"
#include "intp.h"
#include "gpio.h"
#include "wdt.h"
#include "lib_lcd.h"
#include "lib_flashiap.h"
//#include "lib_timer.h"
//#include "lib_gpio.h"
//#include "lib_scu.h"
//#include "lib_rtc.h"
//#include "lib_led.h"
//#include "lcd.h"
#include "Hardware.h"
#include "tim8.h"
//#include "userdefine.h"
#ifdef __T5557__
#include "T5557_Card.h"
#else
#include "sle4442.h"
#endif 
#include "flash.h"
#include "mem.h"
#include "relay.h"
#include "uart1.h"
#include "light.h"
#include "beep.h"
#include "adc.h"
//#include "hw.h"




#endif


