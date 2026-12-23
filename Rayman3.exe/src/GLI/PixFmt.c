#include "GLI.h"
#include "acp_base.h"

#include "ENG.h"
#include <stddef.h>
#include "GLD.h"

struct GLD_stDevice * __cdecl GLD_pGetDevice(GLD_tdhDevice hDev);
extern struct tdstGliCaps_ GLI_g_stCaps;

#define GLI_PC_C_lMaxDefinedPixelFormat 16
struct GLD_stPixelFormat
{
    ACP_tdxIndex  xFormatNumber;
    ACP_tdxBool   bAlpha;
    long          lPixelNbBits;
    unsigned long ulPixelMask;
    long          lPixelNbBytes;
    long          lRedNbBits;
    long          lRedShift;
    unsigned long ulRedMask;
    long          lGreenNbBits;
    long          lGreenShift;
    unsigned long ulGreenMask;
    long          lBlueNbBits;
    long          lBlueShift;
    unsigned long ulBlueMask;
    long          lAlphaNbBits;
    long          lAlphaShift;
    unsigned long ulAlphaMask;
};
static struct GLD_stPixelFormat GLD_g_aDEFstDefinedPixelFormats[GLI_PC_C_lMaxDefinedPixelFormat] = {

    { 0x0, 0, 0x00, 0x00000000, 0, 0, 0x0, 0x00, 0, 0, 0x000, 0, 0x00, 0x0000, 0, 0x0, 0x00000000 },
    { 0x1, 0, 0x10, 0x0000ffff, 2, 5, 0x0, 0x1f, 5, 5, 0x3e0, 5, 0xa, 0x7c00, 0, 0x0, 0x00000000 },
    { 0x2, 1, 0x10, 0x0000ffff, 2, 5, 0x0, 0x1f, 5, 5, 0x3e0, 5, 0xa, 0x7c00, 1, 0xf, 0x00008000 },
    { 0x3, 0, 0x10, 0x0000ffff, 2, 5, 0xa, 0x7c00, 5, 5, 0x3e0, 5, 0x0, 0x1f, 0, 0x0, 0x00000000 },
    { 0x4, 1, 0x10, 0x0000ffff, 2, 4, 0x0, 0x0f, 4, 4, 0x0f0, 4, 0x8, 0x0f00, 4, 0xc, 0x0000f000 },
    { 0x5, 0, 0x18, 0x00ffffff, 3, 8, 0x0, 0xff, 8, 8, 0xff00, 8, 0x10, 0xff00, 0, 0x0, 0x00000000 },
    { 0x6, 1, 0x20, 0xffffffff, 4, 8, 0x0, 0xff, 8, 8, 0xff00, 8, 0x10, 0xff00, 8, 0x18, 0xff000000 },
    { 0x7, 0, 0x10, 0x0000ffff, 2, 5, 0x0, 0x1f, 6, 5, 0x7e0, 5, 0xb, 0xf800, 0, 0x0, 0x00000000 },
    { 0x8, 0, 0x10, 0x0000ffff, 2, 5, 0x0, 0x1f, 5, 5, 0x3e0, 6, 0xa, 0xfc00, 0, 0x0, 0x00000000 },
    { 0x9, 0, 0x10, 0x0000ffff, 2, 6, 0x0, 0x2f, 5, 6, 0x7c0, 5, 0xb, 0xf800, 0, 0x0, 0x00000000 },
    { 0xa, 1, 0x10, 0x0000ffff, 2, 5, 0x1, 0x3e, 5, 6, 0x7c0, 5, 0xb, 0xf800, 1, 0x0, 0x00000001 },
    { 0xb, 0, 0x10, 0x0000ffff, 2, 5, 0xb, 0xf800, 6, 5, 0x7e0, 5, 0x0, 0x1f, 0, 0x0, 0x00000000 },
    { 0xc, 0, 0x10, 0x0000ffff, 2, 6, 0xa, 0xfc00, 5, 5, 0x3e0, 5, 0x0, 0x1f, 0, 0x0, 0x00000000 },
    { 0xd, 0, 0x10, 0x0000ffff, 2, 5, 0xb, 0xf800, 5, 6, 0x7c0, 6, 0x0, 0x2f, 0, 0x0, 0x00000000 },
};

