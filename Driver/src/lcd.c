/***********************************************************************************************************************
* Copyright (C) All rights reserved.
***********************************************************************************************************************/

/***********************************************************************************************************************
* @file    lcd.c
* @brief   This file implements device driver for LCD module.
* @version 1.0.0
* @date    2022/8/24
***********************************************************************************************************************/

/***********************************************************************************************************************
Includes
***********************************************************************************************************************/
#include "main.h"

/* Start user code for include. Do not edit comment generated here */
/* End user code. Do not edit comment generated here */

/***********************************************************************************************************************
Macro definitions 
***********************************************************************************************************************/
#define IN_RES      (0x00U) /* Internal resistance division method */
#define IN_BOOST    (0x40U) /* internal voltage boosting method */
#define CAP_SPLT    (0x80U) /* capacitor split method */
#define EXT_RES     (0xC0U) /* external resistance division method */

#define LCD_MODE_SEL (CAP_SPLT)

#define LCD_VOLTAGE_WAITTIME              (0x8000U)
extern uint8_t dig_table[];
extern uint16_t g_plusdp;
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
* Function Name: LCD_Init
* Description  : This function initializes the LCD module.
* Arguments    : None
* Return Value : None
***********************************************************************************************************************/
uint8_t seg0_port_table[]=
{
	0,0,0,0,0,2,2,1,
};
uint8_t seg0_pin_table[]=
{
	9,10,11,12,7,4,5,0,
};
uint8_t seg1_port_table[]=
{
	0,0,0,0,1,1,1,1,1,1,1,1, 2,2,2,2,
};
uint8_t seg1_pin_table[]=
{
	0,0,0,0,1,2,10,11,12,13,14,15,6,7,8,9,
};
uint8_t seg2_port_table[]=
{
	0,3,3,0,2,2,2,3,0,0,0,0, 0,0,0,0,
};
uint8_t seg2_pin_table[]=
{
	8,6,7,15,10,11,12,2,0,0,0,0,0,0,0,0,
};
uint8_t seg3_port_table[]=
{
	0,0,0,0,0,0,0,0,0,0,
};
uint8_t seg3_pin_table[]=
{
	0,0,0,0,0,0,0,0,0,0,
};


void LCD_Init(LCD_InitTypeDef* pLCDInit)
{
		uint8_t i;
	
    LCD->LCDM1 = 0x00;    /* disable LCD clock operation */
    LCD->LCDM0 = pLCDInit->waveform | pLCDInit->displaymode;
	
	  LCD->LCDM0 |= pLCDInit->mode;
	
    //LCD->LCDM0 |= _40_LCD_VOLTAGE_MODE_INTERNAL;
	
    /* Set CAPL and CAPH pins */
    PPORGA->ISCLCD &= (uint8_t)~_01_LCD_CAPLH_BUFFER_VALID;

    PPORGA->SEGEN0 = pLCDInit->segen0;
    PPORGA->SEGEN1 = pLCDInit->segen1;
    PPORGA->SEGEN2 = pLCDInit->segen2;
    PPORGA->SEGEN3 = pLCDInit->segen3;

    LCD->LCDM1 |= pLCDInit->pattern;
    LCD->LCDC0 = pLCDInit->clocksource;
		
		if(_40_LCD_VOLTAGE_MODE_INTERNAL==pLCDInit->mode)
		{
			LCD->VLCD = pLCDInit->boostvoltage;
			LCD_Voltage_On();
		}
		else if(_80_LCD_VOLTAGE_MODE_CAPACITOR==pLCDInit->mode)
		{
			LCD_Voltage_On();
		}
		else
		{
			LCD->LCDM1 |= LCD_LCDM1_SCOC_Msk;
		}
		
		//define LCD COM/SEG pin
		
		for(i=0;i<8;i++)
		{
			if(pLCDInit->segen0&(1<<i))
			{
				*((volatile uint16_t*)(&PORT->PMCA + seg0_port_table[i])) &= ~(1<<seg0_pin_table[i]);
				*((volatile uint16_t*)(&PORT->PCLRA + seg0_port_table[i])) = (1<<seg0_pin_table[i]);
			}
		}
		for(i=0;i<16;i++)
		{
			if(pLCDInit->segen1&(1<<i))
			{
				*((volatile uint16_t*)(&PORT->PMCA + seg1_port_table[i])) &= ~(1<<seg1_pin_table[i]);
				*((volatile uint16_t*)(&PORT->PCLRA + seg1_port_table[i])) = (1<<seg1_pin_table[i]);
			}
		}
		for(i=0;i<16;i++)
		{
			if(pLCDInit->segen2&(1<<i))
			{
				*((volatile uint16_t*)(&PORT->PMCA + seg2_port_table[i])) &= ~(1<<seg2_pin_table[i]);
				*((volatile uint16_t*)(&PORT->PCLRA + seg2_port_table[i])) = (1<<seg2_pin_table[i]);
			}
		}
		for(i=0;i<10;i++)
		{
			if(pLCDInit->segen3&(1<<i))
			{
				*((volatile uint16_t*)(&PORT->PMCA + seg3_port_table[i])) &= ~(1<<seg3_pin_table[i]);
				*((volatile uint16_t*)(&PORT->PCLRA + seg3_port_table[i])) = (1<<seg3_pin_table[i]);
			}
		}
		
}
/***********************************************************************************************************************
* Function Name: R_LCD_Start
* Description  : This function enables the LCD display.
* Arguments    : None
* Return Value : None
***********************************************************************************************************************/
void LCD_Start(void)
{
    LCD->LCDM1 |= LCD_LCDM1_LCDON_Msk;    /* Enable LCD clock operation */
}
/***********************************************************************************************************************
* Function Name: R_LCD_Stop
* Description  : This function disables the LCD display.
* Arguments    : None
* Return Value : None
***********************************************************************************************************************/
void LCD_Stop(void)
{
    LCD->LCDM1 &= ~LCD_LCDM1_LCDON_Msk;    /* disable LCD clock operation */
}
/***********************************************************************************************************************
* Function Name: R_LCD_Voltage_On
* Description  : This function enables voltage boost circuit or capacitor split circuit.
* Arguments    : None
* Return Value : None
***********************************************************************************************************************/
void LCD_Voltage_On(void)
{
    volatile uint32_t wt_count;

    LCD->LCDM1 |= LCD_LCDM1_VLCON_Msk;

    /* Change the waiting time according to the system */
    for(wt_count = 0U; wt_count <= LCD_VOLTAGE_WAITTIME; wt_count++)
    {
        __NOP();
    }

    LCD->LCDM1 |= LCD_LCDM1_SCOC_Msk;
}
/***********************************************************************************************************************
* Function Name: R_LCD_Voltage_Off
* Description  : This function disables voltage boost circuit or capacitor split circuit.
* Arguments    : None
* Return Value : None
***********************************************************************************************************************/
void LCD_Voltage_Off(void)
{
    LCD->LCDM1 &= ~(LCD_LCDM1_SCOC_Msk + LCD_LCDM1_VLCON_Msk);
    LCD->LCDM0 |= (uint8_t)~_C0_LCD_VOLTAGE_MODE_EXTERNAL;
}
#define  DP6_1  GPIO_WriteBit(GPIO_Pin_A22, 1)
#define  DP6_0  GPIO_WriteBit(GPIO_Pin_A22, 0)

#define  discnlongtime    20  //此处加大会增加屏幕切换时间
#define  discntime        12

unsigned char Lcdstate=0;
unsigned char discnt=0;//显示时间延长
unsigned char discnt1=0;
unsigned char screen=0;//显示内容切换；
extern unsigned char PtMEM[];
extern unsigned char Ptcard_Date[];
extern int32_t Remain;//带符号的剩余电量
extern uint32_t Total;//无符号的总用电量
extern uint16_t  Power;
extern uint16_t PowerValue;
extern volatile uint16_t PlusCount;
extern unsigned char ReadCardErrNo;
extern unsigned char relaystate;//继电器状态
extern unsigned char JDQSTATE;
extern unsigned char flag_disstate;
extern unsigned char flag_FirstPowerSupply;
extern unsigned char PtDec[4];



/*
const uint16_t LCD7Code[] = 
{
    0x070d,           //0
    0x0600,           //1
    0x030E,           //2
    0x070A,           //3
    0x0603,						//4
    0x050B,						//5
    0x050F,    				//6
    0x0700,           //7
    0x070F,           //8 
    0x070B,           //9
	  0x0000,           //消隐
	  0x0707,           //A
	  0x040F,           //B
	  0x010D,           //C
	  0x060E,           //D
	  0x010F,           //E
	  0x0107,           //F
	  0x0607,           //H
	  0x060C,           //J
	  0x000D,           //L
	  0x0705,           //N
		0x040E,           //O
		0x0307,           //P
		0x0703,           //Q
		0x0006,           //R
		0x050B,						//S
		0x000F,						//T
		0x060D,						//U
		0x060B,						//Y
		0x0002						//-
};
*/

void delaylcd(unsigned int n)
{
	while(n--);
}


