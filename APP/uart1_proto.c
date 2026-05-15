#include "main.h"
#include "uart1_proto.h"
#include "cmd_table.h"

#define RS485_RE_EN    PORT_SetBit(PORTD, PIN4)
#define RS485_SEND_EN  PORT_ClrBit(PORTD, PIN4)

extern unsigned short int g_u16Com1Lth01;
extern unsigned char g_u8Com1Buf01[];
extern volatile uint16_t g_uart1_tx_count;

extern unsigned char PtMEM[MA_COUNT];
extern void PtCopy(unsigned char *source, unsigned char *target, unsigned char start, unsigned char count);
extern unsigned char IsPEqu(unsigned char *left, unsigned char *right, unsigned char count);
extern void UlongToBCD(unsigned long lng, unsigned char *p);
extern void PtCopy1(unsigned char *source, unsigned char *target, unsigned char start, unsigned char count);
extern void delay1us(uint32_t u32Cnt);

unsigned char Standard845;
static unsigned char TABLE_BROADCAST[6] = {0x99,0x99,0x99,0x99,0x99,0x99};
static unsigned char TABLE_TP[6]        = {0xAA,0xAA,0xAA,0xAA,0xAA,0xAA};

void Proto_SendBytes(unsigned char *pSendData, unsigned short int u16Length)
{
    unsigned char ctime_send_wait;
    INTC_ClearPendingIRQ(ST1_IRQn);
    RS485_SEND_EN;
    UART1_Send(pSendData, u16Length);
    ctime_send_wait = 250;
    while (ctime_send_wait--)
    {
        if (g_uart1_tx_count != 0)
        {
            delay1us(9000);
        }
        else
        {
            break;
        }
    }
    RS485_RE_EN;
    delay1us(200);
}

void Proto_SendFrame(unsigned char *p)
{
    unsigned char i;
    unsigned char crc;
    unsigned char end, ctime_send_wait;
    crc = 0;
    for (i = 0; i < p[FA_LEN]; i++)
    {
        p[FA_DATASTART + i] += 0x33;
    }
    end = (unsigned char)(p[FA_LEN] + 10);
    for (i = 0; i < end; i++)
        crc += p[i];
    p[end] = crc;
    p[end + 1] = 0x16;
    UART1_Start();
    RS485_SEND_EN;
    UART1_Send(p, p[FA_LEN] + 12);
    ctime_send_wait = 250;
    while (ctime_send_wait--)
    {
        if (g_uart1_tx_count != 0)
        {
            delay1us(9000);
        }
        else
        {
            break;
        }
    }
    RS485_RE_EN;
}

unsigned char Proto_CheckCrc(unsigned char *p)
{
    unsigned char i;
    unsigned char crc;
    unsigned char end;
    crc = 0;
    end = (unsigned char)(p[FA_LEN] + 10);
    for (i = 0; i < end; i++)
        crc += p[i];
    if (p[end] != crc) return(ERR);
    if (p[end + 1] != 0x16) return(ERR);
    for (i = 0; i < p[FA_LEN]; i++)
    {
        p[FA_DATASTART + i] -= 0x33;
    }
    return(OK);
}

unsigned char Proto_CheckAddr(unsigned char *p)
{
    unsigned char i;
    unsigned char pdec[5];
    UlongToBCD(Pt2ToInt(PtMEM + MA_USER), pdec);
    i = p[0];
    if (i == BYTN)
    {
        if (p[5] == PtMEM[MA_TN]) return(TRUE);
        return(FALSE);
    }
    if (i == BYUN)
    {
        if (IsPEqu(p + 3, PtMEM + MA_DEPT, 3) == LREQU) return(TRUE);
        return(FALSE);
    }
    if (IsPEqu(p, TABLE_TP, 6) == LREQU) return(TRUE);
    for (i = 0; i < 6; i++)
    {
        if ((p[i] != 0xaa) && (p[i] != PtMEM[MA_DN + i]))
            break;
    }
    if (i == 6)
    {
        Standard845 = 0;
        return(TRUE);
    }
    else
    {
        for (i = 0; i < 6; i++)
        {
            if ((p[6 - i - 1] != 0xaa) && (p[6 - i - 1] != PtMEM[MA_DN + i])) break;
        }
        if (i == 6)
        {
            Standard845 = 1;
            return(TRUE);
        }
        else
        {
            return(FALSE);
        }
    }
    return(TRUE);
}