void GLD_vSetDefinedPixelFormat ( struct GLD_stPixelFormat* p_stPixelFormat, ACP_tdxIndex xPixelFormatNumber )
{
    *p_stPixelFormat = GLD_g_aDEFstDefinedPixelFormats[xPixelFormatNumber];
}

ACP_tdxBool __cdecl GLD_bGetPixelFormatOfDevice(struct GLD_stPixelFormat* p_stDstPixelFormat,
                                                short hDev, short hVP)
{
    (void)hVP;
    if (GLD_pGetDevice(hDev) == NULL) {
        return 0;
    }
    GLD_vSetDefinedPixelFormat(p_stDstPixelFormat, (ACP_tdxIndex)GLI_g_stCaps.ucPrimarySurfacePixelFormat);
    return 1;
}

void __cdecl GLD_vBitmapConvert16bPixelFormat(struct GLD_stPixelFormat* p_stDstPixelFormat,
                                              struct GLD_stPixelFormat* p_stSrcPixelFormat,
                                              unsigned short *p_usBuffer, long lBufferSize)
{
    unsigned short *p_usPixel;
    unsigned short *p_usEnd;
    unsigned short usRed, usGreen, usBlue;
    long lSrcRed, lSrcGreen, lSrcBlue;
    long lDstRed, lDstGreen, lDstBlue;

    if (p_stDstPixelFormat->xFormatNumber != p_stSrcPixelFormat->xFormatNumber)
    {
        lSrcRed   = 8 - p_stSrcPixelFormat->lRedNbBits;
        lSrcGreen = 8 - p_stSrcPixelFormat->lGreenNbBits;
        lSrcBlue  = 8 - p_stSrcPixelFormat->lBlueNbBits;
        lDstRed   = 8 - p_stDstPixelFormat->lRedNbBits;
        lDstGreen = 8 - p_stDstPixelFormat->lGreenNbBits;
        lDstBlue  = 8 - p_stDstPixelFormat->lBlueNbBits;
        p_usEnd = p_usBuffer + lBufferSize / 2;
        for (p_usPixel = p_usBuffer; p_usPixel < p_usEnd; p_usPixel++)
        {
            usRed = (unsigned short)((unsigned short)(*p_usPixel & p_stSrcPixelFormat->ulRedMask) >> p_stSrcPixelFormat->lRedShift);
            usRed = (unsigned short)(usRed << lSrcRed);
            usRed >>= lDstRed;
            usGreen = (unsigned short)((unsigned short)(*p_usPixel & p_stSrcPixelFormat->ulGreenMask) >> p_stSrcPixelFormat->lGreenShift);
            usGreen = (unsigned short)(usGreen << lSrcGreen);
            usGreen >>= lDstGreen;
            usBlue = (unsigned short)((unsigned short)(*p_usPixel & p_stSrcPixelFormat->ulBlueMask) >> p_stSrcPixelFormat->lBlueShift);
            usBlue = (unsigned short)(usBlue << lSrcBlue);
            usBlue >>= lDstBlue;
            *p_usPixel = (unsigned short)((usRed << p_stDstPixelFormat->lRedShift) | (usGreen << p_stDstPixelFormat->lGreenShift) | (usBlue << p_stDstPixelFormat->lBlueShift));
        }
    }
}

void __cdecl GLD_vBitmapConvert24bTo16bPixelFormat(unsigned short *p_usDstBuffer,
                                                   unsigned char *p_ucSrcBuffer,
                                                   long lWidth, long lHeight)
{
    long lX, lY;
    unsigned long ulRed, ulGreen, ulBlue;

    for (lY = 0; lY < lHeight; lY++)
    {
        for (lX = 0; lX < lWidth; lX++)
        {
            ulRed = *p_ucSrcBuffer;
            ulGreen = *++p_ucSrcBuffer;
            ulBlue = *++p_ucSrcBuffer;
            p_ucSrcBuffer++;
            p_usDstBuffer[lY * lWidth + lX] = (unsigned short)((((unsigned short)ulRed >> 3) << 11) | (((unsigned short)ulGreen >> 2) << 5) | (ulBlue >> 3));
        }
    }
}
