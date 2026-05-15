/***********************************************************************************************************************
* Copyright (C) All rights reserved.
***********************************************************************************************************************/

/***********************************************************************************************************************
* @file    cmp.h
* @brief   This file implements device driver for COMP module.
* @version 1.0.0
* @date    2022/8/24
***********************************************************************************************************************/
#ifndef COMP_H
#define COMP_H
#include <stdint.h>

/***********************************************************************************************************************
Macro definitions (Register bit)
***********************************************************************************************************************/
/*
    Comparator Mode Setting Register (COMPMDR) 
*/
/* Comparator 1 monitor flag bit (C1MON) */
#define _00_COMP1_FLAG_REFERENCE_0                    (0x00U) /* IVCMP1 less than comparator 1 reference voltage or comparator 1 stopped */
#define _80_COMP1_FLAG_REFERENCE_1                    (0x80U) /* IVCMP1 more than comparator 1 reference voltage */
/* Comparator 1 operation enable bit (C1ENB) */
#define _00_COMP1_OPERATION_DISABLED                  (0x00U) /* comparator 1 operation disabled */
#define _10_COMP1_OPERATION_ENABLED                   (0x10U) /* comparator 1 operation enabled */
/* Comparator 0 monitor flag bit (C0MON) */
#define _00_COMP0_FLAG_REFERENCE_0                    (0x00U) /* IVCMP0 less than comparator 0 reference voltage or comparator 0 stopped */
#define _08_COMP0_FLAG_REFERENCE_1                    (0x08U) /* IVCMP0 more than comparator 0 reference voltage */
/* Comparator 0 operation enable bit (C0ENB) */
#define _00_COMP0_OPERATION_DISABLED                  (0x00U) /* comparator 0 operation disabled */
#define _01_COMP0_OPERATION_ENABLED                   (0x01U) /* comparator 0 operation enabled */

/*
    Comparator Filter Control Register (COMPFIR) 
*/
/* Comparator 1 edge detectioin selection (C1EDG) */
#define _00_COMP1_ONE_EDGE_INTERRUPT                  (0x00U) /* interrupt request by comparator 1 one-edge detection */
#define _80_COMP1_BOTH_EDGES_INTERRUPT                (0x80U) /* interrupt request by comparator 1 both-edge detection */
/* Comparator 1 edges polarity selection (C1EPO) */
#define _00_COMP1_RISING_INTERRUPT                    (0x00U) /* interrupt request at comparator 1 rising edge */
#define _40_COMP1_FALLING_INTERRUPT                   (0x40U) /* interrupt request at comparator 1 falling edge */
/* Comparator 1 Filter Selection (C1FCK) */
#define _00_COMP1_FILTER_NONE                         (0x00U) /* disable filter */
#define _10_COMP1_FILTER_FCLK                         (0x10U) /* sampling at fCLK */
#define _20_COMP1_FILTER_FCLK_8                       (0x20U) /* sampling at fCLK/2^3 */
#define _30_COMP1_FILTER_FCLK_32                      (0x30U) /* sampling at fCLK/2^5 */
/* Comparator 0 edge detectioin selection (C0EDG) */
#define _00_COMP0_ONE_EDGE_INTERRUPT                  (0x00U) /* interrupt request by comparator 0 one-edge detection */
#define _08_COMP0_BOTH_EDGES_INTERRUPT                (0x08U) /* interrupt request by comparator 0 both-edge detection */
/* Comparator 0 edges polarity selection (C0EPO) */
#define _00_COMP0_RISING_INTERRUPT                    (0x00U) /* interrupt request at comparator 0 rising edge */
#define _04_COMP0_FALLING_INTERRUPT                   (0x04U) /* interrupt request at comparator 0 falling edge */
/* Comparator 0 Filter Selection (C0FCK) */
#define _00_COMP0_FILTER_NONE                         (0x00U) /* disable filter */
#define _01_COMP0_FILTER_FCLK                         (0x01U) /* sampling at fCLK */
#define _02_COMP0_FILTER_FCLK_8                       (0x02U) /* sampling at fCLK/2^3 */
#define _03_COMP0_FILTER_FCLK_32                      (0x03U) /* sampling at fCLK/2^5 */

