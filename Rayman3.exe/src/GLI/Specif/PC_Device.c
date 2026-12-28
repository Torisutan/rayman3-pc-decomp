#include <stdio.h>
#include "GLI.h"
#include "GLI/GLI_BigGlobals.h"
#include "GLI/Init_Gli.h"
#include "FIL.h"
#include "HMU.h"
#include "FIL/Specif/PC_Pict.h"
#include "GLI/Specif/DispMode.h"
#include "GLI/Specif/d3d8.h"
#include "GLI/Specif/PC_DrawList.h"
#include "GAM.h"
#include "GEO.h"
#include "TXT.h"
#include "GLI/Specif/textu_st.h"
#include "GLI/Specif/mater_st.h"
#include <string.h>

#include "TMR.h"
#include "MTH.h"
#include "FIL/Specif/PC_ConcatFile.h"
#include "FIL/Specif/PC_File.h"
#include "GLI/Specif/PC_Device.h"
#include "GLI/Specif/PC_DrawObj.h"
#include "GLI/Specif/PC_Surface.h"
#include "GLI/Specif/PC_DrawBuf.h"
#include "GLI/Specif/PC_DeviceState.h"
#include "GLI/Specif/PC_DeviceCaps.h"

#define GLI_C_lNbFrameRates 60
long                         DAT_005bf684 = 1;
D3DFORMAT GLI_g_eAdapterFormat = D3DFMT_X8R8G8B8;
static unsigned char         DAT_005bf690 = 1;
static unsigned long         DAT_005e6b28;
static float                 DAT_005e6b2c;
static float                 DAT_005e6b30[GLI_C_lNbFrameRates];
static long                  DAT_005e6c20;
static long                  DAT_005e6c24;
HWND GLI_g_hWindow = NULL;
IDirect3D8 *GLI_g_p_stD3D = NULL;
long                         DAT_005e6c28;
GLI_tdstRenderStates DAT_007eaf60;
D3DMATERIAL8                 DAT_007eafc0;
GLI_tdstTextureStage DAT_007eb020[GLI_C_lNbTextureStages];
char DAT_007edb40[512];
unsigned long GLI_g_ulAdapter;
unsigned char DAT_007edd64;
unsigned char DAT_007edd65;
unsigned char GLI_g_bTrilinear;
char *DAT_007eeee0;
long DAT_007eeeec;
ACP_tdxHandleOfObject *DAT_007efbbc;
extern float                 DAT_007e5ad8;
static struct _stTimerCount  DAT_005e6c34;
static struct _stTimerCount  DAT_005e6c3c;
static unsigned char         DAT_005e6c44;
static short                 DAT_005e6c46;
static long                  DAT_005e6c48;
short __stdcall TMR_fn_wGetTimerFrequency(short wTimerHandle, unsigned long *p_ulFrequency);

static __inline long GLI_lGetTextureEffect(char* p_szName);

float                DAT_007edd80;
GLI_tdstDisplayMode  GLI_g_stWantedDisplayMode;
GUID                 GLI_g_stDeviceIdentifier;
IDirect3DDevice8    *GLI_g_p_stD3DDevice;
char                 DAT_005bf694[] = "Bmp";
struct FIL_tdstGF_   DAT_007edb20;

unsigned char fn_bDoTransition(void);
void FUN_00499620(void);
void FUN_00497ab0(void);
void FUN_00497580(void);

long FUN_0046f870(HWND hWnd, long bFullScreen, unsigned long ulWidth, unsigned long ulHeight, long lBPP);
void FUN_0046fd70(void);
void __cdecl GLI_vEnd2DSpritesWithUVs(void);
void FUN_00470b30(HRESULT hr);

static __inline long GLI_lGetTextureEffect(char* p_szName)
{
    if (p_szName != NULL && *p_szName != 0)
    {
        if (strstr(p_szName, "_reflect1") != NULL)
            return 1;
        if (strstr(p_szName, "_REFLECT1") != NULL)
            return 1;
        if (strstr(p_szName, "_reflect2") != NULL)
            return 2;
        if (strstr(p_szName, "_REFLECT2") != NULL)
            return 2;
        if (strstr(p_szName, "_heatfx") != NULL)
            return 3;
        if (strstr(p_szName, "_HEATFX") != NULL)
            return 3;
    }
    return 0;
}

