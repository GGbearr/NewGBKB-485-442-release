/*************************************************************************************************
*Copyright (C), 2017, Shanghai Eastsoft Microelectronics Co., Ltd.
*文件名:  sle4442.h
*作  者:  LJZ
*版  本:  V1.01
*日  期:  2018/04/26
*描  述:  sle4442.h模块程序
*备  注:  适用于HRSDK-GDB-HR8P506
          本软件仅供学习和演示使用，对用户直接引用代码所带来的风险或后果不承担任何法律责任。
*****************************************************************************************************/
#include "main.h"

#define Delay5Us()     __NOP(); __NOP(); __NOP(); __NOP(); __NOP(); 
   
/* 延时10个us宏定义 */   
#define Delay10Us()    __NOP();__NOP(); __NOP(); __NOP(); __NOP();__NOP(); __NOP(); __NOP(); __NOP();__NOP()
#define OUTMODE 1
#define INMODE 0


#ifdef __ISSANLONG__	
	#define CARDBLOCK_BLOCK0	0X09
	#define CARDBLOCK_READ		0X50
#else
	#ifdef __ISOLDCOP__
		#define CARDBLOCK_READ	0XF0
	#else
		#define CARDBLOCK_READ	0X40
	#endif
#endif


#ifdef __ISSANLONG__
	#define CARDTYPE_SUPERCLEAR		0X07
#else
	#define CARDTYPE_SUPERCLEAR		0X02
#endif
#define CARDTYPE_USERCLEAR		  0X05
#define CARDTYPE_CHECK			    0X03
#ifdef __ISSANLONG__
#define CARDTYPE_TEST			      0X08
#else
#define CARDTYPE_TEST			0X06
#endif


/*************IC卡引脚位定义**************************/ 
#define IO_OUT    Sle4442_CardIoPortInit(OUTPUT)//数据接口输出
#define IO_IN     Sle4442_CardIoPortInit(INPUT)//数据接口为输入状态
#define IO_OUT_1  PORT_SetBit(PORTD,PIN1) //数据接口输出高
#define IO_OUT_0  PORT_ClrBit(PORTD,PIN1) //数据接口输出低
#define IO_IN_V   PORT_GetBit(PORTD,PIN1)//数据接口的值

#define CARD_POWER_1  PORT_ClrBit(PORTC,PIN14)//卡供电
#define CARD_POWER_0  PORT_SetBit(PORTC,PIN14)//卡下电

#define RST_1  PORT_SetBit(PORTC,PIN13)//复位高
#define RST_0  PORT_ClrBit(PORTC,PIN13)//复位低

#define CLK_1  PORT_SetBit(PORTC,PIN0)//时钟高
#define CLK_0  PORT_ClrBit(PORTC,PIN0)//时钟低

#define SW_IN_V  PORT_GetBit(PORTC,PIN1)//开关检测


//*************IC卡常数*************************** 
//此处为IC卡保护区00~03单元的值,用于识别卡,这四个字节是SLE4442的标识, 
//如果  IC卡保护区00~03单元的值 不是这四个字节，表明该卡不是SLE4442卡 
//或卡已损坏 
#define IDENTIFY1   0xA2      
#define IDENTIFY2   0x13 
#define IDENTIFY3   0x10 
#define IDENTIFY4   0x91

union BYTE_DATE
{
  unsigned char byDATE;
  struct BIT_DATE 
  { 
    unsigned bitDate1:1;
    unsigned bitDate2:1;
    unsigned bitDate3:1;
    unsigned bitDate4:1;
    unsigned bitDate5:1;
    unsigned bitDate6:1;
    unsigned bitDate7:1;
    unsigned bitDate8:1;
  }bitDate;
}myDate;

unsigned char sle4442_password[3]={0x00,0x09,0x01};//计算密码用
unsigned char ReadCardErrNo;
unsigned char Sle4442_Card_State;
unsigned char Sle4442card_type;
unsigned char flag_disstate;
unsigned char JDQTEST;
//unsigned char flag_drawcard;

extern unsigned char Ptcard_Date[];
extern unsigned char relaystate;//继电器状态
extern unsigned char PtMEM[];
extern int32_t Remain;//带符号的剩余电量
extern uint32_t Total;//无符号的总用电量
extern unsigned char Remain_L;//剩余电量实时低字节值
extern unsigned char Lcdstate;
extern unsigned char Flag_POver;
extern unsigned char flag_FirstPowerSupply;
extern unsigned char PtDec[4];
extern unsigned char PtDecDp2[4];
extern unsigned char flag_InsertingCard;
extern unsigned char Light_State;
extern unsigned char Beep_State;
extern unsigned char discnt;
extern unsigned char screen;
extern unsigned char discnt1;
extern uint16_t g_plusdp;////////////////////////////////////////////////////////////////////////////////////////////////////////20230814

unsigned char CheckCardPro(void);

#ifdef __ISSANLONG__	
	unsigned char const TABLE_PASS[12]={0x52,0x25,0x63,0x09,0xa2,0x2a,0x29,0x89,0x5a,0xa5,0x10,0x20};
#else
	#ifdef __ISJIUGANG
		unsigned char const TABLE_PASS[12]={0x38,0xA3,0x7B,0x84,0x89,0x98,0x3A,0x9A,0x6B,0xB6,0x28,0xCC};
	#else
		#ifdef __ISOLDCOP__
			unsigned char const TABLE_PASS[12]={0x52,0x25,0x63,0x09,0xa2,0x2a,0x29,0x89,0x5a,0xa5,0x10,0x20};
		#else
			unsigned char const TABLE_PASS[12]={0x29,0x92,0x6a,0x73,0x78,0x87,0x29,0x89,0x5a,0xa5,0x17,0xbb};
		#endif
	#endif
#endif
		
void Delay_5Us(void)	
{
  unsigned char n=80;
	while(n--);
}	
			
		
void Sle4442_PortInit(void)
{
/*
	  GPIO_InitSettingType x;
	  GPIO_InitSettingType y;
	  x.Signal = GPIO_Pin_Signal_Digital;
    x.Dir = GPIO_Direction_Output;
    x.Func = GPIO_Reuse_Func0;
    x.ODE = GPIO_ODE_Output_Disable;
    x.DS = GPIO_DS_Output_Normal;
    x.PUE = GPIO_PUE_Input_Disable;
    x.PDE = GPIO_PDE_Input_Disable;
	
	  y.Signal = GPIO_Pin_Signal_Digital;
    y.Dir = GPIO_Direction_Input;
    y.Func = GPIO_Reuse_Func0;
    y.ODE = GPIO_ODE_Output_Disable;
    y.DS = GPIO_DS_Output_Normal;
    y.PUE = GPIO_PUE_Input_Enable;
    y.PDE = GPIO_PDE_Input_Disable;
	*/
	PORT_Init( PORTC,PIN0,OUTPUT);//clk
	PORT_Init( PORTC,PIN13,OUTPUT);//rst
	PORT_Init( PORTC,PIN14,OUTPUT);//ctr//power
	PORT_Init( PORTC,PIN1,PULLUP_INPUT);//int
	  //GPIO_Init(GPIO_Pin_A6, &x);
    //GPIO_Init(GPIO_Pin_B8, &x);
	  //GPIO_Init(GPIO_Pin_A7, &x);
		
		//GPIO_Init(GPIO_Pin_B7, &y);

}

