#include <windows.h>
#include <string.h>
#include "GLI.h"
#include "TEX.H"
#include "MTH.h"
#include "GLI/Specif/cache.h"
#include "GLI/Specif/d3d8.h"
#include "GLI/Specif/mater_st.h"
#include "HMU.h"
#include "GEO.h"

#include "ERM.h"
#include "ENG.h"
#include "FIL/Specif/PC_Pict.h"

char *FUN_00489fd0(void);
unsigned long FUN_0055aec0(struct FIL_tdstGF_ *p_stGF);
void FUN_0055af10(struct FIL_tdstGF_ *p_stGF);
void FUN_0055b8c0(struct FIL_tdstGF_ *p_stDest, struct FIL_tdstGF_ *p_stSource, unsigned long ulFormat);
void FUN_0055c070(struct FIL_tdstConcatFile_ *hConcatFile, char *p_szPath, char *p_szFileName, struct FIL_tdstGF_ *p_stGF);

struct FIL_tdstConcatFile_ *FIL_fn_vOpenConcatFile(char *p_szFilename);
extern char g_szCDRomPath[];

long FUN_00496b90(char cPixelSize, char cNumberOfLod, long lHeight, long lWidth);

void FUN_00447860(void);
void FUN_00447890(void);
extern IDirect3DDevice8 *GLI_g_p_stD3DDevice;

extern struct GLI_tdstTexture_ *GLI_gs_aDEFTableOfTextureAlreadyRead[1024];
extern unsigned long GLI_gs_aDEFTableOfTextureMemoryChannels[1024];
long TEX_lComputeCompression(unsigned char ucChannel);
long GLI_gs_lConvertBufferMipMappingSizeInBytes;
void *GLI_gs_p_ConvertBufferMipMapping;
long GLI_lGetBigestSizeOfTexture(void);
long FUN_00499960(unsigned char ucChannel);
extern unsigned char DAT_007d7c58;

unsigned long         GLI_gsCurrentMemoryChannel;
void FIL_fn_vCloseConcatFile(struct FIL_tdstConcatFile_* *hConcatFile);
struct FIL_tdstConcatFile_ *GLI_g_hConcatTexturesFile = NULL;

unsigned long         GLI_g_ulNumberOfLoadedTexture;
long                  DAT_007e3a90;

long g_lTextureMode = 6;

void FUN_00486270(struct GLI_tdstMaterial_ *hMaterial, long lIndex, struct GLI_tdstTexture_ *p_stTexture);
struct GLI_tdstTexture_ *FUN_00486300(struct GLI_tdstMaterial_ *hMaterial, long lIndex);
void FUN_0045dc00(void *p_vBlock);
void GLI_xDeleteMaterial( ACP_tdxHandleOfMaterial hMaterial );
void GLI_fn_vUnallocTextureInChannel(unsigned char ucChannel);
void GLI_fn_vUnallocAllTextures(void);
extern IDirect3DSurface8 *GLI_g_p_stBackBuffer;

void GLI_vUnloadTexture(unsigned char ucChannel);
void FUN_00471720(unsigned char ucChannel, int bReload);
void FUN_00471a40(struct GLI_tdstTexture_ *p_stTexture, long lError, char *szText);
void FUN_00471aa0(long lNumber, long lTextureMode, int bReload);
void FUN_00471e10(unsigned char ucChannel, long lNumber, long lTextureMode, int bReload, unsigned char *p_ucState);
void FUN_00472210(unsigned char ucChannel);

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

