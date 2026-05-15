/********************************************************************************************
*Copyright (C), 2017, Shanghai Eastsoft Microelectronics Co., Ltd.
*文件名:  hw.h
*作  者:  LJZ
*版  本:  V1.00
*日  期:  2017/06/29
*描  述:  硬件设置文件
*备  注:  适用于HRSDK-GDB-HR8P506 V1.0
          本软件仅供学习和演示使用，对用户直接引用代码所带来的风险或后果不承担任何法律责任。
***********************************************************************************************/
#include "main.h"

unsigned char HwState;
unsigned char HwRecCnt;
unsigned char HwRecTimeCnt;
//unsigned char Addr0x68;                 //接收到数据帧中第一个0X68在阵中的位置
unsigned char HwRecDataBuffer[84]; //USART0接收缓冲区
unsigned char HwfsDatabuff_temp[128];
//unsigned char Flag_RecDataSource;//设备接收到数据的来源 0=UART0 1=红外
//unsigned char Flag_recok;
unsigned char HwDL645ERRNO;
unsigned char HW_TASK;//根据接收的任务指令返回数据


extern unsigned char PtMEM[];
extern unsigned char Addr0x68;                 //接收到数据帧中第一个0X68在阵中的位置
extern unsigned char EUART_TASK;
extern unsigned char Light_State;
extern unsigned char Beep_State;

void T16N3Init(void)
{/*
    T16Nx_BaseInitStruType x;
    GPIO_InitSettingType y;
    T16Nx_PWMInitStruType z;	  

    y.Signal = GPIO_Pin_Signal_Digital;
    y.Dir = GPIO_Direction_Output;
    y.Func = GPIO_Reuse_Func3;
    y.ODE = GPIO_ODE_Output_Disable;
    y.DS = GPIO_DS_Output_Normal;
    y.PUE = GPIO_PUE_Input_Enable;
    y.PDE = GPIO_PDE_Input_Disable;
    GPIO_Init(GPIO_Pin_B0, &y);                 //配置PA6为T16N3 输出通道0
*/
    /* 初始化T16Nx定时器*/
	/*
    x.T16Nx_ClkS = T16Nx_ClkS_PCLK;             //外部时钟PCLK
    x.T16Nx_SYNC = Disable;
    x.T16Nx_EDGE = T16Nx_EDGE_Rise;
    x.T16Nx_Mode = T16Nx_Mode_PWM;              //PWM模式
    x.T16Nx_PREMAT = 8;                        //预分频比为1:8
    T16Nx_BaseInit(T16N3,&x);                   //初始化定时器T16N3
*/
    /*配置T16N0通道0输出*/
		/*
    z.T16Nx_MOE0 = Enable;                     
    z.T16Nx_POL0 = POSITIVE;                    
    z.T16Nx_PWMMODE = T16Nx_PWMMode_INDEP;      
    z.PWMDZE = Disable;                         
    T16Nx_PMWOutInit(T16N3,&z);
		
		T16Nx_MAT0ITConfig(T16N3,T16Nx_Clr_Int);    
    T16Nx_MAT0Out0Config(T16N3,T16Nx_Out_Switch); 
    T16Nx_SetCNT0(T16N3,0);                     //设置T16N3初始值为0
    T16Nx_SetMAT0(T16N3,25);                    //设置T16N3MAT0值
*/		
    return;
}
void HwPortInit(void)
{/*
	  GPIO_InitSettingType x;
    UART_InitStruType y;
	
    x.Signal = GPIO_Pin_Signal_Digital;
    x.Dir = GPIO_Direction_Output;
    x.Func = GPIO_Reuse_Func3;
    x.ODE = GPIO_ODE_Output_Disable;
    x.DS = GPIO_DS_Output_Strong;
    x.PUE = GPIO_PUE_Input_Disable;
    x.PDE = GPIO_PDE_Input_Disable;
    GPIO_Init(GPIO_Pin_A31, &x);        //TXD - PA31
    
    x.Signal = GPIO_Pin_Signal_Digital;
    x.Dir  = GPIO_Direction_Input;
    x.Func = GPIO_Reuse_Func3;
    x.ODE = GPIO_ODE_Output_Disable;
    x.DS = GPIO_DS_Output_Strong;
    x.PUE = GPIO_PUE_Input_Enable;
    x.PDE = GPIO_PDE_Input_Disable;
    GPIO_Init(GPIO_Pin_A30, &x);        //RXD - PA30
	
	
	
	  y.UART_StopBits = UART_StopBits_1;      //停止位：1
    y.UART_TxMode   = UART_DataMode_8Even;      //发送数据格式：8位数据
    y.UART_TxPolar  = UART_Polar_Normal;    //发送端口极性：正常
    y.UART_RxMode   = UART_DataMode_8Even;      //接收数据格式：8位数据
    y.UART_RxPolar  = UART_Polar_Normal;    //接收端口极性：正常
    y.UART_BaudRate = 1200;                 //波特率
    y.UART_ClockSet = UART_Clock_1;         //时钟选择：Pclk
    UART_Init(UART1, &y);
		
		
		
//    UART_TBIMConfig(UART1, UART_TBIM_Byte);
    UART_RBIMConfig(UART1, UART_TBIM_Byte);
    UART_ITConfig(UART1, UART_IT_RB, Enable);
//  NVIC_Init(NVIC_UART1_IRQn, NVIC_Priority_1, Enable);

    UART1_TxEnable();
//  UART1_RxEnable();
*/
}
void HW_38K_OnOff(unsigned char bit)
{
	if(bit==1)
	{
	
	//	T16Nx_Enable(T16N3);
	
	}
	else if(bit==0)
	{
	
	//	T16Nx_Disable(T16N3);
	
	}

}
void HwRecInterConfig(unsigned char offoron)
{
	if(offoron)
	{
	//	UART1_RxEnable();
	//	NVIC_Init(NVIC_UART1_IRQn, NVIC_Priority_2, Enable);
	}
	else
	{
	//	UART1_RxDisable();
  //  NVIC_Init(NVIC_UART1_IRQn, NVIC_Priority_2, Disable);
	}	
}