void Sle4442_CardIoPortInit(unsigned char dir)
{
	
	    // GPIO_InitSettingType x;
			//x.Signal = GPIO_Pin_Signal_Digital;
			//x.Func = GPIO_Reuse_Func0;
			//x.ODE = GPIO_ODE_Output_Disable;
			//x.DS = GPIO_DS_Output_Normal;
	  	//	x.PDE = GPIO_PDE_Input_Disable;
	   if(dir==4)
		 {
		   // x.Dir = GPIO_Direction_Output;
		   // x.PUE = GPIO_PUE_Input_Disable;
			 // GPIO_Init(GPIO_Pin_B9, &x);
			 
			 PORT_Init( PORTD,PIN1,OUTPUT);//io
		 }
		 else
		 {
		 
		   //x.Dir = GPIO_Direction_Input;
		   //x.PUE = GPIO_PUE_Input_Enable;
			 //GPIO_Init(GPIO_Pin_B9, &x);
			 
			 PORT_Init( PORTD,PIN1,PULLUP_INPUT);
		 
		 }
		 
}

void Sle4442_Init(void)
{
  Sle4442_PortInit();
	 CARD_POWER_0;
	Sle4442_Card_State=0;
}
unsigned char Readchar(void)   
{   
	  IO_IN;  
	
	  CLK_0; if(IO_IN_V) {myDate.bitDate.bitDate1 =1;}else{myDate.bitDate.bitDate1 =0;} CLK_1; Delay5Us();  //一个脉冲接收1 bit   
    CLK_0; if(IO_IN_V) {myDate.bitDate.bitDate2 =1;}else{myDate.bitDate.bitDate2 =0;} CLK_1; Delay5Us();  //一个脉冲接收1 bit   
    CLK_0; if(IO_IN_V) {myDate.bitDate.bitDate3 =1;}else{myDate.bitDate.bitDate3 =0;} CLK_1; Delay5Us();  //一个脉冲接收1 bit   
    CLK_0; if(IO_IN_V) {myDate.bitDate.bitDate4 =1;}else{myDate.bitDate.bitDate4 =0;} CLK_1; Delay5Us();  //一个脉冲接收1 bit   
    CLK_0; if(IO_IN_V) {myDate.bitDate.bitDate5 =1;}else{myDate.bitDate.bitDate5 =0;} CLK_1; Delay5Us();  //一个脉冲接收1 bit   
    CLK_0; if(IO_IN_V) {myDate.bitDate.bitDate6 =1;}else{myDate.bitDate.bitDate6 =0;} CLK_1; Delay5Us();  //一个脉冲接收1 bit   
    CLK_0; if(IO_IN_V) {myDate.bitDate.bitDate7 =1;}else{myDate.bitDate.bitDate7 =0;} CLK_1; Delay5Us();  //一个脉冲接收1 bit   
    CLK_0; if(IO_IN_V) {myDate.bitDate.bitDate8 =1;}else{myDate.bitDate.bitDate8 =0;} CLK_1; Delay5Us();  //一个脉冲接收1 bit 
		
    IO_OUT;    
    return(myDate.byDATE);      //返回读得的一个字节   
}   
  
void SendByte(unsigned char sendchar)   
{      
    unsigned char i = 8;   
    myDate.byDATE = sendchar; 
    IO_OUT;    
    for(; i > 0; i--)            //8个比特发送8次   
    {                              
        CLK_0;           
        Delay5Us();   
        if(myDate.bitDate.bitDate1)           //一个脉冲发送一个比特mybit0 
        {
          IO_OUT_1;
        } 
        else
        {
          IO_OUT_0;
        } 
        CLK_1;   
        Delay5Us();   
        myDate.byDATE = myDate.byDATE>>1;     //将下次要发送的比特位移到mybit0   
    }   
}
   
unsigned char RstCard(void)   
{   
    unsigned char i;   
    unsigned char ReadBuf[4]; 
//    IO_IN;                //IO  引脚置高电平               
    RST_0;                //RST 引脚置低电平   
    CLK_0;                //CLK 引脚置低电平   
   
    Delay10Us();            //下面在一个RST脉冲期间产生一个CLK脉冲   
    RST_1;   
    Delay5Us();   
    CLK_1;   
    Delay5Us();   
    CLK_0;   
    Delay5Us();   
    RST_0;   
    
    
    for(i = 0; i < 4; i++)   
    {   
        ReadBuf[i] = Readchar();   
    }   
   //IO_OUT;   
    CLK_1;   
    Delay5Us();        
    CLK_0;           
    IO_OUT_1;                //置CLK和IO为复位时序图复位完成时的状态        
       
    if ((ReadBuf[0] == IDENTIFY1) && (ReadBuf[1] == IDENTIFY2) &&   
        (ReadBuf[2] == IDENTIFY3) && (ReadBuf[3] == IDENTIFY4))   
    {      
        return 0;           //复位值正确,返回复位成功   
    }   
    else   
    {   
        return 1;           //复位值错误,返回复位失败   
    }     
}  
void SendCommand(unsigned char command,unsigned char Address,unsigned char senddata)   
{   
	  IO_OUT; 
    IO_OUT_1;            /*产生开始状态*/   
    CLK_0;   
    Delay5Us();   
    CLK_1;   
    Delay10Us();   
    IO_OUT_0;   
    Delay10Us();   
    CLK_0;   
                        /*发送命令*/   
    SendByte(command);   
    SendByte(Address);   
    SendByte(senddata);   
                        /*产生停止状态*/   
    CLK_0;   
    IO_OUT_0;   
    Delay5Us();   
    CLK_1;   
    Delay5Us();   
    IO_OUT_1;   
    Delay5Us();   
}  
  
void SendClock(void)   
{      
    CLK_0;              //产生一个脉冲,做为处理的工始   
    Delay10Us();   
    CLK_1;   
    Delay10Us();
    IO_IN;      
    do   
    {   
        CLK_0;             
        Delay10Us();   
        CLK_1;   
        Delay10Us();   
    }while(IO_IN_V==0);    //不断产生处理脉冲,驱动IC卡内部处理,直到IC卡将   
}                       //IO口拉为高电平 
   

unsigned char ReadCm(unsigned char StarAddr,unsigned char ByteNum,unsigned char *RecBuf)   
{   
    unsigned char i = 0;   
   
    if (RstCard() == 1)                     /* 使卡复位*/   
        return 1;                           /* 如果复位失败返回1 */   
           
    SendCommand(0x30,StarAddr,0x00);        /* 发送读主存命令 */   
   
    for(i = 0; i < ByteNum; i++)   
    {   
        *RecBuf = Readchar();               /* 从主存中读出ByteNum个字节并存入RecBuf中 */   
        RecBuf++;   
    }   
        return 0;   
} 
unsigned char Card_ReadMainMemOnce(unsigned char *pt,unsigned char addr,unsigned char count)
{
	unsigned char pt2[20];
	unsigned char ret;
	WDT_Restart();
	ret=ReadCm(addr,count,pt);
	if(ret==1) return(CARDSTAT_DAMAGE);
	WDT_Restart();
	ret=ReadCm(addr,count,pt2);
	if(ret==1) return(CARDSTAT_DAMAGE);
	WDT_Restart();
	if(IsPEqu(pt,pt2,count)!=LREQU)return(CARDSTAT_ReadFail);
	return(CARDSTAT_OK);
}
unsigned char Card_ReadMainMem(unsigned char *pt,unsigned char addr,unsigned char count)
{
	unsigned char i;
	unsigned char ret;
	for(i=0;i<2;i++)
	{
		WDT_Restart();
		ret=Card_ReadMainMemOnce(pt,(unsigned char)(addr),count);
		if(ret==CARDSTAT_OK)return(CARDSTAT_OK);
	}
	return(ret);
} 
  
