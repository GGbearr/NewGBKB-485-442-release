#ifndef __UART1_PROTO_H__
#define __UART1_PROTO_H__

/***********************************************************************************************************************
Frame structure constants
***********************************************************************************************************************/
#define DLTBASICLEN     12

#define FA_START1        0
#define FA_ADDR          1
#define FA_START2        7
#define FA_CONTROL       8
#define FA_LEN           9
#define FA_DATASTART    10

/***********************************************************************************************************************
Write data sub-field offsets
***********************************************************************************************************************/
#define WRITEDATA_DI    0x0A
#define WRITEDATA_PASS  0x0E
#define WRITEDATA_OP    0x12
#define WRITEDATA_DATA  0x16

/***********************************************************************************************************************
Control codes
***********************************************************************************************************************/
#define DLTCMD_READDATA   0x11
#define DLTCMD_WRITEDATA  0x14
#define DLTCMD_READADDR   0x13
#define DLTCMD_WRITEADDR  0x15

/***********************************************************************************************************************
Error codes
***********************************************************************************************************************/
#define DLTERR_NMBERR       0x01
#define DLTERR_ILLEGAL      0x03
#define DLTERR_BUYCOUNTERR  0x04
#define DLTERR_CODEERR      0x05
#define DLTERR_PSWBROKEN    0x06
#define DLTERR_PSWWRONG1    0x07
#define DLTERR_MONEYLIMERR  0x08
#define DLTERR_MONEYGETED   0x09
#define DLTERR_DNWRONG      0x10
#define DLTERR_AREAWRONG    0x11

#define DLTERR_MODE      0x31
#define DLTERR_PARA      0x32
#define DLTERR_PASS      0x33
#define DLTERR_WAY       0x34
#define DLTERR_LEN       0x35
#define DLTERR_DOOR      0x36
#define DLTERR_CMD       0x37
#define DLTERR_LOOP      0x38
#define DLTERR_NOTEXIST  0x39

#define DLT_OK   0
#define ERR      0
#define OK       1

/***********************************************************************************************************************
Protocol layer API
***********************************************************************************************************************/
unsigned char Proto_Parse(unsigned char *p);
void Proto_SendFrame(unsigned char *p);
void Proto_SendBytes(unsigned char *pData, unsigned short int u16Length);
unsigned char Proto_CheckCrc(unsigned char *p);
unsigned char Proto_CheckAddr(unsigned char *p);
unsigned char Proto_ReadAddr(unsigned char *p);
unsigned char Proto_WriteAddr(unsigned char *p);

#endif
