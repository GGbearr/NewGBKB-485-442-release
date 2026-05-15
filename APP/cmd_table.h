#ifndef __CMD_TABLE_H__
#define __CMD_TABLE_H__

#define OP_READ   0x11
#define OP_WRITE  0x14

typedef struct {
    uint32_t di;
    uint8_t  op;
    uint8_t  req_len;
    unsigned char (*handler)(unsigned char *p);
} CmdEntry;

/***********************************************************************************************************************
Data Identifier constants
***********************************************************************************************************************/
#define DI_READDATA      0xEEEF0101
#define RLEN_READDATA    4
#define SLEN_READDATA    52

#define DI_WRITEADDR     0xEEEF0003
#define RLEN_WRITEADDR   18
#define SLEN_WRITEADDR   0

#define DI_WRITETN       0xEEEF0002
#define RLEN_WRITETN     13
#define SLEN_WRITETN     0

#define DI_WRITEPARA     0xEEEF0004
#define RLEN_WRITEPARA   16
#define SLEN_WRITEPARA   0

#define DI_WRITEFORCE    0xEEEF0007
#define RLEN_WRITEFORCE  13
#define SLEN_WRITEFORCE  0

#define DI_CLEAR         0xEFFEAAAA
#define RLEN_CLEAR       13
#define SLEN_CLEAR       0

#define DI_READTE        0x00000000
#define RLEN_READTE      4
#define SLEN_READTE      8

#define DI_READZXTE      0x00010000
#define RLEN_READZXTE    4
#define SLEN_READZXTE    8

#define CMD_COUNT  (sizeof(g_cmd_table) / sizeof(CmdEntry))

unsigned char CmdDispatch(unsigned char *p, unsigned char op);
extern const CmdEntry g_cmd_table[];

#endif
