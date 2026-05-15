
/*********************************************************
*Copyright (C), 2017, Shanghai Eastsoft Microelectronics Co., Ltd.
*文件名:  Hardware.h
*作  者:  LJZ
*版  本:  V1.00
*日  期:  2017/06/29
*描  述:  硬件设置文件
*备  注:  适用于HRSDK-GDB-HR8P506 V1.0
          本软件仅供学习和演示使用，对用户直接引用代码所带来的风险或后果不承担任何法律责任。
**********************************************************/

#include "main.h"

extern unsigned char PtMEM[];
extern volatile uint16_t PulseTimer;
void SystemStart()
{
//   	WDT_Clear();
//		CalCrcForPage(PtMEM);
//		WriteMem_3BLOCK(PtMEM);
//		WDT_Clear();
//	  NVIC_SystemReset();
}
void WdtInit(void)
{
	/*
    WDT_InitStruType x;

    WDT_RegUnLock();
    x.WDT_Tms = 2000;           //喂狗周期2s
    x.WDT_IE = Enable;
    x.WDT_Rst = Enable;
    x.WDT_Clock = WDT_CLOCK_WDT;
    WDT_Init(&x);
    WDT_Enable();               //WDT需在解锁里面Enable
    WDT_RegLock();

    NVIC_Init(NVIC_WDT_IRQn, NVIC_Priority_0, Enable);
	*/
}

void PortB2Init(void)
{
	/*
	  GPIO_InitSettingType x;
	  PINT_InitSettingType y;

    x.Signal = GPIO_Pin_Signal_Digital;
    x.Dir = GPIO_Direction_Input;
    x.Func = GPIO_Reuse_Func0;
    x.ODE = GPIO_ODE_Output_Disable;
    x.DS = GPIO_DS_Output_Normal;
    x.PUE = GPIO_PUE_Input_Enable;
    x.PDE = GPIO_PDE_Input_Disable;
	  GPIO_Init(GPIO_Pin_B2, &x); 	
	
    y.IE_Set = PINT_IE_Set_Enable;
    y.Trigger_Style = PINT_Trigger_Trailing_Edge;
    PINT_Init(GPIO_Pin_B2, &y);                     
    NVIC_Init(NVIC_PINT2_IRQn, NVIC_Priority_1, Enable);
	*/
	 PORT_Init( PORTD,PIN3,INPUT);
	 INTP_Init(1<<3, INTP_FALLING);
   INTP_Start(1<<3);	
	 PulseTimer=0;
}
void PortB1Init(void)
{
	/*
	  GPIO_InitSettingType x;
	  PINT_InitSettingType y;

    x.Signal = GPIO_Pin_Signal_Digital;
    x.Dir = GPIO_Direction_Input;
    x.Func = GPIO_Reuse_Func0;
    x.ODE = GPIO_ODE_Output_Disable;
    x.DS = GPIO_DS_Output_Normal;
    x.PUE = GPIO_PUE_Input_Enable;
    x.PDE = GPIO_PDE_Input_Disable;
	  GPIO_Init(GPIO_Pin_B1, &x); 	
    y.IE_Set = PINT_IE_Set_Enable;
    y.Trigger_Style = PINT_Trigger_Trailing_Edge;
    PINT_Init(GPIO_Pin_B1, &y);                     
    NVIC_Init(NVIC_PINT1_IRQn, NVIC_Priority_1, Enable);
	*/
	  PulseTimer=0;
}

