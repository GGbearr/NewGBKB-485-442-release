/*********************************************************
 *Copyright (C), 2015, Shanghai Eastsoft Microelectronics Co., Ltd.
 *文件名:  lib_flashiap.h
 *作  者:  ESM Application Team 
 *版  本:  V1.01
 *日  期:  2016/11/01
 *描  述:  FlashIAP库函数头文件
 *备  注:  适用于HRSDK-GDB-8P506
 本软件仅供学习和演示使用，对用户直接引用代码所带来的风险或后果不承担任何法律责任。
 **********************************************************/
#ifndef __LIBIAP_H__
#define __LIBIAP_H__


#include "main.h"

/* Register UnLock */
#define IAP_RegUnLock()		(FMC->FLSECPR = 0x5AA5F15 )
#define IAP_RegLock()		(FMC->FLSECPR = 0x5AA5F14)

/* IAP Enable */
#define IAP_Enable()		;
#define IAP_Disable()		;
/* Flash IAP request */
#define IAP_REQ()		;
#define IAP_REQ_END()	;


/* IAP Function */
ErrorStatus IAP_Unlock(void);
ErrorStatus IAP_WriteEnd(void);
ErrorStatus IAP_ErasePage(uint8_t Page_Addr);
ErrorStatus IAP_WriteCont(uint8_t Unit_addr, uint8_t Page_addr, uint32_t Data32);
ErrorStatus IAP_WriteWord(uint8_t Unit_addr, uint8_t Page_addr, uint32_t Data32);
ErrorStatus IAP_Read(uint32_t *Ram_Addr, uint32_t Flash_Addr, uint8_t Len);

#endif
