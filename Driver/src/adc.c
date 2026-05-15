/***********************************************************************************************************************
* Copyright (C) All rights reserved.
***********************************************************************************************************************/

/***********************************************************************************************************************
* @file    adc.c
* @brief   This file implements device driver for ADC module.
* @version 1.0.0  
* @date    2022/8/24
***********************************************************************************************************************/

/***********************************************************************************************************************
Macro definitions 
***********************************************************************************************************************/
#define ADC_OPERMODE_SELECT     /* ADC Operation mode: select mode */
#define ADC_TRIGGER_SOFTWARE    /* ADC Trigger: software trigger */
#define ADC_CONVMODE_ONESHOT    /* ADC Conversion mode: one-shot */
//#define ADC_CONVMODE_SEQUENTIAL
#define ADC_VREF_VDD_VSS        /* ADC reference voltage: VDD/VSS */

/***********************************************************************************************************************
Includes
***********************************************************************************************************************/
#include "BAT32G127.h"
#include "userdefine.h"
#include "adc.h"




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
* Function Name: ADC_Init  //ADC初始化
* @brief  This function initializes the AD converter. 初始化AD转换器
* @param  None
* @return None
***********************************************************************************************************************/
void ADC_Init(void)//////////////////////////////////////////////////////////////////////////////////////////////////////////////////20230814
{
    INTC_DisableIRQ(ADC_IRQn);          /* disable INTAD interrupt---禁用INTAD中断 */
    CGC->PER1 |= CGC_PER1_ADCEN_Msk;    /* enables input clock supply---使能输入时钟供应 */
    ADC->ADM0  = 0x00U;                 /* disable AD conversion and clear ADM0 register---禁用AD转换，清除ADM0寄存器 */
    INTC_ClearPendingIRQ(ADC_IRQn);     /* clear INTAD interrupt flag---清除INTAD中断标志 */
    NVIC_ClearPendingIRQ(ADC_IRQn);     /* clear INTAD interrupt flag---清除INTAD中断标志 */

    ADC_PORT_SETTING();//将端口设定为模拟输出//////////////////////////////////////////////////////////////////////////////////////////////////////////////////20230814

    /* AD operation mode: select or scan mode--AD工作模式  */
    //ADC->ADM0 = _10_AD_CONVERSION_CLOCK_8 | _00_AD_COMPARATOR_DISABLE;
    ADC->ADM0 = _28_AD_CONVERSION_CLOCK_1 | _00_AD_COMPARATOR_DISABLE;

    /* AD conversion mode setting---AD转换模式设置-告诉变换模式*/
    ADC->ADM1 = _00_AD_HISPEED;
	
#ifdef ADC_OPERMODE_SELECT
    ADC->ADM1 |= _00_AD_OPERMODE_SELECT;//选择模式
#endif
	
#ifdef ADC_OPERMODE_SCAN     
    ADC->ADM1 |= _80_AD_OPERMODE_SCAN;//扫描模式
#endif

#ifdef ADC_CONVMODE_SEQUENTIAL
    ADC->ADM1 |= _00_AD_CONVMODE_SEQUENTIAL;//连续转换模式
#endif

#ifdef ADC_CONVMODE_ONESHOT
    ADC->ADM1 |= _08_AD_CONVMODE_ONESHOT;//单次转换模式
#endif

    /* AD reference voltage setting---基准电压设置 */
#ifdef ADC_VREF_VDD_VSS//A/D转换器的正（+）基准电压源的选择
    ADC->ADM2 = _00_AD_POSITIVE_VDD | _00_AD_NEGATIVE_VSS | _00_AD_AREA_MODE_1 ;//当ADLL寄存器≤ADCR寄存器≤ADUL寄存器（AREA1）时，产生中断信号（INTAD）
#endif

#ifdef ADC_VREF_AVREFP_AVREFM//A/D转换器的负（-）基准电压源的选择
    ADC->ADM2 = _40_AD_POSITIVE_AVREFP | _20_AD_NEGATIVE_AVREFM | _00_AD_AREA_MODE_1 ;
#endif

    /* AD trigger selection */
#ifdef ADC_TRIGGER_SOFTWARE//软件触发模式
    ADC->ADTRG = _00_AD_TRIGGER_SOFTWARE;
#endif

#ifdef ADC_TRIGGER_HARDWARE_NOWAIT//硬件触发无等待模式
    ADC->ADTRG = _80_AD_TRIGGER_HARDWARE_NOWAIT;
#endif

#ifdef ADC_TRIGGER_HARDWARE_WAIT//硬件触发等待模式
    ADC->ADTRG = _C0_AD_TRIGGER_HARDWARE_WAIT;
#endif

    /* AD comversion result comprision upper limit setting---AD转换结果比例上限设置 */
    ADC->ADUL = _FF_AD_ADUL_VALUE;
    /* AD comversion result comprision lower limit setting---AD转换结果组成下限设置 */
    ADC->ADLL = _00_AD_ADLL_VALUE;
    /* adhard power up---允许电压比较器运行*/
    ADC->ADM0 |= ADCE;  
}
/***********************************************************************************************************************
* Function Name: ADC_Set_OperationOn---使能ADC运行开启
* @brief  This function enables comparator operation.
* @param  None
* @return None
***********************************************************************************************************************/
void ADC_Set_OperationOn(void)
{
    ADC->ADM0 |= ADCE;      /* enables A/D voltage comparator operation */
}
/***********************************************************************************************************************
* Function Name: ADC_Set_OperationOff---使能ADC运行关闭
* @brief  This function stops comparator operation.
* @param  None
* @return None
***********************************************************************************************************************/
void ADC_Set_OperationOff(void)
{
    ADC->ADM0 &= ~ADCE;      /* stops A/D voltage comparator operation */
}
/***********************************************************************************************************************
* Function Name: ADC_Start---ADC开始
* @brief  This function starts the AD converter.
* @param  ch - specify the conversion channel
* @return None
***********************************************************************************************************************/
void ADC_Start(adc_channel_t ch)//选择通道开始运行
{
    ADC->ADS = ch;//选择通道
    INTC_ClearPendingIRQ(ADC_IRQn); /* clear INTAD interrupt flag */
    NVIC_ClearPendingIRQ(ADC_IRQn); /* clear INTAD interrupt flag */
    INTC_EnableIRQ(ADC_IRQn);       /* enable INTAD interrupt */
    NVIC_EnableIRQ(ADC_IRQn);       /* enable INTAD interrupt */

	if((ADC->ADTRG >> 6) != 3) 			/* write ADCS except for hardwait mode */
	{
		ADC->ADM0 |= ADCS;            /* enables conversion operation */
	}
}
/***********************************************************************************************************************
* Function Name: ADC_Stop---ADC关闭
* @brief  This function stops the AD converter.
* @param  None
* @return None
***********************************************************************************************************************/
void ADC_Stop(void)
{
    ADC->ADM0 &= ~ADCS;             /* stops conversion operation */
    INTC_DisableIRQ(ADC_IRQn);      /* disable INTAD interrupt */
    INTC_ClearPendingIRQ(ADC_IRQn); /* clear INTAD interrupt flag */
    NVIC_ClearPendingIRQ(ADC_IRQn); /* clear INTAD interrupt flag */
}
/***********************************************************************************************************************
* Function Name: ADC_Set_RefVoltage---ADC设置参考电压
* @brief  This function sets the Reference Voltage of AD converter.
* @param  vref - 0: VDD/VSS; 1: AVREFP/AVREFM; 2: Internal 1.45V/VSS
* @return None
***********************************************************************************************************************/
void ADC_Set_RefVoltage(adc_vref_t vref)
{
    ADC->ADM2 &= ~(7<<5);
    if(vref == 0)
    {
        ADC->ADM2 |= _00_AD_POSITIVE_VDD | _00_AD_NEGATIVE_VSS;
    }
    if(vref == 1)
    {
        ADC->ADM2 |= _40_AD_POSITIVE_AVREFP | _20_AD_NEGATIVE_AVREFM;
    }
    if(vref == 2)
    {
        ADC->ADM2 |= _80_AD_POSITIVE_INVREFP | _00_AD_NEGATIVE_VSS;
    }
}
/***********************************************************************************************************************
* Function Name: ADC_Set_HardTrigger---设置硬触发模式
* @brief  This function sets the trigger of AD converter.
* @param  wait - 0: NoWait; 1: Wait
* @param  trg - select the hard trigger signal
* @return None
***********************************************************************************************************************/
void ADC_Set_HardTrigger(uint8_t wait, adc_trigger_t trg)
{
    ADC->ADM0 &= ~ADCE;
    if(wait == 0)
    {
        ADC->ADTRG = _80_AD_TRIGGER_HARDWARE_NOWAIT | trg;
    }
    else
    {
        ADC->ADTRG = _C0_AD_TRIGGER_HARDWARE_WAIT   | trg;
    }
    ADC->ADM0 |= ADCE;
}
/***********************************************************************************************************************
* Function Name: ADC_Set_Clock---设置时钟
* @brief  This function sets the operation clock of AD converter.
* @param  fr - specify the value of FR0~2 in ADM0 register---指定寄存器ADM0的0-2的值
* @param  smp - specify the sample clock number of AD converter---指定ad转换器的采样时钟编号
* @return None
***********************************************************************************************************************/
void ADC_Set_Clock(adc_clock_t fr, uint8_t smp)
{
	ADC->ADM0 &= ~(7 << FR_Pos);
	ADC->ADM0 |= fr << FR_Pos;
	ADC->ADNSMP = smp;
}
/***********************************************************************************************************************
* Function Name: ADC_Converse---AD转换****
* @brief  This function starts the AD converter and returns the conversion result in the buf
*         It is suitable for software trigger mode with polling mode---该函数启动AD转换器，并在buf中返回转换结果适用于具有轮询模式的软件触发模式。
* @param  ch - specify the ad channel
* @param  sz - set the times of ad conversion
* @param  buf - the address where to write the conversion result
* @return average value
***********************************************************************************************************************/
uint16_t ADC_Converse(adc_channel_t ch, uint32_t sz, uint16_t *buf)//////////////////////////////////////////////////////////////////////////////////////////////////////////////////20230814
{
    uint32_t i;
    volatile uint8_t  flag;
    uint32_t total = 0;
    INTC_DisableIRQ(ADC_IRQn);     /* disable INTAD interrupt */
//-----------------------------------------------------------------------
// normal mode
//-----------------------------------------------------------------------
    /* Soft Trigger one-shot select mode */
	  ADC->ADM0 &= ~ADCE;
    ADC->ADM1 = _08_AD_CONVMODE_ONESELECT ;
    ADC->ADTRG = _00_AD_TRIGGER_SOFTWARE;
    ADC->ADM0 |= ADCE;
	
    /* specify ad channel */
    ADC->ADS  = ch; 
    
    /* Execute ADC converse and get the conversion result */
    for (i=0; i<sz; i++)
    {
        /* ADC start */
        ADC->ADM0 |= ADCS; 

        /* waiting interrupt flag */
       while(INTC_GetPendingIRQ(ADC_IRQn) == 0);
       INTC_ClearPendingIRQ(ADC_IRQn);     /* clear INTAD interrupt flag */

        /* Get the conversion result */
        *buf++ = ADC->ADCR;
        /* Calculate the total value of the conversion result */
        total += ADC->ADCR;
    } 
    
    return (total / sz); // return average value
		
}