void Lcd_WriteAll(void)
{   
     LCD->SEG38 = 0x0f;
		 LCD->SEG37 = 0x0f;
		 LCD->SEG36 = 0x0f;
		 LCD->SEG35 = 0x0f;
		 LCD->SEG34 = 0x0f;
		 LCD->SEG33 = 0x0f;
		 LCD->SEG32 = 0x0f; 
		 LCD->SEG16 = 0x0f;
		 LCD->SEG15 = 0x0f;
		 LCD->SEG14 = 0x0f;
		 LCD->SEG13 = 0x0f;
		 LCD->SEG12 = 0x0f;
		 LCD->SEG11 = 0x0f;
		 LCD->SEG10 = 0x0f;
 		 LCD->SEG9 = 0x0f;
 		 LCD->SEG8 = 0x0f;
 		 LCD->SEG7 = 0x0f;
 		 LCD->SEG6 = 0x0f;
 		 LCD->SEG5 = 0x0f;
 		 LCD->SEG4 = 0x0f;
		 LCD->SEG3 = 0x0f;
 		 LCD->SEG2 = 0x0f;
 		 LCD->SEG1 = 0x0f;
 		 LCD->SEG0 = 0x0f;
		 /*
      LCD_PixelWriteHalfWord(LCD_Pixel_LCDD0, LCD_HalfWord_0, 0x0f0f);
	    LCD_PixelWriteHalfWord(LCD_Pixel_LCDD0, LCD_HalfWord_1, 0x0f0f);
	    LCD_PixelWriteHalfWord(LCD_Pixel_LCDD1, LCD_HalfWord_0, 0x0f0f);
	    LCD_PixelWriteHalfWord(LCD_Pixel_LCDD1, LCD_HalfWord_1, 0x0f0f);
	    LCD_PixelWriteHalfWord(LCD_Pixel_LCDD2, LCD_HalfWord_0, 0x0f0f);
	    LCD_PixelWriteHalfWord(LCD_Pixel_LCDD2, LCD_HalfWord_1, 0x0f0f);
			*/
}
void Lcd_ClearAll(void)
{   
	   LCD->SEG38 = 0x00;
		 LCD->SEG37 = 0x00;
		 LCD->SEG36 = 0x00;
		 LCD->SEG35 = 0x00;
		 LCD->SEG34 = 0x00;
		 LCD->SEG33 = 0x00;
		 LCD->SEG32 = 0x00; 
		 LCD->SEG16 = 0x00;
		 LCD->SEG15 = 0x00;
		 LCD->SEG14 = 0x00;
		 LCD->SEG13 = 0x00;
		 LCD->SEG12 = 0x00;
		 LCD->SEG11 = 0x00;
		 LCD->SEG10 = 0x00;
 		 LCD->SEG9 = 0x00;
 		 LCD->SEG8 = 0x00;
 		 LCD->SEG7 = 0x00;
 		 LCD->SEG6 = 0x00;
 		 LCD->SEG5 = 0x00;
 		 LCD->SEG4 = 0x00;
		 LCD->SEG3= 0x00;
 		 LCD->SEG2 = 0x00;
 		 LCD->SEG1 = 0x00;
 		 LCD->SEG0 = 0x00;
    /*
      LCD_PixelWriteHalfWord(LCD_Pixel_LCDD0, LCD_HalfWord_0, 0x0000);
	    LCD_PixelWriteHalfWord(LCD_Pixel_LCDD0, LCD_HalfWord_1, 0x0000);
	    LCD_PixelWriteHalfWord(LCD_Pixel_LCDD1, LCD_HalfWord_0, 0x0000);
	    LCD_PixelWriteHalfWord(LCD_Pixel_LCDD1, LCD_HalfWord_1, 0x0000);
	    LCD_PixelWriteHalfWord(LCD_Pixel_LCDD2, LCD_HalfWord_0, 0x0000);
	    LCD_PixelWriteHalfWord(LCD_Pixel_LCDD2, LCD_HalfWord_1, 0x0000);
	*/
}
void Lcd_Dis1Digit(uint8_t pos,uint8_t dig,uint8_t dp)
{
	
	 if(dp==1)
	 {
	    	switch(pos)
			 {
				 case 1:	LCD_PixelWriteHalfWord(1, LCD_HalfWord_0, dig_table[dig]);break;
				 case 2:	LCD_PixelWriteHalfWord(2, LCD_HalfWord_1, dig_table[dig]);break;
				 case 3:	LCD_PixelWriteHalfWord(3, LCD_HalfWord_0, dig_table[dig]);break;
				 case 4:	LCD_PixelWriteHalfWord(4, LCD_HalfWord_1, dig_table[dig]);break;
				 case 5:	LCD_PixelWriteHalfWord(5, LCD_HalfWord_0, dig_table[dig]);break;
				 case 6:	LCD_PixelWriteHalfWord(6, LCD_HalfWord_1, dig_table[dig]);break;
				 case 7:	LCD_PixelWriteHalfWord(7, LCD_HalfWord_0, dig_table[dig]);break;
				 case 8:	LCD_PixelWriteHalfWord(8, LCD_HalfWord_1, dig_table[dig]);break;
				 default: break;	 
			 }

	 
	 }
	 else
	 {
			switch(pos)
			 {
				 case 1:	LCD_PixelWriteHalfWord(1, LCD_HalfWord_0, dig_table[dig]);break;
				 case 2:	LCD_PixelWriteHalfWord(2, LCD_HalfWord_1, dig_table[dig]);break;
				 case 3:	LCD_PixelWriteHalfWord(3, LCD_HalfWord_0, dig_table[dig]);break;
				 case 4:	LCD_PixelWriteHalfWord(4, LCD_HalfWord_1, dig_table[dig]);break;
				 case 5:	LCD_PixelWriteHalfWord(5, LCD_HalfWord_0, dig_table[dig]);break;
				 case 6:	LCD_PixelWriteHalfWord(6, LCD_HalfWord_1, dig_table[dig]);break;
         case 7:	LCD_PixelWriteHalfWord(7, LCD_HalfWord_0, dig_table[dig]);break;
				 case 8:	LCD_PixelWriteHalfWord(8, LCD_HalfWord_1, dig_table[dig]);break;
				 default: break;	 
			 }
	 }
}
void Lcd_DisByte(uint8_t pos,uint8_t byt)
{
		uint8_t temp_h,temp_l;
	  uint16_t  led[2];
	  temp_h=byt>>4;
	  temp_l=byt&0x0f;
	  if(temp_h>=10)
		{
		 led[0]=dig_table[(byt>>4)+1];		
		}
		else
		{
		  led[0]=dig_table[byt>>4];
		}
	   if(temp_l>=10)
		 {
		   led[1]=dig_table[(byt&0x0f)+1];
		 }
	  else
		{
				led[1]=dig_table[byt&0x0f];
		}
	switch(pos)
	 {
		 /*
		 case 1:	LCD_PixelWriteHalfWord(LCD_Pixel_LCDD0, LCD_HalfWord_0, led[0]);LCD_PixelWriteHalfWord(LCD_Pixel_LCDD0, LCD_HalfWord_1, led[1]);     break;
	   case 2:	LCD_PixelWriteHalfWord(LCD_Pixel_LCDD0, LCD_HalfWord_1, led[0]);LCD_PixelWriteHalfWord(LCD_Pixel_LCDD1, LCD_HalfWord_0, led[1]);     break;
		 case 3:	LCD_PixelWriteHalfWord(LCD_Pixel_LCDD1, LCD_HalfWord_0, led[0]);LCD_PixelWriteHalfWord(LCD_Pixel_LCDD1, LCD_HalfWord_1, led[1]);     break;
		 case 4:	LCD_PixelWriteHalfWord(LCD_Pixel_LCDD1, LCD_HalfWord_1, led[0]);LCD_PixelWriteHalfWord(LCD_Pixel_LCDD2, LCD_HalfWord_0, led[1]);     break;
	   case 5:	LCD_PixelWriteHalfWord(LCD_Pixel_LCDD2, LCD_HalfWord_0, led[0]);LCD_PixelWriteHalfWord(LCD_Pixel_LCDD2, LCD_HalfWord_1, led[1]);     break;
		 */
		 		// case 1:	LCD_PixelWriteHalfWord(1, LCD_HalfWord_0, dig_table[dig]);break;
				 //case 2:	LCD_PixelWriteHalfWord(2, LCD_HalfWord_1, dig_table[dig]);break;
				// case 3:	LCD_PixelWriteHalfWord(3, LCD_HalfWord_0, dig_table[dig]);break;
				// case 4:	LCD_PixelWriteHalfWord(4, LCD_HalfWord_1, dig_table[dig]);break;
		     case 1:	LCD_PixelWriteHalfWord(1, LCD_HalfWord_0, led[0]);
		              LCD_PixelWriteHalfWord(2, LCD_HalfWord_0, led[1]);break;
		     case 2:	LCD_PixelWriteHalfWord(2, LCD_HalfWord_0, led[0]);
		              LCD_PixelWriteHalfWord(3, LCD_HalfWord_0, led[1]);break;
		     case 3:	LCD_PixelWriteHalfWord(3, LCD_HalfWord_0, led[0]);
		              LCD_PixelWriteHalfWord(4, LCD_HalfWord_0, led[1]);break;
		     case 4:	LCD_PixelWriteHalfWord(4, LCD_HalfWord_0, led[0]);
		              LCD_PixelWriteHalfWord(5, LCD_HalfWord_0, led[1]);break;
				 case 5:	LCD_PixelWriteHalfWord(5, LCD_HalfWord_0, led[0]);
		              LCD_PixelWriteHalfWord(6, LCD_HalfWord_0, led[1]);break;
				 case 6:	LCD_PixelWriteHalfWord(6, LCD_HalfWord_0, led[0]);
		              LCD_PixelWriteHalfWord(7, LCD_HalfWord_0, led[1]);break;
				 case 7:	LCD_PixelWriteHalfWord(7, LCD_HalfWord_0, led[0]);
		              LCD_PixelWriteHalfWord(8, LCD_HalfWord_0, led[1]);break;
				 // case 6:	LCD_PixelWriteHalfWord(6, LCD_HalfWord_1, dig_table[led[1]]);break;
         // case 7:	LCD_PixelWriteHalfWord(7, LCD_HalfWord_0, dig_table[dig]);break;
				 // case 8:	LCD_PixelWriteHalfWord(8, LCD_HalfWord_1, dig_table[dig]);break;
		 default: break;	 
	 }
}
void Lcd_Dis2Bcd(unsigned char pos,unsigned char byt,unsigned char dp)
{
	unsigned char p[2];
	unsigned char dig,dig1;
	ByteToBcd(p,byt);
	dig=(unsigned char)(p[1]>>4);
	dig1=(unsigned char)(p[1]&0x0f);
  Lcd_Dis1Digit(pos,dig,dp);
	pos++;
	Lcd_Dis1Digit(pos,dig1,0);

}
void Lcd_Dis3Bcd(unsigned char pos,unsigned char byt,unsigned char dp)
{
	unsigned char p[2];
	unsigned char dig,dig1,dig2;
	ByteToBcd(p,byt);
  dig=(unsigned char)p[0];
	dig1=(unsigned char)(p[1]>>4);
	dig2=(unsigned char)(p[1]&0x0f);
	Lcd_Dis1Digit(pos,dig,0);
	pos++;
	Lcd_Dis1Digit(pos,dig1,dp);
	pos++;
	Lcd_Dis1Digit(pos,dig2,0);

}