void PortA29Init(void)
{	
	/*
	  GPIO_InitSettingType v;
	  v.Signal = GPIO_Pin_Signal_Digital;
    v.Dir = GPIO_Direction_Input;
    v.Func = GPIO_Reuse_Func0;
    v.ODE = GPIO_ODE_Output_Disable;
    v.DS = GPIO_DS_Output_Normal;
    v.PUE = GPIO_PUE_Input_Enable;
    v.PDE = GPIO_PDE_Input_Disable;
	  GPIO_Init(GPIO_Pin_A29, &v);
	*/
		 PORT_Init( PORTD,PIN5,INPUT);
}
void T16N0Init(void)
{
	/*
    T16Nx_BaseInitStruType x;
    GPIO_InitSettingType y;
    T16Nx_PWMInitStruType z;	  

    y.Signal = GPIO_Pin_Signal_Digital;
    y.Dir = GPIO_Direction_Output;
    y.Func = GPIO_Reuse_Func2;
    y.ODE = GPIO_ODE_Output_Disable;
    y.DS = GPIO_DS_Output_Normal;
    y.PUE = GPIO_PUE_Input_Enable;
    y.PDE = GPIO_PDE_Input_Disable;
    GPIO_Init(GPIO_Pin_A6, &y);                 //配置PA6为T16N0 输出通道0
	*/

    /* 初始化T16Nx定时器*/
	 /* 
    x.T16Nx_ClkS = T16Nx_ClkS_PCLK;             //外部时钟PCLK
    x.T16Nx_SYNC = Disable;
    x.T16Nx_EDGE = T16Nx_EDGE_Rise;
    x.T16Nx_Mode = T16Nx_Mode_PWM;              
    x.T16Nx_PREMAT = 8;                       
    T16Nx_BaseInit(T16N0,&x);                  
*/
    /*配置T16N0通道0输出*/
		 /* 
    z.T16Nx_MOE0 = Enable;                      
    z.T16Nx_POL0 = POSITIVE;                    
    z.T16Nx_PWMMODE = T16Nx_PWMMode_INDEP;      
    z.PWMDZE = Disable;                        
    T16Nx_PMWOutInit(T16N0,&z);
		
		T16Nx_MAT0ITConfig(T16N0,T16Nx_Clr_Int);    
    T16Nx_MAT0Out0Config(T16N0,T16Nx_Out_Switch); 
    T16Nx_SetCNT0(T16N0,0);                    
    T16Nx_SetMAT0(T16N0,7);    
*/		
 
TM8_SquareOutput(TM8_CHANNEL_5,64);
    return;
}

void T16N1Init(void)
{
	
  //  T16Nx_BaseInitStruType x;

    /* 初始化T16Nx定时器*/
   // x.T16Nx_ClkS = T16Nx_ClkS_PCLK;                     //内部时钟PCLK
   // x.T16Nx_SYNC = Disable;
   // x.T16Nx_EDGE = T16Nx_EDGE_Rise;
   // x.T16Nx_Mode = T16Nx_Mode_TC0;                      
	 // x.T16Nx_PREMAT = 2;																 
   // T16Nx_BaseInit(T16N1,&x);                           
    /* 设置定时器，每隔40000个系统时钟产生一次中断 */
   // T16Nx_MAT0ITConfig(T16N1,T16Nx_Clr_Int);            

   // T16Nx_SetCNT0(T16N1,0);                             
   // T16Nx_SetMAT0(T16N1,32000);                         
   // T16Nx_ITConfig(T16N1,T16Nx_IT_MAT0,Enable);         

   // NVIC_Init(NVIC_T16N1_IRQn,NVIC_Priority_2,Enable);  //中断设置

  //  T16Nx_Enable(T16N1);

}

