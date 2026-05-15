#include "main.h"
#include "data_access.h"

unsigned char Handler_WriteForce(unsigned char *p)
{
    Mem_ForceRelay(p[WRITEDATA_DATA]);
    if ((IsClearMode() == TRUE) || (IsTestMode() == TRUE))
    {
        Mem_ResetDeptUser();
    }
    else
    {
        Mem_PersistParams();
    }
    p[FA_LEN] = 0;
    return DLT_OK;
}

unsigned char Handler_Clear(unsigned char *p)
{
    if (p[WRITEDATA_DATA] == 0x96)
    {
        Mem_ClearAllData();
    }
    p[FA_LEN] = 0;
    return DLT_OK;
}
