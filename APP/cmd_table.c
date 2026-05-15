#include "main.h"
#include "cmd_table.h"

#include "handler_energy.h"
#include "handler_param.h"
#include "handler_control.h"

extern signed long Pt4ToLong(unsigned char *p);

const CmdEntry g_cmd_table[] = {
    { DI_READDATA,   OP_READ,  RLEN_READDATA,   Handler_ReadAllData },
    { DI_READTE,     OP_READ,  RLEN_READTE,     Handler_ReadTotalEnergy },
    { DI_READZXTE,    OP_READ,  RLEN_READZXTE,    Handler_ReadZxTotalEnergy },
    { DI_WRITEADDR,  OP_WRITE, RLEN_WRITEADDR,  Handler_WriteAddr },
    { DI_WRITEPARA,  OP_WRITE, RLEN_WRITEPARA,  Handler_WritePara },
#ifdef __DLT645_RED__
    { DI_WRITETN,    OP_WRITE, RLEN_WRITETN,    Handler_WriteTn },
#endif
    { DI_WRITEFORCE, OP_WRITE, RLEN_WRITEFORCE, Handler_WriteForce },
    { DI_CLEAR,      OP_WRITE, RLEN_CLEAR,      Handler_Clear },
};

unsigned char CmdDispatch(unsigned char *p, unsigned char op)
{
    uint32_t di;
    unsigned char i;

    di = (uint32_t)Pt4ToLong(p + FA_DATASTART);
    for (i = 0; i < CMD_COUNT; i++)
    {
        if (g_cmd_table[i].di == di && g_cmd_table[i].op == op)
        {
            if (p[FA_LEN] != g_cmd_table[i].req_len)
                return DLTERR_LEN;
            return g_cmd_table[i].handler(p);
        }
    }
    return DLTERR_PARA;
}