void Timer_16N2Init(void)
{
	  // T16Nx_BaseInitStruType x;

    /* 初始化T16Nx定时器*/
  //  x.T16Nx_ClkS = T16Nx_ClkS_PCLK;                     
  //  x.T16Nx_SYNC = Disable;
  //  x.T16Nx_EDGE = T16Nx_EDGE_Rise;
  //  x.T16Nx_Mode = T16Nx_Mode_TC0;                     
	//  x.T16Nx_PREMAT = 2;																  
   // T16Nx_BaseInit(T16N2,&x);                           
    /* 设置定时器，每隔40000个系统时钟产生一次中断 */
   // T16Nx_MAT0ITConfig(T16N2,T16Nx_Clr_Int);            
	
	
                      
  	//  T16Nx_ITConfig(T16N2,T16Nx_IT_MAT0,Enable);  
//CGC->PER0 |= CGC_PER0_TMAEN_Msk;    /* enables input clock supply */
//PORT->PH02CFG = 0x03;       /* default Alternate function */ 
	
//TM8_IntervalTimer(TM8_CHANNEL_0, 200);

}
void T16N3CAP_Init(void)
{
//    T16Nx_BaseInitStruType x; 
//    GPIO_InitSettingType y;
//    T16Nx_CapInitStruType z;

//    /* 初始化T16N3定时器*/
//    x.T16Nx_ClkS = T16Nx_ClkS_PCLK;
//    x.T16Nx_SYNC = Disable;
//    x.T16Nx_EDGE = T16Nx_EDGE_Fall;
//    x.T16Nx_Mode = T16Nx_Mode_CAP;
//    x.T16Nx_PREMAT = 16;
//    T16Nx_BaseInit(T16N3,&x);               //初始化定时器T16N3

//    /*输入捕捉引脚PB0初始化*/
//    y.Signal = GPIO_Pin_Signal_Digital;
//    y.Dir = GPIO_Direction_Input;
//    y.Func = GPIO_Reuse_Func3;
//    y.ODE = GPIO_ODE_Output_Disable;
//    y.DS = GPIO_DS_Output_Normal;
//    y.PUE = GPIO_PUE_Input_Disable;
//    y.PDE = GPIO_PDE_Input_Disable;
//    GPIO_Init(GPIO_Pin_B1, &y);

//    /*初始化T16N3捕捉功能*/
//    z.T16Nx_CAPCAPL1 = Enable;
//    z.T16Nx_CAPCAPL0 = Disable;
//    z.T16Nx_CapRise = Disable;               //捕捉下降沿使能
//    z.T16Nx_CapFall = Enable;
//    z.T16Nx_CapIS0 = Disable;                //使能T16N3，捕捉通道0
//    z.T16Nx_CapIS1 = Enable;
//    z.T16Nx_CapTime = T16Nx_CapTime_1;      //捕捉2次
//    T16Nx_CapInit(T16N3,&z);

//    T16Nx_MAT1ITConfig(T16N3,T16Nx_Go_No); //MAT0匹配设置
//    T16Nx_MAT3ITConfig(T16N3,T16Nx_Go_No); //MAT2匹配设置
//    T16Nx_ITConfig(T16N3,T16Nx_IT_CAP1,Enable);//使能T16N3输入捕捉0中断
//    NVIC_Init(NVIC_T16N3_IRQn,NVIC_Priority_1,Enable);//中断设置
//    T16Nx_Enable(T16N3);
//    return;
}

void RTCInit(void)
{
	//RTC_Init(RTC_LRC,RTC_HOUR24);
	//RTC_InterruptEnable(RTC_Interrupt_Source_Second);

 // RTC_InterruptEnable(RTC_Interrupt_Source_Day);

}


void ADCInit(void)
{

}

void ADCACPConfig(void)
{

}


void LVDInit(void)
{

	//	SCU_RegUnLock();

	//  SCU_LVDVS_3V6();

}

