#include <stdio.h>
#include "GLI.h"
#include "GLI/GLI_BigGlobals.h"
#include "FIL.h"
#include "HMU.h"
#include "FIL/Specif/PC_Pict.h"
#include "GLI/Specif/DispMode.h"
#include "GLI/Specif/d3d8.h"

unsigned char FIL_fn_bIsFileExist(char *_szFileName);

extern char DAT_007edb40[512];

extern unsigned char DAT_007edd64;
extern unsigned char GLI_g_bTrilinear;
extern unsigned long GLI_g_ulAdapter;
extern unsigned char DAT_007edd65;

float                DAT_007edd80;
GLI_tdstDisplayMode  GLI_g_stWantedDisplayMode;
GUID                 GLI_g_stDeviceIdentifier;
IDirect3DDevice8    *GLI_g_p_stD3DDevice;
long                 DAT_005e6c50;
char                 DAT_005bf694[] = "Bmp";
struct FIL_tdstGF_   DAT_007edb20;
extern IDirect3D8   *GLI_g_p_stD3D;
extern HWND          GLI_g_hWindow;

extern IDirect3DSurface8 *GLI_g_p_stBackBuffer;
extern unsigned long  DAT_005f5e6c;
extern unsigned char  DAT_0063be50;
extern unsigned long  DAT_007eafa8;
extern IDirect3DTexture8 *DAT_007eb048;
extern IDirect3DTexture8 *DAT_007eb074;

void FUN_004852f0(void);
void FUN_0055b900(char *p_szFileName, struct FIL_tdstGF_ *p_stGF);
void FUN_0055c850(char *p_szFileName, struct FIL_tdstGF_ *p_stGF);
void FUN_0055cb70(char *p_szFileName, struct FIL_tdstGF_ *p_stGF);
void FUN_0055cfd0(char *p_szFileName, struct FIL_tdstGF_ *p_stGF);

void FUN_0046fd70(void);
BOOL FUN_00470b50(void);

void FUN_0046fd60(void)
{
    DAT_005f5e6c = 0;
    FUN_0046fd70();
}

void FUN_0046fd70(void)
{
    if (GLI_g_p_stD3DDevice)
        GLI_g_p_stD3DDevice->lpVtbl->EndScene(GLI_g_p_stD3DDevice);
    if (GLI_g_p_stBackBuffer)
    {
        while (GLI_g_p_stBackBuffer->lpVtbl->Release(GLI_g_p_stBackBuffer) != 0)
            ;
        GLI_g_p_stBackBuffer = NULL;
    }
    if (DAT_007eb074)
    {
        GLI_g_p_stD3DDevice->lpVtbl->SetTexture(GLI_g_p_stD3DDevice, 1, NULL);
        DAT_007eb074 = NULL;
    }
    if (DAT_007eb048)
    {
        GLI_g_p_stD3DDevice->lpVtbl->SetTexture(GLI_g_p_stD3DDevice, 0, NULL);
        DAT_007eb048 = NULL;
    }
    while (GLI_g_p_stD3DDevice->lpVtbl->Release(GLI_g_p_stD3DDevice) != 0)
        ;
    while (GLI_g_p_stD3D->lpVtbl->Release(GLI_g_p_stD3D) != 0)
        ;
}

void FUN_0046fe20(BOOL bClearZBuffer, BOOL bClearTarget, unsigned long ulColor)
{
    if (FUN_00470b50())
    {
        GLI_g_p_stD3DDevice->lpVtbl->Clear(GLI_g_p_stD3DDevice, 0, NULL, (DAT_0063be50 ? D3DCLEAR_STENCIL : 0) | (bClearZBuffer ? D3DCLEAR_ZBUFFER : 0) | (bClearTarget ? D3DCLEAR_TARGET : 0), (((ulColor & 0xFF) << 16) | (ulColor & 0xFF00) | ((ulColor >> 16) & 0xFF)), 1.0f, 127);
        if (DAT_007eafa8 != (D3DCOLORWRITEENABLE_RED | D3DCOLORWRITEENABLE_GREEN | D3DCOLORWRITEENABLE_BLUE))
        {
            GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, D3DRS_COLORWRITEENABLE, D3DCOLORWRITEENABLE_RED | D3DCOLORWRITEENABLE_GREEN | D3DCOLORWRITEENABLE_BLUE);
            DAT_007eafa8 = D3DCOLORWRITEENABLE_RED | D3DCOLORWRITEENABLE_GREEN | D3DCOLORWRITEENABLE_BLUE;
        }
    }
}

void FUN_0046fec0(long lParam1, long lParam2, long lParam3, long lParam4)
{
    FUN_0046fe20(TRUE, FALSE, 0);
}

void __cdecl FUN_004704e0(char *p_szMode)
{
    char *p_cParse;

    GLI_g_stDisplayMode.bFullScreen = GLI_g_stWantedDisplayMode.bFullScreen = (*p_szMode == '1');
    DAT_007edd80 = 1.0f;
    if ((p_cParse = strchr(p_szMode, '-')) != NULL)
    {
        GLI_g_stDisplayMode.lWidth = GLI_g_stWantedDisplayMode.lWidth = atoi(p_cParse + 1);
        if ((p_cParse = strchr(p_cParse + 1, 'x')) != NULL)
        {
            GLI_g_stDisplayMode.lHeight = GLI_g_stWantedDisplayMode.lHeight = atoi(p_cParse + 1);
            if ((p_cParse = strchr(p_cParse + 1, 'x')) != NULL)
                GLI_g_stDisplayMode.lBitsPerPixel = GLI_g_stWantedDisplayMode.lBitsPerPixel = atoi(p_cParse + 1);
        }
    }
}