void Lcd_Dis3Byte(unsigned char *p,unsigned char dp_dig)//标识和数字显示
{
	 unsigned char flag_dp1,flag_dp2,flag_dp3,flag_dp4,flag_dp5,flag_dp6,flag_dp7,flag_dp8;
	 unsigned int g_plusdp_temp;
	  if(dp_dig)
		{
			flag_dp1=dp_dig&0x01;
			flag_dp2=(dp_dig>>1)&0x01;
			flag_dp3=(dp_dig>>2)&0x01;
			flag_dp4=(dp_dig>>3)&0x01;
			flag_dp5=(dp_dig>>4)&0x01;
			flag_dp6=(dp_dig>>5)&0x01;
			flag_dp7=(dp_dig>>6)&0x01;
			flag_dp8=(dp_dig>>7)&0x01; 
			if(flag_dp1==1)
			{
       LCD->SEG32 |= 0x01;//显示 断电
			}
			if(flag_dp2==1)
			{
			 LCD->SEG32|= 0x02;//显示 供电 
			}
			if(flag_dp3==1)
			{
			 LCD->SEG14 |= 0x01;//显示 总
			 LCD->SEG35 |= 0x02;//显示 电
			 LCD->SEG35 |= 0x04;//显示 量
			 LCD->SEG33 |= 0x02;//显示 h
			 LCD->SEG33 |= 0x04;//显示 kw
	 	//g_plusdp_temp=(g_plusdp*10)/PULSEBASECOUNT;
		//	Lcd_Dis1Digit(7,g_plusdp_temp&0x0f,0);
			}
			if(flag_dp4==1)
			{
       LCD->SEG12 |= 0x01;//显示 剩余
	     LCD->SEG35 |= 0x02;//显示 电
			 LCD->SEG35 |= 0x04;//显示 量
			 LCD->SEG33 |= 0x02;//显示 h
			 LCD->SEG33 |= 0x04;//显示 kw
				/*
		    g_plusdp_temp=(g_plusdp*10)/PULSEBASECOUNT;
				if(g_plusdp_temp==0)
				{
				 Lcd_Dis1Digit(7,g_plusdp_temp,0);
				}else
				{
				g_plusdp_temp=10-g_plusdp_temp;
			   Lcd_Dis1Digit(7,g_plusdp_temp,0);
				 Lcd_Dis1Digit(6,p[2]&0x0f-1,0);
				}
			*/	
			}
			if(flag_dp5==1)
			{     
       LCD->SEG1|= 0x08;//显示 T30小数点
			}
			Lcd_Dis1Digit(1,p[0]>>4,0);
			Lcd_Dis1Digit(2,p[0]&0x0f,0);
			Lcd_Dis1Digit(3,p[1]>>4,0);
			Lcd_Dis1Digit(4,p[1]&0x0f,0);
			Lcd_Dis1Digit(5,p[2]>>4,0);
			Lcd_Dis1Digit(6,p[2]&0x0f,0);
			Lcd_Dis1Digit(7,p[3]>>4,0);
			Lcd_Dis1Digit(8,p[3]&0x0f,0);
			if(flag_dp6==1)
			{
			 LCD->SEG33 |= 0x08;//显示 T31 小数点
			}
		  if(flag_dp7==1)
			{
			 LCD->SEG2 |= 0x01;//显示 方块4 
			}		
			if(flag_dp8==1) 
			{
       LCD->SEG3 |= 0x02;//显示 方块1 
			}	
		}		
		else
    {
			Lcd_Dis1Digit(1,p[0]>>4,0);
			Lcd_Dis1Digit(2,p[0]&0x0f,0);
			Lcd_Dis1Digit(3,p[1]>>4,0);
			Lcd_Dis1Digit(4,p[1]&0x0f,0);
			Lcd_Dis1Digit(5,p[2]>>4,0);
			Lcd_Dis1Digit(6,p[2]&0x0f,0);
			Lcd_Dis1Digit(7,p[3]>>4,0);
			Lcd_Dis1Digit(8,p[3]&0x0f,0);
		}			
}

void Lcd_DisUint32_t(uint32_t numb,unsigned char dp_dig,unsigned char flag_hidden)
{ 
	unsigned char p[5],p1[8];
	unsigned char i;
	Uint32_tToBCD(numb,p);
	
	p1[0]=p[1]>>4;
	p1[1]=p[1]&0x0f;
	p1[2]=p[2]>>4;
	p1[3]=p[2]&0x0f;
	p1[4]=p[3]>>4;
	p1[5]=p[3]&0x0f;
	p1[6]=p[4]>>4;
	p1[7]=p[4]&0x0f;

	 if(flag_hidden==0)//适用于显示剩余和总量
	 {
				for(i=0;i<5;i++)
				{					
					 if(p1[i]!=0)
					 {
						 break;
					 }															
				}
				switch(i)
				{ 
						case 0: 	break;																											//第0位不等于0（从左往右）
					  case 1:   p[1]=(0xa0)|(p[1]&0x0f);break;															//第1位不等于0
						case 2:   p[1]=0xAA;break;																						//第2位不等于0
						case 3:   p[1]=0xAA;p[2]=(0xa0)|(p[2]&0x0f);break;										//第3位不等于0
						case 4:   p[1]=0xAA;p[2]=0xAA;break;																	//第4位不等于0
    				case 5:   p[1]=0xAA;p[2]=0xAA;p[3]=(0xa0)|(p[3]&0x0f);break;					//第5位不等于0
				}
	 }
	 
	 if(flag_hidden==1)//适用于显示刷卡时显示的购买量
	 {
					for(i=0;i<7;i++)
		      {					
						 if(p1[i]!=0)
						 {
							 break;
						 }															
					}
					switch(i)
					{ 
						case 0: 	break;																											//第0位不等于0（从左往右）
					  case 1:   p[1]=(0xa0)|(p[1]&0x0f);break;															//第1位不等于0
						case 2:   p[1]=0xAA;break;																						//第2位不等于0
						case 3:   p[1]=0xAA;p[2]=(0xa0)|(p[2]&0x0f);break;										//第3位不等于0
						case 4:   p[1]=0xAA;p[2]=0xAA;break;																	//第4位不等于0
						case 5:   p[1]=0xAA;p[2]=0xAA;p[3]=(0xa0)|(p[3]&0x0f);break;					//第5位不等于0
						case 6:   p[1]=0xAA;p[2]=0xAA;p[3]=0xAA;break;												//第6位不等于0
						case 7:   p[1]=0xAA;p[2]=0xAA;p[3]=0xAA;p[4]=(0xa0)|(p[4]&0x0f);break;//第7位不等于0
					}
	 }
	 if(flag_hidden==2)//只适用于功率显示
	 {
					for(i=0;i<6;i++)
		      {					
						 if(p1[i]!=0)
						 {
							 break;
						 }															
					}
					switch(i)
					{ 
						case 0: 	break;																											//第0位不等于0（从左往右）
					  case 1:   p[1]=(0xa0)|(p[1]&0x0f);break;															//第1位不等于0
						case 2:   p[1]=0xAA;break;																						//第2位不等于0
						case 3:   p[1]=0xAA;p[2]=(0xa0)|(p[2]&0x0f);break;										//第3位不等于0
						case 4:   p[1]=0xAA;p[2]=0xAA;break;																	//第4位不等于0
						case 5:   p[1]=0xAA;p[2]=0xAA;p[3]=(0xa0)|(p[3]&0x0f);break;					//第5位不等于0
						case 6:   p[1]=0xAA;p[2]=0xAA;p[3]=0xAA;break;												//第6位不等于0
					}
	 }
	 	 if(flag_hidden==3)//只适用于用户号显示
	 {
					for(i=0;i<3;i++)
		      {					
						 if(p1[i]!=0)
						 {
							 break;
						 }															
					}
					switch(i)
					{ 
						case 0: 	break;																											//第0位不等于0（从左往右）
					  case 1:   p[1]=(0xa0)|(p[1]&0x0f);break;															//第1位不等于0
						case 2:   p[1]=0xAA;break;																						//第2位不等于0
						case 3:   p[1]=0xAA;p[2]=(0xa0)|(p[2]&0x0f);break;										//第3位不等于0
					}
	 }
	  Lcd_Dis3Byte((p+1),dp_dig);
}
void Dis_TestCount(void)//显示调试卡使用次数
{
	Lcd_Dis1Digit(1,CHAR_L,0);
	Lcd_Dis1Digit(2,CHAR_LINE,0);
	Lcd_Dis1Digit(3,CHAR_HIDDEN,0);	
	Lcd_Dis1Digit(4,CHAR_HIDDEN,0);	
	Lcd_Dis1Digit(5,CHAR_HIDDEN,0);
	Lcd_Dis3Bcd(6,(unsigned char)(PtMEM[MA_ALARMSTAT]&ASMASK_TESTCOUNT),1);
}
void Dis_Dept(void)//单位号（区域号）
{
	Lcd_Dis1Digit(1,CHAR_D,0);
	Lcd_Dis1Digit(2,CHAR_LINE,0);
	Lcd_Dis1Digit(3,CHAR_HIDDEN,0);	
	Lcd_Dis1Digit(4,CHAR_HIDDEN,0);	
	Lcd_Dis1Digit(5,CHAR_HIDDEN,0);
	Lcd_Dis3Bcd(6,PtMEM[MA_DEPT],0);	
}
void Dis_User(void)//显示用户号
{
	Lcd_DisUint32_t(Pt2ToInt(PtMEM+MA_USER),0,3);
	Lcd_Dis1Digit(1,CHAR_U,0);
	Lcd_Dis1Digit(2,CHAR_R,0);
	Lcd_Dis1Digit(3,CHAR_LINE,0);
}
void Dis_Bhh(void)//表号-高
{
	unsigned char P[4];
	P[0]=0X00;	
	P[1]=*(PtMEM+MA_DN);
	P[2]=*(PtMEM+MA_DN+1);
	P[3]=*(PtMEM+MA_DN+2);
	Lcd_Dis3Byte(P,0);
	Lcd_Dis1Digit(1,CHAR_B,0);
	Lcd_Dis1Digit(2,CHAR_H,0);
	LCD->SEG0 |= 0x04;    //点亮表号
}
void Dis_Bhl(void)//表号-低
{
	unsigned char P[4];
	P[0]=0X00;
	P[1]=*(PtMEM+MA_DN+3);
	P[2]=*(PtMEM+MA_DN+4);
	P[3]=*(PtMEM+MA_DN+5);
	Lcd_Dis3Byte(P,0);
	Lcd_Dis1Digit(1,CHAR_B,0);
	Lcd_Dis1Digit(2,CHAR_L,0);
	LCD->SEG0 |= 0x04;    //点亮表号
}

