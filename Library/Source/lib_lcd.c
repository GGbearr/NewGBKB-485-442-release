/*********************************************************
 *Copyright (C), 2015, Shanghai Eastsoft Microelectronics Co., Ltd.
 *文件名:  lib_gpio.c
 *作  者:  ESM Application Team 
 *版  本:  V1.01
 *日  期:  2016/11/01
 *描  述:  LCD模块库函数
 *备  注:  适用于HRSDK-GDB-8P506
 本软件仅供学习和演示使用，对用户直接引用代码所带来的风险或后果不承担任何法律责任。
 **********************************************************/
#include "main.h"
extern uint8_t dig_table[];
/***************************************************************
  函数名：LCD_Init
  描  述：LCD功能初始化函数
  输入值：LCD_InitStruct 初始化结构体
  输出值：无
  返回值：SUCCESS 成功
  ERROR 失败
 ***************************************************************/

//ErrorStatus LCD_Init(LCD_InitStruType * LCD_InitStruct)
/*

	if(	LCD_InitStruct ->LCD_COMS > LCD_COMS_MAX
			|| LCD_InitStruct ->LCD_SEG > LCD_SEG_MAX
			|| LCD_InitStruct ->LCD_VLCD > LCD_VLCD_MAX
			|| LCD_InitStruct ->LCD_WFS > LCD_WFS_MAX
			|| LCD_InitStruct ->LCD_CLK > LCD_CLK_MAX
			|| LCD_InitStruct ->LCD_PRS > LCD_PRS_MAX
			|| LCD_InitStruct ->LCD_BVS > LCD_BVS_MAX
			|| LCD_InitStruct ->LCD_BIAS > LCD_BIAS_MAX
			|| LCD_InitStruct ->LCD_RT > LCD_RT_MAX
			|| LCD_InitStruct ->LCD_RS > LCD_RS_MAX
			|| LCD_InitStruct ->LCD_FLIK > LCD_FLIK_MAX
			|| LCD_InitStruct ->LCD_TOFF > LCD_TOFF_MAX
			|| LCD_InitStruct ->LCD_TON > LCD_TON_MAX) {
		return ERROR;
	}

	LCD_Reset();

	LCD->CON1.SEL = LCD_SEL_LCD; /* 选择LCD驱动器 */

	//LCD->CON0.COMS = LCD_InitStruct->LCD_COMS;/* 设置LCD驱动端口*/
	//LCD->SEL.SEG = LCD_InitStruct->LCD_SEG;
/*
	LCD->CON0.VLCDEN = LCD_InitStruct ->LCD_VLCD;
	LCD ->CON0.WFS = LCD_InitStruct->LCD_WFS;

	LCD ->CON0.CLK_SEL = LCD_InitStruct ->LCD_CLK;
	LCD ->CON0.PRS = LCD_InitStruct->LCD_PRS;

	LCD ->CON0.BIAS = LCD_InitStruct->LCD_BIAS;
	LCD ->CON0.BVS = LCD_InitStruct->LCD_BVS;

	if(LCD_InitStruct->LCD_RS== LCD_RS_60K_225K || LCD_InitStruct->LCD_RS== LCD_RS_60K_900K) {
		LCD ->CON0.RT = LCD_InitStruct->LCD_RT;
		LCD ->CON0.RS = LCD_InitStruct->LCD_RS;
	}
	else {
		LCD ->CON0.RS = LCD_InitStruct->LCD_RS;
	}


	if(LCD_InitStruct ->LCD_FLIK == LCD_FLIK_YES) {
		LCD->TWI.TOFF = LCD_InitStruct ->LCD_TOFF;
		LCD->TWI.TON = LCD_InitStruct ->LCD_TON;
		LCD->CON0.FLIK = LCD_FLIK_YES;
	}
	else {
		LCD->CON0.FLIK = LCD_FLIK_NO;
	}

	LCD_EN();

	return SUCCESS;
	*/

//}




/***************************************************************
  函数名：LCD_PixelWriteByte
  描  述：LCD 一次写8bit数据
  输入值：LCD_DD 	像素寄存器选择
  nByte 		1/4、2/4、3/4、4/4 8bit选择
  LCD_data		写入8bit数据
  输出值：无
  返回值：SUCCESS 成功
  ERROR 失败
 ***************************************************************/

uint32_t MASK_BYTE[] = {0xff,0xff00,0xff0000,0xff000000};

