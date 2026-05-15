#include "main.h"
#include "data_access.h"

extern unsigned char flag_disstate;
unsigned char Flag_RelayOff;
extern unsigned char flag_InsertingCard;

unsigned char Handler_ReadAllData(unsigned char *p)
{
    ClearP(p + FA_DATASTART, SLEN_READDATA);
    Mem_ReadFullTable(p + FA_DATASTART + 4);
    p[FA_DATASTART + 36] = Mem_GetDecimal(0);
    p[FA_DATASTART + 37] = Mem_GetDecimal(2);
    p[FA_DATASTART + 38] = REV;
    p[FA_DATASTART + 39] = 0x00;
    Flag_RelayOff = flag_disstate - 1;
    p[FA_DATASTART + 39] += (Flag_RelayOff * 0x80);
    IntToPt2(Mem_GetPower(), p + FA_DATASTART + 40);
    p[FA_LEN] = SLEN_READDATA;
    return DLT_OK;
}

unsigned char Handler_WritePara(unsigned char *p)
{
    Mem_SetPowerLimit(p[WRITEDATA_DATA]);
    p[FA_LEN] = 0;
    return DLT_OK;
}

unsigned char Handler_WriteAddr(unsigned char *p)
{
    if (flag_InsertingCard == 1)
    {
        Mem_SetMeterAddr(p + WRITEDATA_DATA);
    }
    p[FA_LEN] = 0;
    return DLT_OK;
}
