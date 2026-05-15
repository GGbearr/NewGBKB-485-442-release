#include "main.h"

extern unsigned char Flag_4msEn;
extern unsigned char PtMEM[];
extern unsigned char flag_FirstPowerSupply;
extern unsigned char Flag_PowerNot;
extern unsigned char PtDec[];
extern unsigned char Lcdstate;
extern unsigned char JDQSTATE;




void T16N1_IRQHandler(void)
{
	 /*
    if(T16Nx_GetFlagStatus(T16N1,T16Nx_IT_MAT0) != RESET)
    {
        T16Nx_ClearITPendingBit(T16N1,T16Nx_IT_MAT0);
			  power_measurement();
				Flag_4msEn=1;    //使能4ms事件处理
			  
    }
	*/
}




void ADC_IRQHandler()
{
////	  uint16_t   meanvalue;
//    if(ADC_GetIFStatus(ADC_IF_ACPOVER) == SET)
//    {
////        meanvalue = ADC_GetACPMeanValue();
//        ADC_ClearIFStatus(ADC_IF_ACPOVER);
//    }

//    if(ADC_GetIFStatus(ADC_IF_ACPMIN) == SET)
//    {
// //       meanvalue = ADC_GetACPMeanValue();
//        ADC_ClearIFStatus(ADC_IF_ACPMIN);
//			  ADC_IE_Disable();
//			  	WDT_Clear();
//					CalCrcForPage(PtMEM);
//					WriteMem_3BLOCK(PtMEM);
//					WDT_Clear();			
//    }

//    if(ADC_GetIFStatus(ADC_IF_ACPMAX) == SET)
//    {
////        meanvalue = ADC_GetACPMeanValue();
//        ADC_ClearIFStatus(ADC_IF_ACPMAX);
//			
//    }

//   ADC_ClearIFStatus(ADC_IF);
}
extern volatile uint16_t PlusCount;
extern volatile uint16_t PulseCountBak;
extern uint16_t Power_PlusCount;
extern volatile uint16_t PulseTimer;

void PINT2_IRQHandler(void)
{
	/*
    if(PINT_GetITFlag(GPIO_Pin_B2) != RESET)
    {
        PINT_ClearITFlag(GPIO_Pin_B2); 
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
			  if(Flag_PowerNot==0)
				{
				   Flag_PowerNot=1;
				}
				else if(Flag_PowerNot==1)
				{
				   Flag_PowerNot=2;			//采样结束	
				}
			  
    }
		*/
}



void PINT1_IRQHandler(void)
{
	/*
    if(PINT_GetITFlag(GPIO_Pin_B1) != RESET)
    {
        PINT_ClearITFlag(GPIO_Pin_B1); 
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
			  
    }
		*/
}

void PINT5_IRQHandler(void)
{
	/*
    if(PINT_GetITFlag(GPIO_Pin_A29) != RESET)
    {
        PINT_ClearITFlag(GPIO_Pin_A29);
        			
			  
    }
	*/
}

void RTC_IRQHandler(void)
{
		/*
	  static unsigned char flag_CheckPower;

    if (RTC_GetFlagStatus(RTC_Interrupt_Source_Second) != RESET
        && RTC_GetITStatus(RTC_Interrupt_Source_Second) != RESET)   //多个中断源时，需同时判断IE和IF
    {
			    	#ifdef __ANTIQIAN__ 
							if(PulseTimer<=PULSETIMER)
							{
								PulseTimer++;
							}
					
						#endif		
					flag_CheckPower++;
			
					if(flag_CheckPower>=13)    //13s刷新功率
					{
						 flag_CheckPower=0;
						 CheckPover();
					}
        
    }

    if (RTC_GetFlagStatus(RTC_Interrupt_Source_Minute) != RESET
        && RTC_GetITStatus(RTC_Interrupt_Source_Minute) != RESET)   //多个中断源时，需同时判断IE和IF
    {

			
    }

    if (RTC_GetFlagStatus(RTC_Interrupt_Source_Hour) != RESET
        && RTC_GetITStatus(RTC_Interrupt_Source_Hour) != RESET) //多个中断源时，需同时判断IE和IF
    {

    }

    if (RTC_GetFlagStatus(RTC_Interrupt_Source_Day) != RESET
        && RTC_GetITStatus(RTC_Interrupt_Source_Day) != RESET)  //多个中断源时，需同时判断IE和IF
    {
					
           CheckReadMem();
					if((PtMEM[MA_LOCKTIME]&0x80)==0)
					{
						if((PtMEM[MA_LOCKTIME]&0x7f)!=0)	
						{
							PtMEM[MA_LOCKTIME]--;
							if(PtMEM[MA_LOCKTIME]==0)
							{
							  PtMEM[MA_LOCKTIME]=0X80;
			          Lcdstate=LCD_LOCKTIMEOUT;
							}
							WDT_Clear();
							CalCrcForPage(PtMEM);
							WriteMem_3BLOCK(PtMEM);
							WDT_Clear();
						}
	        }
			

    }

    if (RTC_GetFlagStatus(RTC_Interrupt_Source_Month) != RESET
        && RTC_GetITStatus(RTC_Interrupt_Source_Month) != RESET)    //多个中断源时，需同时判断IE和IF
    {

    }

    RTC_ClearAllITFlag();
		*/
}


extern unsigned char HwState;
extern unsigned char HwRecDataBuffer[]; 
extern unsigned char HwRecCnt;
extern unsigned char HwRecTimeCnt;
void UART1_IRQHandler(void)
{
	/*
    if ((UART_GetITStatus(UART1,UART_IT_RB) != RESET)
         && (UART_GetFlagStatus(UART1, UART_FLAG_RB) != RESET))//需要同时判断
    {
			        unsigned char  HwRecOK=0;
							HwState=HWRECINGDATA;//设置UART0正在接收数据状态 
							HwRecOK=HwReceiveData(HwRecDataBuffer);
							if(HwRecOK)
							{
									HwRecCnt++;
									HwRecTimeCnt=0;		//清空UART1接收溢出计数器寄存器 
									if(HwRecCnt>(MaxBufferU0R-1)) //溢出>83
									{
										HwRecCnt=0;
										HwState=HW_REINIT;
									}	
							}
							else  
								{
										HwRecCnt=0;
										HwState=HW_REINIT;
								}

    }
		*/
}
extern unsigned char Usart0State;
extern unsigned char Uart0RecCnt;
extern unsigned char Uart0RecTimeCnt;
extern unsigned char Usart0RecDataBuffer[84]; //USART0接收缓冲区

void EUART0_IRQHandler(void)
{
	/*
    if ((EUART_GetITStatus(EUART_IT_RB) != RESET) && (EUART_GetFlagStatus(EUART_FLAG_RB) != RESET))
    {
              unsigned char  Uart0RecOK=0;
							Usart0State=USART0RECINGDATA;//设置UART0正在接收数据状态 
							Uart0RecOK=Uart0ReceiveData(Usart0RecDataBuffer);
							if(Uart0RecOK)
							{
									Uart0RecCnt++;
									Uart0RecTimeCnt=0;		//清空UART1接收溢出计数器寄存器 
									if(Uart0RecCnt>(MaxBufferU0R-1)) //溢出>83
									{
										Uart0RecCnt=0;
										Usart0State=USART0_REINIT;
									}	
							}
							else  
								{
									Uart0RecCnt=0;
									Usart0State=USART0_REINIT; 
								}
    }
		*/
}
