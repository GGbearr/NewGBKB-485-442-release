#include "main.h"

void delay1us(uint32_t u32Cnt)
{
    unsigned char i;
    while (u32Cnt-- > 0)
    {
        for (i = 1; i > 0; i--);
    }
}

void ClearPt(unsigned char *p, unsigned char cnt)
{
    unsigned char i;
    for (i = 0; i < cnt; i++)
    {
        p[i] = 0;
    }
}

void UlongToBCD(unsigned long lng, unsigned char *p)
{
    signed char i, j;
    unsigned char cy, cy1;
    ClearPt(p, 5);
    for (i = 0; i < 32; i++)
    {
        cy = (unsigned char)(lng >> 31);
        lng = lng << 1;
        for (j = 0; j < 5; j++)
        {
            cy1 = (unsigned char)(p[j] >> 7);
            p[j] = (unsigned char)(p[j] << 1);
            p[j] = (unsigned char)(p[j] | cy);
            cy = cy1;
        }
        if (i == 31) return;
        for (j = 0; j < 5; j++)
        {
            cy = (unsigned char)(p[j] + 0x03);
            if ((cy & 0x08) == 0x08)
            {
                p[j] = cy;
            }
            cy = (unsigned char)(p[j] + 0x30);
            if ((cy & 0x80) == 0x80)
            {
                p[j] = cy;
            }
        }
    }
}

signed long Pt4ToLong(unsigned char *p)
{
    signed long lng;
    lng = p[0];
    lng <<= 8;
    lng |= p[1];
    lng <<= 8;
    lng |= p[2];
    lng <<= 8;
    lng |= p[3];
    return(lng);
}

void PtCopy1(unsigned char *source, unsigned char *target, unsigned char start, unsigned char count)
{
    unsigned char i;
    for (i = 0; i < count; i++)
        target[count - i - 1] = source[start + i];
}