void HwVaribleInit()
{
	  	unsigned char i;
//		  if(Usart0State!=USART0_REINIT) NVIC_SystemReset();
	    HwDL645ERRNO=0;
			HwRecTimeCnt=0;
			HwRecCnt=0;
			Addr0x68=0;	
	    HW_TASK=0;
	    EUART_TASK=0;
			for(i=0;i<60;i++)
			{
				HwRecDataBuffer[i]=0; //USART0接收缓冲区
				HwfsDatabuff_temp[i]=0;
			}
			HwRecInterConfig(1);
      HW_38K_OnOff(0);			
	//		HwState=HWSTA_IDLE;
}

void  HwInit(void)
{ 
	T16N3Init();
	HwPortInit();
	HwVaribleInit();
}
void HwFsData(unsigned char fdata)
{
//	UART_SendByte(UART1, fdata);
}

void HwFsSameData(unsigned char fdata,unsigned char n)
{
	unsigned char i;
	__disable_irq();
	for(i=0;i<n;i++)
	{
		HwFsData(fdata);
	//	while(UART1->STA.TXBUSY!=0);
	//	while(UART_GetFlagStatus(UART1, UART_FLAG_TB) != SET);		
	}
	__enable_irq();
}
void HwFsManyData(unsigned char n,unsigned char *pbuffer)
{
	unsigned char i;

	for(i=0;i<n;i++)
	{
		 
		HwFsData(*pbuffer);
	//	while(UART1->STA.TXBUSY!=0);
	//	while(UART_GetFlagStatus(UART1, UART_FLAG_TB) != SET);	
		pbuffer++;
		WDT_Restart();
	}	
	__enable_irq();
}

unsigned char HwReceiveData(unsigned char *prdata)
{
	//*(prdata+HwRecCnt)=UART_RecByte(UART1);
	//if(((UART1->RB0.PE0)==1)||((UART1->RB1.PE1)==1)||((UART1->RB2.PE2)==1)||((UART1->RB3.PE3)==1)||((UART1->RB4.PE4)==1)||((UART1->RB5.PE5)==1)||((UART1->RB6.PE6)==1)||((UART1->RB7.PE7)==1))
	{
	
	  return(0);//判断接收到的数据是否出现帧错误
	
	}
  //	if(((UART1->RB0.FE0)==1)||((UART1->RB1.FE1)==1)||((UART1->RB2.FE2)==1)||((UART1->RB3.FE3)==1)||((UART1->RB4.FE4)==1)||((UART1->RB5.FE5)==1)||((UART1->RB6.FE6)==1)||((UART1->RB7.FE7)==1))
	{
	
	  return(0);//判断接收到的数据是否出现校验错误
	
	}
	return(1);
}