/*
    Comparator Output Control Register (COMPOCR) 
*/
/* TIMER WINDOW output mode control bit of comparator 1 (C1OTWMD) */
#define _00_COMP1_OUTPUT_NORMAL                       (0x00U) /* comparator 1 normal output mode */
#define _80_COMP1_OUTPUT_TIMERWIN                     (0x80U) /* comparator 1 TIMER WINDOW output mode */
/* VCOUT1 output polarity selection (C1OP) */
#define _00_COMP1_OUTPUT_NORMAL_TO_VCOUT1             (0x00U) /* comparator 1 output is output to VCOUT1 */
#define _40_COMP1_OUTPUT_INVERTED_TO_VCOUT1           (0x40U) /* inverted comparator 1 output is output to VCOUT1 */
/* Comparator 1 interrupt request enable (C1OE) */
#define _00_COMP1_OUTPUT_DISABLE                      (0x00U) /* comparator 1 VCOUT1 pin output disabled */
#define _20_COMP1_OUTPUT_ENABLE                       (0x20U) /* comparator 1 VCOUT1 pin output enabled */
/* Comparator 1 interrupt request selection (C1IE) */
#define _00_COMP1_INTERRUPT_DISABLE                   (0x00U) /* comparator 1 interrupt request disabled */
#define _10_COMP1_INTERRPUT_ENABLE                    (0x10U) /* comparator 1 interrupt request enabled */
/* VCOUT0 output polarity selection (C0OP) */
#define _00_COMP0_OUTPUT_NORMAL_TO_VCOUT0             (0x00U) /* comparator 0 output is output to VCOUT0 */
#define _04_COMP0_OUTPUT_INVERTED_TO_VCOUT0           (0x04U) /* inverted comparator 0 output is output to VCOUT0 */
/* VCOUT0 pin output enable (C0OE) */
#define _00_COMP0_OUTPUT_DISABLE                      (0x00U) /* comparator 0 VCOUT0 pin output disabled */
#define _02_COMP0_OUTPUT_ENABLE                       (0x02U) /* comparator 0 VCOUT0 pin output enabled */
/* Comparator 0 interrupt request selection (C0IE) */
#define _00_COMP0_INTERRUPT_DISABLE                   (0x00U) /* comparator 0 interrupt request disabled */
#define _01_COMP0_INTERRPUT_ENABLE                    (0x01U) /* comparator 0 interrupt request enabled */

/*
    Comparator 0 Reference Voltage Selection Register (C0REFS) 
*/
/* Comparator 0 Reference Voltage Selection Register (CnREFS[1:0]) */
#define _00_COMP0_NEG_VCINN0_SELECTED                 (0x00U) /* external pin (VC0_INN0) selected */
#define _01_COMP0_NEG_VCINN1_SELECTED                 (0x01U) /* external pin (VC0_INN1) selected */
#define _02_COMP0_NEG_DAC0_VCINN2_SELECTED            (0x02U) /* external pin (DAC0 or VC0_INN2) selected */
#define _03_COMP0_NEG_INTERNAL_REFERENCE_SELECTED     (0x03U) /* internal reference voltage (1.45 V) selected */

/*
    Comparator 1 Reference Voltage Selection Register (C1REFS) 
*/
/* Comparator 1 Reference Voltage Selection Register (CnREFS[1:0]) */
#define _00_COMP1_NEG_VCINN0_SELECTED                 (0x00U) /* external pin (VC1_INN0) selected */
#define _01_COMP1_NEG_VCINN1_SELECTED                 (0x01U) /* external pin (VC1_INN1) selected */
#define _02_COMP1_NEG_DAC0_VCINN2_SELECTED            (0x02U) /* external pin (DAC0 or VC1_INN2) selected */
#define _03_COMP1_NEG_INTERNAL_REFERENCE_SELECTED     (0x03U) /* internal reference voltage (1.45 V) selected */

/*
    Comparator 0 Input Signal Selection Control Register (CMPSEL0) 
*/
/* Positive pin input signal selection of Comparator 0 (C0INPSEL) */
#define _00_COM0_POS_VCINP0_SELECTED                  (0x00U) /* external pin (VC0_INP0) selected */
#define _01_COM0_POS_VCINP1_SELECTED                  (0x01U) /* external pin (VC0_INP1) selected */
#define _02_COM0_POS_VCINP2_SELECTED                  (0x02U) /* external pin (VC0_INP2) selected */
#define _03_COM0_POS_VCINP3_SELECTED                  (0x03U) /* external pin (VC0_INP3) selected */
#define _04_COM0_POS_VCINP4_SELECTED                  (0x04U) /* external pin (VC0_INP4) selected */
#define _05_COM0_POS_OPA_VCINP5_SELECTED              (0x05U) /* external pin (OPA0O or VC0_INP5) selected */

/*
    Comparator 1 Input Signal Selection Control Register (CMPSEL1) 
*/
/* Positive pin input signal selection of Comparator 1 (C1INPSEL) */
#define _00_COM1_POS_VCINP0_SELECTED                  (0x00U) /* external pin (VC1_INP0) selected */
#define _01_COM1_POS_VCINP1_SELECTED                  (0x01U) /* external pin (VC1_INP1) selected */
#define _02_COM1_POS_VCINP2_SELECTED                  (0x02U) /* external pin (VC1_INP2) selected */
#define _03_COM1_POS_VCINP3_SELECTED                  (0x03U) /* external pin (VC1_INP3) selected */
#define _04_COM1_POS_VCINP4_SELECTED                  (0x04U) /* external pin (VC1_INP4) selected */
#define _05_COM1_POS_VCINP5_SELECTED                  (0x05U) /* external pin (VC1_INP5) selected */