unsigned char WriteCm(unsigned char StarAdr,unsigned char ByteNum,unsigned char *WriteBuf)   
{   
    unsigned char i = 0;   
   
    if (RstCard() == 1)                         /* 使卡复位*/   
        return 1;                               /* 如果复位失败返回1 */   
   
    for(i = 0; i < ByteNum; i++)   
    {   
        SendCommand(0x38,StarAdr,*WriteBuf);    //发送写主存储区命令   
        SendClock();                            //发送处理脉冲           
        StarAdr++;                              //写入字节地址加1   
        WriteBuf++;                             //写入缓冲区指针加1   
    }   
        return 0;   
} 
unsigned char Card_WriteMainMemOnce(unsigned char *pt,unsigned char addr,unsigned char count)
{
	unsigned char pt2[20];
	unsigned char ret;
	WDT_Restart();
	ret=WriteCm(addr,count,pt);
  if(ret==1) return(CARDSTAT_DAMAGE);  
	WDT_Restart();
	ret=ReadCm(addr,count,pt2);
  if(ret==1) return(CARDSTAT_DAMAGE); 
	WDT_Restart();
	if(IsPEqu(pt,pt2,count)!=LREQU)return(CARDSTAT_WRITEFail);
	return(CARDSTAT_OK);
}

unsigned char Card_WriteMainMem(unsigned char *pt,unsigned char addr,unsigned char count)
{
	unsigned char i;
	unsigned char ret;
	for(i=0;i<2;i++)
	{
	  WDT_Restart();
		ret=Card_WriteMainMemOnce(pt,addr,count);
		if(ret==CARDSTAT_OK)return(CARDSTAT_OK);
	}
	return(ret);
}
  
unsigned char ReadPm(unsigned char *RecBuf)   
{   
    unsigned char i = 0;   
   
    if (RstCard() == 1)                 /* 使卡复位*/   
        return 1;                       /* 如果复位失败返回1 */   
   
    SendCommand(0x34,0x00,0x00);        //读保护存储器命令         
   
    //IO_IN;                             // 置IO口为输入状态   
    Delay10Us();                        // 延时一下   
   
    for(i = 0; i < 4; i++)               //读保护存储器4个字节   
    {   
        *RecBuf=Readchar();   
        RecBuf++;                       //接收缓冲区指针加1   
    }   
   
    SendClock();                        //发送处理脉冲       
   
    return 0;   
}   
    
unsigned char WritePm(unsigned char StartAdr,unsigned char ByteNum,unsigned char *WriteBuf)   
{   
    unsigned char i;   
   
    if (RstCard() == 1)                         /* 使卡复位*/   
        return 1;                               /* 如果复位失败返回1 */   
   
    for (i = 0; i < ByteNum; i++)   
    {   
        SendCommand(0x3c,StartAdr,*WriteBuf);   //写入一个字节   
        SendClock();                            //发送写命令处理脉冲   
        StartAdr++;                             //写入字节地址加1   
        WriteBuf++;                             //写入缓冲区指针加1   
    }      
        return 0;   
}   
  
unsigned char ReadPsw(unsigned char *Psw)   
{   
    unsigned char i = 0;   
   
    if (RstCard() == 1)                 /* 使卡复位*/   
        return 1;                       /* 如果复位失败返回1 */   
   
    SendCommand(0x31,0,0);              //读加密存储器命令   
   
    for(i=0;i<4;i++)                  
    {   
        *Psw = Readchar();             
        Psw++;   
    }      
        return 0;   
}   
   
unsigned char CheckPsw(void)   
{   
    unsigned char ReadBuf[4];
	  unsigned char i = 0; 
		#ifdef __ISSANLONG__
		unsigned char pram[6];	
		unsigned char Psw[3];
		Card_ReadMainMem(pram,CARDBLOCK_BLOCK0,6);
		if(pram[5]!=CalPtCrc(pram,5))return(CARDSTAT_PSWWRONG1);
		Psw[0]=pram[1]-0x11;
		Psw[1]=pram[2]-0x22;
		Psw[2]=pram[3]-0x33;
	#else
					  
	#endif

   
    if (ReadPsw(ReadBuf) == 1)          //读加密存储器   
        return(CARDSTAT_DAMAGE);   
   
    if(ReadBuf[0]==0x07)               
    {   
        SendCommand(0x39,0,0x03);       //将EC写为0x03   
        SendClock();                        //发送处理脉冲   
    }   
    else if(ReadBuf[0]==0x06 || ReadBuf[0]==0x05 || ReadBuf[0]==0x03)   
    {   
        SendCommand(0x39,0,0x01);       //将EC写为0x01   
        SendClock();                        //发送处理脉冲   
    }   
    else if(ReadBuf[0]==0x01 || ReadBuf[0]==0x02 || ReadBuf[0]==0x04)   
    {   
        SendCommand(0x39,0,0x00);       //将EC写为0x00   
        SendClock();                        //发送处理脉冲   
    }   
     
     #ifdef __ISSANLONG__
		SendCommand(0x33,1,Psw[0]);            
    SendClock();                               
    SendCommand(0x33,2,Psw[1]);           
    SendClock();   
    SendCommand(0x33,3,Psw[2]);           
    SendClock();  
	#else
		SendCommand(0x33,1,sle4442_password[0]);          
    SendClock();                               
    SendCommand(0x33,2,sle4442_password[1]);            
    SendClock();   
    SendCommand(0x33,3,sle4442_password[2]);            
    SendClock();   

	  #endif      
    SendCommand(0x39,0,0x07);           //擦除错误计数器   
    SendClock();   
   
    SendCommand(0x31,0,0);              //读加密存储器命令     
   
    for(i = 0;i < 4;i++)   
    {   
        ReadBuf[i]=Readchar();          //读加密存储器的四个字节   
    }   
       
    if(ReadBuf[0] == 0x07) return (CARDSTAT_OK);    //剩下3次校验机会,校验密码成功   
    else if(ReadBuf[0] == 0x06 || ReadBuf[0] == 0x05 || ReadBuf[0] == 0x03) return (CARDSTAT_PSWWRONG1);   
                                        //剩下2次校验机会,校验密码失败   
    else if(ReadBuf[0] == 0x04 || ReadBuf[0] == 0x02 || ReadBuf[0] == 0x01) return (CARDSTAT_PSWWRONG1);   
                                        //剩下1次校验机会,校验密码失败          
    else return (CARDSTAT_PSWBROKEN);                      //剩下0次校验机会,卡报废   
}  

void MIL(unsigned char *a,unsigned char count)
{
	unsigned char tp0,tp1;
	unsigned char a0,a1;
	a0=a[0];
	a1=a[1];
	count&=0x0f;
	while(count--!=0)
	{
		tp0=(unsigned char)(a0&0x80);
		a0<<=1;
		tp1=(unsigned char)(a1&0x80);
		a1<<=1;
		if(tp0)	a1++;
		if(tp1) a0++;
	}
	a[0]=a0;
	a[1]=a1;	
}


unsigned char IsPtAllEqu(unsigned char *p,unsigned char count,unsigned char val)
{
	unsigned char i;
	for(i=0;i<count;i++)
	{
		if(p[i]!=val)return(FALSE);
	}
	return(TRUE);

}

void GetPass(unsigned char *a,const unsigned char *gene)
{
	unsigned char a0;
	unsigned char a1;
	a0=a[0];
	a1=a[1];
	a0^=gene[0];
	a0+=gene[2];
	a1^=gene[1];
	a1+=gene[3];
	a[0]=a0;
	a[1]=a1;		
}