unsigned char HwFindFrameFirst0x68()
{
	unsigned char i;
	if(HwRecCnt<4) {return(0);}
	for(i=0;i<HwRecCnt;i++)  
 {
	 // if((HwRecDataBuffer[0]==FRAMESTARTBYTE)&&(i==0)){Addr0x68=0;break;}
	//  if(HwRecDataBuffer[i]==FRAMESTARTBYTE)
	  {
	//    if(HwRecDataBuffer[i-1]==FRAMEBZ)  {Addr0x68=i;break;} 
	  }
	  if(i>(HwRecCnt-3)){return(0);}
	} 
	return(1);  
}

unsigned char HwJudge64597FrameOkOrErr()
{
  unsigned char temp,checksumjubu=0,i;
  temp=HwFindFrameFirst0x68();
  if(!temp){return(6);}
 // if(HwRecDataBuffer[Addr0x68+7]==FRAMESTARTBYTE)//找到第一个0X68,再查找第二个0X68
  {
	   temp=HwRecDataBuffer[Addr0x68+7+2];//取得帧中数据长度
	//   if(HwRecDataBuffer[Addr0x68+7+2+temp+2]==FRAMEENDBYTE)  
	   {
			for(i=0;i<(10+temp);i++){checksumjubu+=HwRecDataBuffer[Addr0x68+i];}
			if(checksumjubu!=HwRecDataBuffer[Addr0x68+7+2+temp+1])  {return(1);} 
	   }
	//   else return(5); 
  }
 // else return(2);
  if(HwRecDataBuffer[Addr0x68+8]>0X80) return(3);//
  return(0);
}
uint8_t Hwcheck_address(unsigned char *pbuf)
{
   uint8_t i,a9,aa,a0;
	 uint8_t ret=0;
	
   a9=0;
   aa=0;
   a0=0;
   for(i=1;i<7;i++)
   {
     if(pbuf[Addr0x68+i]==0x99)
	   {
	     a9++;
	   }
	   if(pbuf[Addr0x68+i]==0xAA)
	   {
	     aa++;
	   }
	  if(pbuf[Addr0x68+i]==PtMEM[MA_DN+(i-1)])	//本地地址
	   {
	     a0++;
	   }
   }
   if(a9==6)								    //2：广播地址99
   {
	   ret=0x99;
	   return ret;
   }
   else if(aa==6)							  //1：万能地址AA
   {
     ret=0xAA;
	   return ret;
   }
   else if(a0==6)							  //0: 本地地址
   {
     ret=0x55;
	   return ret;
   }
   else 
   {
		 return ret;
   }  
}

void HwJudgeUart0RecTimeOut()
{
//	if(HwState!=HWRECINGDATA) NVIC_SystemReset();
	++HwRecTimeCnt;
	if(HwRecTimeCnt>=10)	  
	{
		HwRecTimeCnt=0;
//		HwState=HWRECFINISH;
		HwRecInterConfig(0);		
	}	
}
void JudgeHwRecDataOkOrError()
{
	unsigned char i;
	unsigned char flag_hwrecok=0;
//	if(HwState!=HWRECFINISH) NVIC_SystemReset();
	flag_hwrecok=HwJudge64597FrameOkOrErr();
	if(flag_hwrecok!=0)//接收数据错误
	{
//	  HwState=HW_REINIT;
	}
	else
	{
	//  for(i=0;i<HwRecDataBuffer[Addr0x68+DL645DataLen];i++)
		{
	//		HwRecDataBuffer[Addr0x68+ID3CmdAddr+i]=HwRecDataBuffer[Addr0x68+ID3CmdAddr+i]-0x33;	
		}
	//	HwState=HWFENXIDATA;
	}
}
unsigned char HwActionCMD()
{ 
	unsigned char ret=0;
	unsigned char HwDL645ret=0;
	uint32_t dataid;
//	dataid=(uint32_t)(HwRecDataBuffer[Addr0x68+ID3CmdAddr]<<24)|(uint32_t)(HwRecDataBuffer[Addr0x68+ID2CmdAddr]<<16)|(uint32_t)(HwRecDataBuffer[Addr0x68+ID1CmdAddr]<<8)|(uint32_t)(HwRecDataBuffer[Addr0x68+ID0CmdAddr]);	
	//ret=check_address(HwRecDataBuffer);
  if(ret==0)
	{
//		return(DLTERR_NOUSEER);
	}
	/*
	if(HwRecDataBuffer[Addr0x68+ControlCmdAddr]==WriteCmd)
	{
		switch(dataid)
		{
	//		case DL645IdTN:            HwDL645ret=DL645WriteTN(HwRecDataBuffer,ret);break;
	//		case DL645IdMN:            HwDL645ret=DL645WriteMN(HwRecDataBuffer,ret);break;
	//	  case DL645IdForceOnOff:    HwDL645ret=DL645WriteForceONOFF(HwRecDataBuffer,ret);break;
//			case DL645IdWriteClear:    HwDL645ret=DL645WriteClearMeter(HwRecDataBuffer,ret);break;
	//		case DL645IdWriteDataPara: HwDL645ret=DL645WriteMeterPara(HwRecDataBuffer,ret);break;
	//		default:                   return(DLTERR_PARA);
		}
			
			return(HwDL645ret);
		
	
	}
	/*
	else if(HwRecDataBuffer[Addr0x68+ControlCmdAddr]==ReadCmd)
	{
	
	   switch(dataid)
		{
	//		case DL645IdReadTotal:  HwDL645ret=DL645ReadTotal(HwfsDatabuff_temp,HwRecDataBuffer,ret);break;
	//		case DL645MeterIdReadData:    HwDL645ret=DL645MeterReadData(HwfsDatabuff_temp,HwRecDataBuffer,ret);break;
	//		case DL645MeterIdReadNumber:  HwDL645ret=DL645MeterReadBh(HwfsDatabuff_temp,HwRecDataBuffer,ret);break;
	//		default:                return(DLTERR_PARA);   
		}
		  return(HwDL645ret);
	
	}
	*/
	/*
	else
	{
		    return(DLTERR_NOUSEER);

	}
*/
}