void FUN_0046f6f0(HWND hWnd, long bFullScreen, unsigned long ulWidth, unsigned long ulHeight, unsigned long ulBPP)
{
    struct _D3DVIEWPORT8 stViewport;

    GAM_fn_vPushAllocMode(0);
    if (GLI_BIG_GLOBALS->pvUnknown_5A668 == NULL)
        GLI_BIG_GLOBALS->pvUnknown_5A668 = HMU_fn_p_vMalloc(sizeof(struct GLI_tdstDrawList_), 1);
    if (GLI_BIG_GLOBALS->pvUnknown_5A66C == NULL)
        GLI_BIG_GLOBALS->pvUnknown_5A66C = HMU_fn_p_vMalloc(sizeof(struct GLI_tdstDrawList_), 1);
    memset(GLI_BIG_GLOBALS->pvUnknown_5A66C, 0, sizeof(struct GLI_tdstDrawList_));
    if (GLI_BIG_GLOBALS->pvUnknown_5A670 == NULL)
        GLI_BIG_GLOBALS->pvUnknown_5A670 = HMU_fn_p_vMalloc(sizeof(struct GLI_tdstDrawList_), 1);
    memset(GLI_BIG_GLOBALS->pvUnknown_5A670, 0, sizeof(struct GLI_tdstDrawList_));
    GAM_fn_vPopAllocMode();
    memset(GLI_BIG_GLOBALS->pvUnknown_5A668, 0, sizeof(struct GLI_tdstDrawList_));
    FUN_00494a30();
    GLI_g_hWindow = hWnd;
    FUN_0046f870(hWnd, bFullScreen, ulWidth, ulHeight, ulBPP);
    SetFocus(GLI_g_hWindow);
    hWnd = 0;
    SystemParametersInfoA(97, TRUE, &hWnd, 0);
    FUN_00472430();
    stViewport.MinZ = 0.0f;
    stViewport.MaxZ = 1.0f;
    stViewport.X = 0;
    stViewport.Y = 0;
    stViewport.Width = ulWidth;
    stViewport.Height = ulHeight;
    GLI_g_p_stD3DDevice->lpVtbl->SetViewport(GLI_g_p_stD3DDevice, &stViewport);
    GLI_g_p_stD3DDevice->lpVtbl->BeginScene(GLI_g_p_stD3DDevice);
}