void Dis_BuyCount(void)//显示购买次数
{
	Lcd_Dis1Digit(1,CHAR_B,0);
	Lcd_Dis1Digit(2,CHAR_LINE,0);
	Lcd_Dis1Digit(3,CHAR_HIDDEN,0);	
	Lcd_Dis1Digit(4,CHAR_HIDDEN,0);	
	Lcd_Dis1Digit(5,CHAR_HIDDEN,0);
	Lcd_Dis3Bcd(6,PtMEM[MA_BUYCOUNT],0);	
}
void Dis_Buy(void)//总购电量
{
	Lcd_DisUint32_t(Pt3Toint32_t(PtMEM+MA_BUY),0,1);
	LCD->SEG33 |= 0x02;//显示 h
  LCD->SEG33 |= 0x04;//显示 kw	
}
void Dis_CurrentBuy()//显示当前购买
{
	Lcd_DisUint32_t((uint32_t)Pt2ToInt(Ptcard_Date+CU_BUY),CHAR_READCARDSUCCESS,1);
	LCD->SEG33 |= 0x02;//显示 h
  LCD->SEG33 |= 0x04;//显示 kw		
}

void Dis_Alarm(void)//断电报警值
{	
	Lcd_Dis1Digit(1,CHAR_A,0);
	Lcd_Dis1Digit(2,CHAR_LINE,0);	
	Lcd_Dis1Digit(3,CHAR_HIDDEN,0);	
	Lcd_Dis1Digit(4,CHAR_HIDDEN,0);	
	Lcd_Dis1Digit(5,CHAR_HIDDEN,0);
	Lcd_Dis3Bcd(6,PtMEM[MA_ALARM],0);	
	LCD->SEG33 |= 0x02;//显示 h
  LCD->SEG33 |= 0x04;//显示 kw	
}
void Dis_SLAlarm(void)//声光报警值
{	
	Lcd_Dis1Digit(1,CHAR_S,0);
	Lcd_Dis1Digit(2,CHAR_L,0);
	Lcd_Dis1Digit(3,CHAR_LINE,0);
	Lcd_Dis1Digit(4,CHAR_HIDDEN,0);	
	Lcd_Dis1Digit(5,CHAR_HIDDEN,0);	
	Lcd_Dis3Bcd(6,PtMEM[MA_SLALARM],0);	
	LCD->SEG33 |= 0x02;//显示 h
  LCD->SEG33 |= 0x04;//显示 kw	
}
void Dis_PowerLim(void)//限制功率
{
	unsigned char pl;
	#ifdef __POSTPAYMODE__
	pl=PtMEM[MA_POWER];
	#else
  pl=GetRealPowerLim(PtMEM[MA_POWER]);
	#endif 	
//	pl=GetRealPowerLim(PtMEM[MA_POWER]);
	Lcd_Dis1Digit(1,CHAR_P,0);
	Lcd_Dis1Digit(2,CHAR_L,0);
	Lcd_Dis1Digit(3,CHAR_LINE,0);
	Lcd_Dis1Digit(4,CHAR_HIDDEN,0);	
	Lcd_Dis1Digit(5,CHAR_HIDDEN,0);	
	Lcd_Dis3Bcd(6,pl,1);	
	LCD->SEG33 |= 0x08;//显示 T31 小数点
  LCD->SEG33 |= 0x04;//显示 kw	
}
void Dis_LockTime(void)//锁定值单位 天
{
	Lcd_Dis1Digit(1,CHAR_L,0);
	Lcd_Dis1Digit(2,CHAR_C,0);
	Lcd_Dis1Digit(3,CHAR_LINE,0);
	Lcd_Dis1Digit(4,CHAR_HIDDEN,0);	
	Lcd_Dis1Digit(5,CHAR_HIDDEN,0);	
	Lcd_Dis3Bcd(6,PtMEM[MA_LOCKTIME],0);
}