void HwReceiveFenXiCMD()
{
	/*
  unsigned char ret;
	if(HwState!=HWFENXIDATA) NVIC_SystemReset();
	ret=HwActionCMD();
	switch(ret)
	{
	  case DLTERR_NOUSEER: HwState=HW_REINIT;                                      break;
		case DLTERR_PARA:    HwDL645ERRNO=ret;HwState=HWFSERR;                       break;
	  case DLTERR_LEN:     HwDL645ERRNO=ret;HwState=HWFSERR;                       break;
		default:             HwState=HWFSSTA;                                        break;
	}
*/
}

void HwFsReturnData()
{	
	/*
	unsigned char length=0;
	uint32_t x=0xfffff;
	if(HwState!=HWFSSTA) NVIC_SystemReset();
	WDT_Clear();
	HW_38K_OnOff(1);
	switch(HW_TASK)
	{
		case EUART_RETURN_READTOTAL:     length=ZhReturnTotalData(HwfsDatabuff_temp,HwRecDataBuffer);              
		                                 break;
		case EUART_RETURN_METERREADDATA: length=ZhReturnHwMeterData(HwfsDatabuff_temp,HwRecDataBuffer);  //红外抄表器485抄表          
		                                 break;
	  case EUART_RETURN_METERREADNUMBER: length=ZhReturnMeterNumber(HwfsDatabuff_temp,HwRecDataBuffer);  //红外抄表器485读取表号          
		                                 break;
	  case EUART_RETURN_SUCCESS:    	length=ZhReturnSucess(HwfsDatabuff_temp,HwRecDataBuffer);        
		                                 break;
    default:                        HwState=HW_REINIT;  break;		
	}
//	HwFsSameData(FRAMEBZ,4);
  HwFsManyData(length,HwfsDatabuff_temp);  
	while(x--){}
  WDT_Clear();	
	HwState=HW_REINIT;
	Light_State=LIGHTOPEN;
	Beep_State=BEEPOPEN;
	*/
}

void HwFsReturnErrData(unsigned char err)
{	
	/*
	unsigned char length;
	uint32_t x=0xfffff;
	if(HwState!=HWFSERR) NVIC_SystemReset();
	length=ZhReturnFail(HwfsDatabuff_temp,HwRecDataBuffer,err);
//	HwFsSameData(FRAMEBZ,4);
	HwFsManyData(length,HwfsDatabuff_temp);
  while(x--){}		
	WDT_Clear();
	HwState=HW_REINIT;
	Light_State=LIGHTOPEN;
	*/
}

void HwProcess()
{
	/*
	switch(HwState)
	{
		case HWSTA_IDLE:    	                                        break;  
		case HWRECINGDATA:		     HwJudgeUart0RecTimeOut();          break;	 
		case HWRECFINISH:          JudgeHwRecDataOkOrError();         break;  
		case HWFENXIDATA:		       HwReceiveFenXiCMD();	              break; 
    case HWFSSTA:              HwFsReturnData();                  break; 
    case HWFSERR:		           HwFsReturnErrData(HwDL645ERRNO);   break;		
		case HW_REINIT:            HwVaribleInit();                   break;
		default:				           NVIC_SystemReset();                break; 						
	}
	*/
}



