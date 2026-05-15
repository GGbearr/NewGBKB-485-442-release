
#ifndef __IRQHANDLER_H__
#define __IRQHANDLER_H__


#include "main.h"
extern uint32_t SysCount;
extern uint16_t meanvalue;

/************ÖÐ¶Ïº¯ÊýÉùÃ÷***********/
void    Exception_NMI_IRQHandler(void);
void    Exception_HardFault_IRQHandler(void);
void    Exception_SVCall_IRQHandler(void);
void    Exception_PendSV_IRQHandler(void);
void    Exception_SysTick_IRQHandler(void);

#endif