unsigned char CheckFunCardCode(unsigned char *p)
{
	unsigned char a,b;
	if((IsTestMode()==TRUE)||(IsClearMode()==TRUE))return(SUCCESS);
	a=p[CF_DEPTPASS];
	a=(unsigned char)(~a);
	#ifdef __ISJIUGANG
		a-=0x74;
	#else
		a-=0x63;
	#endif
	b=(unsigned char)(a>>4);
	a=(unsigned char)(a<<4);
	a=(unsigned char)(a|b);
	if((a!=PtMEM[MA_DEPT])&&(a!=0))
		return(ERROR);
	return(SUCCESS);
}

unsigned char CheckUserCardCode(unsigned char *Ram)
{
	unsigned char n1,n2;
	unsigned char a[2];
	n1=Ram[CU_BUYCOUNT];
	n2=(unsigned char)(n1&0x0f);
	n1>>=4;

	a[0]=Ram[CU_USER];
	a[1]=Ram[CU_USER+1];
	MIL(a,n1);
	GetPass(a,TABLE_PASS);
	if(Ram[CU_USERNOPASS]!=a[1])
		return(ERROR);
	a[0]=Ram[CU_PULSECONSTANT];
	a[1]=Ram[CU_DEPT];
	MIL(a,n2);
	GetPass(a,TABLE_PASS+4);
	if(Ram[CU_SUMPASS]!=a[0])return(ERROR);
	if(Ram[CU_SUMPASS+1]!=a[1])return(ERROR);

	a[0]=Ram[CU_BUY];
	a[1]=Ram[CU_BUY+1];
	MIL(a,n2);
	GetPass(a,TABLE_PASS+8);
	if(Ram[CU_BUYVALPASS]!=a[0])return(ERROR);
	if(Ram[CU_BUYVALPASS+1]!=a[1])return(ERROR);
	return(SUCCESS);
}  


unsigned char CheckNo(unsigned char *ptcard)
{
	if(PtMEM[MA_DEPT]!=ptcard[CU_DEPT])return(ERROR);
	if(PtMEM[MA_USER]!=ptcard[CU_USER])return(ERROR);
	if(PtMEM[MA_USER+1]!=ptcard[CU_USER+1])return(ERROR);
	return(SUCCESS);
}

unsigned char IsTestMode(void)
{
	#ifdef __ISSANLONG__
	if(PtMEM[MA_USER]!=0XF7)return(FALSE);	
	#else
	if(PtMEM[MA_USER]!=0XF9)return(FALSE);	
	#endif
	return(TRUE);
}

unsigned char IsClearMode(void)
{
	if(PtMEM[MA_DEPT]!=0X00)return(FALSE);	
	if(PtMEM[MA_USER]!=0X00)return(FALSE);	
	if(PtMEM[MA_USER+1]!=0X00)return(FALSE);
	return(TRUE);
} 
unsigned char UserCardFenXi(unsigned char *ptcard)
{
	int32_t lng;
	uint32_t lng1;
	int16_t rm;
	unsigned char ret;
	unsigned char i;
	unsigned char locktime;
	for(i=0;i<16;i++)
	{
		ptcard[i]=(unsigned char)(~ptcard[i]);
	}
	if(CheckUserCardCode(ptcard)==ERROR)return(CARDSTAT_CODEERR);
	ret=CheckPsw();
	if(ret!=CARDSTAT_OK)return(ret);
	Remain=GetRemain();
	if(IsTestMode()==TRUE)
	{
		if((ptcard[CU_PFLAG])==PLAGEFLAGV)return(CARDSTAT_ILLEGAL);
		if(ptcard[CU_BUYCOUNT]!=1)return(CARDSTAT_ILLEGAL);
		locktime=PtMEM[MA_LOCKTIME];
		ClearPtMEM(PtMEM,1);
		PtMEM[MA_LOCKTIME]=locktime;
		PtMEM[MA_DEPT]=ptcard[CU_DEPT];
		PtMEM[MA_USER]=ptcard[CU_USER];
		PtMEM[MA_USER+1]=ptcard[CU_USER+1];
		Remain=0;
	}
	if(IsClearMode()==TRUE)	
	{
		PtMEM[MA_DEPT]=ptcard[CU_DEPT];
		PtMEM[MA_USER]=ptcard[CU_USER];
		PtMEM[MA_USER+1]=ptcard[CU_USER+1];	
	}	
	if(CheckNo(ptcard)==ERROR)return(CARDSTAT_NMBERR);
	if(PtMEM[MA_LOCKTIME]==0x80)return(CARDSTAT_LOCK);
	if((unsigned char)(PtMEM[MA_BUYCOUNT]+1)==ptcard[CU_BUYCOUNT])
	{
		if((ptcard[CU_PFLAG])==PLAGEFLAGV)return(CARDSTAT_MONEYGETED);
		lng=Pt2ToInt(ptcard+CU_BUY);
		if(lng>50000)return(CARDSTAT_MONEYLIMERR);
		lng*=10;
		lng+=Remain;
		#ifdef __lim50000
		if(lng>500000)return(CARDSTAT_MONEYLIMERR);
		#else
		if(lng>8000000)return(CARDSTAT_MONEYLIMERR);
		#endif
		Remain=lng;
		rm=(int)(((uint32_t)(lng))/0x100);
		IntToPt2(rm,PtMEM+MA_REMAIN);
		WDT_Restart();
		rm=(int16_t)(((uint32_t)(lng))%0x100);
		PtDec[0]=(unsigned char)rm;
		PtDec[1]=(unsigned char)(~PtDec[0]);
		WriteRemainDec(PtDec);		
		WDT_Restart();
		PtMEM[MA_BUYCOUNT]=ptcard[CU_BUYCOUNT];                            //购买次数赋值给PTMEM数组
		lng1=Pt3Toint32_t(PtMEM+MA_BUY);																	 //购买电量
		if(lng1>0xffffff)
		{
			lng1=0;
			int32_tToPt3(lng1,PtMEM+MA_BUY);			
		}
		lng=Pt3Toint32_t(PtMEM+MA_BUY);	
		lng+=Pt2ToInt(ptcard+CU_BUY);							
		int32_tToPt3(lng,PtMEM+MA_BUY);		
		WDT_Restart();
		PtMEM[MA_ALARMSTAT]&=(unsigned char)(~ASMASK_ALARMHAPPEN);
		PtMEM[MA_ALARMSTAT]&=(unsigned char)(~ASMASK_SLALARMHAPPEN);
		if((PtMEM[MA_OWN]&0X80)==0)PtMEM[MA_OWN]=0;
		WDT_Restart();
		PtMEM[MA_POWER]=ptcard[CU_POWER];
		PtMEM[MA_ALARM]=ptcard[CU_ALARM];
		PtMEM[MA_SLALARM]=ptcard[CU_DISALARM];
		PtMEM[MA_ALARMSTAT]|=ASMASK_USERCARD;		
		CalCrcForPage(PtMEM);
		WriteMem_3BLOCK(PtMEM);
		WDT_Restart();
		ptcard[CU_PFLAG]=PLUGEFLAG;
		Card_WriteMainMem(ptcard+CU_PFLAG,CARDBLOCK_READ+CU_PFLAG,1);
		CheckCardPro();
		return(CARDSTAT_OK);
	}
	else if((PtMEM[MA_BUYCOUNT])==ptcard[CU_BUYCOUNT])
	{
		ret=CheckPsw();
	  if(ret!=CARDSTAT_OK)return(ret);
		ptcard[CU_PFLAG]=PLUGEFLAG;
		ret=Card_WriteMainMem(ptcard+CU_PFLAG,CARDBLOCK_READ+CU_PFLAG,1);
		if(ret!=CARDSTAT_OK)return(ret);
		ret=CheckCardPro();
		if(ret!=CARDSTAT_OK)return(ret);
		return(CARDSTAT_MONEYGETED);
	}
	else
	{
		return(CARDSTAT_BUYCOUNTERR);	
	}
}
unsigned char UserCard(unsigned char *pcard)
{
	unsigned char ret;
	ret=UserCardFenXi(pcard);
	switch(ret)
	{
		case CARDSTAT_OK:             Lcdstate=LCD_BUY; Flag_POver=0;Beep_State=BEEPOPEN; break;
		
		case CARDSTAT_MONEYGETED:     Lcdstate=LCD_BUY0;  Flag_POver=0;Beep_State=BEEPOPEN; break;

		default:                      ReadCardErrNo=ret; Lcdstate=LCD_USERCARDERR;break;
	
	}
	Sle4442_Card_State=Sle4442WAIT; 
	relaystate=RELAYSTATE_IDLE;
	return(ret);
}