void Dis_Own(void)//允许透支量
{
  char val;
	val=PtMEM[MA_OWN];
	if((val&0x80)!=0)
	{
		val&=0x7f;
	}
	Lcd_Dis1Digit(1,CHAR_O,0);
	Lcd_Dis1Digit(2,CHAR_D,0);
	Lcd_Dis1Digit(3,CHAR_LINE,0);
	Lcd_Dis1Digit(4,CHAR_HIDDEN,0);	
	Lcd_Dis1Digit(5,CHAR_HIDDEN,0);	
	Lcd_Dis3Bcd(6,val,0);	
	LCD->SEG33 |= 0x02;//显示 h
  LCD->SEG33 |= 0x04;//显示 kw	
}
void Dis_Remain(void)//显示剩余量
{
//	Remain=99999;
	int32_t lng;
	unsigned char hid;
  volatile	unsigned char flag_minus;
	static unsigned char lazhacnt=0;
//	if((IsTestMode()==TRUE)||(IsClearMode()==TRUE))
//	{
//	   hid=0;	
//	}
//	else
//	{
//	   hid=1;	
//	}
	if(JDQSTATE==JDQ_OFF)
	{
	  lazhacnt++;
	}
	else
	{
	  lazhacnt=0;	
	}
	lng=GetRemain();
	
	if(lng<=0)//////////////////////////////////////////////////////////////////////////////////////////////////////////////////20230814
	{
			lng=-lng;
		  lng=lng*10;
	    lng=lng+(g_plusdp*10)/PULSEBASECOUNT;//////////////////////////////////////////////////////////////////////////////////////////////////////////////////20230814
			flag_minus=1;	

			if(lng<=999999)
			{
//				if(lazhacnt%2)
				if(lazhacnt!=0)
				  {
					 Lcd_DisUint32_t(lng,CHAR_REMAIN|CHAR_DP|CHAR_OFF,0);	
					}
					else
					{
					 Lcd_DisUint32_t(lng,CHAR_REMAIN|CHAR_DP|CHAR_ON,0);
					}	
					if(lng!=0)
					{
					 Lcd_Dis1Digit(1,CHAR_LINE,0);		
					}
		  }
			else 
			{
					lng=lng/10;
//				if(lazhacnt%2)
				if(lazhacnt!=0)
					{
					  Lcd_DisUint32_t(lng,CHAR_REMAIN|CHAR_OFF|CHAR_DP,0);
//					  Lcd_Dis1Digit(1,CHAR_LINE,1);		
					}
					else
					{
					  Lcd_DisUint32_t(lng,CHAR_REMAIN|CHAR_ON|CHAR_DP,0);
//						Lcd_Dis1Digit(1,CHAR_LINE,0);		
					}	
					if(lng!=0)
					{
					 Lcd_Dis1Digit(1,CHAR_LINE,0);		
					}
			}
			
//			else if((lng>999999)&&(lng<=9999999))
//			{
//					lng=lng/100;
//				  if(lazhacnt%2)
//					{
//					  Lcd_DisUint32_t(lng,CHAR_REMAIN|CHAR_OFF,1);
//					}
//					else
//					{
//					 Lcd_DisUint32_t(lng,CHAR_REMAIN,1);
//					}
//					Lcd_Dis1Digit(1,CHAR_LINE,0);		
//			}
//			
//			else
//			{
//					lng=lng/1000;
//				  if(lazhacnt%2)
//					{
//					  Lcd_DisUint32_t(lng,CHAR_REMAIN|CHAR_OFF,1);
//					}
//					else
//					{
//					   Lcd_DisUint32_t(lng,CHAR_REMAIN,1);
//					}
//					Lcd_Dis1Digit(1,CHAR_LINE,0);		
//				
//			}
	}
	else
	{
	    	lng=lng*10;
	      lng=lng-(g_plusdp*10)/PULSEBASECOUNT;
		    flag_minus=0;
				if(lng<=999999)
				{
//				if(lazhacnt%2)
				if(lazhacnt!=0)
					{
					   Lcd_DisUint32_t(lng,CHAR_REMAIN|CHAR_DP|CHAR_OFF,0);
					}
					else
					{
					  Lcd_DisUint32_t(lng,CHAR_REMAIN|CHAR_DP|CHAR_ON,0);
					}
				}
				else
				{
					//lng/=10;//注意！！！！！！！！！！！！！！！！！！！！！！！！！！！！！！！
//				if(lazhacnt%2)
				if(lazhacnt!=0)
					{
					  Lcd_DisUint32_t(lng,CHAR_REMAIN|CHAR_OFF|CHAR_DP,0);
					}
					else
					{
					 Lcd_DisUint32_t(lng,CHAR_REMAIN|CHAR_ON|CHAR_DP,0);
					}
			 }
   }
}
void Dis_TotalUse(void)//显示总电量
{
	uint32_t bc;
	unsigned char hid;
	static unsigned char lazhacnt=0;
//	if((IsTestMode()==TRUE)||(IsClearMode()==TRUE))
//	{
//	   hid=0;	
//	}
//	else
//	{
//	   hid=1;	
//	}
	if(JDQSTATE==JDQ_OFF)
	{
	  lazhacnt++;
	}
	else
	{
	  lazhacnt=0;	
	}
  bc=GetTE();
	bc=bc*10;
	bc=bc+(g_plusdp*10)/PULSEBASECOUNT;
	if(bc<=9999999)
	{
		if(lazhacnt!=0)
		{
		  Lcd_DisUint32_t(bc,CHAR_TOTAL|CHAR_DP|CHAR_OFF,0);	
		}
		else
		{
		   Lcd_DisUint32_t(bc,CHAR_TOTAL|CHAR_DP|CHAR_ON,0);	
    }
	}
	else 
	{
//		bc/=10;//注意！！！！！！！！！！！！！！！！！！！！！！！！！！！！！！！
//				if(lazhacnt%2)
		if(lazhacnt!=0)
		{
		  Lcd_DisUint32_t(bc,CHAR_TOTAL|CHAR_OFF|CHAR_DP,0);
		}
		else
		{
		  Lcd_DisUint32_t(bc,CHAR_TOTAL|CHAR_DP,0);
		}
	}
//	else if((bc>9999999)&&(bc<=99999999))
//	{
//		bc/=100;
//		if(lazhacnt%2)
//		{
//		 Lcd_DisUint32_t(bc,CHAR_TOTAL|CHAR_OFF,1);			
//		}
//		else
//		{
//		  Lcd_DisUint32_t(bc,CHAR_TOTAL,1);	
//		}
//	}
//	else
//	{
//	  		bc/=1000;
//		    if(lazhacnt%2)
//				{
//				  Lcd_DisUint32_t(bc,CHAR_TOTAL|CHAR_OFF,1);
//				
//				}
//				else
//				{
//				  Lcd_DisUint32_t(bc,CHAR_TOTAL,1);
//				}
//	}
	
}
void Dis_Rev(void)//显示版本号
{
		#ifdef __T5557__
	Lcd_Dis1Digit(1,CHAR_T,0);
	#else
		#ifdef __POSTPAYMODE__
	  Lcd_Dis1Digit(1,CHAR_H,0);	
		#else
		Lcd_Dis1Digit(1,CHAR_J,0);	
	  #endif 
	#endif 	
#ifdef __DLT645__
#ifdef __DLT645_RED__
	Lcd_Dis1Digit(2,6,0);
#else
	#ifdef __KELIN__
	Lcd_Dis1Digit(2,7,0);
	#else
	Lcd_Dis1Digit(2,4,0);
	#endif
#endif
#else
	Lcd_Dis1Digit(2,CHAR_H,0);
#endif
#ifdef __SX__
	Lcd_Dis1Digit(3,4,0);
#else
	Lcd_Dis1Digit(3,1,0);
#endif
	Lcd_Dis1Digit(4,0,0);
#ifdef  __ISOLDCOP__
	Lcd_Dis1Digit(4,2,0);
#endif
#ifdef  __ISSANLONG__
	Lcd_Dis1Digit(4,1,0);
#endif
#ifdef  __ISSHANXIAN__
	Lcd_Dis1Digit(4,3,0);
#endif
#ifdef  __ISYANGLOU__
	Lcd_Dis1Digit(4,4,0);
#endif
#ifdef  __ISJIUGANG
	Lcd_Dis1Digit(4,5,0);
#endif
#ifdef __OEM__
	Lcd_Dis1Digit(4,6,0);
#endif	
	Lcd_DisByte(5,REV);   ///REV //版本序列号
}
void Dis_PowerDis(void)//功率显示
{
	Lcd_DisUint32_t(PowerValue,CHAR_DP2,2);//使用右边数第一个小数点
	Lcd_Dis1Digit(1,CHAR_P,0);
	Lcd_Dis1Digit(2,CHAR_LINE,0);
	LCD->SEG33 |= 0x04;//显示 kw	
}
void Dis_PulseDis(void)//脉冲显示？？暂时未使用
{
	Lcd_DisUint32_t(PlusCount,CHAR_DP2,4);
}
void Dis_Fn(unsigned char fn)//显示F-X
{
	Lcd_Dis1Digit(1,CHAR_HIDDEN,0);	
	Lcd_Dis1Digit(2,CHAR_HIDDEN,0);	
	Lcd_Dis1Digit(3,CHAR_F,0);	
	Lcd_Dis1Digit(4,CHAR_LINE,0);	
	Lcd_Dis1Digit(5,CHAR_LINE,0);	
	Lcd_Dis1Digit(6,fn,0);	
	Lcd_Dis1Digit(7,CHAR_HIDDEN,0);
	Lcd_Dis1Digit(8,CHAR_HIDDEN,0);	
}

void Dis_Err(unsigned char en)//???
{
	Lcd_Dis1Digit(1,CHAR_HIDDEN ,0);	
	Lcd_Dis1Digit(2,CHAR_E ,0);	
	Lcd_Dis1Digit(3,CHAR_LINE ,1);	
	Lcd_DisByte(4,en);
	Lcd_Dis1Digit(6,CHAR_HIDDEN ,0);	
}
void UserCard_Err(unsigned char en)
{
	    Lcd_Dis1Digit(1,CHAR_HIDDEN ,0);	
			Lcd_Dis1Digit(2,CHAR_Y,0);	
    	Lcd_Dis1Digit(3,CHAR_H ,1);	
	    Lcd_Dis1Digit(4,CHAR_LINE ,0);	
	    Lcd_DisByte(5,en);
}

void TestCard_Err(unsigned char en)
{
	    Lcd_Dis1Digit(1,CHAR_HIDDEN ,0);	
			Lcd_Dis1Digit(2,CHAR_C ,0);	
    	Lcd_Dis1Digit(3,CHAR_S ,1);	
	    Lcd_Dis1Digit(4,CHAR_LINE ,0);	
	    Lcd_DisByte(5,en);
}

void ClearCard_Err(unsigned char en)
{
	    Lcd_Dis1Digit(1,CHAR_HIDDEN ,0);	
			Lcd_Dis1Digit(2,CHAR_Q ,0);	
    	Lcd_Dis1Digit(3,CHAR_L ,1);	
	    Lcd_Dis1Digit(4,CHAR_LINE ,0);	
	    Lcd_DisByte(5,en);
}

void CheckCard_Err(unsigned char en)
{
			Lcd_Dis1Digit(1,CHAR_HIDDEN ,0);	
			Lcd_Dis1Digit(2,CHAR_J,0);	
    	Lcd_Dis1Digit(3,CHAR_C ,1);	
	    Lcd_Dis1Digit(4,CHAR_LINE ,0);	
	    Lcd_DisByte(5,en);
}

void ChangCard_Err(unsigned char en)
{     
		  Lcd_Dis1Digit(1,CHAR_HIDDEN ,0);	
			Lcd_Dis1Digit(2,CHAR_H ,0);	
    	Lcd_Dis1Digit(3,CHAR_B ,1);	
	    Lcd_Dis1Digit(4,CHAR_LINE ,0);	
	    Lcd_DisByte(5,en);
}
void JDQCard_Err(unsigned char en)
{	
	    Lcd_Dis1Digit(1,CHAR_HIDDEN ,0);	
			Lcd_Dis1Digit(2,CHAR_J ,0);	
    	Lcd_Dis1Digit(3,CHAR_D ,1);	
	    Lcd_Dis1Digit(4,CHAR_LINE ,0);	
	    Lcd_DisByte(5,en);
}
void ParaCard_Err(unsigned char en)
{
	    Lcd_Dis1Digit(1,CHAR_HIDDEN ,0);	
			Lcd_Dis1Digit(2,CHAR_P,0);	
    	Lcd_Dis1Digit(3,CHAR_A ,1);	
	    Lcd_Dis1Digit(4,CHAR_LINE ,0);	
	    Lcd_DisByte(5,en);
}

