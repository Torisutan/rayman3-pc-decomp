#include "GLI.h"
#include <windows.h>
#include <stddef.h>
#include "MTH.h"
#include "GLI/Specif/cache.h"
#include "GLI/Specif/PC_TextureFormat.h"

char DAT_007e7c00[256];
extern struct GLI_tdstMaterial_ **DAT_005bfad4;

extern struct GLI_tdstTexture_ *GLI_gs_aDEFTableOfTextureAlreadyRead[1024];
extern unsigned long GLI_gs_aDEFTableOfTextureMemoryChannels[1024];

long __cdecl TEX_fn_lGetTextureRealHeight(struct GLI_tdstTexture_ *p_stTexture)
{
    return p_stTexture->uwRealHeight;
}

long __cdecl TEX_fn_lGetTextureRealWidth(struct GLI_tdstTexture_ *p_stTexture)
{
    return p_stTexture->uwRealWidth;
}

long __cdecl TEX_fn_lGetTextureCaps(struct GLI_tdstTexture_ *p_stTexture)
{
    return p_stTexture->ulTextureCaps;
}

void __cdecl TEX_fn_vSetTextureCaps(struct GLI_tdstTexture_ *p_stTexture, long _lTextureCaps)
{
    p_stTexture->ulTextureCaps = _lTextureCaps;
}

void TEX_vSetTextureTilingMode(struct GLI_tdstTexture_ *p_stTexture, BOOL bTilingX, BOOL bTilingY)
{
    p_stTexture->ucCyclingMode &= ~3;
    if (bTilingX)
    {
        if (bTilingY)
            p_stTexture->ucCyclingMode |= 3;
        else
            p_stTexture->ucCyclingMode |= 1;
    }
    else
    {
        if (bTilingY)
            p_stTexture->ucCyclingMode |= 2;
        else
            p_stTexture->ucCyclingMode |= 0;
    }
}

void TEX_vSetTextureCyclingMode(struct GLI_tdstTexture_ *_p_stTexture, unsigned char _ucNewCyclingMode)
{
    _p_stTexture->ucCyclingMode = _ucNewCyclingMode;
}

void __cdecl TEX_vSetTextureQualityLevel(struct GLI_tdstTexture_ *p_stTexture, unsigned char ucValue)
{
    p_stTexture->ucUnknown5 = ucValue;
}

unsigned char TEX_ucGetTextureQualityLevel(struct GLI_tdstTexture_ *p_stTexture)
{
    return p_stTexture->ucUnknown5;
}

void __cdecl FUN_00485940(struct GLI_tdstTexture_ *p_stTexture, unsigned char ucValue)
{
    p_stTexture->ucUnknown6 = ucValue;
}

char *FUN_00489fd0(void)
{
    return DAT_007e7c00;
}

struct GLI_tdstMaterial_ *FUN_00489fe0(unsigned short uwIndex)
{
    return DAT_005bfad4[uwIndex];
}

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

long GLI_lComputeTexturesSize(unsigned char ucChannel)
{
    int  i;
    long lSize = 0;

    for (i = 0; i < 0x400; i++)
    {
        if (GLI_gs_aDEFTableOfTextureMemoryChannels[i] == ucChannel && GLI_gs_aDEFTableOfTextureAlreadyRead[i] != NULL)
            lSize += FUN_00471880(GLI_gs_aDEFTableOfTextureAlreadyRead[i], GLI_gs_aDEFTableOfTextureAlreadyRead[i]->bIsAvailable);
    }
    return lSize;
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

long FUN_00499960(unsigned char ucChannel)
{
    int  i;
    long lSize, lBiggest = 0;

    for (i = 0; i < 0x400; i++)
    {
        if (GLI_gs_aDEFTableOfTextureMemoryChannels[i] == ucChannel && GLI_gs_aDEFTableOfTextureAlreadyRead[i] != NULL)
        {
            lSize = GLI_gs_aDEFTableOfTextureAlreadyRead[i]->uwRealWidth * GLI_gs_aDEFTableOfTextureAlreadyRead[i]->uwRealHeight * 8;
            if (lBiggest < lSize)
                lBiggest = lSize;
        }
    }
    return lBiggest;
}