long FUN_0046f870(HWND hWnd, long bFullScreen, unsigned long ulWidth, unsigned long ulHeight, long lBPP)
{
    D3DPRESENT_PARAMETERS stParameters;
    D3DDISPLAYMODE        stMode;
    D3DFORMAT             eAdapterFormat;
    long                  i;

    memset(&DAT_007eaf60, 0, sizeof(DAT_007eaf60));
    memset(DAT_007eb020, 0, sizeof(DAT_007eb020));
    for (i = 0; i < GLI_C_lNbTextureStages; i++)
        DAT_007eb020[i].xTexCoordIndex = -1.0f;

    DAT_005bf684 = bFullScreen;
    if (bFullScreen)
    {
        DAT_005e6c20 = ulWidth;
        DAT_005e6c24 = ulHeight;
        DAT_005e6c28 = lBPP;
    }
    else
    {
        DAT_005e6c20 = GLI_g_stWantedDisplayMode.lWidth;
        DAT_005e6c24 = GLI_g_stWantedDisplayMode.lHeight;
        DAT_005e6c28 = GLI_g_stWantedDisplayMode.lBitsPerPixel;
        if (ulWidth == 0)
            ulWidth = DAT_005e6c20;
        if (ulHeight == 0)
            ulHeight = DAT_005e6c24;
        if (lBPP == 0)
            lBPP = DAT_005e6c28;
    }

    GLI_g_p_stD3D = Direct3DCreate8(D3D_SDK_VERSION);
    if (GLI_g_p_stD3D == NULL)
        return 1;
    if (FAILED(GLI_g_p_stD3D->lpVtbl->GetAdapterDisplayMode(GLI_g_p_stD3D, D3DADAPTER_DEFAULT, &stMode)))
        return 1;

    memset(&stParameters, 0, sizeof(stParameters));
    stParameters.Windowed = !DAT_005bf684;
    if (DAT_005bf684)
    {
        stParameters.SwapEffect = D3DSWAPEFFECT_FLIP;
        if (lBPP == 16)
        {
            eAdapterFormat = D3DFMT_R5G6B5;
            stParameters.BackBufferFormat = D3DFMT_R5G6B5;
        }
        else
        {
            stParameters.BackBufferFormat = D3DFMT_A8R8G8B8;
            eAdapterFormat = D3DFMT_X8R8G8B8;
        }
    }
    else
    {
        stParameters.SwapEffect = D3DSWAPEFFECT_COPY_VSYNC;
        eAdapterFormat = stMode.Format;
        stParameters.BackBufferFormat = stMode.Format;
        lBPP = DAT_005e6c28 = FUN_00484ea0(stMode.Format);
    }
    stParameters.BackBufferWidth = ulWidth;
    stParameters.BackBufferHeight = ulHeight;
    stParameters.BackBufferCount = 1;
    stParameters.EnableAutoDepthStencil = TRUE;
    stParameters.FullScreen_RefreshRateInHz = 0;
    stParameters.FullScreen_PresentationInterval = DAT_005bf684 ? D3DPRESENT_INTERVAL_ONE : D3DPRESENT_INTERVAL_DEFAULT;
    if (lBPP > 16)
    {
        if (GLI_g_p_stD3D->lpVtbl->CheckDeviceFormat(GLI_g_p_stD3D, GLI_g_ulAdapter, D3DDEVTYPE_HAL, eAdapterFormat, D3DUSAGE_DEPTHSTENCIL, D3DRTYPE_SURFACE, D3DFMT_D24S8) == D3D_OK)
        {
            stParameters.AutoDepthStencilFormat = D3DFMT_D24S8;
            DAT_0063be50 = TRUE;
        }
        else
        {
            if (GLI_g_p_stD3D->lpVtbl->CheckDeviceFormat(GLI_g_p_stD3D, GLI_g_ulAdapter, D3DDEVTYPE_HAL, eAdapterFormat, D3DUSAGE_DEPTHSTENCIL, D3DRTYPE_SURFACE, D3DFMT_D32) == D3D_OK)
            {
                stParameters.AutoDepthStencilFormat = D3DFMT_D32;
                DAT_0063be50 = FALSE;
            }
            else
            {
                DAT_0063be50 = FALSE;
                stParameters.AutoDepthStencilFormat = D3DFMT_D16;
                GLI_g_p_stD3D->lpVtbl->CheckDeviceFormat(GLI_g_p_stD3D, GLI_g_ulAdapter, D3DDEVTYPE_HAL, eAdapterFormat, D3DUSAGE_DEPTHSTENCIL, D3DRTYPE_SURFACE, D3DFMT_D16);
            }
        }
    }
    else
    {
        DAT_0063be50 = FALSE;
        stParameters.AutoDepthStencilFormat = D3DFMT_D16;
        GLI_g_p_stD3D->lpVtbl->CheckDeviceFormat(GLI_g_p_stD3D, GLI_g_ulAdapter, D3DDEVTYPE_HAL, eAdapterFormat, D3DUSAGE_DEPTHSTENCIL, D3DRTYPE_SURFACE, D3DFMT_D16);
    }
    stParameters.Flags = D3DPRESENTFLAG_LOCKABLE_BACKBUFFER;

    if (DAT_007edd64)
    {
        if (FAILED(GLI_g_p_stD3D->lpVtbl->CreateDevice(GLI_g_p_stD3D, GLI_g_ulAdapter, D3DDEVTYPE_HAL, hWnd, D3DCREATE_HARDWARE_VERTEXPROCESSING | D3DCREATE_MULTITHREADED, &stParameters, &GLI_g_p_stD3DDevice)))
        {
            if (FAILED(GLI_g_p_stD3D->lpVtbl->CreateDevice(GLI_g_p_stD3D, GLI_g_ulAdapter, D3DDEVTYPE_HAL, hWnd, D3DCREATE_SOFTWARE_VERTEXPROCESSING | D3DCREATE_MULTITHREADED, &stParameters, &GLI_g_p_stD3DDevice)))
                return 1;
        }
    }
    else
    {
        if (FAILED(GLI_g_p_stD3D->lpVtbl->CreateDevice(GLI_g_p_stD3D, GLI_g_ulAdapter, D3DDEVTYPE_HAL, hWnd, D3DCREATE_SOFTWARE_VERTEXPROCESSING | D3DCREATE_MULTITHREADED, &stParameters, &GLI_g_p_stD3DDevice)))
            return 1;
    }

    GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, D3DRS_NORMALIZENORMALS, FALSE);
    DAT_007eaf60.ulNormalizeNormals = FALSE;
    GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, D3DRS_ZENABLE, TRUE);
    DAT_007eaf60.ulZEnable = TRUE;
    GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, D3DRS_ZFUNC, D3DCMP_LESSEQUAL);
    DAT_007eaf60.ulZFunc = D3DCMP_LESSEQUAL;
    GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, D3DRS_DITHERENABLE, TRUE);
    GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, D3DRS_SPECULARENABLE, FALSE);
    GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, D3DRS_CULLMODE, D3DCULL_NONE);
    GLI_g_p_stD3DDevice->lpVtbl->SetTextureStageState(GLI_g_p_stD3DDevice, 0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
    GLI_g_p_stD3DDevice->lpVtbl->SetTextureStageState(GLI_g_p_stD3DDevice, 0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
    GLI_g_p_stD3DDevice->lpVtbl->SetTextureStageState(GLI_g_p_stD3DDevice, 0, D3DTSS_COLOROP, D3DTOP_MODULATE);
    GLI_g_p_stD3DDevice->lpVtbl->SetTextureStageState(GLI_g_p_stD3DDevice, 0, D3DTSS_MINFILTER, D3DTEXF_LINEAR);
    GLI_g_p_stD3DDevice->lpVtbl->SetTextureStageState(GLI_g_p_stD3DDevice, 0, D3DTSS_MAGFILTER, D3DTEXF_LINEAR);
    GLI_g_p_stD3DDevice->lpVtbl->SetTextureStageState(GLI_g_p_stD3DDevice, 1, D3DTSS_MINFILTER, D3DTEXF_LINEAR);
    GLI_g_p_stD3DDevice->lpVtbl->SetTextureStageState(GLI_g_p_stD3DDevice, 1, D3DTSS_MAGFILTER, D3DTEXF_LINEAR);
    GLI_vEnd2DSpritesWithUVs();
    GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, D3DRS_ALPHATESTENABLE, FALSE);
    GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, D3DRS_ALPHAFUNC, D3DCMP_GREATEREQUAL);
    GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, D3DRS_ALPHAREF, 192);
    GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, D3DRS_CLIPPING, TRUE);
    GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, D3DRS_LIGHTING, FALSE);

    DAT_007eafc0.Diffuse.r = DAT_007eafc0.Diffuse.g = DAT_007eafc0.Diffuse.b = DAT_007eafc0.Diffuse.a = 1.0f;
    DAT_007eafc0.Ambient.r = DAT_007eafc0.Ambient.g = DAT_007eafc0.Ambient.b = DAT_007eafc0.Ambient.a = 1.0f;
    DAT_007eafc0.Emissive.r = DAT_007eafc0.Emissive.g = DAT_007eafc0.Emissive.b = 0.0f;
    DAT_007eafc0.Emissive.a = 1.0f;
    DAT_007eafc0.Power = 0.0f;
    GLI_g_p_stD3DDevice->lpVtbl->SetMaterial(GLI_g_p_stD3DDevice, &DAT_007eafc0);
    GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, D3DRS_FOGVERTEXMODE, D3DFOG_LINEAR);

    if (GLI_g_p_stBackBuffer != NULL || GLI_g_p_stD3DDevice->lpVtbl->GetBackBuffer(GLI_g_p_stD3DDevice, 0, D3DBACKBUFFER_TYPE_MONO, &GLI_g_p_stBackBuffer) == D3D_OK)
    {
        {
            struct _D3DDISPLAYMODE stDisplayMode;

            GLI_g_p_stD3DDevice->lpVtbl->GetDisplayMode(GLI_g_p_stD3DDevice, &stDisplayMode);
            DAT_007e5ad8 = (float)stDisplayMode.RefreshRate;
        }
        FUN_00496ac0();
    }
    return 0;
}

