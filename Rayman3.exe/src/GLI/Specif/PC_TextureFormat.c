#include "GLI.h"
#include <stddef.h>
#include "MTH.h"

extern struct GLI_tdstTexture_ *GLI_gs_aDEFTableOfTextureAlreadyRead[1024];
extern unsigned long GLI_gs_aDEFTableOfTextureMemoryChannels[1024];

struct GLI_tdstTexture_
{
    int            bIsAvailable;
    unsigned char  ucIsLoaded;
    unsigned char  ucUnknown5;
    unsigned char  ucUnknown6;

    void          *p_vBitMap;
    void          *p_vColorTable;

    void          *p_stSpecParam;

    unsigned long  ulTextureCaps;

    unsigned short uwHeight;
    unsigned short uwWidth;

    unsigned short uwRealHeight;
    unsigned short uwRealWidth;

    MTH_tdxReal    xAddU;
    MTH_tdxReal    xAddV;
    int            lIncrementIsEnable;

    unsigned long  ulChromakeyColorRGBA;
    unsigned long  ulBlendColorRGBA;

    long           lNumberOfLod;
    unsigned long  ulCompressionCounter;
    unsigned long  ulTypeOfCompression;
    unsigned long  ulTypeOfMipMapping;
    struct GLI_tdstTexture_ *p_TextureOfSubstitution;

    unsigned char  ucBilinearMode;
    unsigned char  ucCyclingMode;

    char           szFileName[128];
};

void __cdecl GLI_fn_vUnallocTextureInChannel(unsigned char ucChannel)
{
    int i;

    for (i = 0; i < 0x400; i++) {
        if (GLI_gs_aDEFTableOfTextureMemoryChannels[i] == ucChannel) {
            GLI_gs_aDEFTableOfTextureMemoryChannels[i] = 0xc0de0005;
            GLI_gs_aDEFTableOfTextureAlreadyRead[i] = NULL;
        }
    }
}

void __cdecl GLI_fn_vUnallocAllTextures(void)
{
    int i;

    for (i = 0; i < 0x400; i++) {
        GLI_gs_aDEFTableOfTextureAlreadyRead[i] = NULL;
    }
    for (i = 0; i < 0x400; i++) {
        GLI_gs_aDEFTableOfTextureMemoryChannels[i] = 0xc0de0005;
    }
}

long GLI_lGetBigestSizeOfTexture(void)
{
    int  i;
    long lSize, lBiggest = 0;

    for (i = 0; i < 0x400; i++)
    {
        if (GLI_gs_aDEFTableOfTextureMemoryChannels[i] != 0xc0de0005 && GLI_gs_aDEFTableOfTextureAlreadyRead[i] != NULL)
        {
            lSize = GLI_gs_aDEFTableOfTextureAlreadyRead[i]->uwRealWidth * GLI_gs_aDEFTableOfTextureAlreadyRead[i]->uwRealHeight * 8;
            if (lBiggest < lSize)
                lBiggest = lSize;
        }
    }
    return lBiggest;
}
