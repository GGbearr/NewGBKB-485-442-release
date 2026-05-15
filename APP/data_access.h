#ifndef __DATA_ACCESS_H__
#define __DATA_ACCESS_H__

void Mem_ReadFullTable(unsigned char *dst);
uint8_t  Mem_GetDecimal(uint8_t idx);
uint16_t Mem_GetPower(void);

uint16_t Mem_GetTotalEnergyRaw(void);
uint32_t Mem_GetAccumEnergy(void);

void Mem_GetMeterAddr(unsigned char *dst6);
void Mem_SetMeterAddr(const unsigned char *src6);
void Mem_SetPowerLimit(uint8_t val);

void Mem_ForceRelay(uint8_t state);
void Mem_PersistParams(void);
void Mem_ResetDeptUser(void);
void Mem_ClearAllData(void);

int32_t  Mem_GetRemain(void);
void     Mem_SetRemain(int32_t val);

#endif
