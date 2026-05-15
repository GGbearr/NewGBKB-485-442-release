/***********************************************************************************************************************
* Copyright (C) All rights reserved.
***********************************************************************************************************************/

/***********************************************************************************************************************
* @file    tim4_user.c
* @brief   This file implements device driver for Timer 4 module.
* @version 1.0.0
* @date    2022/8/24
***********************************************************************************************************************/

/***********************************************************************************************************************
Includes
***********************************************************************************************************************/
#include "BAT32G127.h"
#include "tim8.h"
/* Start user code for include. Do not edit comment generated here */
/* End user code. Do not edit comment generated here */

/***********************************************************************************************************************
Pragma directive
***********************************************************************************************************************/
// void IRQ18_Handler(void) __attribute__((alias("tm8_channel00_interrupt")));
 //void IRQ19_Handler(void) __attribute__((alias("tm8_channel01_interrupt")));
// void IRQ20_Handler(void) __attribute__((alias("tm8_channel02_interrupt")));
// void IRQ21_Handler(void) __attribute__((alias("tm8_channel03_interrupt")));
// void IRQ22_Handler(void) __attribute__((alias("tm8_channel04_interrupt")));
// void IRQ23_Handler(void) __attribute__((alias("tm8_channel05_interrupt")));
// void IRQ24_Handler(void) __attribute__((alias("tm8_channel06_interrupt")));
// void IRQ25_Handler(void) __attribute__((alias("tm8_channel07_interrupt")));
/* Start user code for pragma. Do not edit comment generated here */
/* End user code. Do not edit comment generated here */

/***********************************************************************************************************************
Global variables and functions
***********************************************************************************************************************/
/* For TM81 pulse measurement */
volatile uint32_t g_tm8_ch0_width = 0UL;
volatile uint32_t g_tm8_ch1_width = 0UL;
volatile uint32_t g_tm8_ch2_width = 0UL;
volatile uint32_t g_tm8_ch3_width = 0UL;
volatile uint32_t g_tm8_ch4_width = 0UL;
volatile uint32_t g_tm8_ch5_width = 0UL;
volatile uint32_t g_tm8_ch6_width = 0UL;
volatile uint32_t g_tm8_ch7_width = 0UL;
volatile uint32_t g_inttm00Taken = 0UL;
volatile uint32_t g_inttm01Taken = 0UL;
volatile uint32_t g_inttm02Taken = 0UL;
volatile uint32_t g_inttm03Taken = 0UL;
volatile uint32_t g_inttm04Taken = 0UL;
volatile uint32_t g_inttm05Taken = 0UL;
volatile uint32_t g_inttm06Taken = 0UL;
volatile uint32_t g_inttm07Taken = 0UL;
/* Start user code for global. Do not edit comment generated here */
/* End user code. Do not edit comment generated here */