#ifdef __T5557__
void NotUserPinInit(void)
{
/*
    GPIO_InitSettingType v;
	  v.Signal = GPIO_Pin_Signal_Digital;
    v.Dir = GPIO_Direction_Output;
    v.Func = GPIO_Reuse_Func0;
    v.ODE = GPIO_ODE_Output_Disable;
    v.DS = GPIO_DS_Output_Normal;
    v.PUE = GPIO_PUE_Input_Disable;
    v.PDE = GPIO_PDE_Input_Disable;
	
	
	  GPIO_Init(GPIO_Pin_A4, &v);  //SCL
	  GPIO_Init(GPIO_Pin_A5, &v);  //SDA
	  GPIO_Init(GPIO_Pin_A7, &v);      //CARD CTR
		GPIO_Init(GPIO_Pin_A8, &v);
	  GPIO_Init(GPIO_Pin_A9, &v);
	
	  GPIO_Init(GPIO_Pin_A26, &v);
	  GPIO_Init(GPIO_Pin_A27, &v);
	  GPIO_Init(GPIO_Pin_A28, &v);
	  #ifdef __SX__
		GPIO_Init(GPIO_Pin_B2, &v);
		GPIO_WriteBit(GPIO_Pin_B2, 0); 
		#else	
	  GPIO_Init(GPIO_Pin_B1, &v);
		GPIO_WriteBit(GPIO_Pin_B1, 0); 
//		GPIO_Init(GPIO_Pin_B13, &v);
//		GPIO_WriteBit(GPIO_Pin_B13, 0); 
		#endif	
	  GPIO_Init(GPIO_Pin_B3, &v);       //厚卡用于调试管脚
	  GPIO_Init(GPIO_Pin_B7, &v);      //CARD INT
    GPIO_Init(GPIO_Pin_B8, &v);      //CARD RST
	  GPIO_Init(GPIO_Pin_B10, &v);      //外部晶振管脚
    GPIO_Init(GPIO_Pin_B11, &v);   
    
		
		GPIO_WriteBit(GPIO_Pin_A4, 0); 
		GPIO_WriteBit(GPIO_Pin_A5, 0);
    GPIO_WriteBit(GPIO_Pin_A7, 0); 		
		GPIO_WriteBit(GPIO_Pin_A8, 0); 
		GPIO_WriteBit(GPIO_Pin_A9, 0); 
		GPIO_WriteBit(GPIO_Pin_A26, 0); 
		GPIO_WriteBit(GPIO_Pin_A27, 0); 
		GPIO_WriteBit(GPIO_Pin_A28, 0); 

		
		GPIO_WriteBit(GPIO_Pin_B3, 0); 
		GPIO_WriteBit(GPIO_Pin_B7, 0); 
		GPIO_WriteBit(GPIO_Pin_B8, 0); 
		GPIO_WriteBit(GPIO_Pin_B10, 0); 
		GPIO_WriteBit(GPIO_Pin_B11, 0); 

	*/
}
#else
void NotUserPinInit(void)
{

 //     GPIO_InitSettingType v;
	//  v.Signal = GPIO_Pin_Signal_Digital;
 //   v.Dir = GPIO_Direction_Output;
 //   v.Func = GPIO_Reuse_Func0;
 //   v.ODE = GPIO_ODE_Output_Disable;
 //   v.DS = GPIO_DS_Output_Normal;
//    v.PUE = GPIO_PUE_Input_Disable;
//    v.PDE = GPIO_PDE_Input_Disable;
	
	
//	  GPIO_Init(GPIO_Pin_A4, &v);  //SCL
//	  GPIO_Init(GPIO_Pin_A5, &v);  //SDA
//		GPIO_Init(GPIO_Pin_A8, &v);
//	  GPIO_Init(GPIO_Pin_A9, &v);
	
//	  GPIO_Init(GPIO_Pin_A26, &v);
//	  GPIO_Init(GPIO_Pin_A27, &v);
//	  GPIO_Init(GPIO_Pin_A28, &v);
	  #ifdef __SX__
		GPIO_Init(GPIO_Pin_B2, &v);
		GPIO_WriteBit(GPIO_Pin_B2, 0); 
		#else	
//	  GPIO_Init(GPIO_Pin_B1, &v);
//		GPIO_WriteBit(GPIO_Pin_B1, 0); 

		#endif	
//	  GPIO_Init(GPIO_Pin_B3, &v);       //厚卡用于调试管脚
//	  GPIO_Init(GPIO_Pin_B10, &v);      //外部晶振管脚
//    GPIO_Init(GPIO_Pin_B11, &v);   
    
		
//		GPIO_WriteBit(GPIO_Pin_A4, 0); 
//		GPIO_WriteBit(GPIO_Pin_A5, 0);	
//		GPIO_WriteBit(GPIO_Pin_A8, 0); 
//		GPIO_WriteBit(GPIO_Pin_A9, 0); 
//		GPIO_WriteBit(GPIO_Pin_A26, 0); 
//		GPIO_WriteBit(GPIO_Pin_A27, 0); 
//		GPIO_WriteBit(GPIO_Pin_A28, 0); 		
//		GPIO_WriteBit(GPIO_Pin_B3, 0); 
//		GPIO_WriteBit(GPIO_Pin_B10, 0); 
//		GPIO_WriteBit(GPIO_Pin_B11, 0); 

	
}
#endif



