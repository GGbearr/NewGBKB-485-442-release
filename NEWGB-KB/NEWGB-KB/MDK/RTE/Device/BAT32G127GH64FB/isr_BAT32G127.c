/***********************************************************************************************************************
* Copyright (C) All rights reserved.
***********************************************************************************************************************/

/***********************************************************************************************************************
* @file    isr.c
* @brief   This file implements device driver for interrupt module.
* @version 1.0.0
* @date    2022/8/24
***********************************************************************************************************************/

/***********************************************************************************************************************
Includes
***********************************************************************************************************************/
#include "userdefine.h"
#include "main.h"

extern unsigned char Flag_4msEn;
extern unsigned char PtMEM[];
extern unsigned char flag_FirstPowerSupply;
extern unsigned char Flag_PowerNot;
extern unsigned char PtDec[];
extern unsigned char PtDecDp2[];
extern unsigned char Lcdstate;
extern unsigned char JDQSTATE;
extern uint16_t g_plusdp;
/***********************************************************************************************************************
Pragma directive
***********************************************************************************************************************/


/***********************************************************************************************************************
Global variables and functions
***********************************************************************************************************************/

/***********************************************************IRQ00_Handler************************************************************/



/***********************************************************IRQ01_Handler************************************************************/

__WEAK void intp0_interrupt(void)
{
	INTC_ClearPendingIRQ(INTP0_IRQn);
}

void IRQ01_Handler(void)
{
		if(INTC_GetPendingIRQ(INTP0_IRQn))
		{
			intp0_interrupt();
		}
}

/***********************************************************IRQ02_Handler************************************************************/

__WEAK void intp1_interrupt(void)
{
	INTC_ClearPendingIRQ(INTP1_IRQn);
}

void IRQ02_Handler(void)
{
		if(INTC_GetPendingIRQ(INTP1_IRQn))
		{
			intp1_interrupt();
		}
}

/***********************************************************IRQ03_Handler************************************************************/

__WEAK void intp2_interrupt(void)
{
	INTC_ClearPendingIRQ(INTP2_IRQn);
}

void IRQ03_Handler(void)
{
		if(INTC_GetPendingIRQ(INTP2_IRQn))
		{
			intp2_interrupt();
		}
}

/***********************************************************IRQ04_Handler************************************************************/

__WEAK void intp3_interrupt(void)
{
	INTC_ClearPendingIRQ(INTP3_IRQn);
}

void IRQ04_Handler(void)
{
		if(INTC_GetPendingIRQ(INTP3_IRQn))
		{
			intp3_interrupt();
		}
}

/***********************************************************IRQ05_Handler************************************************************/

__WEAK void intp4_interrupt(void)
{
	INTC_ClearPendingIRQ(INTP4_IRQn);
}

void IRQ05_Handler(void)
{
		if(INTC_GetPendingIRQ(INTP4_IRQn))
		{
			intp4_interrupt();
		}
}
/***********************************************************IRQ06_Handler************************************************************/

__WEAK void intp5_interrupt(void)
{
	INTC_ClearPendingIRQ(INTP5_IRQn);
}

void IRQ06_Handler(void)
{
		if(INTC_GetPendingIRQ(INTP5_IRQn))
		{
			intp5_interrupt();
		}
}
/***********************************************************IRQ07_Handler************************************************************/

__WEAK void key_interrupt(void)
{
	INTC_ClearPendingIRQ(KEY_IRQn);
}

void IRQ07_Handler(void)
{
		if(INTC_GetPendingIRQ(KEY_IRQn))
		{
			key_interrupt();
		}
}
/***********************************************************IRQ08_Handler************************************************************/

__WEAK void rtc_interrupt(void)
{
	INTC_ClearPendingIRQ(RTC_IRQn);
}
void IRQ08_Handler(void)
{
		if(INTC_GetPendingIRQ(RTC_IRQn))
		{
			rtc_interrupt();
		}
}
/***********************************************************IRQ09_Handler--------IT4MS*************************************************/

