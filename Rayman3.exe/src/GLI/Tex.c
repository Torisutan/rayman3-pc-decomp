#include "GLI.h"
#include "MTH.h"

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
void FUN_00471aa0(long lNumber, long lTextureMode, int bReload);
unsigned long         GLI_g_ulNumberOfLoadedTexture;
long __cdecl GLI_lGetTextureMode(void);

long g_lTextureMode = 6;

void __cdecl GLI_PC_fn_vParseTexturesMemIni(char *szValue)
{
    if (!_stricmp(szValue, "Vram"))
        g_lTextureMode = 0;
    else if (!_stricmp(szValue, "Vram+"))
        g_lTextureMode = 1;
    else if (!_stricmp(szValue, "Vram4"))
        g_lTextureMode = 2;
    else if (!_stricmp(szValue, "Vram8"))
        g_lTextureMode = 3;
    else if (!_stricmp(szValue, "Agp"))
        g_lTextureMode = 6;
    else if (!_stricmp(szValue, "Agp4"))
        g_lTextureMode = 4;
    else if (!_stricmp(szValue, "Agp8"))
        g_lTextureMode = 5;
    else
        g_lTextureMode = 6;
}

long __cdecl GLI_lGetLog2n(long lSize)
{
    if (lSize > 0x2000)
        return 13;
    if (lSize > 0x1000)
        return 12;
    if (lSize > 0x800)
        return 11;
    if (lSize > 0x400)
        return 10;
    if (lSize > 0x200)
        return 9;
    if (lSize > 0x100)
        return 8;
    if (lSize > 0x80)
        return 7;
    if (lSize > 0x40)
        return 6;
    if (lSize > 0x20)
        return 5;
    if (lSize > 0x10)
        return 4;
    if (lSize > 0x8)
        return 3;
    if (lSize > 0x4)
        return 2;
    return (lSize > 2);
}

void GLI_xCreateTexture(struct GLI_tdstTexture_ **h_stTexture)
{
    *h_stTexture = (struct GLI_tdstTexture_ *)HMU_fn_p_vMalloc(sizeof(struct GLI_tdstTexture_), 0);
    memset(*h_stTexture, 0, sizeof(struct GLI_tdstTexture_));
    FUN_00485920(*h_stTexture, 20);
}

struct GLI_tdstTexture_ *__cdecl FUN_00471210(unsigned short uwHeight, unsigned short uwWidth)
{
    struct GLI_tdstTexture_ *p_stTexture;

    p_stTexture = (struct GLI_tdstTexture_ *)HMU_fn_p_vMalloc(sizeof(struct GLI_tdstTexture_), 1);
    memset(p_stTexture, 0, sizeof(struct GLI_tdstTexture_));
    p_stTexture->uwHeight = p_stTexture->uwRealHeight = uwHeight;
    p_stTexture->uwWidth = p_stTexture->uwRealWidth = uwWidth;
    FUN_00485920(p_stTexture, 20);
    return p_stTexture;
}

void __cdecl GLI_vRealyComputeLod(struct GLI_tdstTexture_ *p_stTexture)
{
    if ((p_stTexture->uwHeight > 1) && (p_stTexture->uwWidth > 1))
    {
        long lLodH = GLI_lGetLog2n(p_stTexture->uwHeight);
        long lLodW = GLI_lGetLog2n(p_stTexture->uwWidth);

        if (lLodH > lLodW)
            p_stTexture->lNumberOfLod = GLI_lGetLog2n(p_stTexture->uwHeight) + 1;
        else
            p_stTexture->lNumberOfLod = GLI_lGetLog2n(p_stTexture->uwWidth) + 1;
    }
}

void __cdecl GLI_vDownLoadTexture(int bReload)
{
    GLI_vAllocLoadingBloc();
    GLI_g_ulNumberOfLoadedTexture = 0;
    FUN_00471aa0(0, GLI_lGetTextureMode(), bReload);
    GLI_vUnAllocLoadingBloc();
}
