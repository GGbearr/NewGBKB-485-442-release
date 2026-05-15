#include "main.h"
#include "data_access.h"

extern unsigned char Standard845;
extern void UlongToBCD(unsigned long lng, unsigned char *p);

unsigned char Handler_ReadTotalEnergy(unsigned char *p)
{
    unsigned long bc;
    unsigned char pb[5];

    ClearP(p + FA_DATASTART, SLEN_READTE);
    if (Standard845 == 0)
    {
        uint16_t raw = Mem_GetTotalEnergyRaw();
        p[14] = 0x00;
        p[15] = (uint8_t)(raw >> 8);
        p[16] = (uint8_t)(raw & 0xFF);
        p[17] = Mem_GetDecimal(2);
    }
    else
    {
        bc = Mem_GetAccumEnergy();
        bc *= 10;
        UlongToBCD(bc, pb);
        PtCopy(pb, p + FA_DATASTART + 4, 0, 4);
    }
    p[FA_LEN] = SLEN_READTE;
    return DLT_OK;
}

unsigned char Handler_ReadZxTotalEnergy(unsigned char *p)
{
    unsigned long bc;
    unsigned char pb[5];

    ClearP(p + FA_DATASTART, SLEN_READZXTE);
    if (Standard845 == 0)
    {
        uint16_t raw = Mem_GetTotalEnergyRaw();
        p[14] = 0x00;
        p[15] = (uint8_t)(raw >> 8);
        p[16] = (uint8_t)(raw & 0xFF);
        p[17] = Mem_GetDecimal(2);
    }
    else
    {
        bc = Mem_GetAccumEnergy();
        bc *= 10;
        UlongToBCD(bc, pb);
        PtCopy(pb, p + FA_DATASTART + 4, 0, 4);
    }
    p[FA_LEN] = SLEN_READZXTE;
    return DLT_OK;
}