unsigned char TestCardPro(unsigned char *ptcard)
{
	long lng;
	uint16_t rm;
//	uint32_t lng1;
	unsigned char i;
	unsigned char ret;
//	unsigned char locktime;
	for(i=0;i<15;i++)
	{
		ptcard[i]=(unsigned char)(~ptcard[i]);
	}
#ifndef __ISOLDCOP__
	#ifdef __ISJIUGANG
		if(ptcard[0X0F]!=0X59)return(CARDSTAT_CODEERR);
	#else
		#ifdef __ISSANLONG__
		if(ptcard[0X0F]!=0X5a)return(CARDSTAT_CODEERR);
		#else
				#ifdef __TANGSHANZHITONG__
				if(ptcard[1]!=0X06)return(CARDSTAT_CODEERR);
				#else
				if(ptcard[0X0F]!=0X48)return(CARDSTAT_CODEERR);
	    #endif
		#endif
	#endif
#endif
	if(PtMEM[MA_LOCKTIME]==0x80)return(CARDSTAT_LOCK);	
	ret=CheckPsw();
	if(ret!=CARDSTAT_OK)return(ret);

	if(((IsClearMode()==ERROR)&&(IsTestMode()==ERROR))||(PtMEM[MA_ALARMSTAT]&ASMASK_USERCARD)!=0)return(CARDSTAT_NMBERR); //电表已过开户，卡类型错误
	
	if((PtMEM[MA_ALARMSTAT]&ASMASK_USERCARD)==0) 																																					//若一直没有开过户，则有次数限制
	{
		if((PtMEM[MA_ALARMSTAT]&ASMASK_TESTCOUNT)>=TESTCOUNT)return(CARDSTAT_ILLEGAL);
		PtMEM[MA_ALARMSTAT]++;
	}
	
	#ifdef __TESTCARDADD__
	Remain=GetRemain();
	#else
	ClearPtMEM(PtMEM,1);
	Remain=0;
	#endif
	if((PtMEM[MA_OWN]&0X80)==0)PtMEM[MA_OWN]=0;
	lng=Pt2ToInt(ptcard+CU_BUY);
	lng*=10;
	lng+=Remain;
	if(lng>TestCardlimit)return(CARDSTAT_MONEYLIMERR);//TestCardlimit调试卡限额 如果超过调试卡就报CS-08
	Remain=lng;
	rm=(uint16_t)(((uint32_t)(lng))/0x100);
	IntToPt2(rm,PtMEM+MA_REMAIN);
	PtMEM[MA_USER]=ptcard[CU_USER];
	WDT_Restart();
	rm=(int)(((uint32_t)(lng))%0x100);
	PtDec[0]=(unsigned char)rm;
	PtDec[1]=(unsigned char)(~PtDec[0]);
	WriteRemainDec(PtDec);	
	WDT_Restart();
	#ifdef __TESTCARDADD__
	lng=Pt3Toint32_t(PtMEM+MA_BUY);																			//购买电量
	if(lng>0xffffff)
	{
		lng=0;
		int32_tToPt3(lng,PtMEM+MA_BUY);			
	}	
//	lng=Pt3Toint32_t(PtMEM+MA_BUY);
	#else
	lng=0;
	#endif
	lng+=Pt2ToInt(ptcard+CU_BUY);
	int32_tToPt3(Remain,PtMEM+MA_BUY);
	CalCrcForPage(PtMEM);
	WriteMem_3BLOCK(PtMEM);
	WDT_Restart();
	
	return(CARDSTAT_OK);
}
unsigned char TestCard(unsigned char *ptcard)
{
	unsigned char ret;
	ret=TestCardPro(ptcard);
	if(ret==CARDSTAT_OK)
	{
		Lcdstate=LCD_BUY;
		Beep_State=BEEPOPEN;
	}
	else
	{
		ReadCardErrNo=ret; 
		Lcdstate=LCD_TESTCARDERR;
	}
	Sle4442_Card_State=Sle4442WAIT; 
	relaystate=RELAYSTATE_IDLE;
	return(ret);
}
void RealClearCardPro(void)
{

	unsigned char j;
		WDT_Restart();	
	Remain=0;
	Total=0;
  Flag_POver=0;
 	WDT_Restart();
		EraseSector(BLOCK0_addr);
		EraseSector(BLOCK0_addr+512);
		EraseSector(BLOCK1_addr);
		EraseSector(BLOCK1_addr+512);
		EraseSector(BLOCK2_addr);
		EraseSector(BLOCK2_addr+512);
		EraseSector(BLOCK3_addr);
		EraseSector(BLOCK3_addr+512);
		EraseSector(BLOCK4_addr);
		EraseSector(BLOCK4_addr+512);
	PtDec[0]=0;
	PtDec[1]=0xff;
	PtDec[2]=0;
	PtDec[3]=0xff;
	WriteRemainDec(PtDec);
	WDT_Restart();
		g_plusdp=0;////////////////////////////////////////////////////////////////////////////////////////////////////////20230814
		PtDecDp2[0]=0;
	  PtDecDp2[1]=0;
		PtDecDp2[2]=0xff;
	  PtDecDp2[3]=0xff;
	WriteRemainDecDp2(PtDecDp2);
	WDT_Restart();
	CalCrcForPage(PtMEM);
	WriteMem_3BLOCK(PtMEM);
		WDT_Restart();
	ReadCardErrNo=0;
}
unsigned char ClearCardPro(unsigned char *ptcard)
{
	unsigned char ret;
//	unsigned char locktime;
	if(PtMEM[MA_LOCKTIME]==0x80)return(CARDSTAT_LOCK);
	if(ptcard[0]==CARDTYPE_USERCLEAR)
	{
		if(CheckFunCardCode(ptcard)==ERROR)return(CARDSTAT_NMBERR);
		if(IsTestMode()==TRUE)
		ClearPtMEM(PtMEM,1);
		else
		ClearPtMEM(PtMEM,0);
	}
		
#ifndef __ISOLDCOP__
	#ifdef __ISJIUGANG
		else
		{
			if(ptcard[0X0F]!=0X59)return(CARDSTAT_CODEERR);
			ClearPtMEM(PtMEM,1);
		}	
	#else
		#ifdef __ISSANLONG__
			else
			{
				if(ptcard[0X0F]!=0X5a)return(CARDSTAT_CODEERR);
				ClearPtMEM(PtMEM,1);
			}		
		#else
			else
			{
				if(ptcard[0X0F]!=0X48)return(CARDSTAT_CODEERR);
				ClearPtMEM(PtMEM,1);
			}
		#endif
	#endif
#endif
	ret=CheckPsw();
	if(ret!=CARDSTAT_OK)return(ret);
	RealClearCardPro();
	return(CARDSTAT_OK);
}
unsigned char ClearCard(unsigned char *ptcard)
{
	unsigned char ret;
	ret=ClearCardPro(ptcard);
	if(ret==CARDSTAT_OK)
	{

	  flag_FirstPowerSupply=0;//清除存储错误标识。
		Lcdstate=LCD_CLEARCARD;
		Beep_State=BEEPOPEN;
		
	}
	else
	{
		ReadCardErrNo=ret;
    Lcdstate=LCD_CLEARCARDERR;
	}
	Sle4442_Card_State=Sle4442WAIT; 
	relaystate=RELAYSTATE_IDLE;
	return(ret);
}


