#include <stdio.h>
#include "GLI.h"
#include "GLI/Specif/d3d8.h"

extern char DAT_007edb40[512];

extern unsigned char DAT_007edd64;
extern unsigned char GLI_g_bTrilinear;
extern unsigned long GLI_g_ulAdapter;
extern unsigned char DAT_007edd65;

typedef struct GLI_tdstDisplayMode_ {
    unsigned char bFullScreen;
    long lWidth;
    long lHeight;
    long lBitsPerPixel;
} GLI_tdstDisplayMode;

float                DAT_007edd80;
GLI_tdstDisplayMode  GLI_g_stDisplayMode;
GLI_tdstDisplayMode  GLI_g_stWantedDisplayMode;
GUID                 GLI_g_stDeviceIdentifier;
IDirect3DDevice8    *GLI_g_p_stD3DDevice;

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
