#ifndef __GLI_PIXFMT_H__
#define __GLI_PIXFMT_H__

#include "acp_base.h"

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

ACP_tdxBool __cdecl GLD_bGetPixelFormatOfDevice(struct GLD_stPixelFormat* p_stDstPixelFormat, GLD_tdhDevice hDevice, GLD_tdhViewport hViewport);

#endif