void FUN_0046fd60(void)
{
    GLI_g_ulVertexShader = 0;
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
    if (DAT_007eb020[1].p_stTexture)
    {
        GLI_g_p_stD3DDevice->lpVtbl->SetTexture(GLI_g_p_stD3DDevice, 1, NULL);
        DAT_007eb020[1].p_stTexture = NULL;
    }
    if (DAT_007eb020[0].p_stTexture)
    {
        GLI_g_p_stD3DDevice->lpVtbl->SetTexture(GLI_g_p_stD3DDevice, 0, NULL);
        DAT_007eb020[0].p_stTexture = NULL;
    }
    while (GLI_g_p_stD3DDevice->lpVtbl->Release(GLI_g_p_stD3DDevice) != 0)
        ;
    while (GLI_g_p_stD3D->lpVtbl->Release(GLI_g_p_stD3D) != 0)
        ;
}

void FUN_0046fe20(BOOL bClearZBuffer, BOOL bClearTarget, unsigned long ulColor)
{
    if (GLI_xIsGliInit())
    {
        GLI_g_p_stD3DDevice->lpVtbl->Clear(GLI_g_p_stD3DDevice, 0, NULL, (DAT_0063be50 ? D3DCLEAR_STENCIL : 0) | (bClearZBuffer ? D3DCLEAR_ZBUFFER : 0) | (bClearTarget ? D3DCLEAR_TARGET : 0), (((ulColor & 0xFF) << 16) | (ulColor & 0xFF00) | ((ulColor >> 16) & 0xFF)), 1.0f, 127);
        if (DAT_007eaf60.ulColorWriteEnable != (D3DCOLORWRITEENABLE_RED | D3DCOLORWRITEENABLE_GREEN | D3DCOLORWRITEENABLE_BLUE))
        {
            GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, D3DRS_COLORWRITEENABLE, D3DCOLORWRITEENABLE_RED | D3DCOLORWRITEENABLE_GREEN | D3DCOLORWRITEENABLE_BLUE);
            DAT_007eaf60.ulColorWriteEnable = D3DCOLORWRITEENABLE_RED | D3DCOLORWRITEENABLE_GREEN | D3DCOLORWRITEENABLE_BLUE;
        }
    }
}