void OwnCard_Err(unsigned char en)
{
	    Lcd_Dis1Digit(1,CHAR_HIDDEN ,0);	
			Lcd_Dis1Digit(2,CHAR_S ,0);	
    	Lcd_Dis1Digit(3,CHAR_Q ,1);	
	    Lcd_Dis1Digit(4,CHAR_LINE ,0);	
	    Lcd_DisByte(5,en);
}

void LockCard_Err(unsigned char en)
{
	    Lcd_Dis1Digit(1,CHAR_HIDDEN ,0);	
			Lcd_Dis1Digit(2,CHAR_S ,0);	
    	Lcd_Dis1Digit(3,CHAR_B ,0);	
	    Lcd_Dis1Digit(4,CHAR_LINE ,0);	
	    Lcd_DisByte(5,en);
}

void CloseCard_Err(unsigned char en)
{
	    Lcd_Dis1Digit(1,CHAR_HIDDEN ,0);	
			Lcd_Dis1Digit(2,CHAR_C ,0);	
    	Lcd_Dis1Digit(3,CHAR_A ,1);	
	    Lcd_Dis1Digit(4,CHAR_LINE ,0);	
	    Lcd_DisByte(5,en);
}

void ForceCard_Err(unsigned char en)
{
	
	    Lcd_Dis1Digit(1,CHAR_HIDDEN ,0);	
			Lcd_Dis1Digit(2,CHAR_F ,0);	
    	Lcd_Dis1Digit(3,CHAR_E ,1);	
	    Lcd_Dis1Digit(4,CHAR_LINE ,0);	
	    Lcd_DisByte(5,en);
	
}

void UnknowCard_Err(unsigned char en)
{
	    Lcd_Dis1Digit(1,CHAR_HIDDEN ,0);	
			Lcd_Dis1Digit(2,CHAR_U ,0);	
    	Lcd_Dis1Digit(3,CHAR_N ,1);	
	    Lcd_Dis1Digit(4,CHAR_LINE ,0);	
	    Lcd_DisByte(5,en);
}

void Dis_ForceOn(void)//显示强制上电
{
		  Lcd_Dis1Digit(1,CHAR_HIDDEN,0);	
			Lcd_Dis1Digit(2,CHAR_F,0);	
	    Lcd_Dis1Digit(3,CHAR_C,0);	
	    Lcd_Dis1Digit(4,CHAR_LINE,0);	
		  Lcd_Dis1Digit(5,CHAR_LINE,0);	
		  Lcd_Dis1Digit(6,CHAR_O,0);	
			Lcd_Dis1Digit(7,CHAR_N,0);
	  	Lcd_Dis1Digit(8,CHAR_HIDDEN,0);	
}
void Dis_ForceOff(void)//显示强制断电
{
		  Lcd_Dis1Digit(1,CHAR_HIDDEN,0);	
			Lcd_Dis1Digit(2,CHAR_F,0);	
	    Lcd_Dis1Digit(3,CHAR_C,0);	
	    Lcd_Dis1Digit(4,CHAR_LINE,0);	
		  Lcd_Dis1Digit(5,CHAR_O,0);	
		  Lcd_Dis1Digit(6,CHAR_F,0);	
			Lcd_Dis1Digit(7,CHAR_F,0);
	  	Lcd_Dis1Digit(8,CHAR_HIDDEN,0);		
}
void Dis_ForceRet(void)//显示强制恢复
{
		  Lcd_Dis1Digit(1,CHAR_HIDDEN,0);	
			Lcd_Dis1Digit(2,CHAR_F,0);	
	    Lcd_Dis1Digit(3,CHAR_C,0);	
	    Lcd_Dis1Digit(4,CHAR_LINE,0);	
		  Lcd_Dis1Digit(5,CHAR_LINE,0);	
		  Lcd_Dis1Digit(6,CHAR_R,0);	
			Lcd_Dis1Digit(7,CHAR_E,0);
	  	Lcd_Dis1Digit(8,CHAR_HIDDEN,0);	
}
void Dis_CheckNum(unsigned char num)//检测卡的检测序号显示
{
			Lcd_Dis1Digit(1,CHAR_HIDDEN,0);	
			Lcd_Dis1Digit(2,CHAR_LINE ,0);	
			Lcd_Dis1Digit(3,CHAR_LINE ,0);
			Lcd_Dis2Bcd(4,num,0);
			Lcd_Dis1Digit(6,CHAR_LINE ,0);
			Lcd_Dis1Digit(7,CHAR_LINE ,0);
			Lcd_Dis1Digit(8,CHAR_HIDDEN,0);	
}

void Dis_ErrNum(uint16_t en)
{
	static unsigned char lazhacnt=0;
	if(JDQSTATE==JDQ_OFF)
	{
	
	  lazhacnt++;
	
	}
	else
	{
	  lazhacnt=0;	
	}	
	if(lazhacnt%2)
	{
		  Lcd_Dis1Digit(1,CHAR_E ,1);	
	}
	else
	{
		  Lcd_Dis1Digit(1,CHAR_E ,0);	
  }		
//	Lcd_Dis1Digit(1,CHAR_E ,0);	
	Lcd_Dis1Digit(2,CHAR_R ,0);	
	Lcd_Dis1Digit(3,CHAR_R ,0);	
	Lcd_Dis1Digit(4,CHAR_LINE ,0);
	Lcd_DisByte(5,en);
}

void LcdDisplaySystemIdle()
{	

#ifdef  __DOUBLEDIS__  
	    Dis_Remain();
#else	
     #ifdef __POSTPAYMODE__
	     Dis_TotalUse();	
     #else	

	   discnt++;
	  if(discnt>discnlongtime)
		{
			discnt=0;
		  screen++;
			Lcd_ClearAll();
		}			
	  if(screen%2)
		{
			Lcd_ClearAll();
		  Dis_TotalUse();		
		}
		else
		{

		  Dis_Remain();
			
		}
		#endif
#endif

/*
	static unsigned char screendate;
	screendate=screen%3;

#ifdef  __DOUBLEDIS__  
	    Dis_Remain();
#else	
     #ifdef __POSTPAYMODE__
	     Dis_TotalUse();	
     #else	

	   discnt++;
	  if(discnt>discnlongtime)
		{
			discnt=0;
		  screen++;
			Lcd_ClearAll();
		}		
   switch(screendate)
	{
	  case 0:  Dis_Remain();;	break;
	  case 1:  Dis_TotalUse();	break;
	  case 2:  Dis_PulseDis();	break;
	  default:  screendate=0;   break;
	
	}
		#endif
#endif
 */  
}

void LcdDisplayCheckCardDate()//显示检测卡数据
{
	  discnt1++;
    if(discnt1>8)
		{
			discnt1=0;
		  screen++;
			Lcd_ClearAll();
			if((IsTestMode()==TRUE)||(IsClearMode()==TRUE))
			{
			   	if(screen>=8)
			   { 
				  screen=0;
					Lcdstate=0;
				  return;			
			   }
			}
			else
			{
					if(screen>=28)
					{ 
							screen=0;
							Lcdstate=0;
							return;			
					}
			}
		}
   if((IsTestMode()==TRUE)||(IsClearMode()==TRUE))
	 {
				 switch(screen)
				{
					case 0: Dis_CheckNum(1); 		break;
					case 1: Lcd_WriteAll();     break;  //全部显示
					case 2: Dis_CheckNum(2); 		break; 
					case 3: Dis_Rev();  		    break;  //显示版本号
					case 4: Dis_CheckNum(3);		break;
					case 5: Dis_TestCount();  	break;  //调试卡使用次数
					case 6: Dis_CheckNum(4); 		break;
					case 7: Dis_PowerDis();    	break;	//功率显示
				}
	 }
	else
	{
    switch(screen)
		{
			case 0: Dis_CheckNum(1); 		break;
			case 1: Dis_Buy();       		break;  //总购电量
			case 2: Dis_CheckNum(2); 		break; 
			case 3: Dis_BuyCount();  		break;  //购电次数
			case 4: Dis_CheckNum(3);		break;
			case 5: Dis_SLAlarm();  		break;	//声光报警值
			case 6: Dis_CheckNum(4); 		break;
			case 7: Dis_Alarm();     		break;	//断电报警值
			case 8: Dis_CheckNum(5); 		break;
			case 9: Dis_User();      		break;	//显示用户号
			case 10: Dis_CheckNum(6); 	break;
			case 11: Dis_Bhh();         break;	//表号-高
		  case 12: Dis_CheckNum(7);   break;
			case 13: Dis_Bhl();         break;	//表号-低
			case 14: Dis_CheckNum(8);   break;
			case 15: Dis_Dept();        break;	//单位号（区域号）
		  case 16: Dis_CheckNum(9);   break;
			case 17: Dis_PowerLim();    break;	//限制功率
			case 18: Dis_CheckNum(10);  break;
			case 19: Dis_Own();         break;	//允许透支量
		  case 20: Dis_CheckNum(11);  break;
		  case 21: Dis_LockTime();    break;	//锁定值
			case 22: Dis_CheckNum(12); 	break;
			case 23: Dis_Rev(); 				break;	//显示版本号
		  case 24: Dis_CheckNum(13); 	break;
			case 25: Dis_TestCount();   break;	//调试卡使用次数
			case 26: Dis_CheckNum(14); 	break;
			case 27: Dis_PowerDis();    break;	//功率显示
		}
	}
}
void LcdDisplayPoverAlarm()//显示超功率报警 F--2
{
	static unsigned char screendate;
	screendate=screen%2;//%3;
	  discnt++;
    if(discnt>discntime)
		{
			discnt=0;
		  screen++;
			Lcd_ClearAll();
		}	

  switch(screendate)
	{
//	  case 0:  Dis_Fn(2);	break;											//显示F-2
//	  case 1:  Dis_Remain();	break;									//显示剩余
//	  case 2:  Lcd_ClearAll(); Dis_PowerDis();	break;//显示功率
	  case 0:  Lcd_ClearAll(); Dis_Fn(2);	break;											//显示F-2
	  case 1:  Lcd_ClearAll(); Dis_PowerDis();	break;//显示当前功率
	  default:  screendate=0;   break;
	}

//		
//	  if(screen%2)
//		{
//		  Dis_Remain();		  	
//		}
//		else
//		{	  
//			
//			
//		}
}