__WEAK void it_interrupt(void)
{
	INTC_ClearPendingIRQ(IT_IRQn);

}

void IRQ09_Handler(void)
{		
		if(INTC_GetPendingIRQ(IT_IRQn))
		{
			it_interrupt();
		}
}
/***********************************************************IRQ10_Handler************************************************************/

__WEAK void uart0_interrupt_send(void)
{
	INTC_ClearPendingIRQ(ST0_IRQn);
}
__WEAK void spi00_interrupt(void)
{
	INTC_ClearPendingIRQ(SPI00_IRQn);
}
__WEAK void iic00_interrupt(void)
{
	INTC_ClearPendingIRQ(IIC00_IRQn);
}

void IRQ10_Handler(void)
{
#if defined(USE_SCI_UART0_TX)
    if(INTC_GetPendingIRQ(ST0_IRQn))
		{
			uart0_interrupt_send();
		}
#elif defined(USE_SCI_SPI00)		
		if(INTC_GetPendingIRQ(SPI00_IRQn))
		{
			spi00_interrupt();
		}
#elif defined(USE_SCI_IIC00)		
		if(INTC_GetPendingIRQ(IIC00_IRQn))
		{
			iic00_interrupt();
		}
#endif
}
/***********************************************************IRQ11_Handler************************************************************/

__WEAK void uart0_interrupt_receive(void)
{
	INTC_ClearPendingIRQ(SR0_IRQn);
}
__WEAK void spi01_interrupt(void)
{
	INTC_ClearPendingIRQ(SPI01_IRQn);
}
__WEAK void iic01_interrupt(void)
{
	INTC_ClearPendingIRQ(IIC01_IRQn);
}

void IRQ11_Handler(void)
{
#if defined(USE_SCI_UART0_RX)
    if(INTC_GetPendingIRQ(SR0_IRQn))
		{
			uart0_interrupt_receive();
		}
#elif defined(USE_SCI_SPI01)		
		if(INTC_GetPendingIRQ(SPI01_IRQn))
		{
			spi01_interrupt();
		}
#elif defined(USE_SCI_IIC01)		
		if(INTC_GetPendingIRQ(IIC01_IRQn))
		{
			iic01_interrupt();
		}
#endif
}
/***********************************************************IRQ12_Handler************************************************************/

__WEAK void uart1_interrupt_send(void)
{
	INTC_ClearPendingIRQ(ST1_IRQn);
}
__WEAK void spi10_interrupt(void)
{
	INTC_ClearPendingIRQ(SPI10_IRQn);
}
__WEAK void iic10_interrupt(void)
{
	INTC_ClearPendingIRQ(IIC10_IRQn);
}


void IRQ12_Handler(void)
{
#if defined(USE_SCI_UART1_TX)
    if(INTC_GetPendingIRQ(ST1_IRQn))
		{
			uart1_interrupt_send();
		}
//#elif defined(USE_SCI_SPI10)		
//		if(INTC_GetPendingIRQ(SPI10_IRQn))
//		{
//			spi10_interrupt();
//		}
//#elif defined(USE_SCI_IIC10)		
//		if(INTC_GetPendingIRQ(IIC10_IRQn))
//		{
//			iic10_interrupt();
//		}
#endif
}
/***********************************************************IRQ13_Handler************************************************************/

__WEAK void uart1_interrupt_receive(void)
{
	INTC_ClearPendingIRQ(SR1_IRQn);
}
__WEAK void spi11_interrupt(void)
{
	INTC_ClearPendingIRQ(SPI11_IRQn);
}
__WEAK void iic11_interrupt(void)
{
	INTC_ClearPendingIRQ(IIC11_IRQn);
}
void IRQ13_Handler(void)
{
#if defined(USE_SCI_UART1_RX)	
    if(INTC_GetPendingIRQ(SR1_IRQn))
		{
			uart1_interrupt_receive();
		}
//#elif defined(USE_SCI_SPI11)		
//		if(INTC_GetPendingIRQ(SPI11_IRQn))
//		{
//			spi11_interrupt();
//		}
//#elif defined(USE_SCI_IIC11)		
//		if(INTC_GetPendingIRQ(IIC11_IRQn))
//		{
//			iic11_interrupt();
//		}
#endif
}
/***********************************************************IRQ14_Handler************************************************************/

