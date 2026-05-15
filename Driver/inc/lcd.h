/***********************************************************************************************************************
* Copyright (C) All rights reserved.
***********************************************************************************************************************/

/***********************************************************************************************************************
* @file    lcd.h
* @brief   This file implements device driver for LCD module.
* @version 1.0.0
* @date    2022/8/24
***********************************************************************************************************************/
#ifndef LCD_H
#define LCD_H

/*LCD define*/
typedef struct {
	uint8_t mode;
	uint8_t waveform;
	uint8_t pattern;
	uint8_t displaymode;
	uint8_t clocksource;
	uint8_t boostvoltage;
	uint16_t segen0;
	uint16_t segen1;
	uint16_t segen2;
	uint16_t segen3;
	
}LCD_InitTypeDef;

/***********************************************************************************************************************
Macro definitions (Register bit)
***********************************************************************************************************************/
/*
    LCD mode register 0 (LCDM0)
*/
/* LCD drive voltage generator selection (MDSET1, MDSET0) */
#define _00_LCD_VOLTAGE_MODE_INITIALVALUE (0x00U) /* Internal resistance division method */
#define _40_LCD_VOLTAGE_MODE_INTERNAL     (0x40U) /* internal voltage boosting method */
#define _80_LCD_VOLTAGE_MODE_CAPACITOR    (0x80U) /* capacitor split method */
#define _C0_LCD_VOLTAGE_MODE_EXTERNAL     (0xC0U) /* external resistance division method */
/* LCD display waveform selection (LWAVE) */
#define _00_LCD_DISPLAY_WAVEFORM_A        (0x00U) /* A waveform */
#define _20_LCD_DISPLAY_WAVEFORM_B        (0x20U) /* B waveform */
/* LCD time slices and bias mode (LDTY2 - LDTY0, LBAS1, LBAS0) */
#define _16_LCD_DISPLAY_MODE0             (0x16U) /* 8 time slices, 1/4 bias mode */
#define _0D_LCD_DISPLAY_MODE1             (0x0DU) /* 4 time slices, 1/3 bias mode */
#define _09_LCD_DISPLAY_MODE2             (0x09U) /* 3 time slices, 1/3 bias mode */
#define _08_LCD_DISPLAY_MODE3             (0x08U) /* 3 time slices, 1/2 bias mode */
#define _04_LCD_DISPLAY_MODE4             (0x04U) /* 2 time slices, 1/2 bias mode */
#define _00_LCD_DISPLAY_STATIC            (0x00U) /* A waveform external resistance division method: static */

/*
    LCD mode register 1 (LCDM1)
*/
/* LCD display enable/disable (LCDON, SCOC) */
#define _00_LCD_DISPLAY_GROUNG            (0x00U) /* output ground level to segment/common pin */
#define _40_LCD_DISPLAY_OFF               (0x40U) /* display off (all segment outputs are deselected) */
#define _C0_LCD_DISPLAY_ON                (0xC0U) /* display on */
/* Voltage boost circuit and capacitor split circuit operation enable/disable (VLCON) */
#define _00_LCD_BOOST_CAPACITOR_DISABLE   (0x00U) /* stops voltage boost and capacitor split operation */
#define _20_LCD_BOOST_CAPACITOR_ENABLE    (0x20U) /* enables voltage boost and capacitor split operation */
/* Display data area control (BLON, LCDSEL) */
#define _00_LCD_DISPLAY_PATTERN_A         (0x00U) /* displaying an A-pattern area data */
#define _08_LCD_DISPLAY_PATTERN_B         (0x08U) /* displaying a B-pattern area data */
#define _10_LCD_DISPLAY_PATTERN_AB        (0x10U) /* blinking display alternately A-pattern and B-pattern area data */
/* Control of default value of voltage boosting pin (LCDVLM) */
#define _00_LCD_VOLTAGE_STOP              (0x00U) /* stops initialization control of voltage boosting pin operation */
#define _01_LCD_VOLTAGE_ENABLE            (0x01U) /* enables initialization control of voltage boosting pin operation */

