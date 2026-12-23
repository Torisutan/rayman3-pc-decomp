#include "ISI.h"
#include "GLI.h"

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
