/************************************************************************************************
*Copyright (C), 2015, Shanghai Eastsoft Microelectronics Co., Ltd.
*�ļ���:  main.h
*��  ��:  ESM Application Team 
*��  ��:  V1.00
*��  ��:  2015/1/22
*��  ��:  ����ģ��
*��  ע:  ������HR8P286 
          ����������ѧϰ����ʾʹ�ã����û�ֱ�����ô����������ķ��ջ������е��κη������Ρ�
**********************************************************************************************/
#ifndef __MAIN_H__
#define __MAIN_H__
typedef enum {Disable = 0x0, Enable = 0x1} TYPE_FUNCEN;
typedef enum {DISABLE = 0, ENABLE = !DISABLE} FuncState;
typedef enum {RESET = 0, SET = !RESET} FlagStatus, ITStatus, PinStatus;
typedef enum {ERROR = 0, SUCCESS = !ERROR} ErrorStatus;
typedef enum {FALSE = 0, TRUE = !FALSE} ReadStatus;

#define CARD_COUNT  20

#define BEEPIDLE           0x00
#define BEEPOPEN           0x01
#define BEEPFLICKLER       0x02

#define LIGHTIDLE          0x00
#define LIGHTOPEN          0x01
#define LIGHTFLICKLER      0x02
#define LIGHTSLOWFLICKLER  0x03

#define RELAYSTATE_IDLE    0
#define RELAYSTATE_ON      1
#define RELAYSTATE_OFF     2
#define RELAYSTATE_TEST    3

#define JDQ_ON             1
#define JDQ_OFF            2

#define CU_BUY             0x07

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
#include "tim8.h"
//#include "userdefine.h"
#include "flash.h"
#include "mem.h"
#include "uart1.h"
#include "adc.h"
//#include "hw.h"




#endif