__WEAK void uart2_interrupt_send(void)
{
	INTC_ClearPendingIRQ(ST2_IRQn);
}
__WEAK void spi20_interrupt(void)
{
	INTC_ClearPendingIRQ(SPI20_IRQn);
}
__WEAK void iic20_interrupt(void)
{
	INTC_ClearPendingIRQ(IIC20_IRQn);
}


void IRQ14_Handler(void)
{
#if defined(USE_SCI_UART2_TX)
		if(INTC_GetPendingIRQ(ST2_IRQn))
		{
			uart2_interrupt_send();
		}
#elif defined(USE_SCI_SPI20)		
		if(INTC_GetPendingIRQ(SPI20_IRQn))
		{
			spi20_interrupt();
		}
#elif defined(USE_SCI_IIC20)		
		if(INTC_GetPendingIRQ(IIC20_IRQn))
		{
			iic20_interrupt();
		}
#endif
}
/***********************************************************IRQ15_Handler************************************************************/

__WEAK void uart2_interrupt_receive(void)
{
	INTC_ClearPendingIRQ(SR2_IRQn);
}
__WEAK void spi21_interrupt(void)
{
	INTC_ClearPendingIRQ(SPI21_IRQn);
}
__WEAK void iic21_interrupt(void)
{
	INTC_ClearPendingIRQ(IIC21_IRQn);
}

void IRQ15_Handler(void)
{
#if defined(USE_SCI_UART2_RX)	
		if(INTC_GetPendingIRQ(SR2_IRQn))
		{
			uart2_interrupt_receive();
		}
#elif defined(USE_SCI_SPI21)		
		if(INTC_GetPendingIRQ(SPI21_IRQn))
		{
			spi21_interrupt();
		}
#elif defined(USE_SCI_IIC21)		
		if(INTC_GetPendingIRQ(IIC21_IRQn))
		{
			iic21_interrupt();
		}
#endif
}
/***********************************************************IRQ16_Handler************************************************************/

__WEAK void iica0_interrupt(void)
{
	INTC_ClearPendingIRQ(IICA0_IRQn);
}

void IRQ16_Handler(void)
{
		if(INTC_GetPendingIRQ(IICA0_IRQn))
		{
			iica0_interrupt();
		}
}
/***********************************************************IRQ17_Handler************************************************************/

__WEAK void spihs0_interrupt(void)
{
	INTC_ClearPendingIRQ(SPIHS0_IRQn);
}

void IRQ17_Handler(void)
{
		if(INTC_GetPendingIRQ(SPIHS0_IRQn))
		{
			spihs0_interrupt();
		}
}
/***********************************************************IRQ18_Handler************************************************************/

__WEAK void tm8_channel00_interrupt(void)
{
	INTC_ClearPendingIRQ(TM00_IRQn);
}

void IRQ18_Handler(void)
{
		if(INTC_GetPendingIRQ(TM00_IRQn))
		{
			tm8_channel00_interrupt();
		}
}
/***********************************************************IRQ19_Handler************************************************************/

__WEAK void tm8_channel01_interrupt(void)
{
	//INTC_ClearPendingIRQ(TM01_IRQn);
}

void IRQ19_Handler(void)
{
		if(INTC_GetPendingIRQ(TM01_IRQn))
		{
			tm8_channel01_interrupt();
		}
}
/***********************************************************IRQ20_Handler************************************************************/

__WEAK void tm8_channel02_interrupt(void)
{
	INTC_ClearPendingIRQ(TM02_IRQn);
}