/***********************************************************************************************************************
* Function Name: ADC_Converse_Scan
* @brief  This function starts the AD converter and returns the conversion result in the buf
*         It is suitable for software trigger mode with polling mode.
* @param  ch - specify the ad channel
* @param  sz - set the times of ad conversion
* @param  buf - the address where to write the conversion result
* @return average value
***********************************************************************************************************************/
uint16_t ADC_Converse_Scan(adc_channel_t ch, adc_scan_t scannum, uint32_t sz, uint16_t *buf)
{
    uint32_t i,j;
    volatile uint8_t  flag;
    uint32_t total = 0;
   
    INTC_DisableIRQ(ADC_IRQn);     /* disable INTAD interrupt */
//-----------------------------------------------------------------------
// normal mode
//-----------------------------------------------------------------------
    /* Soft Trigger one-shot select mode */
	  ADC->ADM0 &= ~ADCE;
		
    ADC->ADM1 = _08_AD_CONVMODE_ONESELECT | _80_AD_OPERMODE_SCAN;
	  ADC->ADM1 |= (4 - scannum) <<5 ; // scan number config	
	
    ADC->ADTRG = _00_AD_TRIGGER_SOFTWARE;
    ADC->ADM0 |= ADCE;
	  ADC->ADM2  = 2; //read ch number
	
    /* specify ad channel */
    ADC->ADS  = ch; 

    /* Execute ADC converse and get the conversion result */
		for (i=0; i<sz; i++)
		{
				/* ADC start */
				ADC->ADM0 |= ADCS; 
				for (j=0; j<scannum; j++)
				{
						/* waiting interrupt flag */
						while(INTC_GetPendingIRQ(ADC_IRQn) == 0);
						INTC_ClearPendingIRQ(ADC_IRQn);     /* clear INTAD interrupt flag */

						/* Get the conversion result */
						*buf++ = ADC->ADCR;
						/* Calculate the total value of the conversion result */
						total += ADC->ADCR;
				}
		}    
    return (total / sz); // return average value
}