ErrorStatus  LCD_PixelWriteByte(LCD_TYPE_PIXEL LCD_DD, LCD_DD_BYTE nByte ,uint8_t LCD_data)
{

	LCD_DD_TypeDef *DD;
	if(nByte >LCD_Byte_MAX || LCD_DD>LCD_Pixel_MAX )
	{
		return ERROR;
	}
	/*
	switch (LCD_DD)
	{
	
		case LCD_Pixel_LCDD0:
			DD = (LCD_DD_TypeDef *)(&(LCD->D0));
			break;
		case LCD_Pixel_LCDD1:
			DD = (LCD_DD_TypeDef *)(&(LCD->D1));
			break;
		case LCD_Pixel_LCDD2:
			DD = (LCD_DD_TypeDef *)(&(LCD->D2));
			break;
		case LCD_Pixel_LCDD3:
			DD = (LCD_DD_TypeDef *)(&(LCD->D3));
			break;
		case LCD_Pixel_LCDD4:
			DD = (LCD_DD_TypeDef *)(&(LCD->D4));
			break;
		case LCD_Pixel_LCDD5:
			DD = (LCD_DD_TypeDef *)(&(LCD->D5));
			break;	
		case LCD_Pixel_LCDD6:
			DD = (LCD_DD_TypeDef *)(&(LCD->D6));
			break;
		default:
			return 	ERROR;
	}
	//DD->Byte[nByte] = LCD_data;
	*/
	return SUCCESS;
}

/***************************************************************
  函数名：LCD_PixelWriteHalfWord
  描  述：LCD 一次写16bit数据
  输入值：LCD_DD 	像素寄存器选择
  nHalfWord 	前/后16bit选择
  LCD_data		写入16bit数据
  输出值：无
  返回值：SUCCESS 成功
  ERROR 失败
 ***************************************************************/
 void LCD_PixelWriteHalfWord(unsigned char LCD_DD, unsigned char  nHalfWord , unsigned char LCD_data)
{
  unsigned char u8temp1;
	
	switch (LCD_DD)
	{
		case 1:
	u8temp1 = LCD_data;
	LCD->SEG15 = u8temp1&0x0f;
	LCD->SEG16 = u8temp1>>4;
			break;
		case 2:
	u8temp1 = LCD_data;
	LCD->SEG13 = u8temp1&0x0f;
	LCD->SEG14 |= u8temp1>>4;
			break;
		case 3:
	u8temp1 = LCD_data;
	LCD->SEG11 = u8temp1&0x0f;
	LCD->SEG12 |= u8temp1>>4;
			break;
		case 4:
	u8temp1 = LCD_data;
	LCD->SEG9 = u8temp1&0x0f;
	LCD->SEG10 = u8temp1>>4;
			break;
		case 5:
	u8temp1 = LCD_data;
	LCD->SEG7 = u8temp1&0x0f;
	LCD->SEG8 = u8temp1>>4;
			break;
		case 6:
	u8temp1 = LCD_data;
	LCD->SEG5 = u8temp1&0x0f;
	LCD->SEG6 = u8temp1>>4;
			break;
		case 7:
	u8temp1 = LCD_data;
	LCD->SEG38 = u8temp1&0x0f;
	LCD->SEG4= u8temp1>>4;
			break;		
				case 8:
	u8temp1 = LCD_data;
	LCD->SEG36 = u8temp1&0x0f;
	LCD->SEG37 = u8temp1>>4;
			break;		
	default: break;
	}
}

/***************************************************************
  函数名：LCD_PixelWriteWord
  描  述：LCD 一次写32bit数据
  输入值：LCD_DD 	像素寄存器选择
  LCD_data		写入32bit数据
  输出值：无
  返回值：SUCCESS 成功
  ERROR 失败
 ***************************************************************/
ErrorStatus  LCD_PixelWriteWord(LCD_TYPE_PIXEL LCD_DD,uint32_t LCD_data)
{
//	if(LCD_DD>LCD_Pixel_MAX)
		{
		return ERROR;
	}
	switch (LCD_DD)
	{/*
		case LCD_Pixel_LCDD0:
			LCD->D0.Word = LCD_data;
			break;
		case LCD_Pixel_LCDD1:
			LCD->D1.Word = LCD_data;
			break;
		case LCD_Pixel_LCDD2:
			LCD->D2.Word = LCD_data;
			break;
		case LCD_Pixel_LCDD3:
			LCD->D3.Word = LCD_data;
			break;
		case LCD_Pixel_LCDD4:
			LCD->D4.Word = LCD_data;
			break;
		case LCD_Pixel_LCDD5:
			LCD->D5.Word = LCD_data;
			break;
		case LCD_Pixel_LCDD6:
			LCD->D6.Word = LCD_data;
			break;		
		default:
			return 	ERROR;
			*/
	}
	return SUCCESS;
}