void GLI_TEX_vKillMemoryChannel(unsigned char ucChannel)
{
    GLI_vUnloadTexture(ucChannel);
    GLI_fn_vUnallocTextureInChannel(ucChannel);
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

void FUN_00471100(void)
{
    GLI_fn_vUnallocAllTextures();
    DAT_007e3a90 = 0;
}

void __cdecl GLI_fn_vOpenBigFileTextures(char *p_szArchivePath)
{
    char szOriginalPath[256];

    FUN_00447860();
    GLI_g_hConcatTexturesFile = FIL_fn_vOpenConcatFile(p_szArchivePath);
    if (GLI_g_hConcatTexturesFile == NULL)
    {
        strcpy(szOriginalPath, p_szArchivePath);
        sprintf(p_szArchivePath, "%s\\%s", g_szCDRomPath, szOriginalPath);
        GLI_g_hConcatTexturesFile = FIL_fn_vOpenConcatFile(p_szArchivePath);
        while (GLI_g_hConcatTexturesFile == NULL)
        {
            if (Erm_fn_iMessageBox("Please insert the CD", "Please insert the CD", MB_TOPMOST | MB_ICONEXCLAMATION | MB_RETRYCANCEL) == IDCANCEL)
                exit(-1);
            GLI_g_hConcatTexturesFile = FIL_fn_vOpenConcatFile(p_szArchivePath);
        }
        strcpy(p_szArchivePath, szOriginalPath);
    }
    FUN_00447890();
}

void __cdecl GLI_fn_vCloseBigFileTextures(void)
{
    FIL_fn_vCloseConcatFile(&GLI_g_hConcatTexturesFile);
}

void GLI_xCreateTexture(struct GLI_tdstTexture_ **h_stTexture)
{
    *h_stTexture = (struct GLI_tdstTexture_ *)HMU_fn_p_vMalloc(sizeof(struct GLI_tdstTexture_), 0);
    memset(*h_stTexture, 0, sizeof(struct GLI_tdstTexture_));
    TEX_vSetTextureQualityLevel(*h_stTexture, TEX_C_QNORMAL);
}

struct GLI_tdstTexture_ *__cdecl FUN_00471210(unsigned short uwHeight, unsigned short uwWidth)
{
    struct GLI_tdstTexture_ *p_stTexture;

    p_stTexture = (struct GLI_tdstTexture_ *)HMU_fn_p_vMalloc(sizeof(struct GLI_tdstTexture_), 1);
    memset(p_stTexture, 0, sizeof(struct GLI_tdstTexture_));
    p_stTexture->uwHeight = p_stTexture->uwRealHeight = uwHeight;
    p_stTexture->uwWidth = p_stTexture->uwRealWidth = uwWidth;
    TEX_vSetTextureQualityLevel(p_stTexture, TEX_C_QNORMAL);
    return p_stTexture;
}

long FUN_00471260(struct GLI_tdstTexture_ *p_stTexture, char *szFileName, void *p_vBuffer)
{
    struct FIL_tdstGF_ stGF;
    struct FIL_tdstGF_ stReduced;
    char szName[260];
    long lFormat;
    long lLod;
    unsigned long ulWidth, ulHeight, ulSize, ulNumberOfPixels, x, y, ulValue;
    unsigned char *p_ucBuffer;
    unsigned long *p_ulSource, *p_ulDest;

    if (p_stTexture->ulTextureCaps & 0x20000)
        p_stTexture->uwRealHeight = p_stTexture->uwHeight = 1;

    strcpy(szName, szFileName);
    strcpy(strrchr(szName, '.'), ".gf");
    FUN_0055c070(GLI_g_hConcatTexturesFile, FUN_00489fd0(), szName, &stGF);
    if (stGF.ucBytesPerPixel == 0)
        return 0;

    p_stTexture->uwRealWidth = p_stTexture->uwWidth = (unsigned short)stGF.ulWidth;
    p_stTexture->uwRealHeight = p_stTexture->uwHeight = (unsigned short)stGF.ulHeight;
    ulNumberOfPixels = FUN_0055aec0(&stGF);
    p_ucBuffer = (unsigned char *)p_vBuffer;
    memcpy(p_ucBuffer, stGF.p_ucBitMap, stGF.ucBytesPerPixel * ulNumberOfPixels);

    if (!(p_stTexture->ulTextureCaps & 0x20000))
    {
        if (p_stTexture->lNumberOfLod != 0)
        {
            if (stGF.ucNumberOfLod == 0)
            {
                ulWidth = stGF.ulWidth;
                ulHeight = stGF.ulHeight;
                p_ucBuffer += stGF.ucBytesPerPixel * ulHeight * ulWidth;
                for (lLod = 1; lLod < p_stTexture->lNumberOfLod; lLod++)
                {
                    if (ulWidth != 1)
                        ulWidth /= 2;
                    if (ulHeight != 1)
                        ulHeight /= 2;
                    if (p_stTexture->ulTextureCaps & 0x100)
                        FUN_0055b8c0(&stReduced, &stGF, 1555);
                    else
                        FUN_0055b8c0(&stReduced, &stGF, 0);
                    memcpy(p_ucBuffer, stReduced.p_ucBitMap, stReduced.ucBytesPerPixel * stReduced.ulHeight * stReduced.ulWidth);
                    p_ucBuffer += stReduced.ucBytesPerPixel * ulHeight * ulWidth;
                    FUN_0055af10(&stGF);
                    stGF = stReduced;
                }
            }
            else
                p_stTexture->lNumberOfLod = stGF.ucNumberOfLod;
        }
    }

    if (p_stTexture->ulTextureCaps & 0x20000)
    {
        p_stTexture->uwRealHeight = p_stTexture->uwRealWidth;
        p_stTexture->uwHeight = p_stTexture->uwWidth;
        if (stGF.ulFormat == 888 || stGF.ulFormat == 8888)
        {
            ulSize = p_stTexture->uwRealWidth;
            p_ulDest = ((unsigned long *)p_vBuffer) + ulSize;
            for (y = 1; y < ulSize; y++)
            {
                for (x = 0; x < ulSize; x++)
                {
                    ulValue = (((unsigned long *)p_vBuffer)[x] & 0xff) - (((unsigned long *)p_vBuffer)[0] & 0xff) + (((unsigned long *)p_vBuffer)[y] & 0xff);
                    if (ulValue > 0xff)
                        ulValue = 0xff;
                    *p_ulDest++ = ((((0xffffff00 | ulValue) << 8) | ulValue) << 8) | ulValue;
                }
            }
        }
    }

    p_stTexture->bIsAvailable = stGF.ulFormat;
    switch (stGF.ulFormat)
    {
    case 1555:
    case 1888:
        p_stTexture->ulTextureCaps &= ~8;
        p_stTexture->ulTextureCaps |= 0x100;
        break;
    case 4444:
    case 8888:
        if (!(p_stTexture->ulTextureCaps & 0x100))
            p_stTexture->ulTextureCaps |= 8;
        break;
    }
    lFormat = stGF.ulFormat;
    FUN_0055af10(&stGF);
    return lFormat;
}

long FUN_00471570(struct GLI_tdstTexture_ *p_stTexture, void *p_vBuffer, int bReload)
{
    long lFormat;

    if (p_stTexture != NULL)
    {
        GLI_g_ulNumberOfLoadedTexture++;
        if (p_stTexture->ulTextureCaps & 0x8000)
        {
            lFormat = FUN_00471260(p_stTexture, p_stTexture->szFileName, p_vBuffer);
            p_stTexture->p_vBitMap = p_vBuffer;
            return lFormat;
        }
    }
    return 0;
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
    TEX_lComputeCompression(ucChannel);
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

void FUN_00471760(void)
{
    GLI_vDownLoadTexture(TRUE);
}

void FUN_00471770(ACP_tdxHandleOfMaterial hMaterial)
{
    struct GLI_tdstTexture_ *p_stTexture;

    p_stTexture = FUN_00486300(hMaterial, 0);
    if (p_stTexture != NULL)
    {
        if (p_stTexture->p_stSpecParam != NULL)
        {
            ((IDirect3DTexture8 *)p_stTexture->p_stSpecParam)->lpVtbl->Release((IDirect3DTexture8 *)p_stTexture->p_stSpecParam);
            p_stTexture->p_stSpecParam = NULL;
        }
        FUN_0045dc00(p_stTexture);
    }
    GLI_xDeleteMaterial(hMaterial);
}

BOOL FUN_004717b0(char *p_szFileName, ACP_tdxHandleOfMaterial *p_hMaterial)
{
    IDirect3DTexture8       *p_stD3DTexture = NULL;
    struct _D3DSURFACE_DESC          stDesc;
    struct GLI_tdstTexture_ *p_stTexture;

    if (SUCCEEDED(D3DXCreateTextureFromFileA(GLI_g_p_stD3DDevice, p_szFileName, &p_stD3DTexture)))
    {
        if (*p_hMaterial == NULL)
            GLI_xCreateMaterial(p_hMaterial);
        else
        {
            p_stTexture = FUN_00486300(*p_hMaterial, 0);
            if (p_stTexture != NULL)
            {
                ((IDirect3DTexture8 *)p_stTexture->p_stSpecParam)->lpVtbl->Release((IDirect3DTexture8 *)p_stTexture->p_stSpecParam);
                p_stTexture->p_stSpecParam = NULL;
                FUN_0045dc00(p_stTexture);
            }
        }
        p_stD3DTexture->lpVtbl->GetLevelDesc(p_stD3DTexture, 0, &stDesc);
        p_stTexture = FUN_00471210((unsigned short)stDesc.Width, (unsigned short)stDesc.Height);
        FUN_00486270(*p_hMaterial, 0, p_stTexture);
        p_stTexture->p_stSpecParam = p_stD3DTexture;
        p_stTexture->ucIsLoaded = TRUE;
        return TRUE;
    }
    if (*p_hMaterial != NULL)
    {
        FUN_00471770(*p_hMaterial);
        *p_hMaterial = NULL;
    }
    return FALSE;
}

long FUN_00471880(struct GLI_tdstTexture_ *p_stTexture, long lFormat)
{
    char cPixelSize = 0;
    char cNumberOfLod;

    if (lFormat == 8)
        cPixelSize = 1;
    else if (lFormat == 1888 || lFormat == 8888 || lFormat == 4444 || lFormat == 1555 || lFormat == 888 || lFormat == 565)
        cPixelSize = 2;
    else
        FUN_00471a40(p_stTexture, 0, "GLI_DRV_lGetTextureSize : Invalid format");
    cNumberOfLod = p_stTexture->lNumberOfLod != 0;
    return FUN_00496b90(cPixelSize, cNumberOfLod, p_stTexture->uwWidth, p_stTexture->uwHeight);
}

int FUN_00471910(void *p_vBitMap, IDirect3DTexture8 *p_stD3DTexture, long lFormat, long lLod)
{
    IDirect3DSurface8 *p_stSurface;
    RECT stRect;
    struct _D3DSURFACE_DESC stDesc;
    char szError[1024];
    D3DFORMAT eFormat = D3DFMT_UNKNOWN;
    long lPixelSize = 0;
    HRESULT hr;

    if (p_vBitMap == NULL)
        return 0;

    p_stD3DTexture->lpVtbl->GetLevelDesc(p_stD3DTexture, lLod, &stDesc);
    stRect.left = 0;
    stRect.top = 0;
    stRect.right = stDesc.Width;
    stRect.bottom = stDesc.Height;

    if (lFormat == 888)
    {
        eFormat = D3DFMT_R8G8B8;
        lPixelSize = 3;
    }
    else if (lFormat == 8888 || lFormat == 1888)
    {
        eFormat = D3DFMT_A8R8G8B8;
        lPixelSize = 4;
    }
    else if (lFormat == 565)
    {
        eFormat = D3DFMT_R5G6B5;
        lPixelSize = 2;
    }
    else if (lFormat == 1555)
    {
        eFormat = D3DFMT_A1R5G5B5;
        lPixelSize = 2;
    }
    else if (lFormat == 4444)
    {
        eFormat = D3DFMT_A4R4G4B4;
        lPixelSize = 2;
    }
    else
        return 0;

    p_stD3DTexture->lpVtbl->GetSurfaceLevel(p_stD3DTexture, lLod, &p_stSurface);
    D3DXLoadSurfaceFromMemory(p_stSurface, NULL, NULL, p_vBitMap, eFormat, stDesc.Width * lPixelSize, NULL, &stRect, D3DX_FILTER_POINT, 0);
    hr = p_stSurface->lpVtbl->Release(p_stSurface);
    D3DXGetErrorStringA(hr, szError, 1024);
    return 1;
}

void FUN_00471a40(struct GLI_tdstTexture_ *p_stTexture, long lError, char *szText)
{
    char szMessage[128];

    sprintf(szMessage, "texture.c :%s : %X -> ", szText, lError);
    if (p_stTexture)
        FUN_00401100(szMessage, p_stTexture->szFileName);
    else
        FUN_00401100(szMessage, "Unknown texture name");
}

extern struct GLI_tdstMaterial_ **DAT_005bfad4;
extern unsigned long DAT_005f5e80;
extern struct tdstGliCaps_ GLI_g_stCaps;
void FUN_00470b30(HRESULT hr);
extern unsigned char DAT_007edd65;
unsigned char FUN_00496b60(D3DFORMAT eFormat);
static __inline void GLI_fn_vGetPixelFormat(long lFormat, D3DFORMAT *p_eFormat)
{
    if (DAT_007edd65 && FUN_00496b60(D3DFMT_DXT3) && FUN_00496b60(D3DFMT_DXT1))
    {
        if (lFormat == 8888 || lFormat == 1888 || lFormat == 4444 || lFormat == 1555)
            *p_eFormat = D3DFMT_DXT3;
        else if (lFormat == 888 || lFormat == 565)
            *p_eFormat = D3DFMT_DXT1;
        else
            FUN_00471a40(NULL, 0, "GLI_fn_vGetPixelFormat : Invalid format");
    }
    else
    {
        if (lFormat == 8888 || lFormat == 1888)
            *p_eFormat = FUN_00496b60(D3DFMT_A8R8G8B8) ? D3DFMT_A8R8G8B8 : D3DFMT_A4R4G4B4;
        else if (lFormat == 4444)
            *p_eFormat = D3DFMT_A4R4G4B4;
        else if (lFormat == 1555)
            *p_eFormat = D3DFMT_A1R5G5B5;
        else if (lFormat == 888)
        {
            if (FUN_00496b60(D3DFMT_R8G8B8))
                *p_eFormat = D3DFMT_R8G8B8;
            else
                *p_eFormat = FUN_00496b60(D3DFMT_A8R8G8B8) ? D3DFMT_A8R8G8B8 : D3DFMT_R5G6B5;
        }
        else if (lFormat == 565)
            *p_eFormat = D3DFMT_R5G6B5;
        else
            FUN_00471a40(NULL, 0, "GLI_fn_vGetPixelFormat : Invalid format");
    }
}

void FUN_00471aa0(long lNumber, long lTextureMode, int bReload)
{
    long i;
    unsigned long lLod;
    long lFormat;
    long lNextStep = DAT_007e3a90 / 10;
    D3DFORMAT eFormat = D3DFMT_UNKNOWN;
    long lMipMapping = GLI_g_stCaps.ulTextureCaps & 4;
    struct GLI_tdstTexture_ *p_stTexture;
    IDirect3DTexture8 *p_stD3DTexture;
    unsigned char *p_ucBitMap;
    unsigned long ulWidth, ulHeight;
    HRESULT hr;
    unsigned long ulMaterial;
    struct GLI_tdstMaterial_ *p_stMaterial;

    for (i = 0; i < 0x400; i++)
    {
        if (GLI_gs_aDEFTableOfTextureMemoryChannels[i] != 0xc0de0005 && GLI_gs_aDEFTableOfTextureAlreadyRead[i] != NULL)
        {
            p_stTexture = GLI_gs_aDEFTableOfTextureAlreadyRead[i];
            if (!lMipMapping || p_stTexture->lNumberOfLod == 0)
                p_stTexture->lNumberOfLod = 1;
            p_stTexture->uwWidth = p_stTexture->uwRealWidth;
            p_stTexture->uwHeight = p_stTexture->uwRealHeight;

            lFormat = FUN_00471570(p_stTexture, GLI_gs_p_ConvertBufferMipMapping, bReload);
            GLI_gs_aDEFTableOfTextureAlreadyRead[i]->bIsAvailable = lFormat;
            GLI_fn_vGetPixelFormat(lFormat, &eFormat);

            hr = GLI_g_p_stD3DDevice->lpVtbl->CreateTexture(GLI_g_p_stD3DDevice, p_stTexture->uwWidth, p_stTexture->uwHeight, p_stTexture->lNumberOfLod, 0, eFormat, D3DPOOL_MANAGED, &p_stD3DTexture);
            if (hr < 0)
                FUN_00470b30(hr);

            p_ucBitMap = p_stTexture->p_vBitMap;
            ulWidth = p_stTexture->uwRealWidth;
            ulHeight = p_stTexture->uwRealHeight;
            for (lLod = 0; lLod < p_stTexture->lNumberOfLod; lLod++)
            {
                if (!FUN_00471910(p_ucBitMap, p_stD3DTexture, lFormat, lLod))
                    FUN_00471a40(p_stTexture, 5, "Copy bitmap failed");
                else
                {
                    if (p_stTexture->bIsAvailable == 565 || p_stTexture->bIsAvailable == 1555 || p_stTexture->bIsAvailable == 4444)
                        p_ucBitMap += ulWidth * ulHeight * 2;
                    else if (p_stTexture->bIsAvailable == 888)
                        p_ucBitMap += ulWidth * ulHeight * 3;
                    else if (p_stTexture->bIsAvailable == 8888 || p_stTexture->bIsAvailable == 1888)
                        p_ucBitMap += ulWidth * ulHeight * 4;
                    if (ulWidth != 1)
                        ulWidth /= 2;
                    if (ulHeight != 1)
                        ulHeight /= 2;
                }
            }
            p_stTexture->p_stSpecParam = p_stD3DTexture;
            p_stTexture->ucIsLoaded = 1;
            if (i >= lNextStep)
                lNextStep += DAT_007e3a90 / 10;
        }
    }

    for (ulMaterial = 0; ulMaterial < DAT_005f5e80; ulMaterial++)
    {
        p_stMaterial = DAT_005bfad4[ulMaterial];
        if ((p_stMaterial->ulNbTextureStages == 0 || p_stMaterial->ulNbTextureStages == 1) && p_stMaterial->a_stMultiMaterial[0].pst_Texture != NULL
            && (p_stMaterial->a_stMultiMaterial[0].pst_Texture->bIsAvailable == 1555 || p_stMaterial->a_stMultiMaterial[0].pst_Texture->bIsAvailable == 1888)
            && p_stMaterial->a_stMultiMaterial[0].c_Operator == 3)
            p_stMaterial->a_stMultiMaterial[0].c_Operator = 8;
    }
}

void FUN_00471e10(unsigned char ucChannel, long lNumber, long lTextureMode, int bReload, unsigned char *p_ucState)
{
    long i;
    long lLod;
    long lFormat;
    long lNextStep = DAT_007e3a90 / 10;
    D3DFORMAT eFormat = D3DFMT_UNKNOWN;
    long lMipMapping = GLI_g_stCaps.ulTextureCaps & 4;
    struct GLI_tdstTexture_ *p_stTexture;
    IDirect3DTexture8 *p_stD3DTexture;
    unsigned char *p_ucBitMap;
    unsigned long ulWidth, ulHeight;
    HRESULT hr;

    i = 0;
    while (i < 0x400)
    {
        if (GLI_gs_aDEFTableOfTextureMemoryChannels[i] == ucChannel && GLI_gs_aDEFTableOfTextureAlreadyRead[i] != NULL)
        {
            p_stTexture = GLI_gs_aDEFTableOfTextureAlreadyRead[i];
            if (!lMipMapping || p_stTexture->lNumberOfLod == 0)
                p_stTexture->lNumberOfLod = 1;
            p_stTexture->uwWidth = p_stTexture->uwRealWidth;
            p_stTexture->uwHeight = p_stTexture->uwRealHeight;

            lFormat = FUN_00471570(p_stTexture, GLI_gs_p_ConvertBufferMipMapping, bReload);
            GLI_gs_aDEFTableOfTextureAlreadyRead[i]->bIsAvailable = lFormat;
            GLI_fn_vGetPixelFormat(lFormat, &eFormat);

            FUN_00447860();
            hr = GLI_g_p_stD3DDevice->lpVtbl->CreateTexture(GLI_g_p_stD3DDevice, p_stTexture->uwWidth, p_stTexture->uwHeight, p_stTexture->lNumberOfLod, 0, eFormat, D3DPOOL_MANAGED, &p_stD3DTexture);
            if (hr < 0)
                FUN_00470b30(hr);

            p_ucBitMap = p_stTexture->p_vBitMap;
            ulWidth = p_stTexture->uwRealWidth;
            ulHeight = p_stTexture->uwRealHeight;
            for (lLod = 0; lLod < p_stTexture->lNumberOfLod; lLod++)
            {
                if (!FUN_00471910(p_ucBitMap, p_stD3DTexture, lFormat, lLod))
                    FUN_00471a40(p_stTexture, 5, "Copy bitmap failed");
                else
                {
                    if (p_stTexture->bIsAvailable == 565 || p_stTexture->bIsAvailable == 1555 || p_stTexture->bIsAvailable == 4444)
                        p_ucBitMap += ulWidth * ulHeight * 2;
                    else if (p_stTexture->bIsAvailable == 888)
                        p_ucBitMap += ulWidth * ulHeight * 3;
                    else if (p_stTexture->bIsAvailable == 8888 || p_stTexture->bIsAvailable == 1888)
                        p_ucBitMap += ulWidth * ulHeight * 4;
                    if (ulWidth != 1)
                        ulWidth /= 2;
                    if (ulHeight != 1)
                        ulHeight /= 2;
                }
            }
            p_stTexture->p_stSpecParam = p_stD3DTexture;
            p_stTexture->ucIsLoaded = 1;
            FUN_00447890();
            if (i >= lNextStep)
                lNextStep += DAT_007e3a90 / 10;
        }
        i++;
        *p_ucState &= ~2;
    }
}

void FUN_00472150(void)
{
    struct GLI_tdstTexture_ *p_stTexture;
    IDirect3DTexture8 *p_stD3DTexture;
    long i;

    if (GLI_g_p_stD3DDevice != NULL)
    {
        GLI_g_p_stD3DDevice->lpVtbl->EndScene(GLI_g_p_stD3DDevice);
        GLI_g_p_stD3DDevice->lpVtbl->SetTexture(GLI_g_p_stD3DDevice, 0, NULL);
        GLI_g_p_stD3DDevice->lpVtbl->SetTexture(GLI_g_p_stD3DDevice, 1, NULL);
        GLI_g_p_stD3DDevice->lpVtbl->SetTexture(GLI_g_p_stD3DDevice, 2, NULL);
    }
    for (i = 0; i < 1024; i++)
    {
        if (GLI_gs_aDEFTableOfTextureMemoryChannels[i] == 0xC0DE0005)
            continue;
        p_stTexture = GLI_gs_aDEFTableOfTextureAlreadyRead[i];
        if (p_stTexture != NULL && p_stTexture->ucIsLoaded)
        {
            p_stD3DTexture = (IDirect3DTexture8 *)p_stTexture->p_stSpecParam;
            if (p_stD3DTexture != NULL)
            {
                while (p_stD3DTexture->lpVtbl->Release(p_stD3DTexture) != 0)
                    ;
                p_stTexture->p_stSpecParam = NULL;
                p_stTexture->ucIsLoaded = FALSE;
            }
        }
    }
    GLI_g_p_stD3DDevice->lpVtbl->GetBackBuffer(GLI_g_p_stD3DDevice, 0, D3DBACKBUFFER_TYPE_MONO, &GLI_g_p_stBackBuffer);
    GLI_g_p_stD3DDevice->lpVtbl->BeginScene(GLI_g_p_stD3DDevice);
}

void FUN_00472210(unsigned char ucChannel)
{
    int i;
    struct GLI_tdstTexture_ *p_stTexture;
    IDirect3DTexture8 *p_stD3DTexture;
    ULONG ulCount;

    FUN_00447860();
    if (GLI_g_p_stD3DDevice != NULL)
        GLI_g_p_stD3DDevice->lpVtbl->SetTexture(GLI_g_p_stD3DDevice, 0, NULL);
    FUN_00447890();

    for (i = 0; i < 0x400; i++)
    {
        if (GLI_gs_aDEFTableOfTextureMemoryChannels[i] == ucChannel)
        {
            p_stTexture = GLI_gs_aDEFTableOfTextureAlreadyRead[i];
            if (p_stTexture != NULL && p_stTexture->ucIsLoaded)
            {
                p_stD3DTexture = (IDirect3DTexture8 *)p_stTexture->p_stSpecParam;
                if (p_stD3DTexture != NULL)
                {
                    do
                    {
                        FUN_00447860();
                        ulCount = p_stD3DTexture->lpVtbl->Release(p_stD3DTexture);
                        FUN_00447890();
                    } while (ulCount != 0);
                    p_stTexture->p_stSpecParam = NULL;
                    p_stTexture->ucIsLoaded = 0;
                }
            }
        }
    }
}
