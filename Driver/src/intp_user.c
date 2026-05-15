/***********************************************************************************************************************
* Copyright (C) All rights reserved.
***********************************************************************************************************************/

/***********************************************************************************************************************
* @file    intp_user.c
* @brief   This file implements device driver for INTP module.
* @version 1.0.0
* @date    2022/8/24
***********************************************************************************************************************/

/***********************************************************************************************************************
Includes
***********************************************************************************************************************/
#include "userdefine.h"
#include "BAT32G127.h"
#include "intp.h"


extern unsigned char Flag_4msEn;
extern unsigned char PtMEM[];
extern unsigned char flag_FirstPowerSupply;
extern unsigned char Flag_PowerNot;
extern unsigned char PtDec[];
extern unsigned char Lcdstate;
extern unsigned char JDQSTATE;
extern volatile uint16_t PlusCount;
extern volatile uint16_t PulseCountBak;
extern uint16_t Power_PlusCount;
extern volatile uint16_t PulseTimer;
extern uint16_t g_plusdp;
/* Start user code for include. Do not edit comment generated here */
/* End user code. Do not edit comment generated here */

/***********************************************************************************************************************
Pragma directive
***********************************************************************************************************************/
// void IRQ01_Handler(void) __attribute__((alias("intp0_interrupt")));
// void IRQ02_Handler(void) __attribute__((alias("intp1_interrupt")));
// void IRQ03_Handler(void) __attribute__((alias("intp2_interrupt")));
// void IRQ04_Handler(void) __attribute__((alias("intp3_interrupt")));
// void IRQ05_Handler(void) __attribute__((alias("intp4_interrupt")));
// void IRQ06_Handler(void) __attribute__((alias("intp5_interrupt")));

/* Start user code for pragma. Do not edit comment generated here */
/* End user code. Do not edit comment generated here */

/***********************************************************************************************************************
Global variables and functions
***********************************************************************************************************************/
/* Start user code for global. Do not edit comment generated here */
/* End user code. Do not edit comment generated here */
volatile uint32_t g_intp0Taken;  	/* INTP0 taken */
volatile uint32_t g_intp1Taken;  	/* INTP1 taken */
volatile uint32_t g_intp2Taken;  	/* INTP2 taken */
volatile uint32_t g_intp3Taken;  	/* INTP3 taken */
volatile uint32_t g_intp4Taken;  	/* INTP4taken */
volatile uint32_t g_intp5Taken;  	/* INTP5 taken */
volatile uint32_t g_intp9Taken;  	/* INTP9 taken */