void FUN_0046fec0(long lParam1, long lParam2, long lParam3, long lParam4)
{
    FUN_0046fe20(TRUE, FALSE, 0);
}

void FUN_0046fed0(void)
{
    float xMaxRate = 60.0f;
    struct _D3DDISPLAYMODE stMode;

    if (!GLI_xIsGliInit())
        return;
    if (DAT_005bf690)
    {
        long i;

        DAT_005bf690 = FALSE;
        GLI_g_p_stD3DDevice->lpVtbl->GetDisplayMode(GLI_g_p_stD3DDevice, &stMode);
        DAT_005e6b30[0] = DAT_005e6b2c = (stMode.RefreshRate == 0) ? 60.0f : (float)stMode.RefreshRate;
        for (i = 1; i < GLI_C_lNbFrameRates - 1; i++)
            DAT_005e6b30[i] = DAT_005e6b30[i - 1];
        DAT_005e6c46 = TMR_fn_wCreateTimer(C_wTimerFrequencyMedium);
        TMR_fn_wGetTimerFrequency(DAT_005e6c46, &DAT_005e6b28);
        TMR_fn_wResetTimer(DAT_005e6c46);
        TMR_fn_wStartTimer(DAT_005e6c46);
        TMR_fn_wReadTimer(DAT_005e6c46, &DAT_005e6c3c);
        DAT_005e6c34 = DAT_005e6c3c;
    }
    else
    {
        float xFrameTime;

        TMR_fn_wReadTimer(DAT_005e6c46, &DAT_005e6c3c);
        DAT_005e6c44 = FALSE;
        xFrameTime = (float)(DAT_005e6c3c.m_ulLowPart - DAT_005e6c34.m_ulLowPart) / DAT_005e6b28;
        if (g_stEngineStructure.eEngineMode == EM_ModePlaying)
        {
            float xMinRate = DAT_005e6b2c;
            float xHalfRate;
            unsigned long i;

            for (i = 0; i < GLI_C_lNbFrameRates - 1; i++)
                xMinRate = MTH_M_xMin(xMinRate, DAT_005e6b30[i]);
            xMaxRate = xMinRate * 1.2f;
            xHalfRate = DAT_005e6b2c * 0.5f;
            if (xMaxRate < xHalfRate)
                xMaxRate = xHalfRate * 1.2f;
            if (xMaxRate > xHalfRate && xMaxRate < DAT_005e6b2c)
                xMaxRate = xHalfRate * 1.2f;
            if (xFrameTime != 0.0)
            {
                float xRate = 1.0f / xFrameTime;

                if (xRate > DAT_005e6b2c * 0.1f)
                {
                    DAT_005e6b30[DAT_005e6c48++] = xRate;
                    if (DAT_005e6c48 > GLI_C_lNbFrameRates - 1)
                        DAT_005e6c48 = 0;
                }
            }
        }
        while (1.0f / xFrameTime > xMaxRate && g_stEngineStructure.eEngineMode == EM_ModePlaying)
        {
            TMR_fn_wReadTimer(DAT_005e6c46, &DAT_005e6c3c);
            DAT_005e6c44 = TRUE;
            xFrameTime = (float)(DAT_005e6c3c.m_ulLowPart - DAT_005e6c34.m_ulLowPart) / DAT_005e6b28;
        }
        DAT_005e6c34 = DAT_005e6c3c;
    }
    GLI_BIG_GLOBALS->lAMirrorIsDetected = 0;
    GLI_BIG_GLOBALS->lDisplayMenuIsDetected = 0;
    GLI_g_p_stD3DDevice->lpVtbl->EndScene(GLI_g_p_stD3DDevice);
    GLI_g_p_stD3DDevice->lpVtbl->Present(GLI_g_p_stD3DDevice, NULL, NULL, NULL, NULL);
    GLI_g_p_stD3DDevice->lpVtbl->BeginScene(GLI_g_p_stD3DDevice);
}

