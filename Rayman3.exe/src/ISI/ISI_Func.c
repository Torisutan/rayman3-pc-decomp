#include "ISI.h"
#include "GLI.h"

#include "MTH.h"

void ISI_ColISIToGEO(float *pfDst, const short *psSrc, long lCount)
{
    float       *pf    = pfDst;
    const short *ps    = psSrc;
    float       *pfEnd = pf + lCount * 4;

    while (pf < pfEnd)
    {
        *pf++ = (float)*ps++ * (1.0f / 255.0f);
        *pf++ = (float)*ps++ * (1.0f / 255.0f);
        *pf++ = (float)*ps++ * (1.0f / 255.0f);
        *pf++ = (float)*ps++ * (1.0f / 255.0f);
    }
}

void ISI_ColGEOToISI(short *psDst, const float *pfSrc, long lCount)
{
    long lX;
    long lY;
    long lZ;
    long lW;

    while (lCount--)
    {
        lX = (long)(pfSrc[0] * ISI_tdxColorCompFac);
        lY = (long)(pfSrc[1] * ISI_tdxColorCompFac);
        lZ = (long)(pfSrc[2] * ISI_tdxColorCompFac);
        lW = (long)(pfSrc[3] * ISI_tdxColorCompFac);
        if (lX < ISI_tdxColorCompMin) lX = ISI_tdxColorCompMin; else if (lX > ISI_tdxColorCompMax) lX = ISI_tdxColorCompMax;
        if (lY < ISI_tdxColorCompMin) lY = ISI_tdxColorCompMin; else if (lY > ISI_tdxColorCompMax) lY = ISI_tdxColorCompMax;
        if (lZ < ISI_tdxColorCompMin) lZ = ISI_tdxColorCompMin; else if (lZ > ISI_tdxColorCompMax) lZ = ISI_tdxColorCompMax;
        if (lW < ISI_tdxColorCompMin) lW = ISI_tdxColorCompMin; else if (lW > ISI_tdxColorCompMax) lW = ISI_tdxColorCompMax;
        psDst[0] = (short)lX;
        psDst[1] = (short)lY;
        psDst[2] = (short)lZ;
        psDst[3] = (short)lW;
        pfSrc += 4;
        psDst += 4;
    }
}

void FUN_00587730(unsigned long *p_ulDst, short *p_sSrc, long lCount, float *p_fLightMap)
{
    unsigned long *p_ul = p_ulDst;
    unsigned long *p_ulEnd = p_ul + lCount;
    long lR, lG, lB, lA;
    float x;
    short *p_sColor = p_sSrc;

    while (p_ul < p_ulEnd)
    {
        x = (*p_fLightMap >= 1.0f) ? 1.0f : *p_fLightMap;
        x = (float)sqrt(x);
        lR = (long)(p_sColor[0] * x);
        lG = (long)(p_sColor[1] * x);
        lB = (long)(p_sColor[2] * x);
        lA = (long)(p_sColor[3] * x);
        if (lR > 0xff) lR = 0xff; else if (lR < 0) lR = 0;
        if (lG > 0xff) lG = 0xff; else if (lG < 0) lG = 0;
        if (lB > 0xff) lB = 0xff; else if (lB < 0) lB = 0;
        if (lA > 0xff) lA = 0xff; else if (lA < 0) lA = 0;
        *p_ul++ = (((((lA << 8) | lR) << 8) | lG) << 8) | lB;
        p_sColor += 4;
        p_fLightMap++;
    }
}

