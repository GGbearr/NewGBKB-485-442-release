#include "main.h"
#include "data_access.h"

extern unsigned char PtMEM[MA_COUNT];
extern unsigned char PtDec[4];
extern uint16_t PowerValue;
extern int32_t Remain;

void Mem_ReadFullTable(unsigned char *dst)
{
    PtCopy(PtMEM, dst, 0, MA_COUNT);
}

uint8_t Mem_GetDecimal(uint8_t idx)
{
    return PtDec[idx];
}

uint16_t Mem_GetPower(void)
{
    return PowerValue;
}

uint16_t Mem_GetTotalEnergyRaw(void)
{
    return (uint16_t)((PtMEM[MA_TOTAL] << 8) | PtMEM[MA_TOTAL + 1]);
}

uint32_t Mem_GetAccumEnergy(void)
{
    return GetTE();
}

void Mem_GetMeterAddr(unsigned char *dst6)
{
    PtCopy(PtMEM + MA_DN, dst6, 0, 6);
}

void Mem_SetMeterAddr(const unsigned char *src6)
{
    PtCopy((unsigned char *)src6, PtMEM + MA_DN, 0, 6);
    CalCrcForPage(PtMEM);
    WriteMem_3BLOCK(PtMEM);
}

void Mem_SetPowerLimit(uint8_t val)
{
    PtMEM[MA_POWER] = val;
    CalCrcForPage(PtMEM);
    WriteMem_3BLOCK(PtMEM);
}

void Mem_ForceRelay(uint8_t state)
{
    WriteForce(state);
}

void Mem_PersistParams(void)
{
    CalCrcForPage(PtMEM);
    WriteMem_3BLOCK(PtMEM);
}

void Mem_ResetDeptUser(void)
{
    PtMEM[MA_DEPT]    = 0xFF;
    PtMEM[MA_USER]    = 0xFF;
    PtMEM[MA_USER + 1] = 0xFF;
    CalCrcForPage(PtMEM);
    WriteMem_3BLOCK(PtMEM);
}

void Mem_ClearAllData(void)
{
    ClearPtMEM(PtMEM, 1);
    RealClearCardPro();
    Remain = 0;
}

int32_t Mem_GetRemain(void)
{
    return Remain;
}

void Mem_SetRemain(int32_t val)
{
    Remain = val;
}
