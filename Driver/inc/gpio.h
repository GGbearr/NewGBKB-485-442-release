/***********************************************************************************************************************
* Copyright (C) All rights reserved.
***********************************************************************************************************************/

/***********************************************************************************************************************
* @file    gpio.h
* @brief   This file implements device driver for GPIO module.
* @version 1.0.0
* @date    2022/8/24
***********************************************************************************************************************/
#ifndef GPIO_H
#define GPIO_H
#ifndef __CORE_CM0PLUS_H_GENERIC
#include "core_cm0plus.h"
#endif

/***********************************************************************************************************************
Macro definitions (Register bit)
***********************************************************************************************************************/

/***********************************************************************************************************************
Macro definitions
***********************************************************************************************************************/

/***********************************************************************************************************************
Typedef definitions
***********************************************************************************************************************/
typedef enum {
	PORTA = 0,
	PORTB = 1,
	PORTC = 2,
	PORTD = 3,
	PORTH = 7,
}PORT_TypeDef;

typedef enum {
	PIN0 = 0,
	PIN1,
	PIN2,
	PIN3,
	PIN4,
	PIN5,
	PIN6,
	PIN7,
	PIN8,
	PIN9,
	PIN10,
	PIN11,
	PIN12,
	PIN13,
	PIN14,
	PIN15,
}PIN_TypeDef;

typedef enum {
	INPUT = 0,
	PULLUP_INPUT,
	TTL_INPUT,
	ANALOG_INPUT,
	OUTPUT,
	OPENDRAIN_OUTPUT,
	PULLDOWN_INPUT,
}PIN_ModeDef;

#define PIN_MASK_0                 ((uint16_t)(0x0001))  /*!< Pin 0 selected    */
#define PIN_MASK_1                 ((uint16_t)(0x0002))  /*!< Pin 1 selected    */
#define PIN_MASK_2                 ((uint16_t)(0x0004))  /*!< Pin 2 selected    */
#define PIN_MASK_3                 ((uint16_t)(0x0008))  /*!< Pin 3 selected    */
#define PIN_MASK_4                 ((uint16_t)(0x0010))  /*!< Pin 4 selected    */
#define PIN_MASK_5                 ((uint16_t)(0x0020))  /*!< Pin 5 selected    */
#define PIN_MASK_6                 ((uint16_t)(0x0040))  /*!< Pin 6 selected    */
#define PIN_MASK_7                 ((uint16_t)(0x0080))  /*!< Pin 7 selected    */
#define PIN_MASK_8                 ((uint16_t)(0x0100))  /*!< Pin 8 selected    */
#define PIN_MASK_9                 ((uint16_t)(0x0200))  /*!< Pin 9 selected    */
#define PIN_MASK_10                ((uint16_t)(0x0400))  /*!< Pin 10 selected    */
#define PIN_MASK_11                ((uint16_t)(0x0800))  /*!< Pin 11 selected    */
#define PIN_MASK_12                ((uint16_t)(0x1000))  /*!< Pin 12 selected    */
#define PIN_MASK_13                ((uint16_t)(0x2000))  /*!< Pin 13 selected    */
#define PIN_MASK_14                ((uint16_t)(0x4000))  /*!< Pin 14 selected    */
#define PIN_MASK_15                ((uint16_t)(0x8000))  /*!< Pin 15 selected    */

/***********************************************************************************************************************
Global functions
***********************************************************************************************************************/
void GPIO_Output_Enable(__IO uint16_t *port, uint16_t pinMsk);
void GPIO_Output_Disable(__IO uint16_t *port, uint16_t pinMsk);
void GPIO_Input_Enable(__IO uint16_t *port, uint16_t pinMsk);
void GPIO_PullUp_Enable(__IO uint16_t *port, uint16_t pinMsk);
void GPIO_PullUp_Disable(__IO uint16_t *port, uint16_t pinMsk);
void GPIO_PullDown_Enable(__IO uint16_t *port, uint16_t pinMsk);
void GPIO_PullDown_Disable(__IO uint16_t *port, uint16_t pinMsk);
void GPIO_Nch_OpenDrain(__IO uint16_t *port, uint16_t pinMsk);
void GPIO_Set_Value(__IO uint16_t *port, uint16_t value);
uint16_t GPIO_Get_Value(__IO uint16_t *port);


void PORT_Init(PORT_TypeDef PORTx,PIN_TypeDef PINx,PIN_ModeDef MODEx);
void PORT_SetBit(PORT_TypeDef PORTx,PIN_TypeDef PINx);
void PORT_ClrBit(PORT_TypeDef PORTx,PIN_TypeDef PINx);
void PORT_ToggleBit(PORT_TypeDef PORTx,PIN_TypeDef PINx);
uint16_t PORT_GetBit(PORT_TypeDef PORTx,PIN_TypeDef PINx);

#endif