unsigned char CheckCardPro(void)
{
//	unsigned char ret;
	unsigned char p[16];
	int32_t re;
	re=GetRemain();
	ClearP(p,16);
	p[CC_USER]=PtMEM[MA_USER];
	p[CC_USER+1]=PtMEM[MA_USER+1];	
	p[CC_PULSECONSTANT]=PtMEM[MA_LOCKTIME];
	p[CC_DEPT]=PtMEM[MA_DEPT];
	p[CC_BUYCOUNT]=(unsigned char)(PtMEM[MA_BUYCOUNT]+1);
	p[CC_DISALARM]=PtMEM[MA_SLALARM];
	p[CC_ALARM]=PtMEM[MA_ALARM];
	p[CC_OWN]=PtMEM[MA_OWN];
	p[CC_TOTALBUY]=PtMEM[MA_BUY+1];
	p[CC_TOTALBUY+1]=PtMEM[MA_BUY+2];
	p[CC_POWER]=PtMEM[MA_POWER];
	p[CC_STAT]=PtMEM[MA_ALARMSTAT];
	
	if(re<0)
	{
		re=-re;
		re=re/10;
		p[CC_REMAIN]=0;
		p[CC_REMAIN+1]=0;
		p[CC_NEGATIVEVAL]=(unsigned char)(re>>8);
		p[CC_NEGATIVEVAL+1]=(unsigned char)(re&0xff);
	}
	else
	{
		re=re/10;
		p[CC_REMAIN]=(unsigned char)(re>>8);
		p[CC_REMAIN+1]=(unsigned char)(re&0xff);	
		p[CC_NEGATIVEVAL]=0;
		p[CC_NEGATIVEVAL+1]=0;
	}
	return(Card_WriteMainMem(p,CARDBLOCK_WRITE,16));
	
}
unsigned char CheckCard(unsigned char *ptcard)
{
	unsigned char ret;
	ret=CheckPsw();
	if(ret==CARDSTAT_OK)
	{
		ret=CheckCardPro();
		if(ret==CARDSTAT_OK)
		{		
			Lcdstate=LCD_CHECKCARD;
			Beep_State=BEEPOPEN;
		}
		else
		{
		  ReadCardErrNo=ret;
      Lcdstate=LCD_CHECKCARDERR;
		
		}		
	}
	else
	{
		ReadCardErrNo=ret;
    Lcdstate=LCD_CHECKCARDERR;
	}
	Sle4442_Card_State=Sle4442WAIT; 
	relaystate=RELAYSTATE_IDLE;
	return(ret);
} 

unsigned char ChangeCardPro(unsigned char *ptcard)
{
	unsigned char ret;
	unsigned char locktime;
	int32_t rm;
	locktime=PtMEM[MA_LOCKTIME];
	if(PtMEM[MA_LOCKTIME]==0x80)return(CARDSTAT_LOCK);	
	if(CheckFunCardCode(ptcard)==ERROR)return(CARDSTAT_NMBERR);
	ret=CheckPsw();
	if(ret!=CARDSTAT_OK)return(ret);
	Card_ReadMainMem(ptcard,0X20,17);
	if((IsTestMode()==TRUE)||(IsClearMode()==TRUE))	
	{
		if(ptcard[16]!=(unsigned char)(~CalPtCrc(ptcard,16)))return(CARDSTAT_CODEERR);
		PtCopy(ptcard,PtMEM,0,13);	  
		PtMEM[MA_LOCKTIME]=ptcard[13];
		PtMEM[MA_TN]=ptcard[14];
		PtDec[0]=ptcard[15];
		PtDec[1]=~(PtDec[0]);	
		rm=GetRemain();
		Write_TotalPtmem(rm);
		WriteRemainDec(PtDec);	
		WDT_Restart();
		CalCrcForPage(PtMEM);
		WriteMem_3BLOCK(PtMEM);	
		WDT_Restart();
		ClearP(ptcard,17);
		ret=Card_WriteMainMem(ptcard,0x20,17);
	}
	else
	{
		if(IsPtAllEqu(ptcard,17,0x00)==FALSE)return(CARDSTAT_ILLEGAL);
		PtCopy(PtMEM,ptcard,0,13);
		ptcard[13]=PtMEM[MA_LOCKTIME];
		ptcard[14]=PtMEM[MA_TN];
		ptcard[15]=PtDec[0];
		ptcard[16]=(unsigned char)(~CalPtCrc(ptcard,16));
		ret=Card_WriteMainMem(ptcard,0x20,17);
		if(ret==CARDSTAT_OK)
		{
			locktime=PtMEM[MA_LOCKTIME];
			Flag_POver=0;
			WDT_Restart();
  		ClearPtMEM(PtMEM,1);
			/*
		EraseSector(BLOCK0_addr);
		EraseSector(BLOCK1_addr);
		EraseSector(BLOCK2_addr);
		EraseSector(BLOCK3_addr);
		EraseSector(BLOCK4_addr);
			PtDec[0]=0;
			PtDec[1]=0xff;
			WriteRemainDec(PtDec);
			WDT_Restart();
			
			PtMEM[MA_LOCKTIME]=locktime;	
			CalCrcForPage(PtMEM);
			WriteMem_3BLOCK(PtMEM);		
     WDT_Restart();	
*/
	WDT_Restart();
		EraseSector(BLOCK0_addr);
		EraseSector(BLOCK0_addr+512);
		EraseSector(BLOCK1_addr);
			EraseSector(BLOCK1_addr+512);
		EraseSector(BLOCK2_addr);
			EraseSector(BLOCK2_addr+512);
		EraseSector(BLOCK3_addr);
			EraseSector(BLOCK3_addr+512);
		EraseSector(BLOCK4_addr);
			EraseSector(BLOCK4_addr+512);
	PtDec[0]=0;
	PtDec[1]=0xff;
	WriteRemainDec(PtDec);
	WDT_Restart();
	
		g_plusdp=0;////////////////////////////////////////////////////////////////////////////////////////////////////////20230814
		PtDecDp2[0]=0;
	  PtDecDp2[1]=0;
		PtDecDp2[2]=0xff;
	  PtDecDp2[3]=0xff;
	WriteRemainDecDp2(PtDecDp2);
	WDT_Restart();
	
	CalCrcForPage(PtMEM);
	WriteMem_3BLOCK(PtMEM);
	WDT_Restart();			
		}
	}
	return(ret);
}
unsigned char ChangeCard(unsigned char *ptcard)
{
	unsigned char ret;
	ret=ChangeCardPro(ptcard);
	if(ret==CARDSTAT_OK)
	{
			Lcdstate=LCD_CHANGCARD;
		  Beep_State=BEEPOPEN;
	}
	else
	{
		ReadCardErrNo=ret;
    Lcdstate=LCD_CHANGCARDERR;
	}
	Sle4442_Card_State=Sle4442WAIT; 
	relaystate=RELAYSTATE_IDLE;
	return(ret);	
}

