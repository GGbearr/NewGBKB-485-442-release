/***********************************************************************************************************************
* Copyright (C) All rights reserved.
***********************************************************************************************************************/

/***********************************************************************************************************************
* @file    tim4.c
* @brief   This file implements device driver for TM8 module.
* @version 1.0.0
* @date    2022/8/24
***********************************************************************************************************************/

/***********************************************************************************************************************
Includes
***********************************************************************************************************************/
#include "BAT32G127.h"
#include "userdefine.h"
#include "tim8.h"
#include "gpio.h"

/***********************************************************************************************************************
Pragma directive
***********************************************************************************************************************/

/***********************************************************************************************************************
Global variables and functions
***********************************************************************************************************************/
/***********************************************************************************************************************
* Function Name: TM8_IntervalTimer
* @brief  TM8 specified channel operates as interval timer mode.
* @param  ch - specify the channel number
* @param  num - specify the number count clock
* @return None
***********************************************************************************************************************/
void TM8_IntervalTimer(tm8_channel_t ch, uint16_t num)
{
    CGC->PER0 |= CGC_PER0_TM8EN_Msk;    /* enables input clock supply */
   // TM8->TPS0 = _0000_TM8_CKM3_fCLK_8 | _0000_TM8_CKM2_fCLK_1 | _00F0_TM8_CKM1_fCLK_15 | _0000_TM8_CKM0_fCLK_0; 
    TM8->TPS0 = _0000_TM8_CKM0_fCLK_0; 
    /* stop specify channel */
   // TM8_Channel_Stop(ch);  
    
    switch(ch) 
    {
        case TM8_CHANNEL_0: 
        /* clear interrupt flag */
            INTC_ClearPendingIRQ(TM00_IRQn);
            NVIC_ClearPendingIRQ(TM00_IRQn);
        /* Channel 0 is used as interval timer */
            TM8->TMR00 = _8000_TM8_CLOCK_SELECT_CKM1 | _0000_TM8_CLOCK_MODE_CKS | _0000_TM8_TRIGGER_SOFTWARE |
                          _0000_TM8_MODE_INTERVAL_TIMER | _0000_TM8_START_INT_UNUSED;
            TM8->TDR00 = num - 1;
            TM8->TOE0 &= ~_0001_TM8_CH0_OUTPUT_ENABLE;
            break;
        case TM8_CHANNEL_1: 
        /* clear interrupt flag */
            INTC_ClearPendingIRQ(TM01_IRQn);
            NVIC_ClearPendingIRQ(TM01_IRQn);
        /* Channel 1 is used as interval timer */
            TM8->TMR01 = _0000_TM8_CLOCK_SELECT_CKM0 | _0000_TM8_CLOCK_MODE_CKS | _0400_TM8_TRIGGER_MASTER_INT |
                          _0000_TM8_MODE_INTERVAL_TIMER | _0000_TM8_START_INT_UNUSED;
            TM8->TDR01 = num - 1;
            TM8->TOE0 &= ~_0002_TM8_CH1_OUTPUT_ENABLE;
            break;
				/*
				    TM8->TMR01 = _8000_TM8_CLOCK_SELECT_CKM1 | _0000_TM8_CLOCK_MODE_CKS | _0000_TM8_TRIGGER_SOFTWARE |
                          _0000_TM8_MODE_INTERVAL_TIMER | _0001_TM8_START_INT_USED;
            TM8->TDR01 = num - 1;
            TM8->TOE0 &= ~_0002_TM8_CH1_OUTPUT_ENABLE;
            break;
				*/
        case TM8_CHANNEL_2:
        /* clear interrupt flag */
            INTC_ClearPendingIRQ(TM02_IRQn);
            NVIC_ClearPendingIRQ(TM02_IRQn);
        /* Channel 2 is used as interval timer */
            TM8->TMR02 = _8000_TM8_CLOCK_SELECT_CKM1 | _0000_TM8_CLOCK_MODE_CKS | _0000_TM8_TRIGGER_SOFTWARE |
                          _0000_TM8_MODE_INTERVAL_TIMER | _0000_TM8_START_INT_UNUSED;
            TM8->TDR02 = num - 1;
            TM8->TOE0 &= ~_0004_TM8_CH2_OUTPUT_ENABLE;
            break;
        case TM8_CHANNEL_3:
        /* clear interrupt flag */
            INTC_ClearPendingIRQ(TM03_IRQn);
            NVIC_ClearPendingIRQ(TM03_IRQn);
        /* Channel 3 is used as interval timer */
            TM8->TMR03 = _8000_TM8_CLOCK_SELECT_CKM1 | _0000_TM8_CLOCK_MODE_CKS | _0000_TM8_TRIGGER_SOFTWARE |
                          _0000_TM8_MODE_INTERVAL_TIMER | _0000_TM8_START_INT_UNUSED;
            TM8->TDR03 = num - 1;
            TM8->TOE0 &= ~_0008_TM8_CH3_OUTPUT_ENABLE;
            break;
        case TM8_CHANNEL_4: 
        /* clear interrupt flag */
            INTC_ClearPendingIRQ(TM04_IRQn);
            NVIC_ClearPendingIRQ(TM04_IRQn);
        /* Channel 4 is used as interval timer */
            TM8->TMR04 = _8000_TM8_CLOCK_SELECT_CKM1 | _0000_TM8_CLOCK_MODE_CKS | _0000_TM8_TRIGGER_SOFTWARE |
                          _0000_TM8_MODE_INTERVAL_TIMER | _0000_TM8_START_INT_UNUSED;
            TM8->TDR04 = num - 1;
            TM8->TOE0 &= ~_0010_TM8_CH4_OUTPUT_ENABLE;
            break;
        case TM8_CHANNEL_5: 
        /* clear interrupt flag */
            INTC_ClearPendingIRQ(TM05_IRQn);
            NVIC_ClearPendingIRQ(TM05_IRQn);
        /* Channel 5 is used as interval timer */
            TM8->TMR05 = _8000_TM8_CLOCK_SELECT_CKM1 | _0000_TM8_CLOCK_MODE_CKS | _0000_TM8_TRIGGER_SOFTWARE |
                          _0000_TM8_MODE_INTERVAL_TIMER | _0000_TM8_START_INT_UNUSED;
            TM8->TDR05 = num - 1;
            TM8->TOE0 &= ~_0020_TM8_CH5_OUTPUT_ENABLE;
            break;
        case TM8_CHANNEL_6:
        /* clear interrupt flag */
            INTC_ClearPendingIRQ(TM06_IRQn);
            NVIC_ClearPendingIRQ(TM06_IRQn);
        /* Channel 6 is used as interval timer */
            TM8->TMR06 = _8000_TM8_CLOCK_SELECT_CKM1 | _0000_TM8_CLOCK_MODE_CKS | _0000_TM8_TRIGGER_SOFTWARE |
                          _0000_TM8_MODE_INTERVAL_TIMER | _0000_TM8_START_INT_UNUSED;
            TM8->TDR02 = num - 1;
            TM8->TOE0 &= ~_0040_TM8_CH6_OUTPUT_ENABLE;
            break;
        case TM8_CHANNEL_7:
        /* clear interrupt flag */
            INTC_ClearPendingIRQ(TM07_IRQn);
            NVIC_ClearPendingIRQ(TM07_IRQn);
        /* Channel 7 is used as interval timer */
            TM8->TMR07 = _8000_TM8_CLOCK_SELECT_CKM1 | _0000_TM8_CLOCK_MODE_CKS | _0000_TM8_TRIGGER_SOFTWARE |
                          _0000_TM8_MODE_INTERVAL_TIMER | _0000_TM8_START_INT_UNUSED;
            TM8->TDR07 = num - 1;
            TM8->TOE0 &= ~_0080_TM8_CH7_OUTPUT_ENABLE;
            break;
        default: 
            break;
    }
    /* Start specify channel */
  //  TM8_Channel_Start(ch);

#if 0   
    /* polling INTTMmn interrupt flag */
    switch(ch) 
    {
        case TM8_CHANNEL_0:
            while(INTC_GetPendingIRQ(TM00_IRQn) == 0);
            INTC_ClearPendingIRQ(TM00_IRQn);
            break;
        case TM8_CHANNEL_1:
            while(INTC_GetPendingIRQ(TM01_IRQn) == 0);
            INTC_ClearPendingIRQ(TM01_IRQn);
            break;
        case TM8_CHANNEL_2:
            while(INTC_GetPendingIRQ(TM02_IRQn) == 0);
            INTC_ClearPendingIRQ(TM02_IRQn);
            break;
        case TM8_CHANNEL_3:
            while(INTC_GetPendingIRQ(TM03_IRQn) == 0);
            INTC_ClearPendingIRQ(TM03_IRQn);
            break;
        case TM8_CHANNEL_4:
            while(INTC_GetPendingIRQ(TM04_IRQn) == 0);
            INTC_ClearPendingIRQ(TM04_IRQn);
            break;
        case TM8_CHANNEL_5:
            while(INTC_GetPendingIRQ(TM05_IRQn) == 0);
            INTC_ClearPendingIRQ(TM05_IRQn);
            break;
        case TM8_CHANNEL_6:
            while(INTC_GetPendingIRQ(TM06_IRQn) == 0);
            INTC_ClearPendingIRQ(TM06_IRQn);
            break;
        case TM8_CHANNEL_7:
            while(INTC_GetPendingIRQ(TM07_IRQn) == 0);
            INTC_ClearPendingIRQ(TM07_IRQn);
            break;
        default: 
            break;
    }

    /* stop specify channel */
    TM8_Channel_Stop(ch);  
#endif  
}
/***********************************************************************************************************************
* Function Name: TM8_SquareOutput
* @brief  TM8 specified channel operates as square wave output mode.
* @param  ch - specify the channel number
* @param  num - specify the number of count clock 
* @return None
***********************************************************************************************************************/
void TM8_SquareOutput(tm8_channel_t ch, uint16_t num)
{
    CGC->PER0 |= CGC_PER0_TM8EN_Msk;    /* enables input clock supply */
    //TM8->TPS0 = _0000_TM8_CKM3_fCLK_8 | _0000_TM8_CKM2_fCLK_1 | _0000_TM8_CKM1_fCLK_0 | _0000_TM8_CKM0_fCLK_0; 
      TM8->TPS0 = _0000_TM8_CKM0_fCLK_0; 
    /* stop specify channel */
    TM8_Channel_Stop(ch);  
    
    switch(ch) 
    {
        case TM8_CHANNEL_0: 
        /* clear interrupt flag */
            INTC_ClearPendingIRQ(TM00_IRQn);
            NVIC_ClearPendingIRQ(TM00_IRQn);
        /* Channel 0 is used as interval timer */
            TM8->TMR00 = _0000_TM8_CLOCK_SELECT_CKM0 | _0000_TM8_CLOCK_MODE_CKS | _0000_TM8_TRIGGER_SOFTWARE |
                          _0000_TM8_MODE_INTERVAL_TIMER | _0000_TM8_START_INT_UNUSED;
            TM8->TDR00 = num - 1;
            TM8->TO0  &= ~_0001_TM8_CH0_OUTPUT_VALUE_1;
            TM8->TOE0 |=  _0001_TM8_CH0_OUTPUT_ENABLE;
            TO00_PORT_SETTING();
            break;
        case TM8_CHANNEL_1: 
        /* clear interrupt flag */
            INTC_ClearPendingIRQ(TM01_IRQn);
            NVIC_ClearPendingIRQ(TM01_IRQn);
        /* Channel 1 is used as interval timer */
            TM8->TMR01 = _0000_TM8_CLOCK_SELECT_CKM0 | _0000_TM8_CLOCK_MODE_CKS | _0000_TM8_TRIGGER_SOFTWARE |
                          _0000_TM8_MODE_INTERVAL_TIMER | _0000_TM8_START_INT_UNUSED;
            TM8->TDR01 = num - 1;
            TM8->TOM0 &= ~_0002_TM8_CH1_SLAVE_OUTPUT;
            TM8->TOL0 &= ~_0002_TM8_CH1_OUTPUT_LEVEL_L;
            TM8->TO0  &= ~_0002_TM8_CH1_OUTPUT_VALUE_1;
            TM8->TOE0 |=  _0002_TM8_CH1_OUTPUT_ENABLE;
            TO01_PORT_SETTING();
            break;
        case TM8_CHANNEL_2:
        /* clear interrupt flag */
            INTC_ClearPendingIRQ(TM02_IRQn);
            NVIC_ClearPendingIRQ(TM02_IRQn);
        /* Channel 2 is used as interval timer */
            TM8->TMR02 = _0000_TM8_CLOCK_SELECT_CKM0 | _0000_TM8_CLOCK_MODE_CKS | _0000_TM8_TRIGGER_SOFTWARE |
                          _0000_TM8_MODE_INTERVAL_TIMER | _0000_TM8_START_INT_UNUSED;
            TM8->TDR02 = num - 1;
            TM8->TOM0 &= ~_0004_TM8_CH2_SLAVE_OUTPUT;
            TM8->TOL0 &= ~_0004_TM8_CH2_OUTPUT_LEVEL_L;
            TM8->TO0  &= ~_0004_TM8_CH2_OUTPUT_VALUE_1;
            TM8->TOE0 |=  _0004_TM8_CH2_OUTPUT_ENABLE;
            TO02_PORT_SETTING();
            break;
        case TM8_CHANNEL_3:
        /* clear interrupt flag */
            INTC_ClearPendingIRQ(TM03_IRQn);
            NVIC_ClearPendingIRQ(TM03_IRQn);
        /* Channel 3 is used as interval timer */
            TM8->TMR03 = _0000_TM8_CLOCK_SELECT_CKM0 | _0000_TM8_CLOCK_MODE_CKS | _0000_TM8_TRIGGER_SOFTWARE |
                          _0000_TM8_MODE_INTERVAL_TIMER | _0000_TM8_START_INT_UNUSED;
            TM8->TDR03 = num - 1;
            TM8->TOM0 &= ~_0008_TM8_CH3_SLAVE_OUTPUT;
            TM8->TOL0 &= ~_0008_TM8_CH3_OUTPUT_LEVEL_L;
            TM8->TO0  &= ~_0008_TM8_CH3_OUTPUT_VALUE_1;
            TM8->TOE0 |=  _0008_TM8_CH3_OUTPUT_ENABLE;
            TO03_PORT_SETTING();
            break;
        case TM8_CHANNEL_4: 
        /* clear interrupt flag */
            INTC_ClearPendingIRQ(TM04_IRQn);
            NVIC_ClearPendingIRQ(TM04_IRQn);
        /* Channel 4 is used as interval timer */
            TM8->TMR04 = _0000_TM8_CLOCK_SELECT_CKM0 | _0000_TM8_CLOCK_MODE_CKS | _0000_TM8_TRIGGER_SOFTWARE |
                          _0000_TM8_MODE_INTERVAL_TIMER | _0000_TM8_START_INT_UNUSED;
            TM8->TDR04 = num - 1;
            TM8->TOM0 &= ~_0010_TM8_CH4_SLAVE_OUTPUT;
            TM8->TOL0 &= ~_0010_TM8_CH4_OUTPUT_LEVEL_L;
            TM8->TO0  &= ~_0010_TM8_CH4_OUTPUT_VALUE_1;
            TM8->TOE0 |=  _0010_TM8_CH4_OUTPUT_ENABLE;
            TO04_PORT_SETTING();
            break;
        case TM8_CHANNEL_5: 
        /* clear interrupt flag */
            INTC_ClearPendingIRQ(TM05_IRQn);
            NVIC_ClearPendingIRQ(TM05_IRQn);
        /* Channel 5 is used as interval timer */
            TM8->TMR05 = _0000_TM8_CLOCK_SELECT_CKM0 | _0000_TM8_CLOCK_MODE_CKS | _0000_TM8_TRIGGER_SOFTWARE |
                          _0000_TM8_MODE_INTERVAL_TIMER | _0000_TM8_START_INT_UNUSED;
            TM8->TDR05 = num - 1;
            TM8->TOM0 &= ~_0020_TM8_CH5_SLAVE_OUTPUT;
            TM8->TOL0 &= ~_0020_TM8_CH5_OUTPUT_LEVEL_L;
            TM8->TO0  &= ~_0020_TM8_CH5_OUTPUT_VALUE_1;
            TM8->TOE0 |=  _0020_TM8_CH5_OUTPUT_ENABLE;
            TO05_PORT_SETTING();
            break;
        case TM8_CHANNEL_6:
        /* clear interrupt flag */
            INTC_ClearPendingIRQ(TM06_IRQn);
            NVIC_ClearPendingIRQ(TM06_IRQn);
        /* Channel 6 is used as interval timer */
            TM8->TMR06 = _0000_TM8_CLOCK_SELECT_CKM0 | _0000_TM8_CLOCK_MODE_CKS | _0000_TM8_TRIGGER_SOFTWARE |
                          _0000_TM8_MODE_INTERVAL_TIMER | _0000_TM8_START_INT_UNUSED;
            TM8->TDR06 = num - 1;
            TM8->TOM0 &= ~_0040_TM8_CH6_SLAVE_OUTPUT;
            TM8->TOL0 &= ~_0040_TM8_CH6_OUTPUT_LEVEL_L;
            TM8->TO0  &= ~_0040_TM8_CH6_OUTPUT_VALUE_1;
            TM8->TOE0 |=  _0040_TM8_CH6_OUTPUT_ENABLE;
            TO02_PORT_SETTING();
            break;
        case TM8_CHANNEL_7:
        /* clear interrupt flag */
            INTC_ClearPendingIRQ(TM07_IRQn);
            NVIC_ClearPendingIRQ(TM07_IRQn);
        /* Channel 7 is used as interval timer */
            TM8->TMR07 = _0000_TM8_CLOCK_SELECT_CKM0 | _0000_TM8_CLOCK_MODE_CKS | _0000_TM8_TRIGGER_SOFTWARE |
                          _0000_TM8_MODE_INTERVAL_TIMER | _0000_TM8_START_INT_UNUSED;
            TM8->TDR07 = num - 1;
            TM8->TOM0 &= ~_0080_TM8_CH7_SLAVE_OUTPUT;
            TM8->TOL0 &= ~_0080_TM8_CH7_OUTPUT_LEVEL_L;
            TM8->TO0  &= ~_0080_TM8_CH7_OUTPUT_VALUE_1;
            TM8->TOE0 |=  _0080_TM8_CH7_OUTPUT_ENABLE;
            TO03_PORT_SETTING();
            break;
        default: 
            break;
    }
    /* Start specify channel */
   // TM8_Channel_Start(ch);
}
/***********************************************************************************************************************
* Function Name: TM8_FreqDivider
* @brief  TM8 specified channel operates as frequency divider mode.
* @param  ch - specify the channel number
* @param  edge - specify the input edge of TI
* @param  num - specify the number of divider
* @return None
***********************************************************************************************************************/
void TM8_FreqDivider(tm8_channel_t ch, tm8_edge_t edge, uint16_t num)
{
    CGC->PER0 |= CGC_PER0_TM8EN_Msk;    /* enables input clock supply */
    TM8->TPS0 = _0000_TM8_CKM3_fCLK_8 | _0000_TM8_CKM2_fCLK_1 | _0000_TM8_CKM1_fCLK_0 | _0000_TM8_CKM0_fCLK_0; 

    /* stop specify channel */
    TM8_Channel_Stop(ch);  
    
    if(ch == TM8_CHANNEL_0) 
    {
        /* clear interrupt flag */
        INTC_ClearPendingIRQ(TM00_IRQn);
        NVIC_ClearPendingIRQ(TM00_IRQn);
        /* Channel 0 is used as interval timer */
        TM8->TMR00 = _0000_TM8_CLOCK_SELECT_CKM0 | _1000_TM8_CLOCK_MODE_TIMN | _0000_TM8_TRIGGER_SOFTWARE |
                      (edge << TMRMN_CIS_Pos) | _0000_TM8_MODE_INTERVAL_TIMER | _0000_TM8_START_INT_UNUSED;
        if(edge == TM8_TI_BOTHEDGE)
        {
            TM8->TDR00 = num - 1;
        }
        else
        {
            TM8->TDR00 = num / 2 - 1;
        }
        TM8->TO0  &= ~_0001_TM8_CH0_OUTPUT_VALUE_1;
        TM8->TOE0 |=  _0001_TM8_CH0_OUTPUT_ENABLE;
        TI00_PORT_SETTING();
        TO00_PORT_SETTING();
    }

    /* Start specify channel */
    TM8_Channel_Start(ch);
}
/***********************************************************************************************************************
* Function Name: TM8_EventCount
* @brief  TM8 specified channel operates as external event counter.
* @param  ch - specify the channel number
* @param  edge - specify the input edge of TI
* @param  num - specify the number of specifed edge of TI
* @return None
***********************************************************************************************************************/
void TM8_EventCount(tm8_channel_t ch, tm8_edge_t edge, uint16_t num)
{
    CGC->PER0 |= CGC_PER0_TM8EN_Msk;    /* enables input clock supply */
    TM8->TPS0 = _0000_TM8_CKM3_fCLK_8 | _0000_TM8_CKM2_fCLK_1 | _0000_TM8_CKM1_fCLK_0 | _000A_TM8_CKM0_fCLK_10; 

    /* stop specify channel */
    TM8_Channel_Stop(ch);  
    
    switch(ch) 
    {
        case TM8_CHANNEL_0: 
        /* clear interrupt flag */
            INTC_ClearPendingIRQ(TM00_IRQn);
            NVIC_ClearPendingIRQ(TM00_IRQn);
        /* Channel 0 is used to external event counter */
            TM8->TMR00 = _0000_TM8_CLOCK_SELECT_CKM0 | _1000_TM8_CLOCK_MODE_TIMN | _0000_TM8_TRIGGER_SOFTWARE |
                         (edge << TMRMN_CIS_Pos) | _0006_TM8_MODE_EVENT_COUNT;
            TM8->TDR00 = num - 1;
            TM8->TO0  &= ~_0001_TM8_CH0_OUTPUT_VALUE_1;
            TM8->TOE0 &= ~_0001_TM8_CH0_OUTPUT_ENABLE;
            MISC->NFEN1 |= _01_TM8_CH0_NOISE_ON;
            TI00_PORT_SETTING();
            break;
        case TM8_CHANNEL_1: 
        /* clear interrupt flag */
            INTC_ClearPendingIRQ(TM01_IRQn);
            NVIC_ClearPendingIRQ(TM01_IRQn);
        /* Channel 1 is used to external event counter */
            TM8->TMR01 = _0000_TM8_CLOCK_SELECT_CKM0 | _1000_TM8_CLOCK_MODE_TIMN | _0000_TM8_TRIGGER_SOFTWARE |
                         (edge << TMRMN_CIS_Pos) | _0006_TM8_MODE_EVENT_COUNT;
            TM8->TDR01 = num - 1;
            TM8->TO0  &= ~_0002_TM8_CH1_OUTPUT_VALUE_1;
            TM8->TOE0 &= ~_0002_TM8_CH1_OUTPUT_ENABLE;
            MISC->NFEN1 |= _02_TM8_CH1_NOISE_ON;
            TI01_PORT_SETTING();
            break;
        case TM8_CHANNEL_2:
        /* clear interrupt flag */
            INTC_ClearPendingIRQ(TM02_IRQn);
            NVIC_ClearPendingIRQ(TM02_IRQn);
        /* Channel 2 is used to external event counter */
            TM8->TMR02 = _0000_TM8_CLOCK_SELECT_CKM0 | _1000_TM8_CLOCK_MODE_TIMN | _0000_TM8_TRIGGER_SOFTWARE |
                         (edge << TMRMN_CIS_Pos) | _0006_TM8_MODE_EVENT_COUNT;
            TM8->TDR02 = num - 1;
            TM8->TO0  &= ~_0004_TM8_CH2_OUTPUT_VALUE_1;
            TM8->TOE0 &= ~_0004_TM8_CH2_OUTPUT_ENABLE;
            MISC->NFEN1 |= _04_TM8_CH2_NOISE_ON;
            TI02_PORT_SETTING();
            break;
        case TM8_CHANNEL_3:
        /* clear interrupt flag */
            INTC_ClearPendingIRQ(TM03_IRQn);
            NVIC_ClearPendingIRQ(TM03_IRQn);
        /* Channel 3 is used to external event counter */
            TM8->TMR03 = _0000_TM8_CLOCK_SELECT_CKM0 | _1000_TM8_CLOCK_MODE_TIMN | _0000_TM8_TRIGGER_SOFTWARE |
                         (edge << TMRMN_CIS_Pos) | _0006_TM8_MODE_EVENT_COUNT;
            TM8->TDR03 = num - 1;
            TM8->TO0  &= ~_0008_TM8_CH3_OUTPUT_VALUE_1;
            TM8->TOE0 &= ~_0008_TM8_CH3_OUTPUT_ENABLE;
            MISC->NFEN1 |= _08_TM8_CH3_NOISE_ON;
            TI03_PORT_SETTING();
            break;
        case TM8_CHANNEL_4: 
        /* clear interrupt flag */
            INTC_ClearPendingIRQ(TM04_IRQn);
            NVIC_ClearPendingIRQ(TM04_IRQn);
        /* Channel 4 is used to external event counter */
            TM8->TMR04 = _0000_TM8_CLOCK_SELECT_CKM0 | _1000_TM8_CLOCK_MODE_TIMN | _0000_TM8_TRIGGER_SOFTWARE |
                         (edge << TMRMN_CIS_Pos) | _0006_TM8_MODE_EVENT_COUNT;
            TM8->TDR04 = num - 1;
            TM8->TO0  &= ~_0010_TM8_CH4_OUTPUT_VALUE_1;
            TM8->TOE0 &= ~_0010_TM8_CH4_OUTPUT_ENABLE;
            MISC->NFEN1 |= _10_TM8_CH4_NOISE_ON;
            TI04_PORT_SETTING();
            break;
        case TM8_CHANNEL_5: 
        /* clear interrupt flag */
            INTC_ClearPendingIRQ(TM05_IRQn);
            NVIC_ClearPendingIRQ(TM05_IRQn);
        /* Channel 5 is used to external event counter */
            TM8->TMR05 = _0000_TM8_CLOCK_SELECT_CKM0 | _1000_TM8_CLOCK_MODE_TIMN | _0000_TM8_TRIGGER_SOFTWARE |
                         (edge << TMRMN_CIS_Pos) | _0006_TM8_MODE_EVENT_COUNT;
            TM8->TDR05 = num - 1;
            TM8->TO0  &= ~_0020_TM8_CH5_OUTPUT_VALUE_1;
            TM8->TOE0 &= ~_0020_TM8_CH5_OUTPUT_ENABLE;
            MISC->NFEN1 |= _20_TM8_CH5_NOISE_ON;
            TI05_PORT_SETTING();
            break;
        case TM8_CHANNEL_6:
        /* clear interrupt flag */
            INTC_ClearPendingIRQ(TM05_IRQn);
            NVIC_ClearPendingIRQ(TM05_IRQn);
        /* Channel 5 is used to external event counter */
            TM8->TMR05 = _0000_TM8_CLOCK_SELECT_CKM0 | _1000_TM8_CLOCK_MODE_TIMN | _0000_TM8_TRIGGER_SOFTWARE |
                         (edge << TMRMN_CIS_Pos) | _0006_TM8_MODE_EVENT_COUNT;
            TM8->TDR05 = num - 1;
            TM8->TO0  &= ~_0040_TM8_CH6_OUTPUT_VALUE_1;
            TM8->TOE0 &= ~_0040_TM8_CH6_OUTPUT_ENABLE;
            MISC->NFEN1 |= _40_TM8_CH6_NOISE_ON;
            TI06_PORT_SETTING();
            break;
        case TM8_CHANNEL_7:
        /* clear interrupt flag */
            INTC_ClearPendingIRQ(TM03_IRQn);
            NVIC_ClearPendingIRQ(TM03_IRQn);
        /* Channel 7 is used to external event counter */
            TM8->TMR07 = _0000_TM8_CLOCK_SELECT_CKM0 | _1000_TM8_CLOCK_MODE_TIMN | _0000_TM8_TRIGGER_SOFTWARE |
                         (edge << TMRMN_CIS_Pos) | _0006_TM8_MODE_EVENT_COUNT;
            TM8->TDR07 = num - 1;
            TM8->TO0  &= ~_0080_TM8_CH7_OUTPUT_VALUE_1;
            TM8->TOE0 &= ~_0080_TM8_CH7_OUTPUT_ENABLE;
            MISC->NFEN1 |= _80_TM8_CH7_NOISE_ON;
            TI07_PORT_SETTING();
            break;
        default: 
            break;
    }
    /* Start specify channel */
    TM8_Channel_Start(ch);
 
#if 0		
    /* polling INTTMmn interrupt flag */
    switch(ch) 
    {
        case TM8_CHANNEL_0:
            while(INTC_GetPendingIRQ(TM00_IRQn) == 0);
            INTC_ClearPendingIRQ(TM00_IRQn);
            break;
        case TM8_CHANNEL_1:
            while(INTC_GetPendingIRQ(TM01_IRQn) == 0);
            INTC_ClearPendingIRQ(TM01_IRQn);
            break;
        case TM8_CHANNEL_2:
            while(INTC_GetPendingIRQ(TM02_IRQn) == 0);
            INTC_ClearPendingIRQ(TM02_IRQn);
            break;
        case TM8_CHANNEL_3:
            while(INTC_GetPendingIRQ(TM03_IRQn) == 0);
            INTC_ClearPendingIRQ(TM03_IRQn);
            break;
        case TM8_CHANNEL_4:
            while(INTC_GetPendingIRQ(TM04_IRQn) == 0);
            INTC_ClearPendingIRQ(TM04_IRQn);
            break;
        case TM8_CHANNEL_5:
            while(INTC_GetPendingIRQ(TM05_IRQn) == 0);
            INTC_ClearPendingIRQ(TM05_IRQn);
            break;
        case TM8_CHANNEL_6:
            while(INTC_GetPendingIRQ(TM06_IRQn) == 0);
            INTC_ClearPendingIRQ(TM06_IRQn);
            break;
        case TM8_CHANNEL_7:
            while(INTC_GetPendingIRQ(TM07_IRQn) == 0);
            INTC_ClearPendingIRQ(TM07_IRQn);
            break;
        default: 
            break;
    }

    /* stop specify channel */
    TM8_Channel_Stop(ch);  
 #endif   
}
/***********************************************************************************************************************
* Function Name: TM8_Get_PulsePeriod
* @brief  This function measures the pulse period with polling mode for TM8 module.
* @param  ch - specify the channel number
* @param  edge - specify the input edge of TI
* @return period - return the pulse period at specified edge
***********************************************************************************************************************/
uint32_t TM8_Get_PulsePeriod(tm8_channel_t ch, tm8_pulse_t edge)
{
    uint32_t period;

    CGC->PER0 |= CGC_PER0_TM8EN_Msk;    /* enables input clock supply */
    TM8->TPS0 = _0000_TM8_CKM3_fCLK_8 | _0000_TM8_CKM2_fCLK_1 | _0000_TM8_CKM1_fCLK_0 | _0000_TM8_CKM0_fCLK_0; 

    /* stop specify channel */
    TM8_Channel_Stop(ch);  
    
    switch(ch) 
    {
        case TM8_CHANNEL_0:
        /* clear interrupt flag */
            INTC_ClearPendingIRQ(TM00_IRQn);
            NVIC_ClearPendingIRQ(TM00_IRQn);
        /* Channel 0 is used to measure input pulse interval */
            TM8->TMR00 = _0000_TM8_CLOCK_SELECT_CKM0 | _0000_TM8_CLOCK_MODE_CKS | _0100_TM8_TRIGGER_TIMN_VALID |
                         (edge << TMRMN_CIS_Pos) | _0004_TM8_MODE_CAPTURE | _0000_TM8_START_INT_UNUSED;
            TM8->TO0  &= ~_0001_TM8_CH0_OUTPUT_VALUE_1;
            TM8->TOE0 &= ~_0001_TM8_CH0_OUTPUT_ENABLE;
            MISC->NFEN1 |= _01_TM8_CH0_NOISE_ON;
            TI00_PORT_SETTING();
        /* enable interrupt */
            INTC_EnableIRQ(TM00_IRQn);
            break;
        case TM8_CHANNEL_1:
        /* clear interrupt flag */
            INTC_ClearPendingIRQ(TM01_IRQn);
            NVIC_ClearPendingIRQ(TM01_IRQn);
        /* Channel 1 is used to measure input pulse interval */
            TM8->TMR01 = _0000_TM8_CLOCK_SELECT_CKM0 | _0000_TM8_CLOCK_MODE_CKS | _0100_TM8_TRIGGER_TIMN_VALID |
                         (edge << TMRMN_CIS_Pos) | _0004_TM8_MODE_CAPTURE | _0000_TM8_START_INT_UNUSED;
            TM8->TO0  &= ~_0002_TM8_CH1_OUTPUT_VALUE_1;
            TM8->TOE0 &= ~_0002_TM8_CH1_OUTPUT_ENABLE;
            MISC->NFEN1 |= _02_TM8_CH1_NOISE_ON;
            TI01_PORT_SETTING();
        /* enable interrupt */
            INTC_EnableIRQ(TM01_IRQn);
            break;
        case TM8_CHANNEL_2:
        /* clear interrupt flag */
            INTC_ClearPendingIRQ(TM02_IRQn);
            NVIC_ClearPendingIRQ(TM02_IRQn);
        /* Channel 2 is used to measure input pulse interval */
            TM8->TMR02 = _0000_TM8_CLOCK_SELECT_CKM0 | _0000_TM8_CLOCK_MODE_CKS | _0100_TM8_TRIGGER_TIMN_VALID |
                         (edge << TMRMN_CIS_Pos) | _0004_TM8_MODE_CAPTURE | _0000_TM8_START_INT_UNUSED;
            TM8->TO0  &= ~_0004_TM8_CH2_OUTPUT_VALUE_1;
            TM8->TOE0 &= ~_0004_TM8_CH2_OUTPUT_ENABLE;
            MISC->NFEN1 |= _04_TM8_CH2_NOISE_ON;
            TI02_PORT_SETTING();
        /* enable interrupt */
            INTC_EnableIRQ(TM02_IRQn);
            break;
        case TM8_CHANNEL_3:
        /* clear interrupt flag */
            INTC_ClearPendingIRQ(TM03_IRQn);
            NVIC_ClearPendingIRQ(TM03_IRQn);
        /* Channel 3 is used to measure input pulse interval */
            TM8->TMR03 = _0000_TM8_CLOCK_SELECT_CKM0 | _0000_TM8_CLOCK_MODE_CKS | _0100_TM8_TRIGGER_TIMN_VALID |
                         (edge << TMRMN_CIS_Pos) | _0004_TM8_MODE_CAPTURE | _0000_TM8_START_INT_UNUSED;
            TM8->TO0  &= ~_0008_TM8_CH3_OUTPUT_VALUE_1;
            TM8->TOE0 &= ~_0008_TM8_CH3_OUTPUT_ENABLE;
            MISC->NFEN1 |= _08_TM8_CH3_NOISE_ON;
            TI03_PORT_SETTING();
        /* enable interrupt */
            INTC_EnableIRQ(TM03_IRQn);
            break;
        case TM8_CHANNEL_4:
        /* clear interrupt flag */
            INTC_ClearPendingIRQ(TM04_IRQn);
            NVIC_ClearPendingIRQ(TM04_IRQn);
        /* Channel 4 is used to measure input pulse interval */
            TM8->TMR04 = _0000_TM8_CLOCK_SELECT_CKM0 | _0000_TM8_CLOCK_MODE_CKS | _0100_TM8_TRIGGER_TIMN_VALID |
                         (edge << TMRMN_CIS_Pos) | _0004_TM8_MODE_CAPTURE | _0000_TM8_START_INT_UNUSED;
            TM8->TO0  &= ~_0010_TM8_CH4_OUTPUT_VALUE_1;
            TM8->TOE0 &= ~_0010_TM8_CH4_OUTPUT_ENABLE;
            MISC->NFEN1 |= _10_TM8_CH4_NOISE_ON;
            TI04_PORT_SETTING();
        /* enable interrupt */
            INTC_EnableIRQ(TM04_IRQn);
            break;
        case TM8_CHANNEL_5:
        /* clear interrupt flag */
            INTC_ClearPendingIRQ(TM05_IRQn);
            NVIC_ClearPendingIRQ(TM05_IRQn);
        /* Channel 5 is used to measure input pulse interval */
            TM8->TMR05 = _0000_TM8_CLOCK_SELECT_CKM0 | _0000_TM8_CLOCK_MODE_CKS | _0100_TM8_TRIGGER_TIMN_VALID |
                         (edge << TMRMN_CIS_Pos) | _0004_TM8_MODE_CAPTURE | _0000_TM8_START_INT_UNUSED;
            TM8->TO0  &= ~_0020_TM8_CH5_OUTPUT_VALUE_1;
            TM8->TOE0 &= ~_0020_TM8_CH5_OUTPUT_ENABLE;
            MISC->NFEN1 |= _20_TM8_CH5_NOISE_ON;
            TI05_PORT_SETTING();
        /* enable interrupt */
            INTC_EnableIRQ(TM05_IRQn);
            break;
        case TM8_CHANNEL_6:
        /* clear interrupt flag */
            INTC_ClearPendingIRQ(TM06_IRQn);
            NVIC_ClearPendingIRQ(TM06_IRQn);
        /* Channel 6 is used to measure input pulse interval */
            TM8->TMR06 = _0000_TM8_CLOCK_SELECT_CKM0 | _0000_TM8_CLOCK_MODE_CKS | _0100_TM8_TRIGGER_TIMN_VALID |
                         (edge << TMRMN_CIS_Pos) | _0004_TM8_MODE_CAPTURE | _0000_TM8_START_INT_UNUSED;
            TM8->TO0  &= ~_0040_TM8_CH6_OUTPUT_VALUE_1;
            TM8->TOE0 &= ~_0040_TM8_CH6_OUTPUT_ENABLE;
            MISC->NFEN1 |= _40_TM8_CH6_NOISE_ON;
            TI06_PORT_SETTING();
        /* enable interrupt */
            INTC_EnableIRQ(TM06_IRQn);
            break;
        case TM8_CHANNEL_7:
        /* clear interrupt flag */
            INTC_ClearPendingIRQ(TM07_IRQn);
            NVIC_ClearPendingIRQ(TM07_IRQn);
        /* Channel 7 is used to measure input pulse interval */
            TM8->TMR07 = _0000_TM8_CLOCK_SELECT_CKM0 | _0000_TM8_CLOCK_MODE_CKS | _0100_TM8_TRIGGER_TIMN_VALID |
                         (edge << TMRMN_CIS_Pos) | _0004_TM8_MODE_CAPTURE | _0000_TM8_START_INT_UNUSED;
            TM8->TO0  &= ~_0080_TM8_CH7_OUTPUT_VALUE_1;
            TM8->TOE0 &= ~_0080_TM8_CH7_OUTPUT_ENABLE;
            MISC->NFEN1 |= _80_TM8_CH7_NOISE_ON;
            TI07_PORT_SETTING();
        /* enable interrupt */
            INTC_EnableIRQ(TM07_IRQn);
            break;
        default: 
            break;
    }
    /* Start specify channel */
    TM8_Channel_Start(ch);
    
    /* polling INTTMmn interrupt flag */
    switch(ch) 
    {
        case TM8_CHANNEL_0:
            g_inttm00Taken = 0;
            while(g_inttm00Taken < 2);
            period = g_tm8_ch0_width;
            break;
        case TM8_CHANNEL_1:
            g_inttm01Taken = 0;
            while(g_inttm01Taken < 2);
            period = g_tm8_ch1_width;
            break;
        case TM8_CHANNEL_2:
            g_inttm02Taken = 0;
            while(g_inttm02Taken < 2);
            period = g_tm8_ch2_width;
            break;
        case TM8_CHANNEL_3:
            g_inttm03Taken = 0;
            while(g_inttm03Taken < 2);
            period = g_tm8_ch3_width;
            break;
        case TM8_CHANNEL_4:
            g_inttm04Taken = 0;
            while(g_inttm04Taken < 2);
            period = g_tm8_ch4_width;
            break;
        case TM8_CHANNEL_5:
            g_inttm05Taken = 0;
            while(g_inttm05Taken < 2);
            period = g_tm8_ch5_width;
            break;
        case TM8_CHANNEL_6:
            g_inttm06Taken = 0;
            while(g_inttm06Taken < 2);
            period = g_tm8_ch6_width;
            break;
        case TM8_CHANNEL_7:
            g_inttm07Taken = 0;
            while(g_inttm07Taken < 2);
            period = g_tm8_ch7_width;
            break;
        default: 
            break;
    }

    /* stop specify channel */
    TM8_Channel_Stop(ch);  
    
    return (period); 
}
/***********************************************************************************************************************
* Function Name: TM8_Get_PulseWidth
* @brief  This function initializes the TM8 module.
* @param  ch - specify the channel number
* @param  level - specify the input levle of TI
* @return width - return the pulse width at specified level
***********************************************************************************************************************/
uint32_t TM8_Get_PulseWidth(tm8_channel_t ch, tm8_pulse_t level)
{
    uint32_t width;

    CGC->PER0 |= CGC_PER0_TM8EN_Msk;    /* enables input clock supply */
    TM8->TPS0 = _0000_TM8_CKM3_fCLK_8 | _0000_TM8_CKM2_fCLK_1 | _0000_TM8_CKM1_fCLK_0 | _0000_TM8_CKM0_fCLK_0; 

    /* stop specify channel */
    TM8_Channel_Stop(ch);  
    
    switch(ch) 
    {
        case TM8_CHANNEL_0: 
        /* clear interrupt flag */
            INTC_ClearPendingIRQ(TM00_IRQn);
            NVIC_ClearPendingIRQ(TM00_IRQn);
        /* Channel 0 is used to measure input pulse width */
            TM8->TMR00 = _0000_TM8_CLOCK_SELECT_CKM0 | _0000_TM8_CLOCK_MODE_CKS | _0200_TM8_TRIGGER_TIMN_BOTH |
                         (level << TMRMN_CIS_Pos) | _000C_TM8_MODE_HIGHLOW_MEASURE;
            TM8->TO0  &= ~_0001_TM8_CH0_OUTPUT_VALUE_1;
            TM8->TOE0 &= ~_0001_TM8_CH0_OUTPUT_ENABLE;
            MISC->NFEN1 |= _01_TM8_CH0_NOISE_ON;
            TI00_PORT_SETTING();
        /* enable interrupt */
            INTC_EnableIRQ(TM00_IRQn);
            break;
        case TM8_CHANNEL_1: 
        /* clear interrupt flag */
            INTC_ClearPendingIRQ(TM01_IRQn);
            NVIC_ClearPendingIRQ(TM01_IRQn);
        /* Channel 1 is used to measure input pulse width */
            TM8->TMR01 = _0000_TM8_CLOCK_SELECT_CKM0 | _0000_TM8_CLOCK_MODE_CKS | _0200_TM8_TRIGGER_TIMN_BOTH |
                         (level << TMRMN_CIS_Pos) | _000C_TM8_MODE_HIGHLOW_MEASURE;
            TM8->TO0  &= ~_0002_TM8_CH1_OUTPUT_VALUE_1;
            TM8->TOE0 &= ~_0002_TM8_CH1_OUTPUT_ENABLE;
            MISC->NFEN1 |= _02_TM8_CH1_NOISE_ON;
            TI01_PORT_SETTING();
        /* enable interrupt */
            INTC_EnableIRQ(TM01_IRQn);
            break;
        case TM8_CHANNEL_2:
        /* clear interrupt flag */
            INTC_ClearPendingIRQ(TM02_IRQn);
            NVIC_ClearPendingIRQ(TM02_IRQn);
        /* Channel 2 is used to measure input pulse width */
            TM8->TMR02 = _0000_TM8_CLOCK_SELECT_CKM0 | _0000_TM8_CLOCK_MODE_CKS | _0200_TM8_TRIGGER_TIMN_BOTH |
                         (level << TMRMN_CIS_Pos) | _000C_TM8_MODE_HIGHLOW_MEASURE;
            TM8->TO0  &= ~_0004_TM8_CH2_OUTPUT_VALUE_1;
            TM8->TOE0 &= ~_0004_TM8_CH2_OUTPUT_ENABLE;
            MISC->NFEN1 |= _04_TM8_CH2_NOISE_ON;
            TI02_PORT_SETTING();
        /* enable interrupt */
            INTC_EnableIRQ(TM02_IRQn);
            break;
        case TM8_CHANNEL_3:
        /* clear interrupt flag */
            INTC_ClearPendingIRQ(TM03_IRQn);
            NVIC_ClearPendingIRQ(TM03_IRQn);
        /* Channel 3 is used to measure input pulse width */
            TM8->TMR03 = _0000_TM8_CLOCK_SELECT_CKM0 | _0000_TM8_CLOCK_MODE_CKS | _0200_TM8_TRIGGER_TIMN_BOTH |
                         (level << TMRMN_CIS_Pos) | _000C_TM8_MODE_HIGHLOW_MEASURE;
            TM8->TO0  &= ~_0008_TM8_CH3_OUTPUT_VALUE_1;
            TM8->TOE0 &= ~_0008_TM8_CH3_OUTPUT_ENABLE;
            MISC->NFEN1 |= _08_TM8_CH3_NOISE_ON;
            TI03_PORT_SETTING();
        /* enable interrupt */
            INTC_EnableIRQ(TM03_IRQn);
            break;
        case TM8_CHANNEL_4: 
        /* clear interrupt flag */
            INTC_ClearPendingIRQ(TM04_IRQn);
            NVIC_ClearPendingIRQ(TM04_IRQn);
        /* Channel 4 is used to measure input pulse width */
            TM8->TMR04 = _0000_TM8_CLOCK_SELECT_CKM0 | _0000_TM8_CLOCK_MODE_CKS | _0200_TM8_TRIGGER_TIMN_BOTH |
                         (level << TMRMN_CIS_Pos) | _000C_TM8_MODE_HIGHLOW_MEASURE;
            TM8->TO0  &= ~_0010_TM8_CH4_OUTPUT_VALUE_1;
            TM8->TOE0 &= ~_0010_TM8_CH4_OUTPUT_ENABLE;
            MISC->NFEN1 |= _10_TM8_CH4_NOISE_ON;
            TI04_PORT_SETTING();
        /* enable interrupt */
            INTC_EnableIRQ(TM04_IRQn);
            break;
        case TM8_CHANNEL_5: 
        /* clear interrupt flag */
            INTC_ClearPendingIRQ(TM05_IRQn);
            NVIC_ClearPendingIRQ(TM05_IRQn);
        /* Channel 5 is used to measure input pulse width */
            TM8->TMR05 = _0000_TM8_CLOCK_SELECT_CKM0 | _0000_TM8_CLOCK_MODE_CKS | _0200_TM8_TRIGGER_TIMN_BOTH |
                         (level << TMRMN_CIS_Pos) | _000C_TM8_MODE_HIGHLOW_MEASURE;
            TM8->TO0  &= ~_0020_TM8_CH5_OUTPUT_VALUE_1;
            TM8->TOE0 &= ~_0020_TM8_CH5_OUTPUT_ENABLE;
            MISC->NFEN1 |= _20_TM8_CH5_NOISE_ON;
            TI05_PORT_SETTING();
        /* enable interrupt */
            INTC_EnableIRQ(TM05_IRQn);
            break;
        case TM8_CHANNEL_6:
        /* clear interrupt flag */
            INTC_ClearPendingIRQ(TM06_IRQn);
            NVIC_ClearPendingIRQ(TM06_IRQn);
        /* Channel 6 is used to measure input pulse width */
            TM8->TMR06 = _0000_TM8_CLOCK_SELECT_CKM0 | _0000_TM8_CLOCK_MODE_CKS | _0200_TM8_TRIGGER_TIMN_BOTH |
                         (level << TMRMN_CIS_Pos) | _000C_TM8_MODE_HIGHLOW_MEASURE;
            TM8->TO0  &= ~_0040_TM8_CH6_OUTPUT_VALUE_1;
            TM8->TOE0 &= ~_0040_TM8_CH6_OUTPUT_ENABLE;
            MISC->NFEN1 |= _40_TM8_CH6_NOISE_ON;
            TI06_PORT_SETTING();
        /* enable interrupt */
            INTC_EnableIRQ(TM06_IRQn);
            break;
        case TM8_CHANNEL_7:
        /* clear interrupt flag */
            INTC_ClearPendingIRQ(TM07_IRQn);
            NVIC_ClearPendingIRQ(TM07_IRQn);
        /* Channel 7 is used to measure input pulse width */
            TM8->TMR07 = _0000_TM8_CLOCK_SELECT_CKM0 | _0000_TM8_CLOCK_MODE_CKS | _0200_TM8_TRIGGER_TIMN_BOTH |
                         (level << TMRMN_CIS_Pos) | _000C_TM8_MODE_HIGHLOW_MEASURE;
            TM8->TO0  &= ~_0080_TM8_CH7_OUTPUT_VALUE_1;
            TM8->TOE0 &= ~_0080_TM8_CH7_OUTPUT_ENABLE;
            MISC->NFEN1 |= _80_TM8_CH7_NOISE_ON;
            TI07_PORT_SETTING();
        /* enable interrupt */
            INTC_EnableIRQ(TM07_IRQn);
            break;
        default: 
            break;
    }

    /* Start specify channel */
    TM8_Channel_Start(ch);
    
    /* polling INTTMmn interrupt flag */
    switch(ch) 
    {
        case TM8_CHANNEL_0:
            g_inttm00Taken = 0;
            while(g_inttm00Taken < 1);
            width = g_tm8_ch0_width;
            break;
        case TM8_CHANNEL_1:
            g_inttm01Taken = 0;
            while(g_inttm01Taken < 1);
            width = g_tm8_ch1_width;
            break;
        case TM8_CHANNEL_2:
            g_inttm02Taken = 0;
            while(g_inttm02Taken < 1);
            width = g_tm8_ch2_width;
        case TM8_CHANNEL_3:
            g_inttm03Taken = 0;
            while(g_inttm03Taken < 1);
            width = g_tm8_ch3_width;
            break;
        case TM8_CHANNEL_4:
            g_inttm04Taken = 0;
            while(g_inttm04Taken < 1);
            width = g_tm8_ch4_width;
            break;
        case TM8_CHANNEL_5:
            g_inttm05Taken = 0;
            while(g_inttm05Taken < 1);
            width = g_tm8_ch5_width;
            break;
        case TM8_CHANNEL_6:
            g_inttm06Taken = 0;
            while(g_inttm06Taken < 1);
            width = g_tm8_ch6_width;
        case TM8_CHANNEL_7:
            g_inttm07Taken = 0;
            while(g_inttm07Taken < 1);
            width = g_tm8_ch7_width;
            break;
        default: 
            break;
    }

    /* stop specify channel */
    TM8_Channel_Stop(ch);  
    
    return (width); 
}
/***********************************************************************************************************************
* Function Name: TM8_DelayCounter
* @brief  This function initializes the TM8 module.
* @param  ch - specify the channel number
* @param  edge - specify the input edge of TI
* @param  delay - specify the delay number of TI
* @return None
***********************************************************************************************************************/
void TM8_DelayCounter(tm8_channel_t ch, tm8_edge_t edge, uint16_t delay)
{
    CGC->PER0 |= CGC_PER0_TM8EN_Msk;    /* enables input clock supply */
    TM8->TPS0 = _0000_TM8_CKM3_fCLK_8 | _0000_TM8_CKM2_fCLK_1 | _0000_TM8_CKM1_fCLK_0 | _0000_TM8_CKM0_fCLK_0; 

    /* stop specify channel */
    TM8_Channel_Stop(ch);  
    
    switch(ch) 
    {
        case TM8_CHANNEL_0: 
        /* clear interrupt flag */
            INTC_ClearPendingIRQ(TM00_IRQn);
            NVIC_ClearPendingIRQ(TM00_IRQn);
        /* Channel 0 is used to measure input pulse width */
            TM8->TMR00 = _0000_TM8_CLOCK_SELECT_CKM0 | _0000_TM8_CLOCK_MODE_CKS | _0100_TM8_TRIGGER_TIMN_VALID |
                          (edge << TMRMN_CIS_Pos) | _0008_TM8_MODE_ONE_COUNT | _0000_TM8_START_INT_UNUSED;
            TM8->TDR00 = delay - 1;
            TM8->TO0  &= ~_0001_TM8_CH0_OUTPUT_VALUE_1;
            TM8->TOE0 &= ~_0001_TM8_CH0_OUTPUT_ENABLE;
            MISC->NFEN1 |= _01_TM8_CH0_NOISE_ON;
            TI00_PORT_SETTING();
            break;
        case TM8_CHANNEL_1: 
        /* clear interrupt flag */
            INTC_ClearPendingIRQ(TM01_IRQn);
            NVIC_ClearPendingIRQ(TM01_IRQn);
        /* Channel 1 is used to measure input pulse width */
            TM8->TMR01 = _0000_TM8_CLOCK_SELECT_CKM0 | _0000_TM8_CLOCK_MODE_CKS | _0100_TM8_TRIGGER_TIMN_VALID |
                          (edge << TMRMN_CIS_Pos) | _0008_TM8_MODE_ONE_COUNT | _0000_TM8_START_INT_UNUSED;
            TM8->TDR01 = delay - 1;
            TM8->TO0  &= ~_0002_TM8_CH1_OUTPUT_VALUE_1;
            TM8->TOE0 &= ~_0002_TM8_CH1_OUTPUT_ENABLE;
            MISC->NFEN1 |= _02_TM8_CH1_NOISE_ON;
            TI01_PORT_SETTING();
            break;
        case TM8_CHANNEL_2:
        /* clear interrupt flag */
            INTC_ClearPendingIRQ(TM02_IRQn);
            NVIC_ClearPendingIRQ(TM02_IRQn);
        /* Channel 2 is used to measure input pulse width */
            TM8->TMR02 = _0000_TM8_CLOCK_SELECT_CKM0 | _0000_TM8_CLOCK_MODE_CKS | _0100_TM8_TRIGGER_TIMN_VALID |
                          (edge << TMRMN_CIS_Pos) | _0008_TM8_MODE_ONE_COUNT | _0000_TM8_START_INT_UNUSED;
            TM8->TDR02 = delay - 1;
            TM8->TO0  &= ~_0004_TM8_CH2_OUTPUT_VALUE_1;
            TM8->TOE0 &= ~_0004_TM8_CH2_OUTPUT_ENABLE;
            MISC->NFEN1 |= _04_TM8_CH2_NOISE_ON;
            TI02_PORT_SETTING();
            break;
        case TM8_CHANNEL_3:
        /* clear interrupt flag */
            INTC_ClearPendingIRQ(TM03_IRQn);
            NVIC_ClearPendingIRQ(TM03_IRQn);
        /* Channel 3 is used to measure input pulse width */
            TM8->TMR03 = _0000_TM8_CLOCK_SELECT_CKM0 | _0000_TM8_CLOCK_MODE_CKS | _0100_TM8_TRIGGER_TIMN_VALID |
                          (edge << TMRMN_CIS_Pos) | _0008_TM8_MODE_ONE_COUNT | _0000_TM8_START_INT_UNUSED;
            TM8->TDR03 = delay - 1;
            TM8->TO0  &= ~_0008_TM8_CH3_OUTPUT_VALUE_1;
            TM8->TOE0 &= ~_0008_TM8_CH3_OUTPUT_ENABLE;
            MISC->NFEN1 |= _08_TM8_CH3_NOISE_ON;
            TI03_PORT_SETTING();
            break;
        case TM8_CHANNEL_4: 
        /* clear interrupt flag */
            INTC_ClearPendingIRQ(TM04_IRQn);
            NVIC_ClearPendingIRQ(TM04_IRQn);
        /* Channel 4 is used to measure input pulse width */
            TM8->TMR04 = _0000_TM8_CLOCK_SELECT_CKM0 | _0000_TM8_CLOCK_MODE_CKS | _0100_TM8_TRIGGER_TIMN_VALID |
                          (edge << TMRMN_CIS_Pos) | _0008_TM8_MODE_ONE_COUNT | _0000_TM8_START_INT_UNUSED;
            TM8->TDR04 = delay - 1;
            TM8->TO0  &= ~_0010_TM8_CH4_OUTPUT_VALUE_1;
            TM8->TOE0 &= ~_0010_TM8_CH4_OUTPUT_ENABLE;
            MISC->NFEN1 |= _10_TM8_CH4_NOISE_ON;
            TI04_PORT_SETTING();
            break;
        case TM8_CHANNEL_5: 
        /* clear interrupt flag */
            INTC_ClearPendingIRQ(TM05_IRQn);
            NVIC_ClearPendingIRQ(TM05_IRQn);
        /* Channel 5 is used to measure input pulse width */
            TM8->TMR05 = _0000_TM8_CLOCK_SELECT_CKM0 | _0000_TM8_CLOCK_MODE_CKS | _0100_TM8_TRIGGER_TIMN_VALID |
                          (edge << TMRMN_CIS_Pos) | _0008_TM8_MODE_ONE_COUNT | _0000_TM8_START_INT_UNUSED;
            TM8->TDR05 = delay - 1;
            TM8->TO0  &= ~_0020_TM8_CH5_OUTPUT_VALUE_1;
            TM8->TOE0 &= ~_0020_TM8_CH5_OUTPUT_ENABLE;
            MISC->NFEN1 |= _20_TM8_CH5_NOISE_ON;
            TI05_PORT_SETTING();
            break;
        case TM8_CHANNEL_6:
        /* clear interrupt flag */
            INTC_ClearPendingIRQ(TM06_IRQn);
            NVIC_ClearPendingIRQ(TM06_IRQn);
        /* Channel 6 is used to measure input pulse width */
            TM8->TMR06 = _0000_TM8_CLOCK_SELECT_CKM0 | _0000_TM8_CLOCK_MODE_CKS | _0100_TM8_TRIGGER_TIMN_VALID |
                          (edge << TMRMN_CIS_Pos) | _0008_TM8_MODE_ONE_COUNT | _0000_TM8_START_INT_UNUSED;
            TM8->TDR06 = delay - 1;
            TM8->TO0  &= ~_0040_TM8_CH6_OUTPUT_VALUE_1;
            TM8->TOE0 &= ~_0040_TM8_CH6_OUTPUT_ENABLE;
            MISC->NFEN1 |= _40_TM8_CH6_NOISE_ON;
            TI06_PORT_SETTING();
            break;
        case TM8_CHANNEL_7:
        /* clear interrupt flag */
            INTC_ClearPendingIRQ(TM07_IRQn);
            NVIC_ClearPendingIRQ(TM07_IRQn);
        /* Channel 7 is used to measure input pulse width */
            TM8->TMR07 = _0000_TM8_CLOCK_SELECT_CKM0 | _0000_TM8_CLOCK_MODE_CKS | _0100_TM8_TRIGGER_TIMN_VALID |
                          (edge << TMRMN_CIS_Pos) | _0008_TM8_MODE_ONE_COUNT | _0000_TM8_START_INT_UNUSED;
            TM8->TDR07 = delay - 1;
            TM8->TO0  &= ~_0080_TM8_CH7_OUTPUT_VALUE_1;
            TM8->TOE0 &= ~_0080_TM8_CH7_OUTPUT_ENABLE;
            MISC->NFEN1 |= _80_TM8_CH7_NOISE_ON;
            TI07_PORT_SETTING();
            break;
        default: 
            break;
    }

    /* Start specify channel */
    TM8_Channel_Start(ch);   
}
/***********************************************************************************************************************
* Function Name: TM8_One_Shot_Pulse_Output
* @brief  This function initializes the TM8 module as one-shot pulse output function.
* @param  edge - the valid edge of TI 
* @param  delay - the delay time from TI valid edge 
* @param  width - the pulse width of output
* @return None
***********************************************************************************************************************/
void TM8_One_Shot_Pulse_Output(tm8_edge_t edge, uint16_t delay, uint16_t width)
{
    CGC->PER0 |= CGC_PER0_TM8EN_Msk;    /* enables input clock supply */
    TM8->TPS0 = _0000_TM8_CKM3_fCLK_8 | _0000_TM8_CKM2_fCLK_1 | _0000_TM8_CKM1_fCLK_0 | _0000_TM8_CKM0_fCLK_0; 

    /* master channel */
    TM8->TMR00 = _8000_TM8_CLOCK_SELECT_CKM1 | _0100_TM8_TRIGGER_TIMN_VALID | (edge << TMRMN_CIS_Pos) | _0008_TM8_MODE_ONE_COUNT;
    TM8->TDR00 = delay - 2;
    TM8->TO0  &= ~_0001_TM8_CH0_OUTPUT_VALUE_1;
    TM8->TOE0 &= ~_0001_TM8_CH0_OUTPUT_ENABLE;
    /* slave channel */
    TM8->TMR01 = _8000_TM8_CLOCK_SELECT_CKM1 | _0400_TM8_TRIGGER_MASTER_INT | _0008_TM8_MODE_ONE_COUNT;
    TM8->TDR01 = width;
    TM8->TOM0 |=  _0002_TM8_CH1_SLAVE_OUTPUT;       /* slave channel output mode */
    TM8->TOL0 &= ~_0002_TM8_CH1_OUTPUT_LEVEL_L;     /* positive logic output (active-high) */
    TM8->TO0  &= ~_0002_TM8_CH1_OUTPUT_VALUE_1;     /* TOmp default output level */
    TM8->TOE0 |=  _0002_TM8_CH1_OUTPUT_ENABLE;      /* Enable TOmp output by counting operation */
    TO01_PORT_SETTING();

    /* Start specify channel */
    TM8_Channel_Start(TM8_CHANNEL_0 | TM8_CHANNEL_1);
}
/***********************************************************************************************************************
* Function Name: TM8_PWM_1Period_1Duty
* @brief  This function initializes the TM8 module as PWM function.
* @param  period - the period of PWM waveform
* @param  duty - the duty factor of PWM waveform
* @return None
***********************************************************************************************************************/
void TM8_PWM_1Period_1Duty(uint16_t period, uint16_t duty)
{
    CGC->PER0 |= CGC_PER0_TM8EN_Msk;    /* enables input clock supply */
    TM8->TPS0 = _0000_TM8_CKM3_fCLK_8 | _0000_TM8_CKM2_fCLK_1 | _0000_TM8_CKM1_fCLK_0 | _0000_TM8_CKM0_fCLK_0; 

    /* master channel */
    TM8->TMR00 = _8000_TM8_CLOCK_SELECT_CKM1 | _0000_TM8_TRIGGER_SOFTWARE | _0001_TM8_MODE_PWM_MASTER;
    TM8->TDR00 = period - 1;
    TM8->TO0  &= ~_0001_TM8_CH0_OUTPUT_VALUE_1;
    TM8->TOE0 &= ~_0001_TM8_CH0_OUTPUT_ENABLE;
    /* slave channel */
    TM8->TMR01 = _8000_TM8_CLOCK_SELECT_CKM1 | _0400_TM8_TRIGGER_MASTER_INT | _0009_TM8_MODE_PWM_SLAVE;
    TM8->TDR01 = duty;
    TM8->TOM0 |=  _0002_TM8_CH1_SLAVE_OUTPUT;       /* slave channel output mode */
    TM8->TOL0 &= ~_0002_TM8_CH1_OUTPUT_LEVEL_L;     /* positive logic output (active-high) */
    TM8->TO0  &= ~_0002_TM8_CH1_OUTPUT_VALUE_1;     /* TOmp default output level */
    TM8->TOE0 |=  _0002_TM8_CH1_OUTPUT_ENABLE;      /* Enable TOmp output by counting operation */
    TO01_PORT_SETTING();

    /* Start specify channel */
    TM8_Channel_Start(TM8_CHANNEL_0 | TM8_CHANNEL_1);
}
/***********************************************************************************************************************
* Function Name: TM8_PWM_1Period_2Duty
* @brief  This function initializes the TM8 module as PWM function.
* @param  period - the period of PWM waveform
* @param  duty1 - the duty1 factor of PWM waveform
* @param  duty2 - the duty2 factor of PWM waveform
* @return None
***********************************************************************************************************************/
void TM8_PWM_1Period_2Duty(uint16_t period, uint16_t duty1, uint16_t duty2)
{
    CGC->PER0 |= CGC_PER0_TM8EN_Msk;    /* enables input clock supply */
    TM8->TPS0 = _0000_TM8_CKM3_fCLK_8 | _0000_TM8_CKM2_fCLK_1 | _0000_TM8_CKM1_fCLK_0 | _0000_TM8_CKM0_fCLK_0; 

    /* master channel */
    TM8->TMR00 = _8000_TM8_CLOCK_SELECT_CKM1 | _0000_TM8_TRIGGER_SOFTWARE | _0001_TM8_MODE_PWM_MASTER;
    TM8->TDR00 = period - 1;
    TM8->TO0  &= ~_0001_TM8_CH0_OUTPUT_VALUE_1;
    TM8->TOE0 &= ~_0001_TM8_CH0_OUTPUT_ENABLE;
    /* slave channel */
    TM8->TMR01 = _8000_TM8_CLOCK_SELECT_CKM1 | _0400_TM8_TRIGGER_MASTER_INT | _0009_TM8_MODE_PWM_SLAVE;
    TM8->TDR01 = duty1;
    TM8->TOM0 |=  _0002_TM8_CH1_SLAVE_OUTPUT;       /* slave channel output mode */
    TM8->TOL0 &= ~_0002_TM8_CH1_OUTPUT_LEVEL_L;     /* positive logic output (active-high) */
    TM8->TO0  &= ~_0002_TM8_CH1_OUTPUT_VALUE_1;     /* TOmp default output level */
    TM8->TOE0 |=  _0002_TM8_CH1_OUTPUT_ENABLE;      /* Enable TOmp output by counting operation */
    TO01_PORT_SETTING();
    /* slave channel */
    TM8->TMR02 = _8000_TM8_CLOCK_SELECT_CKM1 | _0400_TM8_TRIGGER_MASTER_INT | _0009_TM8_MODE_PWM_SLAVE;
    TM8->TDR02 = duty2;
    TM8->TOM0 |=  _0004_TM8_CH2_SLAVE_OUTPUT;       /* slave channel output mode */
    TM8->TOL0 &= ~_0004_TM8_CH2_OUTPUT_LEVEL_L;     /* positive logic output (active-high) */
    TM8->TO0  &= ~_0004_TM8_CH2_OUTPUT_VALUE_1;     /* TOmp default output level */
    TM8->TOE0 |=  _0004_TM8_CH2_OUTPUT_ENABLE;      /* Enable TOmp output by counting operation */
    TO02_PORT_SETTING();

    /* Start specify channel */
    TM8_Channel_Start(TM8_CHANNEL_0 | TM8_CHANNEL_1 | TM8_CHANNEL_2);
}
/***********************************************************************************************************************
* Function Name: TM8_PWM_1Period_3Duty
* @brief  This function initializes the TM8 module as PWM function.
* @param  period - the period of PWM waveform
* @param  duty1 - the duty1 factor of PWM waveform
* @param  duty2 - the duty2 factor of PWM waveform
* @param  duty3 - the duty3 factor of PWM waveform
* @return None
***********************************************************************************************************************/
void TM8_PWM_1Period_3Duty(uint16_t period, uint16_t duty1, uint16_t duty2, uint16_t duty3)
{
    CGC->PER0 |= CGC_PER0_TM8EN_Msk;    /* enables input clock supply */
    TM8->TPS0 = _0000_TM8_CKM3_fCLK_8 | _0000_TM8_CKM2_fCLK_1 | _0000_TM8_CKM1_fCLK_0 | _0000_TM8_CKM0_fCLK_0; 

    /* master channel */
    TM8->TMR00 = _8000_TM8_CLOCK_SELECT_CKM1 | _0000_TM8_TRIGGER_SOFTWARE | _0001_TM8_MODE_PWM_MASTER;
    TM8->TDR00 = period - 1;
    TM8->TO0  &= ~_0001_TM8_CH0_OUTPUT_VALUE_1;
    TM8->TOE0 &= ~_0001_TM8_CH0_OUTPUT_ENABLE;
    /* slave channel */
    TM8->TMR01 = _8000_TM8_CLOCK_SELECT_CKM1 | _0400_TM8_TRIGGER_MASTER_INT | _0009_TM8_MODE_PWM_SLAVE;
    TM8->TDR01 = duty1;
    TM8->TOM0 |=  _0002_TM8_CH1_SLAVE_OUTPUT;       /* slave channel output mode */
    TM8->TOL0 &= ~_0002_TM8_CH1_OUTPUT_LEVEL_L;     /* positive logic output (active-high) */
    TM8->TO0  &= ~_0002_TM8_CH1_OUTPUT_VALUE_1;     /* TOmp default output level */
    TM8->TOE0 |=  _0002_TM8_CH1_OUTPUT_ENABLE;      /* Enable TOmp output by counting operation */
    TO01_PORT_SETTING();
    /* slave channel */
    TM8->TMR02 = _8000_TM8_CLOCK_SELECT_CKM1 | _0400_TM8_TRIGGER_MASTER_INT | _0009_TM8_MODE_PWM_SLAVE;
    TM8->TDR02 = duty2;
    TM8->TOM0 |=  _0004_TM8_CH2_SLAVE_OUTPUT;       /* slave channel output mode */
    TM8->TOL0 &= ~_0004_TM8_CH2_OUTPUT_LEVEL_L;     /* positive logic output (active-high) */
    TM8->TO0  &= ~_0004_TM8_CH2_OUTPUT_VALUE_1;     /* TOmp default output level */
    TM8->TOE0 |=  _0004_TM8_CH2_OUTPUT_ENABLE;      /* Enable TOmp output by counting operation */
    TO02_PORT_SETTING();
    /* slave channel */
    TM8->TMR03 = _8000_TM8_CLOCK_SELECT_CKM1 | _0400_TM8_TRIGGER_MASTER_INT | _0009_TM8_MODE_PWM_SLAVE;
    TM8->TDR03 = duty3;
    TM8->TOM0 |=  _0008_TM8_CH3_SLAVE_OUTPUT;       /* slave channel output mode */
    TM8->TOL0 &= ~_0008_TM8_CH3_OUTPUT_LEVEL_L;     /* positive logic output (active-high) */
    TM8->TO0  &= ~_0008_TM8_CH3_OUTPUT_VALUE_1;     /* TOmp default output level */
    TM8->TOE0 |=  _0008_TM8_CH3_OUTPUT_ENABLE;      /* Enable TOmp output by counting operation */
    TO03_PORT_SETTING();

    /* Start specify channel */
    TM8_Channel_Start(TM8_CHANNEL_0 | TM8_CHANNEL_1 | TM8_CHANNEL_2 | TM8_CHANNEL_3);
}
/***********************************************************************************************************************
* Function Name: TM8_PWM_2Period_2Duty
* @brief  This function initializes the TM8 module as PWM function.
* @param  period1 - the period1 of PWM waveform
* @param  duty1 - the duty1 factor of PWM waveform
* @param  period2 - the period2 of PWM waveform
* @param  duty2 - the duty2 factor of PWM waveform
* @return None
***********************************************************************************************************************/
void TM8_PWM_2Period_2Duty(uint16_t period1, uint16_t duty1, uint16_t period2, uint16_t duty2)
{
    CGC->PER0 |= CGC_PER0_TM8EN_Msk;    /* enables input clock supply */
    TM8->TPS0 = _0000_TM8_CKM3_fCLK_8 | _0000_TM8_CKM2_fCLK_1 | _0000_TM8_CKM1_fCLK_0 | _0000_TM8_CKM0_fCLK_0; 

    /* master channel */
    TM8->TMR00 = _8000_TM8_CLOCK_SELECT_CKM1 | _0000_TM8_TRIGGER_SOFTWARE | _0001_TM8_MODE_PWM_MASTER;
    TM8->TDR00 = period1 - 1;
    TM8->TO0  &= ~_0001_TM8_CH0_OUTPUT_VALUE_1;
    TM8->TOE0 &= ~_0001_TM8_CH0_OUTPUT_ENABLE;
    /* slave channel */
    TM8->TMR01 = _8000_TM8_CLOCK_SELECT_CKM1 | _0400_TM8_TRIGGER_MASTER_INT | _0009_TM8_MODE_PWM_SLAVE;
    TM8->TDR01 = duty1;
    TM8->TOM0 |=  _0002_TM8_CH1_SLAVE_OUTPUT;       /* slave channel output mode */
    TM8->TOL0 &= ~_0002_TM8_CH1_OUTPUT_LEVEL_L;     /* positive logic output (active-high) */
    TM8->TO0  &= ~_0002_TM8_CH1_OUTPUT_VALUE_1;     /* TOmp default output level */
    TM8->TOE0 |=  _0002_TM8_CH1_OUTPUT_ENABLE;      /* Enable TOmp output by counting operation */
    TO01_PORT_SETTING();
    /* master channel */
    TM8->TMR02 = _8000_TM8_CLOCK_SELECT_CKM1 | _0800_TM8_COMBINATION_MASTER | _0000_TM8_TRIGGER_SOFTWARE | _0001_TM8_MODE_PWM_MASTER;
    TM8->TDR02 = period2 - 1;
    TM8->TO0  &= ~_0004_TM8_CH2_OUTPUT_VALUE_1;
    TM8->TOE0 &= ~_0004_TM8_CH2_OUTPUT_ENABLE;
    TO02_PORT_SETTING();
    /* slave channel */
    TM8->TMR03 = _8000_TM8_CLOCK_SELECT_CKM1 | _0400_TM8_TRIGGER_MASTER_INT | _0009_TM8_MODE_PWM_SLAVE;
    TM8->TDR03 = duty2;
    TM8->TOM0 |=  _0008_TM8_CH3_SLAVE_OUTPUT;       /* slave channel output mode */
    TM8->TOL0 &= ~_0008_TM8_CH3_OUTPUT_LEVEL_L;     /* positive logic output (active-high) */
    TM8->TO0  &= ~_0008_TM8_CH3_OUTPUT_VALUE_1;     /* TOmp default output level */
    TM8->TOE0 |=  _0008_TM8_CH3_OUTPUT_ENABLE;      /* Enable TOmp output by counting operation */
    TO03_PORT_SETTING();

    /* Start specify channel */
    TM8_Channel_Start(TM8_CHANNEL_0 | TM8_CHANNEL_1 | TM8_CHANNEL_2 | TM8_CHANNEL_3 | TM8_CHANNEL_4 );
}
/***********************************************************************************************************************
* Function Name: TM8_Channel_Start
* @brief  This function starts TM8 channel counter.
* @param  ch - specify the channel number
* @return None
***********************************************************************************************************************/
void TM8_Channel_Start(uint8_t ch)
{
    TM8->TS0 |= ch;
}
/***********************************************************************************************************************
* Function Name: TM8_Channel1_Stop
* @brief  This function stops TM8 channel counter.
* @param  ch - specify the channel number
* @return None
***********************************************************************************************************************/
void TM8_Channel_Stop(uint8_t ch)
{
    TM8->TT0 |= ch;
}
/* Start user code for adding. Do not edit comment generated here */
/* End user code. Do not edit comment generated here */