#define C0MON                                         (1<<3U) /* CMP0 monitor flag */
#define C1MON                                         (1<<7U) /* CMP1 monitor flag */

/***********************************************************************************************************************
Macro definitions
***********************************************************************************************************************/
#define COMP_WAIT_TIME                                (0x08U)   /* change the waiting time according to the system */
#define _00_C0RVM_VALUE                               (0x00U) /* comparator 0 internal reference voltage selection register */
#define _00_C1RVM_VALUE                               (0x00U) /* Comparator 1 internal reference voltage selection register */

/***********************************************************************************************************************
Typedef definitions
***********************************************************************************************************************/
typedef enum 
{
    CMP_CHANNEL_0 = 1U,  // COMP0
    CMP_CHANNEL_1 = 2U,  // COMP1
    CMP_CHANNEL_A = 3U   // COMP0 & COMP1
} cmp_channel_t;

typedef enum 
{
    CMP_NSIDE_VCINN0 = 0U,          // CMP0: PA06; CMP1: PB13
    CMP_NSIDE_VCINN1 = 1U,          // CMP0: PA07; CMP1: PC02
    CMP_NSIDE_VCINN2 = 2U,          // CMP0: PA05; CMP1: PA05
    CMP_NSIDE_DAC0 = 2U,            // CMP0: PA05; CMP1: PA05
    CMP_NSIDE_BGR = 3U              // CMP0 & CMP1: BGR
} cmp_nside_t;

typedef enum 
{
    CMP_PSIDE_VCINP0   = 0U,        // CMP0: PA00; CMP1: PB02
    CMP_PSIDE_VCINP1   = 1U,        // CMP0: PA01; CMP1: PB10
    CMP_PSIDE_VCINP2   = 2U,        // CMP0: PA02; CMP1: PB11
    CMP_PSIDE_VCINP3   = 3U,        // CMP0: PA03; CMP1: PB12
    CMP_PSIDE_VCINP4   = 4U,        // CMP0: PA04; CMP1: PC00
    CMP_PSIDE_VCINP5   = 5U,        // CMP0: PD04; CMP1: PC01
    CMP_PSIDE_VC0OPA0O  = 5U,       // CMP0: PD04
} cmp_pside_t;

typedef enum 
{
    CMP_FILTER_NONE    = 0U,  // None Filter
    CMP_FILTER_FCLK    = 1U,  // Comparator filter enabled, sampling at fCLK
    CMP_FILTER_FCLK_8  = 2U,  // Comparator filter enabled, sampling at fCLK/8    
    CMP_FILTER_FCLK_32 = 3U   // Comparator filter enabled, sampling at fCLK/32
} cmp_filter_t;

typedef enum 
{
    CMP_HYEDGE_NONE    = 0U,  // None Hy
    CMP_HYEDGE_RISING  = 1U,  // Comparator Hy at risting edge
    CMP_HYEDGE_FALLING = 2U,  // Comparator Hy at falling edge    
    CMP_HYEDGE_BOTH    = 3U   // Comparator Hy at both edge
} cmp_hymode_t;

typedef enum 
{
    CMP_HYVAL_NONE    = 0U,  // None Hy
    CMP_HYVAL_20mv    = 1U,  // Comparator Hy 20mV
    CMP_HYVAL_40mv    = 2U,  // Comparator Hy 40mV    
    CMP_HYVAL_60mv    = 3U   // Comparator Hy 60mV
} cmp_hyval_t;

typedef enum 
{
    CMP_EDGE_RISING    = 0U,  // Interrupt request at comparator rising edge
    CMP_EDGE_FALLING   = 1U,  // Interrupt request at comparator falling edge
    CMP_EDGE_BOTH      = 2U   // Interrupt request at comparator both edge    
} cmp_edge_t;

/***********************************************************************************************************************
Global variables
***********************************************************************************************************************/
extern volatile uint32_t g_Cmp0IntTaken;
extern volatile uint32_t g_Cmp1IntTaken;

/***********************************************************************************************************************
Global functions
***********************************************************************************************************************/
void CMP_PstInput_Select(cmp_channel_t ch, cmp_pside_t positive_side);
void CMP_NegInput_Select(cmp_channel_t ch, cmp_nside_t negative_side);
void CMP_Filter_Setting(cmp_channel_t ch, cmp_filter_t fck, cmp_edge_t edge);
void CMP_Hy_Setting(cmp_channel_t ch, cmp_hymode_t mode, cmp_hyval_t val);

void CMP_Init(cmp_channel_t ch, cmp_pside_t positive_side, cmp_nside_t negative_side);
void CMP_Start(cmp_channel_t ch);
void CMP_Stop(cmp_channel_t ch);
/* Start user code for function. Do not edit comment generated here */
/* End user code. Do not edit comment generated here */
#endif

