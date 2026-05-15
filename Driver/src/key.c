/***********************************************************************************************************************
* Copyright (C) All rights reserved.
***********************************************************************************************************************/

/***********************************************************************************************************************
* @file    key.c
* @brief   This file implements device driver for KEY module.
* @version 1.0.0
* @date    2022/8/24
***********************************************************************************************************************/

/***********************************************************************************************************************
Includes
***********************************************************************************************************************/
#include "userdefine.h"
#include "BAT32G127.h"
#include "key.h"
/* Start user code for include. Do not edit comment generated here */
/* End user code. Do not edit comment generated here */

/***********************************************************************************************************************
Pragma directive
***********************************************************************************************************************/
/* Start user code for pragma. Do not edit comment generated here */
/* End user code. Do not edit comment generated here */

/***********************************************************************************************************************
Global variables and functions
***********************************************************************************************************************/
/* Start user code for global. Do not edit comment generated here */
/* End user code. Do not edit comment generated here */

/***********************************************************************************************************************
* Function Name: KEY_Init
* @brief  This function initializes the key return module.
* @param  keyMsk - select the active key input pins by KEY_INIT(1<<keyMsk);
* @return None
* @pins   PA15/KR0,PA14/KR1,PD07/KR2,PD06/KR3,PA13/KR4,PC09/KR5,PC08/KR6,PC07/KR7
***********************************************************************************************************************/
void KEY_Init(key_input_t keyMsk)
{
    volatile uint8_t w_count;
    /* Set KRn pin */
	  
    switch (keyMsk){
      case KR0:
          PORT->PA15CFG = 0x06;
          PORT->PMCA &= ~(1<<15);
          PORT->PUA  |=  (1<<15);
          PORT->PMA  |=  (1<<15);
          break;
      case KR1:
          PORT->PA14CFG = 0x06;
          PORT->PMCA &= ~(1<<14);
          PORT->PUA  |=  (1<<14);
          PORT->PMA  |=  (1<<14);
          break;
      case KR2:
          PORT->PD07CFG = 0x06;
          PORT->PMCD &= ~(1<<7);
          PORT->PUD  |=  (1<<7);
          PORT->PMD  |=  (1<<7);
          break;
      case KR3:
          PORT->PD06CFG = 0x06;
          PORT->PMCD &= ~(1<<6);
          PORT->PUD  |=  (1<<6);
          PORT->PMD  |=  (1<<6);
          break;
      case KR4:
          PORT->PA13CFG = 0x06;
          PORT->PMCA &= ~(1<<13);
          PORT->PUA  |=  (1<<13);
          PORT->PMA  |=  (1<<13);
          break;
      case KR5:
          PORT->PC09CFG = 0x06;
          PORT->PMCC &= ~(1<<9);
          PORT->PUC  |=  (1<<9);
          PORT->PMC  |=  (1<<9);
          break;
      case KR6:
          PORT->PC08CFG = 0x06;
          PORT->PMCC &= ~(1<<8);
          PORT->PUC  |=  (1<<8);
          PORT->PMC  |=  (1<<8);
          break;
      case KR7:
          PORT->PC07CFG = 0x06;
          PORT->PMCC &= ~(1<<7);
          PORT->PUC  |=  (1<<7);
          PORT->PMC  |=  (1<<7);
          break;
      default:
          keyMsk = 0;
          break;
    }
    INTC_DisableIRQ(KEY_IRQn);      /* disable INTKR interrupt */
    INTC_ClearPendingIRQ(KEY_IRQn); /* clear INTKR interrupt flag */
	
    KEY->KRM |= keyMsk;
	
    /* Change the waiting time according to the system  */
    for (w_count = 0U; w_count <= KEY_WAITTIME; w_count++)
    {   
        __NOP();
    }
}
/***********************************************************************************************************************
* Function Name: KEY_Start
* @brief  This function clears INTKR interrupt flag and enables interrupt.
* @param  None
* @return None
***********************************************************************************************************************/
void KEY_Start(void)
{
    INTC_ClearPendingIRQ(KEY_IRQn); /* clear INTKR interrupt flag */
    INTC_EnableIRQ(KEY_IRQn);/* enable INTKR interrupt */
}
/***********************************************************************************************************************
* Function Name: KEY_Stop
* @brief  This function disables INTKR interrupt and clears interrupt flag.
* @param  None
* @return None
***********************************************************************************************************************/
void KEY_Stop(void)
{
    INTC_DisableIRQ(KEY_IRQn);      /* disable INTKR interrupt */
    INTC_ClearPendingIRQ(KEY_IRQn); /* clear INTKR interrupt flag */
}

/* Start user code for adding. Do not edit comment generated here */
/* End user code. Do not edit comment generated here */