unsigned char RelayTestCardPro(unsigned char *ptcard)
{
	unsigned char ret;
	if(CheckFunCardCode(ptcard)==ERROR)return(CARDSTAT_NMBERR);
	ret=CheckPsw();
	if(ret!=CARDSTAT_OK)return(ret);
	return(CARDSTAT_OK);
}
unsigned char RelayTestCard(unsigned char *ptcard)
{
	unsigned char ret;
	ret=RelayTestCardPro(ptcard);
	if(ret==CARDSTAT_OK)
	{
		
			  relaystate=RELAYSTATE_TEST;			  
		    Lcdstate=LCD_JDQCARD;
		    BeepOn();
  }
	else
	{
	   		ReadCardErrNo=ret;
        Lcdstate=LCD_JDQCARDERR;
	}
 Sle4442_Card_State=Sle4442WAIT; 
	return(ret);
}
unsigned char OwnCardPro(unsigned char *ptcard)
{
	unsigned char ret;
	if(PtMEM[MA_LOCKTIME]==0x80)return(CARDSTAT_LOCK);
	if(CheckFunCardCode(ptcard)==ERROR)return(CARDSTAT_NMBERR);
	ret=CheckPsw();
	if(ret!=CARDSTAT_OK)return(ret);
	
	if(((PtMEM[MA_ALARMSTAT]&ASMASK_USERCARD)==0))return(CARDSTAT_ILLEGAL);//从来没有开户（刷过用户卡）则赊欠卡不能用
	
//	if(((PtMEM[MA_ALARMSTAT]&ASMASK_USERCARD)!=0)&&(IsClearMode()==TRUE))//开户后，电表清零
//	{
//		if((PtMEM[MA_ALARMSTAT]&ASMASK_TESTCOUNT)>=TESTCOUNT)return(CARDSTAT_BUYCOUNTERR);
//		PtMEM[MA_ALARMSTAT]++;
//	}	
  	if(ptcard[CF_PARA]>0x7f)
	{
	   return(CARDSTAT_ILLEGAL);
	}
	
	if(((PtMEM[MA_OWN]&0X80)!=0)&&((PtMEM[MA_OWN]&0X7F)!=0))return(CARDSTAT_ILLEGAL);
	if(IsTestMode()==TRUE)
	{
		ClearPtMEM(PtMEM,1);		
		Remain=0;
		PtDec[0]=0;
		PtDec[1]=0xff;
		PtDec[2]=0;
		PtDec[3]=0xff;		
		WriteRemainDec(PtDec);
	}
	PtMEM[MA_OWN]=ptcard[CF_PARA];
	if(PtMEM[MA_OWN]==0X80)PtMEM[MA_OWN]=0;
	WDT_Restart();
	CalCrcForPage(PtMEM);
	WriteMem_3BLOCK(PtMEM);
	WDT_Restart();
	return(CARDSTAT_OK);	
}
unsigned char OwnCard(unsigned char *ptcard)
{
	unsigned char ret;
	ret=OwnCardPro(ptcard);
	if(ret==CARDSTAT_OK)
	{
		Lcdstate=LCD_OWN;
		Beep_State=BEEPOPEN;
		
	}
	else
	{
        ReadCardErrNo=ret;
        Lcdstate=LCD_OWNCARDERR;
	}
	Sle4442_Card_State=Sle4442WAIT; 
	relaystate=RELAYSTATE_IDLE;
	return(ret);
	
}
unsigned char LockCardPro(unsigned char *ptcard)
{
	unsigned char ret;
	if(CheckFunCardCode(ptcard)==ERROR)return(CARDSTAT_NMBERR);
	ret=CheckPsw();
	if(ret!=CARDSTAT_OK)return(ret);
	if(ptcard[CF_PARA+1]==0)return(CARDSTAT_ILLEGAL);
	ptcard[CF_PARA+1]--;
	ret=Card_WriteMainMem(ptcard,CARDBLOCK_READ,16);
	if(ret!=CARDSTAT_OK)return(ret);
	PtMEM[MA_LOCKTIME]=ptcard[CF_PARA];
	WDT_Restart();
	CalCrcForPage(PtMEM);
	WriteMem_3BLOCK(PtMEM);
	WDT_Restart();
	return(CARDSTAT_OK);
}
unsigned char LockCard(unsigned char *ptcard)
{
		unsigned char ret;
	ret=LockCardPro(ptcard);
	if(ret==CARDSTAT_OK)
	{
	 
		Lcdstate=LCD_CHECK;
		Beep_State=BEEPOPEN;
	}
	else
	{
	      ReadCardErrNo=ret;
        Lcdstate=LCD_LOCKCARDERR;

	}
	Sle4442_Card_State=Sle4442WAIT; 
	relaystate=RELAYSTATE_IDLE;
	 return(ret);
} 
unsigned char CloseCardPro(unsigned char *ptcard)
{
	unsigned char ret;
	if(PtMEM[MA_LOCKTIME]==0x80)return(CARDSTAT_LOCK);	
	if(CheckFunCardCode(ptcard)==ERROR)return(CARDSTAT_NMBERR);
	ret=CheckPsw();
	if(ret!=CARDSTAT_OK)return(ret);
	if(Pt2ToInt(ptcard+0x04)!=Pt2ToInt(PtMEM+MA_USER))return(CARDSTAT_NMBERR);
	Card_ReadMainMem(ptcard,0X20,17);
	if((IsTestMode()==TRUE)||(IsClearMode()==TRUE))return(CARDSTAT_ILLEGAL);
	if(IsPtAllEqu(ptcard,17,0x00)==FALSE)return(CARDSTAT_CODEERR);
	
	PtCopy(PtMEM,ptcard,0,13);
	ptcard[13]=PtMEM[MA_LOCKTIME];
	ptcard[14]=PtMEM[MA_TN];
	ptcard[15]=PtDec[0];
	ptcard[16]=(unsigned char)(~CalPtCrc(ptcard,16));
	ret=Card_WriteMainMem(ptcard,0x20,17);
	if(ret!=CARDSTAT_OK)return(ret);
	
	ret=PtMEM[MA_LOCKTIME];
	ClearPtMEM(PtMEM,1);
	PtMEM[MA_LOCKTIME]=ret;
//	Pover_Timer=0;
	Flag_POver=0;
	WriteRemainDec(PtDec);
	WDT_Restart();
	CalCrcForPage(PtMEM);
	WriteMem_3BLOCK(PtMEM);
	WDT_Restart();
	
	return(CARDSTAT_OK);
}
unsigned char CloseCard(unsigned char *ptcard)
{
	unsigned char ret;
	ret=CloseCardPro(ptcard);
	if(ret==CARDSTAT_OK)
	{
	 
		  Lcdstate=LCD_CLOSECARD;
		  Beep_State=BEEPOPEN;
	}
	else
	{
	      ReadCardErrNo=ret;
        Lcdstate=LCD_CLOSECARDERR;

	}
	Sle4442_Card_State=Sle4442WAIT; 
	relaystate=RELAYSTATE_IDLE;
	return(ret);
}
unsigned char ForceCardPro(unsigned char *ptcard)
{
	unsigned char ret;
	if(PtMEM[MA_LOCKTIME]==0x80)return(CARDSTAT_LOCK);	
	if(CheckFunCardCode(ptcard)==ERROR)return(CARDSTAT_NMBERR);
	ret=CheckPsw();
	if(ret!=CARDSTAT_OK)return(ret);
	WriteForce(ptcard[CF_PARA]);
	return(CARDSTAT_OK);	
}
unsigned char ForceCard(unsigned char *ptcard)
{
	unsigned char ret;
	ret=ForceCardPro(ptcard);
	if(ret==CARDSTAT_OK)
	{
		Beep_State=BEEPOPEN;
	}
	else
	{
     	  ReadCardErrNo=ret;
        Lcdstate=LCD_FORCECARDERR;
	}
	Sle4442_Card_State=Sle4442WAIT; 
	relaystate=RELAYSTATE_IDLE;
	return(ret);
}
unsigned char Sle4442_Detect()
{
	if(SW_IN_V==0)
	{
	  return  0;
	}
	else
	{
	  return  1;
	
	}
}
void Sle4442_DetectDeal(void)
{
	unsigned char flag=0;
	static unsigned char detect_4mscount;
	if(Sle4442_Card_State!=Sle4442IDLE) NVIC_SystemReset();
	detect_4mscount++;
	if(detect_4mscount<40) {Sle4442_Card_State=Sle4442IDLE;return;}//160ms处理一次卡检测
	detect_4mscount=0;
	CARD_POWER_0;
	flag_InsertingCard=0;
	flag=Sle4442_Detect();
	if(flag){	Sle4442_Card_State=Sle4442XIAODOUSTA;}
	else    {	Sle4442_Card_State=Sle4442IDLE;}



}
void Sle4442XiaoDouDeal(void)
{
	unsigned char flag;
	static unsigned char detect_4mscount;
	if(Sle4442_Card_State!=Sle4442XIAODOUSTA) NVIC_SystemReset();
	detect_4mscount++;
	if(detect_4mscount>15)
	{
		detect_4mscount=0;
		flag=Sle4442_Detect();
		if(flag){	Sle4442_Card_State=Sle4442READ;flag_InsertingCard=1;Light_State=LIGHTOPEN;}
		else    {	Sle4442_Card_State=Sle4442IDLE;flag_InsertingCard=0;}
	}

}
void ReadSle4442(void)
{
  	unsigned char ptcard[20];
	  unsigned char ret,i;
	  if(Sle4442_Card_State!=Sle4442READ) NVIC_SystemReset();
	  CARD_POWER_1;
	  ReadCardErrNo=0;
		Lcd_ClearAll();
	  ReadMem_3BLOCK(PtMEM);
	  Delay10Us();
	  ret=Card_ReadMainMem(ptcard,CARDBLOCK_READ,16);
	  if(ret!=CARDSTAT_OK)
	  {
		  Sle4442_Card_State=Sle4442WAIT;
			ReadCardErrNo=ret;
			Lcdstate=LCD_CARDERR;
			CARD_POWER_0;
			
			return;
	  }
		WDT_Restart();

	  if((IsPtAllEqu(ptcard,16,0xff)==TRUE)||(IsPtAllEqu(ptcard,16,0)==TRUE))
	 {
		 Sle4442_Card_State=Sle4442WAIT;
		 Lcdstate=LCD_UNKNOWCARDERR;
		 CARD_POWER_0;
		 return;
	 }

		for(i=0;i<CARD_COUNT;i++)
		{
		
		  Ptcard_Date[i]=ptcard[i];
		}
		if(Ptcard_Date[0]==0x01)
		{
	    Sle4442card_type=(Ptcard_Date[0]<<4)|(Ptcard_Date[1]);
			if((Sle4442card_type<CARDTYPE2_OWN)||(Sle4442card_type>CARDTYPE2_FORCE))
			{
			       Sle4442_Card_State=Sle4442WAIT;
			   		 Lcdstate=LCD_UNKNOWCARDERR;
		         CARD_POWER_0;
		         return;
			}
		}
		else
		{
		
		  Sle4442card_type=Ptcard_Date[0];
		
		}
    Sle4442_Card_State=Sle4442FENXI;

}
void FenXiSle4442Card()
{	
	  if(Sle4442_Card_State!=Sle4442FENXI) NVIC_SystemReset();
    if(flag_FirstPowerSupply==1)                  //显示存储错误，只识别高清卡
		{
		   if(Sle4442card_type!=CARDTYPE_SUPERCLEAR)
			 {
			     CARD_POWER_0;
				   Lcdstate=LCD_MEMERR;
				   Sle4442_Card_State=Sle4442WAIT;
				   return;		 
			 }		
		}
	

		switch(Sle4442card_type)
		{
			case CARDTYPE_TEST:            TestCard(Ptcard_Date);      break;//调试卡
			case CARDTYPE_SUPERCLEAR:      ClearCard(Ptcard_Date);     break;//高级清零卡
			case CARDTYPE_USERCLEAR:       ClearCard(Ptcard_Date);     break;//用户清零卡
			case CARDTYPE_CHECK:           CheckCard(Ptcard_Date);     break;//检测卡
			case CARDTYPE2_OWN:            OwnCard(Ptcard_Date);       break;//赊欠设置卡
			case CARDTYPE2_LOCK:           LockCard(Ptcard_Date);      break;//锁表卡                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                         rdFenXi();break;//设置锁表卡
			case CARDTYPE2_RELAYTEST:      RelayTestCard(Ptcard_Date); break;//继电器测试卡 
			case CARDTYPE2_CHANGECARD:     ChangeCard(Ptcard_Date);    break;//换表卡	
			case CARDTYPE2_CLOSEACCOUNT:   CloseCard(Ptcard_Date);     break;//销户卡	
			case CARDTYPE2_FORCE:          ForceCard(Ptcard_Date);     break;//强制通断电卡	
			default:                       UserCard(Ptcard_Date);      break;//用户卡	
			
		}
		Sle4442_Card_State=Sle4442WAIT;
    discnt=0;//显示时间延长
		discnt1=0;
		screen=0;		
		Total=GetTE();
		Remain=GetRemain();
		CloseAlarm();

}