void FUN_00587860(unsigned long *p_ulDst, short *p_sSrc, long lCount, float *p_fLightMap)
{
    unsigned long *p_ul = p_ulDst;
    unsigned long *p_ulEnd = p_ul + lCount;
    long lR, lG, lB, lA;
    float x;
    float xR, xG, xB, xA;
    short *p_sColor = p_sSrc;

    if (p_fLightMap)
    {
        while (p_ul < p_ulEnd)
        {
            x = (*p_fLightMap >= 1.0f) ? 1.0f : *p_fLightMap;
            xR = p_sColor[0] * 0.00390625f;
            xG = p_sColor[1] * 0.00390625f;
            xB = p_sColor[2] * 0.00390625f;
            xA = p_sColor[3] * 0.00390625f;
            lR = (long)(xR * xR * x * 256.0f);
            lG = (long)(xG * xG * x * 256.0f);
            lB = (long)(xB * xB * x * 256.0f);
            lA = (long)(xA * xA * x * 256.0f);
            if (lR > 0xff) lR = 0xff; else if (lR < 0) lR = 0;
            if (lG > 0xff) lG = 0xff; else if (lG < 0) lG = 0;
            if (lB > 0xff) lB = 0xff; else if (lB < 0) lB = 0;
            if (lA > 0xff) lA = 0xff; else if (lA < 0) lA = 0;
            *p_ul++ = (((((lA << 8) | lR) << 8) | lG) << 8) | lB;
            p_sColor += 4;
            p_fLightMap++;
        }
    }
    else
    {
        while (p_ul < p_ulEnd)
        {
            xR = p_sColor[0] * 0.00390625f;
            xG = p_sColor[1] * 0.00390625f;
            xB = p_sColor[2] * 0.00390625f;
            xA = p_sColor[3] * 0.00390625f;
            lR = (long)(xR * xR * 256.0f);
            lG = (long)(xG * xG * 256.0f);
            lB = (long)(xB * xB * 256.0f);
            lA = (long)(xA * xA * 256.0f);
            if (lR > 0xff) lR = 0xff; else if (lR < 0) lR = 0;
            if (lG > 0xff) lG = 0xff; else if (lG < 0) lG = 0;
            if (lB > 0xff) lB = 0xff; else if (lB < 0) lB = 0;
            if (lA > 0xff) lA = 0xff; else if (lA < 0) lA = 0;
            *p_ul++ = (((((lA << 8) | lR) << 8) | lG) << 8) | lB;
            p_sColor += 4;
        }
    }
}

void FUN_00587b40(unsigned long *p_ulDst, short *p_sSrc, long lCount, float *p_fTable)
{
    unsigned long *p_ul = p_ulDst;
    unsigned long *p_ulEnd = p_ul + lCount;
    long lR, lG, lB, lA;
    float xR, xG, xB;
    float xLum, xCoef;
    short *p_sColor = p_sSrc;

    if (p_fTable == 0)
    {
        while (p_ul < p_ulEnd)
        {
            lR = p_sColor[0];
            lG = p_sColor[1];
            lB = p_sColor[2];
            lA = p_sColor[3];
            if (lR > 0xff) lR = 0xff; else if (lR < 0) lR = 0;
            if (lG > 0xff) lG = 0xff; else if (lG < 0) lG = 0;
            if (lB > 0xff) lB = 0xff; else if (lB < 0) lB = 0;
            if (lA > 0xff) lA = 0xff; else if (lA < 0) lA = 0;
            *p_ul++ = (((((lA << 8) | lR) << 8) | lG) << 8) | lB;
            p_sColor += 4;
        }
    }
    else
    {
        while (p_ul < p_ulEnd)
        {
            lR = p_sColor[0];
            lG = p_sColor[1];
            lB = p_sColor[2];
            lA = p_sColor[3];
            xR = lR * (1.0f / 255.0f);
            xG = lG * (1.0f / 255.0f);
            xB = lB * (1.0f / 255.0f);
            if (*(long *)&xR & 0x80000000) xR = 0.0f;
            if (*(long *)&xG & 0x80000000) xG = 0.0f;
            if (*(long *)&xB & 0x80000000) xB = 0.0f;
            xLum = (MTH_M_xMax(xR, MTH_M_xMax(xG, xB)) + MTH_M_xMin(xR, MTH_M_xMin(xG, xB))) * 0.25f;
            if (xLum <= 0.5f)
            {
                xCoef = p_fTable[-(long)(xLum * -255.0f)];
                lR = (long)(lR * xCoef * xR);
                lG = (long)(lG * xCoef * xG);
                lB = (long)(lB * xCoef * xB);
            }
            if (lR > 0xff) lR = 0xff; else if (lR < 0) lR = 0;
            if (lG > 0xff) lG = 0xff; else if (lG < 0) lG = 0;
            if (lB > 0xff) lB = 0xff; else if (lB < 0) lB = 0;
            if (lA > 0xff) lA = 0xff; else if (lA < 0) lA = 0;
            *p_ul++ = (((((lA << 8) | lR) << 8) | lG) << 8) | lB;
            p_sColor += 4;
        }
    }
}
