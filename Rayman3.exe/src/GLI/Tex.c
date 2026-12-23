#include <string.h>
#include "GLI.h"
#include "MTH.h"
#include "GLI/Specif/cache.h"
#include "HMU.h"

extern struct GLI_tdstTexture_ *GLI_gs_aDEFTableOfTextureAlreadyRead[1024];
extern unsigned long GLI_gs_aDEFTableOfTextureMemoryChannels[1024];
void FUN_00499a60(unsigned char ucChannel);
void FUN_00472210(unsigned char ucChannel);
long GLI_gs_lConvertBufferMipMappingSizeInBytes;
void *GLI_gs_p_ConvertBufferMipMapping;
long GLI_lGetBigestSizeOfTexture(void);
long FUN_00499960(unsigned char ucChannel);
extern unsigned char DAT_007d7c58;
void FUN_00471e10(unsigned char ucChannel, long lNumber, long lTextureMode, int bReload, unsigned char *p_ucState);

unsigned long         GLI_gsCurrentMemoryChannel;
void FIL_fn_vCloseConcatFile(struct FIL_tdstConcatFile_* *hConcatFile);
struct FIL_tdstConcatFile_ *GLI_g_hConcatTexturesFile = NULL;

void FUN_00471aa0(long lNumber, long lTextureMode, int bReload);
unsigned long         GLI_g_ulNumberOfLoadedTexture;

long g_lTextureMode = 6;

void GLI_vUnloadTexture(unsigned char ucChannel);
void FUN_00471720(unsigned char ucChannel, int bReload);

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

long __cdecl GLI_lGetTextureMode(void)
{
    return g_lTextureMode;
}

void __cdecl GLI_TEX_vSignalCurrentMemoryChannel(unsigned char ucChannel)
{
    GLI_gsCurrentMemoryChannel = ucChannel;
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

void __cdecl GLI_fn_vCloseBigFileTextures(void)
{
    FIL_fn_vCloseConcatFile(&GLI_g_hConcatTexturesFile);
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

void TEX_fn_vComputeLODForAllTextures(unsigned char ucChannel)
{
    long lIdx;

    for (lIdx = 0; lIdx < 1024; lIdx++)
    {
        if (GLI_gs_aDEFTableOfTextureMemoryChannels[lIdx] == ucChannel &&
            GLI_gs_aDEFTableOfTextureAlreadyRead[lIdx]->lNumberOfLod != 0)
            GLI_vRealyComputeLod(GLI_gs_aDEFTableOfTextureAlreadyRead[lIdx]);
    }
}

void GLI_vComputeTextures(unsigned char ucChannel)
{
    GLI_vUnloadTexture(ucChannel);
    FUN_00499a60(ucChannel);
    TEX_fn_vComputeLODForAllTextures(ucChannel);
    FUN_00471720(ucChannel, 0);
}

void GLI_vUnloadTexture(unsigned char ucChannel)
{
    FUN_00472210(ucChannel);
}

void GLI_vAllocLoadingBloc(void)
{
    GLI_gs_lConvertBufferMipMappingSizeInBytes = GLI_lGetBigestSizeOfTexture();
    if (GLI_gs_lConvertBufferMipMappingSizeInBytes != 0)
        GLI_gs_p_ConvertBufferMipMapping = HMU_fn_p_vMalloc(GLI_gs_lConvertBufferMipMappingSizeInBytes, 1);
}

void FUN_004716a0(unsigned char ucChannel)
{
    GLI_gs_lConvertBufferMipMappingSizeInBytes = FUN_00499960(ucChannel);
    if (GLI_gs_lConvertBufferMipMappingSizeInBytes != 0)
        GLI_gs_p_ConvertBufferMipMapping = HMU_fn_p_vMalloc(GLI_gs_lConvertBufferMipMappingSizeInBytes, 1);
}

void GLI_vUnAllocLoadingBloc(void)
{
    if (GLI_gs_lConvertBufferMipMappingSizeInBytes != 0)
        HMU_fn_vFree(&GLI_gs_p_ConvertBufferMipMapping, 1);
}

void __cdecl GLI_vDownLoadTexture(int bReload)
{
    GLI_vAllocLoadingBloc();
    GLI_g_ulNumberOfLoadedTexture = 0;
    FUN_00471aa0(0, GLI_lGetTextureMode(), bReload);
    GLI_vUnAllocLoadingBloc();
}

void FUN_00471720(unsigned char ucChannel, int bReload)
{
    FUN_004716a0(ucChannel);
    GLI_g_ulNumberOfLoadedTexture = 0;
    FUN_00471e10(ucChannel, 0, GLI_lGetTextureMode(), bReload, &DAT_007d7c58);
    GLI_vUnAllocLoadingBloc();
}