void IRQ20_Handler(void)
{
		if(INTC_GetPendingIRQ(TM02_IRQn))
		{
			tm8_channel02_interrupt();
		}
}
/***********************************************************IRQ21_Handler************************************************************/

__WEAK void tm8_channel03_interrupt(void)
{
	INTC_ClearPendingIRQ(TM03_IRQn);
}
		

void IRQ21_Handler(void)
{
		if(INTC_GetPendingIRQ(TM03_IRQn))
		{
			tm8_channel03_interrupt();
		}		
}
/***********************************************************IRQ22_Handler************************************************************/

__WEAK void tm8_channel04_interrupt(void)
{
	INTC_ClearPendingIRQ(TM04_IRQn);
}

void IRQ22_Handler(void)
{
		if(INTC_GetPendingIRQ(TM04_IRQn))
		{
			tm8_channel04_interrupt();
		}		
}
/***********************************************************IRQ23_Handler************************************************************/

__WEAK void tm8_channel05_interrupt(void)
{
	INTC_ClearPendingIRQ(TM05_IRQn);
}
		
void IRQ23_Handler(void)
{
		if(INTC_GetPendingIRQ(TM05_IRQn))
		{
			tm8_channel05_interrupt();
		}
}
/***********************************************************IRQ24_Handler************************************************************/

__WEAK void tm8_channel06_interrupt(void)
{
	INTC_ClearPendingIRQ(TM06_IRQn);
}
		
void IRQ24_Handler(void)
{
		if(INTC_GetPendingIRQ(TM06_IRQn))
		{
			tm8_channel06_interrupt();
		}
}
/***********************************************************IRQ25_Handler************************************************************/

__WEAK void tm8_channel07_interrupt(void)
{
	INTC_ClearPendingIRQ(TM07_IRQn);
}

void IRQ25_Handler(void)
{
		if(INTC_GetPendingIRQ(TM07_IRQn))
		{
			tm8_channel07_interrupt();
		}
}
/***********************************************************IRQ26_Handler************************************************************/

__WEAK void tma0_interrupt(void)
{
	INTC_ClearPendingIRQ(TMA0_IRQn);
}

void IRQ26_Handler(void)
{
		if(INTC_GetPendingIRQ(TMA0_IRQn))
		{
			tma0_interrupt();
		}
}
/***********************************************************IRQ27_Handler************************************************************/

__WEAK void adc_interrupt(void)
{
	INTC_ClearPendingIRQ(ADC_IRQn);
}

void IRQ27_Handler(void)
{
		if(INTC_GetPendingIRQ(ADC_IRQn))
		{
			adc_interrupt();
		}
}
/***********************************************************IRQ28_Handler************************************************************/

__WEAK void cmp0_interrupt(void)
{
	INTC_ClearPendingIRQ(CMP0_IRQn);
}

void IRQ28_Handler(void)
{
		if(INTC_GetPendingIRQ(CMP0_IRQn))
		{
			cmp0_interrupt();
		}
}
/***********************************************************IRQ29_Handler************************************************************/

__WEAK void cmp1_interrupt(void)
{
	INTC_ClearPendingIRQ(CMP1_IRQn);
}

void IRQ29_Handler(void)
{
		if(INTC_GetPendingIRQ(CMP1_IRQn))
		{
			cmp1_interrupt();
		}
}
/***********************************************************IRQ30_Handler************************************************************/

__WEAK void osdc_interrupt(void)
{
	INTC_ClearPendingIRQ(OSDC_IRQn);
}
		
void IRQ30_Handler(void)
{
		if(INTC_GetPendingIRQ(OSDC_IRQn))
		{
			osdc_interrupt();
		}
}
/***********************************************************IRQ31_Handler************************************************************/

__WEAK void flash_interrupt(void)
{
	INTC_ClearPendingIRQ(FMC_IRQn);
}

void IRQ31_Handler(void)
{
		if(INTC_GetPendingIRQ(FMC_IRQn))
		{
			flash_interrupt();
		}
}