/***********************************************************************************************************************
* Function Name: tm8_channel00_interrupt
* @brief  This function INTTM00 interrupt service routine.
* @param  None
* @return None
***********************************************************************************************************************/
void tm8_channel00_interrupt(void)
{
    volatile uint8_t tm8_if;
    tm8_if = INTC_GetPendingIRQ(TM00_IRQn);

    if(tm8_if)
    {
      INTC_ClearPendingIRQ(TM00_IRQn);    /* clear INTTM00 interrupt flag */
      g_inttm00Taken++;
      if (1U == (TM8->TSR00 & _0001_TM8_OVERFLOW_OCCURS))    /* overflow occurs */
      {
          g_tm8_ch0_width = (uint32_t)(TM8->TDR00 + 1UL) + 0x10000UL;
      }
      else
      {
          g_tm8_ch0_width = (uint32_t)(TM8->TDR00 + 1UL);
      }
    }
    /* Start user code. Do not edit comment generated here */
    /* End user code. Do not edit comment generated here */
}
/***********************************************************************************************************************
* Function Name: tm8_channel01_interrupt
* @brief  This function INTTM01 interrupt service routine.
* @param  None
* @return None
***********************************************************************************************************************/
void tm8_channel01_interrupt(void)
{
    volatile uint8_t tm8_if;
    tm8_if = INTC_GetPendingIRQ(TM01_IRQn);

    if(tm8_if)
    {
      INTC_ClearPendingIRQ(TM01_IRQn);    /* clear INTTM01 interrupt flag */
      g_inttm01Taken++;
      if (1U == (TM8->TSR01 & _0001_TM8_OVERFLOW_OCCURS))    /* overflow occurs */
      {
          g_tm8_ch1_width = (uint32_t)(TM8->TDR01 + 1UL) + 0x10000UL;
      }
      else
      {
          g_tm8_ch1_width = (uint32_t)(TM8->TDR01 + 1UL);
      }
    }
    /* Start user code. Do not edit comment generated here */
    /* End user code. Do not edit comment generated here */
}
/***********************************************************************************************************************
* Function Name: tm8_channel02_interrupt
* @brief  This function INTTM02 interrupt service routine.
* @param  None
* @return None
***********************************************************************************************************************/
void tm8_channel02_interrupt(void)
{
    volatile uint8_t tm8_if;
    tm8_if = INTC_GetPendingIRQ(TM02_IRQn);

    if(tm8_if)
    {
      INTC_ClearPendingIRQ(TM02_IRQn);    /* clear INTTM02 interrupt flag */
      g_inttm02Taken++;
      if (1U == (TM8->TSR02 & _0001_TM8_OVERFLOW_OCCURS))    /* overflow occurs */
      {
          g_tm8_ch2_width = (uint32_t)(TM8->TDR02 + 1UL) + 0x10000UL;
      }
      else
      {
          g_tm8_ch2_width = (uint32_t)(TM8->TDR02 + 1UL);
      }
    }
    /* Start user code. Do not edit comment generated here */
    /* End user code. Do not edit comment generated here */
}
/***********************************************************************************************************************
* Function Name: tm8_channel03_interrupt
* @brief  This function INTTM03 interrupt service routine.
* @param  None
* @return None
***********************************************************************************************************************/
void tm8_channel03_interrupt(void)
{
    volatile uint8_t tm8_if;
    tm8_if = INTC_GetPendingIRQ(TM03_IRQn);
		
    if(tm8_if)
    {
      INTC_ClearPendingIRQ(TM03_IRQn);    /* clear INTTM03 interrupt flag */
      g_inttm03Taken++;
      if (1U == (TM8->TSR03 & _0001_TM8_OVERFLOW_OCCURS))    /* overflow occurs */
      {
          g_tm8_ch3_width = (uint32_t)(TM8->TDR03 + 1UL) + 0x10000UL;
      }
      else
      {
          g_tm8_ch3_width = (uint32_t)(TM8->TDR03 + 1UL);
      }
    }
    /* Start user code. Do not edit comment generated here */
    /* End user code. Do not edit comment generated here */
}
/***********************************************************************************************************************
* Function Name: tm8_channel04_interrupt
* @brief  This function INTTM04 interrupt service routine.
* @param  None
* @return None
***********************************************************************************************************************/
void tm8_channel04_interrupt(void)
{
    volatile uint8_t tm8_if;
    tm8_if = INTC_GetPendingIRQ(TM04_IRQn);
    if(tm8_if)
    {
      INTC_ClearPendingIRQ(TM04_IRQn);    /* clear INTTM04 interrupt flag */
      g_inttm04Taken++;
      if (1U == (TM8->TSR04 & _0001_TM8_OVERFLOW_OCCURS))    /* overflow occurs */
      {
        g_tm8_ch4_width = (uint32_t)(TM8->TDR04 + 1UL) + 0x10000UL;
      }
      else
      {
        g_tm8_ch4_width = (uint32_t)(TM8->TDR04 + 1UL);
      }	
    }
    /* Start user code. Do not edit comment generated here */
    /* End user code. Do not edit comment generated here */
}
/***********************************************************************************************************************
* Function Name: tm8_channel05_interrupt
* @brief  This function INTTM05 interrupt service routine.
* @param  None
* @return None
***********************************************************************************************************************/
void tm8_channel05_interrupt(void)
{
    volatile uint8_t tm8_if;
    tm8_if = INTC_GetPendingIRQ(TM05_IRQn);

    if(tm8_if)
    {
      INTC_ClearPendingIRQ(TM05_IRQn);    /* clear INTTM05 interrupt flag */
      g_inttm05Taken++;
      if (1U == (TM8->TSR05 & _0001_TM8_OVERFLOW_OCCURS))    /* overflow occurs */
      {
        g_tm8_ch5_width = (uint32_t)(TM8->TDR05 + 1UL) + 0x10000UL;
      }
      else
      {
        g_tm8_ch5_width = (uint32_t)(TM8->TDR05 + 1UL);
      }
    }
    /* Start user code. Do not edit comment generated here */
    /* End user code. Do not edit comment generated here */
}
/***********************************************************************************************************************
* Function Name: tm8_channel06_interrupt
* @brief  This function INTTM06 interrupt service routine.
* @param  None
* @return None
***********************************************************************************************************************/
void tm8_channel06_interrupt(void)
{
    volatile uint8_t tm8_if;
    tm8_if = INTC_GetPendingIRQ(TM06_IRQn);
    if(tm8_if)
    {
      INTC_ClearPendingIRQ(TM06_IRQn);    /* clear INTTM03 interrupt flag */
      g_inttm06Taken++;
      if (1U == (TM8->TSR06 & _0001_TM8_OVERFLOW_OCCURS))    /* overflow occurs */
      {
          g_tm8_ch6_width = (uint32_t)(TM8->TDR06 + 1UL) + 0x10000UL;
      }
      else
      {
          g_tm8_ch6_width = (uint32_t)(TM8->TDR06 + 1UL);
      }			
    }
    /* Start user code. Do not edit comment generated here */
    /* End user code. Do not edit comment generated here */
}
/***********************************************************************************************************************
* Function Name: tm8_channel07_interrupt
* @brief  This function INTTM07 interrupt service routine.
* @param  None
* @return None
***********************************************************************************************************************/
void tm8_channel07_interrupt(void)
{
    volatile uint8_t tm8_if;
    tm8_if = INTC_GetPendingIRQ(TM07_IRQn);
    if(tm8_if)
    {
      INTC_ClearPendingIRQ(TM07_IRQn);    /* clear INTTM03 interrupt flag */
      g_inttm07Taken++;
      if (1U == (TM8->TSR07 & _0001_TM8_OVERFLOW_OCCURS))    /* overflow occurs */
      {
          g_tm8_ch7_width = (uint32_t)(TM8->TDR07 + 1UL) + 0x10000UL;
      }
      else
      {
          g_tm8_ch7_width = (uint32_t)(TM8->TDR07 + 1UL);
      }			
    }
    /* Start user code. Do not edit comment generated here */
    /* End user code. Do not edit comment generated here */
}