/*
    LCD clock control register (LCDC0)
*/
/* LCD clock (LCDCL) selection (LCDC05 - LCDC00) */
#define _04_LCD_CLOCK_FSUB_FIL_5           (0x04U) /* fSUB/2^5 or fIL/2^5 */
#define _05_LCD_CLOCK_FSUB_FIL_6           (0x05U) /* fSUB/2^6 or fIL/2^6 */
#define _06_LCD_CLOCK_FSUB_FIL_7           (0x06U) /* fSUB/2^7 or fIL/2^7 */
#define _07_LCD_CLOCK_FSUB_FIL_8           (0x07U) /* fSUB/2^8 or fIL/2^8 */
#define _08_LCD_CLOCK_FSUB_FIL_9           (0x08U) /* fSUB/2^9 or fIL/2^9 */
#define _09_LCD_CLOCK_FSUB_10              (0x09U) /* fSUB/2^10 */
/* LCD clock (LCDCL) selection (LCDC05 - LCDC00) */
#define _13_LCD_CLOCK_FMAIN_10             (0x13U) /* fMAIN/2^10 */
#define _14_LCD_CLOCK_FMAIN_11             (0x14U) /* fMAIN/2^11 */
#define _15_LCD_CLOCK_FMAIN_12             (0x15U) /* fMAIN/2^12 */
#define _16_LCD_CLOCK_FMAIN_13             (0x16U) /* fMAIN/2^13 */
#define _17_LCD_CLOCK_FMAIN_14             (0x17U) /* fMAIN/2^14 */
#define _18_LCD_CLOCK_FMAIN_15             (0x18U) /* fMAIN/2^15 */
#define _19_LCD_CLOCK_FMAIN_16             (0x19U) /* fMAIN/2^16 */
#define _1A_LCD_CLOCK_FMAIN_17             (0x1AU) /* fMAIN/2^17 */
#define _1B_LCD_CLOCK_FMAIN_18             (0x1BU) /* fMAIN/2^18 */
#define _2B_LCD_CLOCK_FMAIN_19             (0x2BU) /* fMAIN/2^19 */

/*
    LCD boost level control register (VLCD)
*/
/* Reference voltage selection (contrast adjustment) (VLCD4 - VLCD0) */
#define _03_LCD_BOOST_VOLTAGE_100V        (0x03U) /* 1.00 V (1/3 bias: 3.00 V; 1/4 bias: 4.00 V) */
#define _04_LCD_BOOST_VOLTAGE_105V        (0x04U) /* 1.05 V (1/3 bias: 3.15 V; 1/4 bias: 4.20 V) */
#define _05_LCD_BOOST_VOLTAGE_110V        (0x05U) /* 1.10 V (1/3 bias: 3.30 V; 1/4 bias: 4.40 V) */
#define _06_LCD_BOOST_VOLTAGE_115V        (0x06U) /* 1.15 V (1/3 bias: 3.45 V; 1/4 bias: 4.60 V) */
#define _07_LCD_BOOST_VOLTAGE_120V        (0x07U) /* 1.20 V (1/3 bias: 3.60 V; 1/4 bias: 4.80 V) */
#define _08_LCD_BOOST_VOLTAGE_125V        (0x08U) /* 1.25 V (1/3 bias: 3.75 V; 1/4 bias: 5.00 V) */
#define _09_LCD_BOOST_VOLTAGE_130V        (0x09U) /* 1.30 V (1/3 bias: 3.90 V; 1/4 bias: 5.20 V) */
#define _0A_LCD_BOOST_VOLTAGE_135V        (0x0AU) /* 1.35 V (1/3 bias: 4.05 V; 1/4 bias: setting prohibited) */
#define _0B_LCD_BOOST_VOLTAGE_140V        (0x0BU) /* 1.40 V (1/3 bias: 4.20 V; 1/4 bias: setting prohibited) */
#define _0C_LCD_BOOST_VOLTAGE_145V        (0x0CU) /* 1.45 V (1/3 bias: 4.35 V; 1/4 bias: setting prohibited) */
#define _0D_LCD_BOOST_VOLTAGE_150V        (0x0DU) /* 1.50 V (1/3 bias: 4.50 V; 1/4 bias: setting prohibited) */
#define _0E_LCD_BOOST_VOLTAGE_155V        (0x0EU) /* 1.55 V (1/3 bias: 4.65 V; 1/4 bias: setting prohibited) */
#define _0F_LCD_BOOST_VOLTAGE_160V        (0x0FU) /* 1.60 V (1/3 bias: 4.80 V; 1/4 bias: setting prohibited) */
#define _10_LCD_BOOST_VOLTAGE_165V        (0x10U) /* 1.65 V (1/3 bias: 4.95 V; 1/4 bias: setting prohibited) */
#define _11_LCD_BOOST_VOLTAGE_170V        (0x11U) /* 1.70 V (1/3 bias: 5.10 V; 1/4 bias: setting prohibited) */
#define _12_LCD_BOOST_VOLTAGE_175V        (0x12U) /* 1.75 V (1/3 bias: 5.25 V; 1/4 bias: setting prohibited) */

/* 
    LCD input switch control register (ISCLCD)
*/
/* VL3/P125 pin schmitt trigger buffer control (ISCVL3) */
#define _02_LCD_VLx_BUFFER_VALID          (0x02U) /* VLx pin buffer control valid */
#define _00_LCD_VLx_BUFFER_INVALID        (0x00U) /* VLx pin buffer control invalid */
/* CAPL/P126, CAPH/P127 pins schmitt trigger buffer control (ISCCAP) */
#define _01_LCD_CAPLH_BUFFER_VALID        (0x01U) /* CAPL, CAPH pins buffer control valid */
#define _00_LCD_CAPLH_BUFFER_INVALID      (0x00U) /* CAPL, CAPH pins buffer control invalid */