unsigned long FUN_004701c0(ACP_tdxHandleOfObject hObject)
{
    ACP_tdxHandleOfObject *p_hObject;
    ACP_tdxHandleOfObject *p_hLast;
    short i;

    p_hLast = DAT_005f5e74 + DAT_005f5e78;
    for (i = 0, p_hObject = DAT_005f5e74; p_hObject < p_hLast; i++, p_hObject++)
    {
        if (hObject == *p_hObject)
            return DAT_005f5e8c[i];
    }
    return 0;
}

void FUN_00470200(ACP_tdxHandleOfObject hObject)
{
    struct GEO_tdstElementIndexedTriangles_* p_stElement;
    struct GLI_tdstMaterial_* p_stMaterial;
    long  bFound = FALSE;
    long  i;
    short xElement;

    for (xElement = 0; xElement < hObject->xNbElements; xElement++)
    {
        if (hObject->d_xListOfElementsTypes[xElement] == GEO_C_xElementIndexedTriangles)
        {
            p_stElement = (struct GEO_tdstElementIndexedTriangles_*)hObject->d_stListOfElements[xElement];
            p_stMaterial = p_stElement->hVisualMaterial;
            for (i = 0; i < 4; i++)
            {
                if (p_stMaterial->a_stMultiMaterial[i].pst_Texture != NULL)
                {
                    switch (GLI_lGetTextureEffect(p_stMaterial->a_stMultiMaterial[i].pst_Texture->szFileName))
                    {
                        case 1:
                            hObject->ulUnknown58 |= 0x10;
                            p_stMaterial->a_stMultiMaterial[i].c_Operator = 9;
                            bFound = TRUE;
                            break;
                        case 2:
                            hObject->ulUnknown58 |= 0x20;
                            bFound = TRUE;
                            break;
                        case 3:
                            hObject->ulUnknown58 |= 8;
                            p_stMaterial->a_stMultiMaterial[i].c_Operator = 9;
                            bFound = TRUE;
                            break;
                    }
                }
            }
            if (bFound)
                break;
        }
    }
}

void FUN_00470350(void)
{
    ACP_tdxHandleOfObject *p_hObject;
    ACP_tdxHandleOfObject *p_hLast;
    void         **p_hRLI;
    unsigned char  ucModeChanged;
    short          i;

    p_hRLI = DAT_005f5e7c;
    p_hLast = DAT_005f5e74 + DAT_005f5e78;
    i = 0;
    for (p_hObject = DAT_005f5e74; p_hObject < p_hLast; i++, p_hObject++, p_hRLI++)
    {
        ucModeChanged = FALSE;
        if (fn_bLevelHasTransitionMemory() && DAT_005f5e8c[i])
        {
            GAM_fn_vSetEngineInTransitionMode();
            ucModeChanged = TRUE;
        }
        FUN_004891c0(*p_hObject, *p_hRLI);
        if ((GLI_BIG_GLOBALS->lUnknown_5A6E0 & 1) == 1 && (GLI_BIG_GLOBALS->lUnknown_5A6E4 & 1) == 1)
            FUN_00470200(*p_hObject);
        if (ucModeChanged)
            GAM_fn_vSetEngineInLevelMode();
    }
}