void LcdDisplayShutAlarm()//显示关闸报警 F--1
{

	discnt++;
    if(discnt>discntime)
		{
			discnt=0;
		  screen++;
			Lcd_ClearAll();
		}		
	  if(screen%2)
		{
			Lcd_ClearAll();
		  Dis_Remain();		  	
		}
		else
		{	  
			Lcd_ClearAll();Dis_Fn(1);	
		}
}
void LcdDisplayOwnCard()//显示赊欠卡 和赊欠卡的设置值
{
	discnt++;
	if(discnt>discntime)
	{
			discnt=0;
		  Lcdstate=LCD_OWNALARM;
			Lcd_ClearAll();
	}
	else
	{
	  Dis_Own();
	}
}
void LcdDisplayOwnAlarm()//显示赊欠报警量
{
	static unsigned char screendate;
	screendate=screen%3;
	  discnt1++;
    if(discnt1>discntime)
		{
			discnt1=0;
		  screen++;
			Lcd_ClearAll();
		}	
  switch(screendate)
	{
	  case 0: Lcd_ClearAll(); Dis_TotalUse();	break;
	  case 1: Lcd_ClearAll(); Dis_Remain();	break;
	  case 2: Lcd_ClearAll(); Dis_Own();	break;
	  default:  screendate=0;   break;
	}
}

void LcdDisplayForceOffCard()
{
	  discnt++;
    if(discnt>discntime)
		{
			discnt=0;
		  screen++;
			Lcd_ClearAll();
		}			
	  if(screen%2)
		{
		  Dis_TotalUse();	  	
		}
		else
		{	  
			Dis_ForceOff();	
		}
}

void LcdDisplayForceOnCard()
{
	  discnt++;
    if(discnt>discntime)
		{
			discnt=0;
		  screen++;
			Lcd_ClearAll();
		}			
	  if(screen%2)
		{
		  Dis_TotalUse();	  	
		}
		else
		{
		  Dis_ForceOn();	
		}
	
}
void LcdDisplayForceRetCard()
{
	discnt++;
	if(discnt>discntime)
	{
			discnt=0;
		  Lcdstate=LCD_IDLE;
			Lcd_ClearAll();
	}
	else
	{
	
	  Dis_ForceRet();
	
	}
}

void LcdDisplayLockCard()
{
	discnt++;
	if(discnt>discntime)
	{
			discnt=0;
		  Lcdstate=LCD_IDLE;
			Lcd_ClearAll();
	}
	else
	{
		Dis_LockTime();
	}
}

void LcdDisplayLockTimeOut()
{
	  discnt++;
    if(discnt>discntime)
		{
			discnt=0;
		  screen++;
			Lcd_ClearAll();
		}			
	  if(screen%2)
		{
		  Dis_Remain(); 	
		}
		else
		{	  
			Dis_Fn(9);
			
		}
	
}
void LcdDisplayCurrentBuy()//显示当前购买
{
	discnt++;
	if(discnt>discntime)
	{
			discnt=0;
		  Lcdstate=LCD_IDLE;
			Lcd_ClearAll();
	}
	else
	{
				Lcd_ClearAll();
	  Dis_CurrentBuy();
	}
}
void LcdDisplayCurrentBuy0()//显示当前购买0
{
	discnt++;
	if(discnt>discntime)
	{
			discnt=0;
		  Lcdstate=LCD_CHECK;
			Lcd_ClearAll();
	}
	else
	{
		Lcd_ClearAll();
	  Lcd_DisUint32_t(0,CHAR_READCARDSUCCESS,1);
		LCD->SEG33 |= 0x02;//显示 h
		LCD->SEG33 |= 0x04;//显示 kw
	}
}
void LcdDisplayClearCard()//清零卡
{
	discnt++;
	if(discnt>discntime)
	{
			discnt=0;
		  Lcdstate=LCD_IDLE;;
			Lcd_ClearAll();
	}
	else
	{
	    Lcd_Dis1Digit(1,CHAR_HIDDEN,0);	
	  	Lcd_Dis1Digit(2,CHAR_HIDDEN,0);	
			Lcd_Dis1Digit(3,CHAR_HIDDEN,0);	
	    Lcd_Dis1Digit(4,CHAR_Q ,0);	
	    Lcd_Dis1Digit(5,CHAR_L ,0);	
		  Lcd_Dis1Digit(6,CHAR_HIDDEN,0);	
		  Lcd_Dis1Digit(7,CHAR_HIDDEN,0);	
			Lcd_Dis1Digit(8,CHAR_HIDDEN,0);	
	}
}
void LcdDisplayCheckCard()//检测卡
{
	discnt++;
	if(discnt>discntime)
	{
			discnt=0;
		  Lcdstate=LCD_CHECK;
			Lcd_ClearAll();
	}
	else
	{
		  Lcd_Dis1Digit(1,CHAR_HIDDEN,0);	
	  	Lcd_Dis1Digit(2,CHAR_HIDDEN,0);	
			Lcd_Dis1Digit(3,CHAR_HIDDEN,0);	
	    Lcd_Dis1Digit(4,CHAR_J ,0);	
	    Lcd_Dis1Digit(5,CHAR_C ,0);	
		  Lcd_Dis1Digit(6,CHAR_HIDDEN,0);	
		  Lcd_Dis1Digit(7,CHAR_HIDDEN,0);	
			Lcd_Dis1Digit(8,CHAR_HIDDEN,0);	
	}
}
void LcdDisplayChangCard()//换表卡
{
	discnt++;
	if(discnt>discntime)
	{
			discnt=0;
		  Lcdstate=LCD_IDLE;
			Lcd_ClearAll();
	}
	else
	{
		  Lcd_Dis1Digit(1,CHAR_HIDDEN,0);	
	  	Lcd_Dis1Digit(2,CHAR_HIDDEN,0);	
			Lcd_Dis1Digit(3,CHAR_HIDDEN,0);	
	    Lcd_Dis1Digit(4,CHAR_H ,0);	
	    Lcd_Dis1Digit(5,CHAR_B ,0);	
		  Lcd_Dis1Digit(6,CHAR_HIDDEN,0);	
		  Lcd_Dis1Digit(7,CHAR_HIDDEN,0);	
			Lcd_Dis1Digit(8,CHAR_HIDDEN,0);			
	}
}

void LcdDisplayJDQCard()//继电器测试卡
{
		  if(flag_disstate==LCD_JDQSTATON)
			{
		  Lcd_Dis1Digit(1,CHAR_HIDDEN,0);	
	  	Lcd_Dis1Digit(2,CHAR_HIDDEN,0);	
			Lcd_Dis1Digit(3,CHAR_HIDDEN,0);	
	    Lcd_Dis1Digit(4,CHAR_O ,0);	
	    Lcd_Dis1Digit(5,CHAR_N ,0);	
		  Lcd_Dis1Digit(6,CHAR_HIDDEN,0);	
		  Lcd_Dis1Digit(7,CHAR_HIDDEN,0);	
			Lcd_Dis1Digit(8,CHAR_HIDDEN,0);		
			}
			else
			{
		  Lcd_Dis1Digit(1,CHAR_HIDDEN,0);	
	  	Lcd_Dis1Digit(2,CHAR_HIDDEN,0);	
			Lcd_Dis1Digit(3,CHAR_HIDDEN,0);	
	    Lcd_Dis1Digit(4,CHAR_O ,0);	
	    Lcd_Dis1Digit(5,CHAR_F ,0);	
		  Lcd_Dis1Digit(6,CHAR_F ,0);	
		  Lcd_Dis1Digit(7,CHAR_HIDDEN,0);	
			Lcd_Dis1Digit(8,CHAR_HIDDEN,0);		
			}
}

void LcdDisplayParaCard()//参数设置卡
{
	discnt++;
	if(discnt>discntime)
	{
			discnt=0;
		  Lcdstate=LCD_IDLE;
			Lcd_ClearAll();
	}
	else
	{
		  Lcd_Dis1Digit(1,CHAR_HIDDEN,0);	
	  	Lcd_Dis1Digit(2,CHAR_HIDDEN,0);	
			Lcd_Dis1Digit(3,CHAR_HIDDEN,0);	
	    Lcd_Dis1Digit(4,CHAR_P ,0);	
	    Lcd_Dis1Digit(5,CHAR_A ,0);	
		  Lcd_Dis1Digit(6,CHAR_HIDDEN,0);	
		  Lcd_Dis1Digit(7,CHAR_HIDDEN,0);	
			Lcd_Dis1Digit(8,CHAR_HIDDEN,0);
	}
}

