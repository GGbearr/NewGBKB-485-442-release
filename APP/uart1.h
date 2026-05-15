#ifndef __uart1_H__
#define __uart1_H__

#include "uart1_proto.h"
#include "cmd_table.h"

#define RS485TIMEOUT   2
#define REDTIMEOUT     2

#define TRANBUFFLEN  162
#define WAIT485       50
#define WAITRED       10

#define BYTN   0xF0
#define BYUN   0xF1

#define COM01_TIMER  25

extern unsigned char g_u8Met_Add[6];
extern unsigned char g_u8Com1Timer01;
extern unsigned short int g_u16Com1Lth01;
extern unsigned short int g_u16Com1Cnt01;
extern unsigned short int g_b1Com1Over01;
extern unsigned char  g_b1Com1Ing01;
extern unsigned char  g_u8Com1Buf01[301];
extern unsigned short int g_u16Com1Lth10;

unsigned char Proto_Parse(unsigned char *p);

#endif