void WaitSle4442CarddDealOk()
{
	unsigned char flag;
	static unsigned char waitcnt4ms=0;
//	static unsigned char waitcnt4ms=0,waitcnt160ms=0;
//	static unsigned char detect_count;
	if(Sle4442_Card_State!=Sle4442WAIT)  NVIC_SystemReset();
	waitcnt4ms++;
	if(waitcnt4ms<40) return;
	waitcnt4ms=0;
//	waitcnt160ms++;
	flag=Sle4442_Detect();
	if(flag)//卡仍然存在
	{
		Sle4442_Card_State=Sle4442WAIT;
		CARD_POWER_0;
		WDT_Restart();
//		if(waitcnt160ms>75)
//		{
//			 waitcnt160ms=0;
//			 flag_drawcard=1;		  	
//			 CalCrcForPage(PtMEM);
//	     WriteMem_3BLOCK(PtMEM);
//	     WDT_Restart();
//		
////		  NVIC_SystemReset();;//超过12s复位
//		}


		
	}
	else//卡拿掉
	{
//		  flag_drawcard=0;	
//			waitcnt160ms=0;
		  flag_InsertingCard=0;
		  CARD_POWER_0;
			Sle4442_Card_State=Sle4442IDLE;
	}

}
void KaSle4442Process(void)
{
	switch(Sle4442_Card_State)
	{
		case Sle4442IDLE:        Sle4442_DetectDeal();      break;
		case Sle4442XIAODOUSTA:  Sle4442XiaoDouDeal();      break;
		case Sle4442READ:        ReadSle4442();             break;//读取4442卡
		case Sle4442FENXI:       FenXiSle4442Card();        break;//分析4442卡，分类处理
		case Sle4442WAIT:        WaitSle4442CarddDealOk();  break;
		default:                 NVIC_SystemReset();        break;
	}
}