void __cdecl FUN_00470570(char *p_szIdentifier)
{
    unsigned long a_ulValue[11];

    sscanf(p_szIdentifier, "%08X-%04X-%04X-%02X%02X-%02X%02X%02X%02X%02X%02X", &a_ulValue[0], &a_ulValue[1], &a_ulValue[2], &a_ulValue[3], &a_ulValue[4], &a_ulValue[5], &a_ulValue[6], &a_ulValue[7], &a_ulValue[8], &a_ulValue[9], &a_ulValue[10]);
    GLI_g_stDeviceIdentifier.Data1 = a_ulValue[0];
    GLI_g_stDeviceIdentifier.Data2 = (unsigned short)a_ulValue[1];
    GLI_g_stDeviceIdentifier.Data3 = (unsigned short)a_ulValue[2];
    GLI_g_stDeviceIdentifier.Data4[0] = (unsigned char)a_ulValue[3];
    GLI_g_stDeviceIdentifier.Data4[1] = (unsigned char)a_ulValue[4];
    GLI_g_stDeviceIdentifier.Data4[2] = (unsigned char)a_ulValue[5];
    GLI_g_stDeviceIdentifier.Data4[3] = (unsigned char)a_ulValue[6];
    GLI_g_stDeviceIdentifier.Data4[4] = (unsigned char)a_ulValue[7];
    GLI_g_stDeviceIdentifier.Data4[5] = (unsigned char)a_ulValue[8];
    GLI_g_stDeviceIdentifier.Data4[6] = (unsigned char)a_ulValue[9];
    GLI_g_stDeviceIdentifier.Data4[7] = (unsigned char)a_ulValue[10];
}

void __cdecl FUN_00470630(unsigned char ucValue)
{
    DAT_007edd64 = ucValue;
}

void __cdecl FUN_00470640(unsigned char ucValue)
{
    GLI_g_bTrilinear = ucValue;
}

void __cdecl FUN_00470650(unsigned long ulAdapter)
{
    GLI_g_ulAdapter = ulAdapter;
}

void __cdecl FUN_00470660(unsigned char ucValue)
{
    DAT_007edd65 = ucValue;
}

unsigned char __cdecl FUN_00470670(void)
{
    return DAT_007edd64;
}

BOOL FUN_004709b0(char *p_szName)
{
    char szPath[24];

    sprintf(szPath, "%s%s.%s", "SnapShot\\", p_szName, DAT_005bf694);
    return FIL_fn_bIsFileExist(szPath) != FALSE;
}

void FUN_004709f0(char *p_szName)
{
    char szPath[24];

    sprintf(szPath, "%s%s.%s", "SnapShot\\", p_szName, DAT_005bf694);
    if (!_stricmp(DAT_005bf694, "Bmp"))
        FUN_0055c850(szPath, &DAT_007edb20);
    else if (!_stricmp(DAT_005bf694, "Jpg"))
        FUN_0055cfd0(szPath, &DAT_007edb20);
    else if (!_stricmp(DAT_005bf694, "Png"))
        FUN_0055cb70(szPath, &DAT_007edb20);
    else if (!_stricmp(DAT_005bf694, "Gf"))
        FUN_0055b900(szPath, &DAT_007edb20);
}

void FUN_00470ad0(void)
{
    HMU_fn_vFree((void **)&DAT_007edb20.p_ucBitMap, 1);
}

void FUN_00470ae0(void)
{
    GLI_g_p_stD3DDevice->lpVtbl->SetTextureStageState(GLI_g_p_stD3DDevice, 0, D3DTSS_MIPFILTER, 0);
}

void __cdecl FUN_00470b00(void)
{
    if (!GLI_g_bTrilinear)
        GLI_g_p_stD3DDevice->lpVtbl->SetTextureStageState(GLI_g_p_stD3DDevice, 0, D3DTSS_MIPFILTER, D3DTEXF_POINT);
    else
        GLI_g_p_stD3DDevice->lpVtbl->SetTextureStageState(GLI_g_p_stD3DDevice, 0, D3DTSS_MIPFILTER, D3DTEXF_LINEAR);
}

void FUN_00470b30(HRESULT hr)
{
    D3DXGetErrorStringA(hr, DAT_007edb40, 512);
}

BOOL FUN_00470b50(void)
{
    return DAT_005e6c50 == 1;
}

void FUN_00470b60(unsigned long ulMask, BOOL bSet)
{
    if (bSet)
        GLI_BIG_GLOBALS->lUnknown_5A6E0 |= ulMask;
    else
        GLI_BIG_GLOBALS->lUnknown_5A6E0 &= ~ulMask;
}

void FUN_00470ba0(unsigned long ulMask, BOOL bSet)
{
    if (bSet)
        GLI_BIG_GLOBALS->lUnknown_5A6E4 |= ulMask;
    else
        GLI_BIG_GLOBALS->lUnknown_5A6E4 &= ~ulMask;
}

void FUN_00470db0(void)
{
    if (DAT_005e6c50 == 1)
    {
        FUN_004852f0();
        DAT_005e6c50 = 3;
        FUN_0046fd60();
        DAT_005e6c50 = 0;
    }
}