/***********************************************************************************************************************
* Function Name: ADC_SelfTest
* @brief  This function starts the AD converter and returns the conversion result in the buf
*         It is suitable for software trigger mode with polling mode.
* @param  tes - select the self test mode
* @param  sz - set the times of ad conversion
* @param  buf - the address where to write the conversion result
* @return average value
***********************************************************************************************************************/
uint16_t ADC_SelfTest(adc_tes_t tes, uint32_t sz, uint16_t *buf)
{
    uint32_t i;
    volatile uint8_t  flag;
    uint32_t total = 0;
   
    INTC_DisableIRQ(ADC_IRQn);     /* disable INTAD interrupt */
//-----------------------------------------------------------------------
// normal mode
//-----------------------------------------------------------------------
    if(tes == ADTES_FREE_CODE)
    {
        /* one-shot select mode, low current mode only for free code test */
        ADC->ADM1 = _08_AD_CONVMODE_ONESELECT | _03_AD_LOW_CURRENT;
    }
    else
    {
        /* one-shot select mode, high speed mode for others code test */
        ADC->ADM1 = _08_AD_CONVMODE_ONESELECT;
    }

    ADC->ADTRG = _00_AD_TRIGGER_SOFTWARE;
    
    /* test mode */
    ADC->ADTES = tes;  
	
    /* specify ad channel */
    ADC->ADS  = ADC_CHANNEL_OFF; 
    
    /* Execute ADC converse and get the conversion result */
    for (i=0; i<sz; i++)
    {
        if(tes == ADTES_FREE_CODE)
        {
	        /* ADVALL */	
	        *((uint16_t *)0x40045012) = (((i + 1) * (4096 / sz) - 1) << 2);
        }

        /* ADC start */
        ADC->ADM0 |= ADCS; 

        /* waiting interrupt flag */
        while(INTC_GetPendingIRQ(ADC_IRQn) == 0);
        INTC_ClearPendingIRQ(ADC_IRQn);     /* clear INTAD interrupt flag */

        /* Get the conversion result */
        *buf++ = ADC->ADCR;
        /* Calculate the total value of the conversion result */
        total += ADC->ADCR;
    } 
    
    return (total / sz); // return average value
}
/***********************************************************************************************************************
* Function Name: ADC_MidAvg_Filter
* @brief  This function gets the middle average of middle values of the AD results---该函数获取结果中间值的中间平均值.  
* @param  buf - the pointer of the conversion result
* @param  num - set the numbers of ad conversion result
* @return average
***********************************************************************************************************************/
uint16_t ADC_MidAvg_Filter(uint16_t *buf, uint8_t num)
{
    uint8_t i, j;
    uint16_t tmp;
    uint32_t sum;

    /* sort the value from small to large */
    for(i = 0; i < num; i++)
    {
        for(j = 0; j < ((num - 1) - i); j++)
        {
            if(buf[j] > buf[j + 1])
            {
                tmp = buf[j];
                buf[j] = buf[j + 1];
                buf[j + 1] = tmp;
            }
        }
    }

    /* Remove the smallest and largest values, then take the average */
    sum = 0;
    for(i = 2; i < (num - 2); i++)
    {
        sum += buf[i];
    }
    tmp = (uint16_t) (sum / (num - 4));

    return (tmp);
}
/* Start user code for adding. Do not edit comment generated here */
/* End user code. Do not edit comment generated here */




/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