unsigned char Proto_ReadAddr(unsigned char *p)
{
    if (p[FA_LEN] != 0) return(DLTERR_LEN);
    p[FA_ADDR]     = PtMEM[MA_DN + 5];
    p[FA_ADDR + 1] = PtMEM[MA_DN + 4];
    p[FA_ADDR + 2] = PtMEM[MA_DN + 3];
    p[FA_ADDR + 3] = PtMEM[MA_DN + 2];
    p[FA_ADDR + 4] = PtMEM[MA_DN + 1];
    p[FA_ADDR + 5] = PtMEM[MA_DN];
    p[FA_DATASTART]     = PtMEM[MA_DN + 5];
    p[FA_DATASTART + 1] = PtMEM[MA_DN + 4];
    p[FA_DATASTART + 2] = PtMEM[MA_DN + 3];
    p[FA_DATASTART + 3] = PtMEM[MA_DN + 2];
    p[FA_DATASTART + 4] = PtMEM[MA_DN + 1];
    p[FA_DATASTART + 5] = PtMEM[MA_DN];
    return(DLT_OK);
}

unsigned char Proto_WriteAddr(unsigned char *p)
{
    if (p[FA_LEN] != 6) return(DLTERR_LEN);
    PtMEM[MA_DN + 5] = p[FA_DATASTART];
    PtMEM[MA_DN + 4] = p[FA_DATASTART + 1];
    PtMEM[MA_DN + 3] = p[FA_DATASTART + 2];
    PtMEM[MA_DN + 2] = p[FA_DATASTART + 3];
    PtMEM[MA_DN + 1] = p[FA_DATASTART + 4];
    PtMEM[MA_DN]     = p[FA_DATASTART + 5];
    CalCrcForPage(PtMEM);
    WriteMem_3BLOCK(PtMEM);
    return(DLT_OK);
}

unsigned char Proto_Parse(unsigned char *p)
{
    unsigned char ret;

    if (p[FA_START1] != 0x68) return(ERR);
    if (p[FA_START2] != 0x68) return(ERR);
    if (g_u8Com1Buf01[0] != 0x68) return(ERR);
    if (g_u16Com1Lth01 != (p[FA_LEN] + 12)) return(ERR);
    if ((p[g_u16Com1Lth01 - 1] != 0x16)) return(ERR);
    if (Proto_CheckCrc(p) == ERR) return(ERR);
    if ((p[FA_CONTROL] & 0xE0) != 0) return(ERR);

    if (IsPEqu(p + FA_ADDR, TABLE_BROADCAST, 6) == LREQU) { /* broadcast */ }
    else if (Proto_CheckAddr(p + FA_ADDR) == TRUE) { /* unicast */ }
    else return(FALSE);

    if (Standard845 == 1)
        PtCopy1(PtMEM + MA_DN, p + FA_ADDR, 0, 6);
    else
        PtCopy(PtMEM + MA_DN, p + FA_ADDR, 0, 6);

    if (p[FA_CONTROL] == DLTCMD_READDATA || p[FA_CONTROL] == DLTCMD_WRITEDATA)
    {
        ret = CmdDispatch(p, p[FA_CONTROL]);
        if (ret == DLT_OK)
        {
            p[FA_CONTROL] |= 0x80;
            Proto_SendFrame(p);
        }
        return ret;
    }
    else if (p[FA_CONTROL] == DLTCMD_READADDR)
    {
        ret = Proto_ReadAddr(p);
        if (ret == DLT_OK)
        {
            p[FA_CONTROL] |= 0x80;
            p[FA_LEN] = 6;
            Proto_SendFrame(p);
        }
        return ret;
    }
    else if (p[FA_CONTROL] == DLTCMD_WRITEADDR)
    {
        ret = Proto_WriteAddr(p);
        if (ret == DLT_OK)
        {
            p[FA_CONTROL] |= 0x80;
            p[FA_LEN] = 6;
            Proto_SendFrame(p);
        }
        return ret;
    }
    return ERR;
}