void FUN_00470410(void)
{
    ACP_tdxHandleOfObject *p_hObject;
    ACP_tdxHandleOfObject *p_hLast;
    long i;

    p_hLast = DAT_005f5e74 + DAT_005f5e78;
    for (i = 0, p_hObject = DAT_005f5e74; p_hObject < p_hLast; i++, p_hObject++)
    {
        if (fn_bLevelHasTransitionMemory() && DAT_005f5e8c[i] && fn_bDoTransition())
            continue;
        if (*p_hObject != NULL)
            GLI_DRV_vFreeVertexBuffersForElementsInObject(*p_hObject, 1);
    }
    GLI_g_p_stD3DDevice->lpVtbl->SetStreamSource(GLI_g_p_stD3DDevice, 0, NULL, 0);
    GLI_g_p_stD3DDevice->lpVtbl->SetStreamSource(GLI_g_p_stD3DDevice, 1, NULL, 0);
    FUN_00499620();
    FUN_00497ab0();
    FUN_00497580();
}

void FUN_004704a0(void)
{
    ACP_tdxHandleOfObject *p_hObject;
    ACP_tdxHandleOfObject *p_hLast;
    long i;

    i = 0;
    p_hObject = DAT_007efbbc;
    p_hLast = p_hObject + DAT_007eeeec;
    for (; p_hObject < p_hLast; p_hObject++, i++)
    {
        if (DAT_007eeee0[i] && *p_hObject != NULL)
            GLI_DRV_vFreeVertexBuffersForElementsInObject(*p_hObject, 1);
    }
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

void GLI_vDisplayWorldTriangle(struct GLD_tdstViewportAttributes_ *p_stVpt, struct MTH3D_tdstVector_ *a3_stPoint, struct GLI_tdst2DUVValues_ *a3_stUV, struct GLI_tdstMaterial_ *hMaterial)
{
    FUN_00472ba0(p_stVpt, a3_stPoint, a3_stUV, hMaterial);
}

BOOL FUN_00470690(unsigned long ulWidth, unsigned long ulHeight, unsigned char *p_ucBuffer)
{
    struct _D3DLOCKED_RECT      stLockedRect;
    struct _D3DDISPLAYMODE      stMode;
    RECT                stRect;
    IDirect3DSurface8  *p_stSurface;
    HRESULT             hr;
    unsigned char      *p_ucDest;
    unsigned char      *p_ucSource;
    unsigned char      *p_ucLine;
    unsigned long       i, j;

    if (p_ucBuffer == NULL)
        return FALSE;
    if (GLI_g_stDisplayMode.bFullScreen)
        hr = GLI_g_p_stD3DDevice->lpVtbl->CreateImageSurface(GLI_g_p_stD3DDevice, ulWidth, ulHeight, D3DFMT_A8R8G8B8, &p_stSurface);
    else
    {
        if (FAILED(GLI_g_p_stD3D->lpVtbl->GetAdapterDisplayMode(GLI_g_p_stD3D, 0, &stMode)))
            return FALSE;
        hr = GLI_g_p_stD3DDevice->lpVtbl->CreateImageSurface(GLI_g_p_stD3DDevice, stMode.Width, stMode.Height, D3DFMT_A8R8G8B8, &p_stSurface);
    }
    if (FAILED(hr))
        FUN_00470b30(hr);
    if (hr != D3D_OK)
        return FALSE;
    if (GLI_g_p_stD3DDevice->lpVtbl->GetFrontBuffer(GLI_g_p_stD3DDevice, p_stSurface) != D3D_OK)
        return FALSE;
    if (GLI_g_stDisplayMode.bFullScreen)
    {
        if (p_stSurface->lpVtbl->LockRect(p_stSurface, &stLockedRect, NULL, D3DLOCK_READONLY) == D3D_OK)
        {
            p_ucDest = p_ucBuffer;
            p_ucSource = (unsigned char *)stLockedRect.pBits;
            for (i = 0; i < ulWidth * ulHeight; i++)
            {
                *p_ucDest++ = *p_ucSource++;
                *p_ucDest++ = *p_ucSource++;
                *p_ucDest++ = *p_ucSource++;
                p_ucSource++;
            }
            p_stSurface->lpVtbl->UnlockRect(p_stSurface);
        }
    }
    else
    {
        GetWindowRect(GLI_g_hWindow, &stRect);
        if (p_stSurface->lpVtbl->LockRect(p_stSurface, &stLockedRect, &stRect, D3DLOCK_READONLY) == D3D_OK)
        {
            p_ucLine = (unsigned char *)stLockedRect.pBits;
            p_ucDest = p_ucBuffer;
            for (j = 0; j < ulHeight; j++)
            {
                p_ucSource = p_ucLine;
                for (i = 0; i < ulWidth; i++)
                {
                    *p_ucDest++ = *p_ucSource++;
                    *p_ucDest++ = *p_ucSource++;
                    *p_ucDest++ = *p_ucSource++;
                    p_ucSource++;
                }
                p_ucLine += stLockedRect.Pitch;
            }
            p_stSurface->lpVtbl->UnlockRect(p_stSurface);
        }
    }
    p_stSurface->lpVtbl->Release(p_stSurface);
    return TRUE;
}

BOOL FUN_00470820(unsigned long ulWidth, unsigned long ulHeight, unsigned char *p_ucBuffer)
{
    struct _D3DLOCKED_RECT      stLockedRect;
    RECT                stRect;
    IDirect3DSurface8  *p_stSurface;
    IDirect3DSurface8  *p_stBackBuffer;
    unsigned char      *p_ucDest;
    unsigned char      *p_ucSource;
    unsigned long       ulBorder;
    unsigned long       i;

    if (p_ucBuffer == NULL)
        return FALSE;
    if (FAILED(GLI_g_p_stD3DDevice->lpVtbl->CreateImageSurface(GLI_g_p_stD3DDevice, ulWidth, ulHeight, D3DFMT_A8R8G8B8, &p_stSurface)))
        return FALSE;
    if (FAILED(GLI_g_p_stD3DDevice->lpVtbl->GetBackBuffer(GLI_g_p_stD3DDevice, 0, D3DBACKBUFFER_TYPE_MONO, &p_stBackBuffer)))
    {
        p_stSurface->lpVtbl->Release(p_stSurface);
        return FALSE;
    }
    ulBorder = (unsigned long)((float)ulHeight - (float)DAT_005e6c24 / (float)DAT_005e6c20 * (float)ulHeight);
    stRect.left = 0;
    stRect.right = ulWidth - 1;
    stRect.top = ulBorder / 2;
    stRect.bottom = ulHeight - ulBorder + ulBorder / 2;
    D3DXLoadSurfaceFromSurface(p_stSurface, NULL, &stRect, p_stBackBuffer, NULL, NULL, D3DX_DEFAULT, 0);
    if (p_stSurface->lpVtbl->LockRect(p_stSurface, &stLockedRect, NULL, D3DLOCK_READONLY) == D3D_OK)
    {
        p_ucDest = p_ucBuffer;
        p_ucSource = (unsigned char *)stLockedRect.pBits;
        for (i = 0; i < ulWidth * ulHeight; i++)
        {
            *p_ucDest++ = *p_ucSource++;
            *p_ucDest++ = *p_ucSource++;
            *p_ucDest++ = *p_ucSource++;
            p_ucSource++;
        }
        p_stSurface->lpVtbl->UnlockRect(p_stSurface);
    }
    p_stSurface->lpVtbl->Release(p_stSurface);
    return TRUE;
}

void GLI_vAskToTakePicture(void)
{
    DAT_007edb20.ulWidth = 512;
    DAT_007edb20.ulHeight = 512;
    DAT_007edb20.ucNumberOfLod = 0;
    DAT_007edb20.ucBytesPerPixel = 3;
    DAT_007edb20.ulFormat = 888;
    DAT_007edb20.p_ucBitMap = (unsigned char *)HMU_fn_p_vMalloc(512 * 512 * 3, 1);
    FUN_004914d0(g_stEngineStructure.hGLDDevice, g_stEngineStructure.a_hGLDViewport[4], DAT_007edb20.ulWidth, DAT_007edb20.ulHeight, DAT_007edb20.p_ucBitMap);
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

void __cdecl GLI_vEnd2DSpritesWithUVs(void)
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