void LcdDisplayCloseCard()//销户卡
{
		  Lcd_Dis1Digit(1,CHAR_HIDDEN,0);	
	  	Lcd_Dis1Digit(2,CHAR_HIDDEN,0);	
			Lcd_Dis1Digit(3,CHAR_HIDDEN,0);	
	    Lcd_Dis1Digit(4,CHAR_C ,0);	
	    Lcd_Dis1Digit(5,CHAR_A ,0);	
		  Lcd_Dis1Digit(6,CHAR_HIDDEN,0);	
		  Lcd_Dis1Digit(7,CHAR_HIDDEN,0);	
			Lcd_Dis1Digit(8,CHAR_HIDDEN,0);
}

void LcdDisplayUserCardErr(unsigned char en)//显示用户卡错误
{
	discnt++;
	if(discnt>discntime)
	{
			discnt=0;
		  Lcdstate=LCD_IDLE;
			Lcd_ClearAll();
	}
	else
	{
	
	  UserCard_Err(en);	
	
	}
}

void LcdDisplayTestCardErr(unsigned char en)//显示测试卡错误
{
	discnt++;
	if(discnt>discntime)
	{
			discnt=0;
		  Lcdstate=LCD_IDLE;
			Lcd_ClearAll();
	}
	else
	{
	
	  TestCard_Err(en);	
	
	}
}
void LcdDisplayClearCardErr(unsigned char en)//显示清零卡错误
{
	discnt++;
	if(discnt>discntime)
	{
			discnt=0;
		  Lcdstate=LCD_IDLE;
			Lcd_ClearAll();
	}
	else
	{
		ClearCard_Err(en);
	
	}
}
void LcdDisplayCheckCardErr(unsigned char en)//显示检测卡错误
{
	discnt++;
	if(discnt>2)
	{
			discnt=0;
		  Lcdstate=LCD_IDLE;
			Lcd_ClearAll();
	}
	else
	{
		CheckCard_Err(en);
	}
}
void LcdDisplayChangCardErr(unsigned char en)//显示换表卡错误
{
	discnt++;
	if(discnt>discntime)
	{
			discnt=0;
		  Lcdstate=LCD_IDLE;
			Lcd_ClearAll();
	}
	else
	{
		ChangCard_Err(en);
	
	}
}
void LcdDisplayJDQCardErr(unsigned char en)//显示继电器卡错误
{
	discnt++;
	if(discnt>discntime)
	{
			discnt=0;
		  Lcdstate=LCD_IDLE;
			Lcd_ClearAll();
	}
	else
	{
		JDQCard_Err(en);
	
	}
}

void LcdDisplayParaCardErr(unsigned char en)//显示参数设置卡错误
{
	discnt++;
	if(discnt>discntime)
	{
			discnt=0;
		  Lcdstate=LCD_IDLE;
			Lcd_ClearAll();
	}
	else
	{
		ParaCard_Err(en);
	
	}
}
void LcdDisplayOwnCardErr(unsigned char en)//显示赊欠卡（临时透支用电卡）错误
{
	discnt++;
	if(discnt>discntime)
	{
			discnt=0;
		  Lcdstate=LCD_IDLE;
			Lcd_ClearAll();
	}
	else
	{
		OwnCard_Err(en);
	
	}
}

void LcdDisplayLockCardErr(unsigned char en)//显示锁表卡错误
{
	discnt++;
	if(discnt>discntime)
	{
			discnt=0;
		  Lcdstate=LCD_IDLE;
			Lcd_ClearAll();
	}
	else
	{
		LockCard_Err(en);
	}
}

void LcdDisplayCloseCardErr(unsigned char en)//显示销户卡错误
{
	discnt++;
	if(discnt>discntime)
	{
			discnt=0;
		  Lcdstate=LCD_IDLE;
			Lcd_ClearAll();
	}
	else
	{
		CloseCard_Err(en);
	
	}
}

void LcdDisplayForceCardErr(unsigned char en)//显示强制卡错误
{
	discnt++;
	if(discnt>discntime)
	{
			discnt=0;
		  Lcdstate=LCD_IDLE;
			Lcd_ClearAll();
	}
	else
	{
		ForceCard_Err(en);
	
	}
}

void LcdDisplayUnknowCardErr(unsigned char en)//显示未知卡错误
{
	discnt++;
	if(discnt>discntime)
	{
			discnt=0;
		  Lcdstate=LCD_IDLE;
			Lcd_ClearAll();
	}
	else
	{
		UnknowCard_Err(en);
	
	}
}

void LcdDisplayCardBlockErr(unsigned char en)//显示卡块区错误
{
	discnt++;
	if(discnt>discntime)
	{
			discnt=0;
		  Lcdstate=LCD_IDLE;
			Lcd_ClearAll();
	}
	else
	{
		Dis_Err(en);
	
	}
}

void LcdTest()
{
	unsigned char i;
	Lcd_WriteAll(); 
	for(i=0;i<20;i++)
	{
		WDT_Restart();
		delaylcd(0xDfff);
		WDT_Restart();
	}
	Lcd_ClearAll();
	Dis_Rev();//LCD显示版本号
	for(i=0;i<20;i++)
	{
		delaylcd(0x30D40);//大约可以持续显示2~3秒
		WDT_Restart();
	}
	Lcd_ClearAll();	
}
void LcdDisplayMeterNumber()
{
	  discnt++;
	  if(discnt>discntime)
		{
			discnt=0;
		  screen++;
			Lcd_ClearAll();
		}			
		if(screen>=2)
		{
			  screen=0;
			  Lcdstate=LCD_IDLE;
				Lcd_ClearAll();	
		}
		else
		{
		   	  if(screen%2)
					{
						Dis_Bhl(); 	
					}
					else
					{
						Dis_Bhh(); 
					}
		}
}

void DisplayProcess(void)
{
	 if(flag_FirstPowerSupply==1)                  //显示存储错误，只识别高清卡
		{
			  CheckReadMem();
	      Lcdstate=LCD_MEMERR;
		}	
	
	switch(Lcdstate)
	{
		case LCD_IDLE:	                LcdDisplaySystemIdle();   break;//显示空闲状态
		case LCD_CHECK:                 LcdDisplayCheckCardDate();break;  
		case LCD_DEPTNMB:
		case LCD_USERNMB:	              LcdDisplayMeterNumber();  break;//显示表号
		case LCD_BUYCOUNT:
		case LCD_BUY_TOTAL:
		case LCD_ALARM:
		case LCD_POWERLIM:
    case LCD_REMAIN:	    			
		case LCD_TOTALUSE:
		case LCD_REV:
		case LCD_POVER: 							 LcdDisplayPoverAlarm();break;
		case LCD_POWERDIS:             Dis_PowerDis();        break;
    case LCD_CHECKDIS:			
		case LCD_CLEAR:
		case LCD_ALLDIS:
		case LCD_SHUTALARM:            LcdDisplayShutAlarm();                break;
		case LCD_OWN:                  LcdDisplayOwnCard();                  break; 
    case LCD_OWNALARM:             LcdDisplayOwnAlarm();                 break;    
    case LCD_MEMERR:			         Dis_ErrNum(ReadCardErrNo);            break;
		case LCD_CARDERR:              LcdDisplayCardBlockErr(ReadCardErrNo);break;
		case LCD_FORCEOFF:						 LcdDisplayForceOffCard();             break;
		case LCD_FORCEON:              LcdDisplayForceOnCard();              break;
		case LCD_FORCERET:             LcdDisplayForceRetCard();             break;
		case LCD_LOCK:                 LcdDisplayLockCard();                 break;
		case LCD_LOCKTIMEOUT:          LcdDisplayLockTimeOut();              break;
		case LCD_BUY:                  LcdDisplayCurrentBuy();               break;
		case LCD_BUY0:                 LcdDisplayCurrentBuy0();              break;
		case LCD_CLEARCARD:            LcdDisplayClearCard();                break;
		case LCD_CHECKCARD:						 LcdDisplayCheckCard();                break;
		case LCD_CHANGCARD:	 					 LcdDisplayChangCard();                break;
		case LCD_JDQCARD:							 LcdDisplayJDQCard();		               break;
		case LCD_PARACARD:						 LcdDisplayParaCard();	               break;
		case LCD_CLOSECARD:            LcdDisplayCloseCard();                break;
		
		
		case LCD_USERCARDERR:          LcdDisplayUserCardErr(ReadCardErrNo);    break; 
		case LCD_TESTCARDERR:          LcdDisplayTestCardErr(ReadCardErrNo);    break;
		case LCD_CLEARCARDERR:         LcdDisplayClearCardErr(ReadCardErrNo);   break;
		case LCD_CHECKCARDERR:         LcdDisplayCheckCardErr(ReadCardErrNo);   break;
		case LCD_CHANGCARDERR:				 LcdDisplayChangCardErr(ReadCardErrNo);   break;
		case LCD_JDQCARDERR:           LcdDisplayJDQCardErr(ReadCardErrNo);     break;
		case LCD_PARACARDERR:          LcdDisplayParaCardErr(ReadCardErrNo);    break;
		case LCD_OWNCARDERR:           LcdDisplayOwnCardErr(ReadCardErrNo);     break;
		case LCD_LOCKCARDERR:          LcdDisplayLockCardErr(ReadCardErrNo);    break;
		case LCD_CLOSECARDERR:				 LcdDisplayCloseCardErr(ReadCardErrNo);   break;
		case LCD_FORCECARDERR:				 LcdDisplayForceCardErr(ReadCardErrNo);   break;
		case LCD_UNKNOWCARDERR:        LcdDisplayUnknowCardErr(ReadCardErrNo);  break;

	}

}
/* Start user code for adding. Do not edit comment generated here */
/* End user code. Do not edit comment generated here */