/***********************************************************************************************************************
* Function Name: intp0_interrupt
* @brief  INTP0 interrupt service routine
* @param  None
* @return None
***********************************************************************************************************************/
void intp0_interrupt(void)
{

    INTC_ClearPendingIRQ(INTP0_IRQn);
    intp0_callback();   

    /* Start user code. Do not edit comment generated here */
    /* End user code. Do not edit comment generated here */
}
/***********************************************************************************************************************
* Function Name: intp0_callback
* @brief  This function is a callback function when INTP0 interrupt occurs.
* @param  None
* @return None
***********************************************************************************************************************/
static void intp0_callback(void)
{
    /* Start user code. Do not edit comment generated here */
    g_intp0Taken++;
    /* End user code. Do not edit comment generated here */
}
/***********************************************************************************************************************
* Function Name: intp1_interrupt
* @brief  INTP1 interrupt service routine
* @param  None
* @return None
***********************************************************************************************************************/
void intp1_interrupt(void)
{
    INTC_ClearPendingIRQ(INTP1_IRQn);
    intp1_callback();   

    /* Start user code. Do not edit comment generated here */
    /* End user code. Do not edit comment generated here */
}
/***********************************************************************************************************************
* Function Name: intp1_callback
* @brief  This function is a callback function when INTP1 interrupt occurs.
* @param  None
* @return None
***********************************************************************************************************************/
static void intp1_callback(void)
{
    /* Start user code. Do not edit comment generated here */
    g_intp1Taken++;
    /* End user code. Do not edit comment generated here */
}
/***********************************************************************************************************************
* Function Name: intp2_interrupt
* @brief  INTP2 interrupt service routine
* @param  None
* @return None
***********************************************************************************************************************/
void intp2_interrupt(void)
{
    INTC_ClearPendingIRQ(INTP2_IRQn);
    intp2_callback();   

    /* Start user code. Do not edit comment generated here */
    /* End user code. Do not edit comment generated here */
}
/***********************************************************************************************************************
* Function Name: intp2_callback
* @brief  This function is a callback function when INTP2 interrupt occurs.
* @param  None
* @return None
***********************************************************************************************************************/
static void intp2_callback(void)
{
    /* Start user code. Do not edit comment generated here */
    g_intp2Taken++;
    /* End user code. Do not edit comment generated here */
}
/***********************************************************************************************************************
* Function Name: intp3_interrupt
* @brief  INTP3 interrupt service routine
* @param  None
* @return None
***********************************************************************************************************************/
void intp3_interrupt(void)
{
    INTC_ClearPendingIRQ(INTP3_IRQn);
    intp3_callback();   

    /* Start user code. Do not edit comment generated here */
    /* End user code. Do not edit comment generated here */
}
/***********************************************************************************************************************
* Function Name: intp3_callback
* @brief  This function is a callback function when INTP3 interrupt occurs.
* @param  None
* @return None
***********************************************************************************************************************/
static void intp3_callback(void)
{
    /* Start user code. Do not edit comment generated here */
    g_intp3Taken++;
    /* End user code. Do not edit comment generated here */
}
/***********************************************************************************************************************
* Function Name: intp4_interrupt
* @brief  INTP4 interrupt service routine
* @param  None
* @return None
***********************************************************************************************************************/
void intp4_interrupt(void)
{
    INTC_ClearPendingIRQ(INTP4_IRQn);
    intp4_callback();   

    /* Start user code. Do not edit comment generated here */
    /* End user code. Do not edit comment generated here */
}
/***********************************************************************************************************************
* Function Name: intp4_callback
* @brief  This function is a callback function when INTP4 interrupt occurs.
* @param  None
* @return None
***********************************************************************************************************************/
static void intp4_callback(void)
{
    /* Start user code. Do not edit comment generated here */
    g_intp4Taken++;
    /* End user code. Do not edit comment generated here */
}
/***********************************************************************************************************************
* Function Name: intp5_interrupt
* @brief  INTP5 interrupt service routine
* @param  None
* @return None
***********************************************************************************************************************/
void intp5_interrupt(void)
{
    INTC_ClearPendingIRQ(INTP5_IRQn);
    intp5_callback();   

    /* Start user code. Do not edit comment generated here */
    /* End user code. Do not edit comment generated here */
}
/***********************************************************************************************************************
* Function Name: intp5_callback
* @brief  This function is a callback function when INTP5 interrupt occurs.
* @param  None
* @return None
***********************************************************************************************************************/
static void intp5_callback(void)
{
    /* Start user code. Do not edit comment generated here */
    g_intp5Taken++;
	
				#ifdef __ANTIQIAN__
				if(PulseTimer<PULSETIMER)
				{
					PlusCount++;
					PulseCountBak=(~PlusCount);
				}
				#else
					PlusCount++;
				  PulseCountBak=(~PlusCount);
				#endif
				PulseTimer=0;
//			  Power_PlusCount++;
//			  Power_PlusCount++;
				
			  if(Flag_PowerNot==0)
				{
				   Flag_PowerNot=1;
				}
				else if(Flag_PowerNot==1)
				{
				   Flag_PowerNot=2;			//采样结束	
				}
			  
    
    /* End user code. Do not edit comment generated here */
}
/* Start user code for adding. Do not edit comment generated here */
/* End user code. Do not edit comment generated here */

/***********************************************************************************************************************
* Function Name: intp5_interrupt
* @brief  INTP5 interrupt service routine
* @param  None
* @return None
***********************************************************************************************************************/
void intp9_interrupt(void)
{
    INTC_ClearPendingIRQ(IT_IRQn);
	 // power_measurement();
		//Flag_4msEn=1;    //使能4ms事件处理
    intp9_callback();   

    /* Start user code. Do not edit comment generated here */
    /* End user code. Do not edit comment generated here */
}
/***********************************************************************************************************************
* Function Name: intp5_callback
* @brief  This function is a callback function when INTP5 interrupt occurs.
* @param  None
* @return None
***********************************************************************************************************************/
static void intp9_callback(void)
{
    /* Start user code. Do not edit comment generated here */
    g_intp9Taken++;
    /* End user code. Do not edit comment generated here */
}
/* Start user code for adding. Do not edit comment generated here */
/* End user code. Do not edit comment generated here */