/***********************************************************************************************************************
Macro definitions
***********************************************************************************************************************/

/***********************************************************************************************************************
Typedef definitions
***********************************************************************************************************************/

/***********************************************************************************************************************
Global functions
***********************************************************************************************************************/
void LCD_Init(LCD_InitTypeDef* pLCDInit);
void LCD_Start(void);
void LCD_Stop(void);
void LCD_Voltage_On(void);
void LCD_Voltage_Off(void);
//特殊字符代码宏定义
#define CHAR_HIDDEN  10
#define CHAR_A       11
#define CHAR_B       12
#define CHAR_C       13
#define CHAR_D       14
#define CHAR_E       15
#define CHAR_F       16

#define CHAR_H       17
#define CHAR_J       18
#define CHAR_L       19
#define CHAR_N       20
#define CHAR_O       21
#define CHAR_P       22
#define CHAR_Q       23
#define CHAR_R       24
#define CHAR_S       25
#define CHAR_T       26
#define CHAR_U       27
#define CHAR_Y       28
#define CHAR_LINE    29

#define CHAR_OFF    						0X01
#define CHAR_ON      				    0X02
#define CHAR_TOTAL              0X04
#define CHAR_REMAIN             0X08
#define CHAR_DP                 0X10//右边数第二个小数点
#define CHAR_DP2                0X20//右边数第一个小数点
#define CHAR_READCARDSUCCESS    0X40
#define CHAR_READCARDfAIL       0X80

#define LCD_IDLE	      0                
#define LCD_DEPTNMB     1
#define LCD_USERNMB	    2
#define LCD_BUYCOUNT    3
#define LCD_BUY_TOTAL   4
#define LCD_ALARM       5
#define LCD_POWERLIM    6
#define LCD_REMAIN	    7   			
#define LCD_TOTALUSE		8
#define LCD_REV					9
#define LCD_POVER				10
#define LCD_POWERDIS		11
#define LCD_CHECKDIS		12	
#define LCD_CLEAR				13
#define LCD_ALLDIS			14
#define LCD_SHUTALARM		15
#define LCD_OWN					16
#define LCD_MEMERR			17
#define LCD_CARDERR			18
#define LCD_FORCEOFF		19	
#define LCD_FORCEON			20	
#define LCD_LOCK				21
#define LCD_LOCKTIME		22

#define LCD_CHECK		       23
#define LCD_BUY		         24
#define LCD_BUY0		       25
#define LCD_USERCARDERR    26
#define LCD_TESTCARDERR    27
#define LCD_CLEARCARD      28 
#define LCD_CLEARCARDERR   29 
#define LCD_CHECKCARD   	 30 
#define LCD_CHECKCARDERR   31 
#define LCD_CHANGCARD      32 
#define LCD_CHANGCARDERR   33 
#define LCD_JDQCARD        34 
#define LCD_JDQCARDERR     35
#define LCD_PARACARD       36 
#define LCD_PARACARDERR    37
#define LCD_OWNCARDERR     38
#define LCD_LOCKCARDERR    39
#define LCD_CLOSECARD      40 
#define LCD_CLOSECARDERR   41 
#define LCD_FORCECARDERR   42 
#define LCD_FORCERET			 43
#define LCD_UNKNOWCARDERR	 44
#define LCD_LOCKTIMEOUT	   45
#define LCD_OWNALARM			 46

#define LCD_JDQSTATON       1
#define LCD_JDQSTATOFF      2

void LCDInit(void);     //LCD显示初始化子程序
void Lcd_WriteAll(void);
void Lcd_ClearAll(void);
//void Led_Dis1Digit(uint8_t pos,uint8_t dig,uint8_t dp);
//void Led_DisByte(uint8_t pos,uint8_t byt);
//void Led_Dis2Bcd(unsigned char pos,unsigned char byt);
//void Led_Dis3Bcd(unsigned char pos,unsigned char byt);
//void Led_DisUint32_t(uint32_t numb,unsigned char dp_dig,unsigned char flag_hidden);
//void Dis_TestCount(void);
//void Dis_Dept(void);
//void Dis_User(void);
//void Dis_BuyCount(void);
//void Dis_Buy(void);
//void Dis_Alarm(void);
//void Dis_PowerLim(void);
//void Dis_Own(void);
//void Dis_Remain(void);
//void Dis_TotalUse(void);
//void Dis_Rev(void);
//void Dis_PowerDis(void);
//void Dis_Err(unsigned char en);
//void Dis_Fn(unsigned char fn);
//void Dis_ForceOn(void);
//void Dis_ForceOff(void);
void LcdTest(void);
void DisplayProcess(void);
/* Start user code for function. Do not edit comment generated here */
/* End user code. Do not edit comment generated here */
#endif
