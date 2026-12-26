#include "GLI.h"
#include "GLI/GLI_BigGlobals.h"
#include "GLI/Init_Gli.h"
#include "HMU.h"
#include "GAM.h"
#include "TMR.h"
#include "ENG.h"
#include "GLI/Specif/DispMode.h"
#include "GLI/Specif/d3d8.h"

extern float DAT_007eb220[512];
long FUN_00471260(struct GLI_tdstTexture_ *p_stTexture, char *szFileName, void *p_vBuffer);
void FUN_00485940(struct GLI_tdstTexture_ *p_stTexture, unsigned char ucValue);

long                     g_lGliInit;
long                     DAT_005bf71c = 1;
unsigned long            GLI_g_ulFrameLength;
extern struct tdstGliCaps_ GLI_g_stCaps;
extern struct GLI_tdstTexture_ *DAT_007eba20;
extern struct GLI_tdstMaterial_ *gs_hDefaultMaterial;

HWND FUN_00401300(void);
void FUN_00401100(void);
void FUN_0046f6f0(HWND hWnd, long bFullScreen, unsigned long ulWidth, unsigned long ulHeight, unsigned long ulBPP);
void FUN_0046fd60(void);
void FUN_00471100(void);
void FUN_00485180(void);
void FUN_004852f0(void);

long GLI_xIsGliInit(void)
{
    return g_lGliInit == 1;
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

void GLI_xInitGli(void)
{
    if (g_lGliInit == 0)
    {
        g_lGliInit = 2;
        if (DAT_005bf71c)
        {
            GLI_BIG_GLOBALS = (struct GLI_tdstInternalGlobalValuesFor3dEngine_ *)HMU_fn_p_vMalloc(sizeof(struct GLI_tdstInternalGlobalValuesFor3dEngine_), 1);
            GLI_BIG_GLOBALS->GLD_RenderingCounter = -1;
            GLI_BIG_GLOBALS->p_stActiveFog = NULL;
            GLI_BIG_GLOBALS->p_stLastComputedFog = NULL;
            GLI_BIG_GLOBALS->xFogIsOn = 0;
            GLI_BIG_GLOBALS->lAMirrorIsDetected = 0;
            GLI_BIG_GLOBALS->bDrawMirrorSymetric = 0;
            GLI_BIG_GLOBALS->lDisplayMenuIsDetected = 0;
            GLI_BIG_GLOBALS->xGlobalAlpha = 0.0f;
            GLI_BIG_GLOBALS->p_stCurrentCamera = NULL;
            GLI_BIG_GLOBALS->pvUnknown_5A668 = NULL;
            GLI_BIG_GLOBALS->pvUnknown_5A66C = NULL;
            GLI_BIG_GLOBALS->pvUnknown_5A670 = NULL;
            GLI_BIG_GLOBALS->p_stUnknown_5A58C = NULL;
            DAT_007eba20 = NULL;
            GLI_xCreateMaterial(&gs_hDefaultMaterial);
            GLI_Material_fn_lSetTextureOp(gs_hDefaultMaterial, 0, 2);
            FUN_00471100();
            GLI_vInitWaterplaneModule();
            FUN_00401100();
            GLI_xInitMatrixStack();
            FUN_00470b60(-1, TRUE);
            FUN_00470ba0(-1, TRUE);
        }
        FUN_0046f6f0(FUN_00401300(), GLI_fn_lIsFullScreenMode(), GLI_fn_lDisplayModeWidth(), GLI_fn_lDisplayModeHeight(), GLI_fn_lDisplayModeBPP());
        DAT_005bf71c = 0;
        if (GLI_g_stCaps.fRefreshRate < 40.0f || GLI_g_stCaps.fRefreshRate >= 210.0f)
        {
            GLI_g_stCaps.fRefreshRate = 60.0f;
            GLI_g_stCaps.ulDriverCaps |= 0x40;
        }
        GLI_g_ulFrameLength = (unsigned long)(fn_ulTimerTickPerSecond(1) / GLI_g_stCaps.fRefreshRate);
        fn_vInitFrameLenght();
        g_lGliInit = 1;
        FUN_00485180();
    }
}

void GLI_vCloseGli(void)
{
    if (g_lGliInit == 1)
    {
        FUN_004852f0();
        g_lGliInit = 3;
        FUN_0046fd60();
        g_lGliInit = 0;
    }
}

void FUN_00470de0(struct GLI_tdstTexture_ *p_stTexture)
{
    unsigned char *p_ucBuffer = NULL;
    long lNbValues = 512;
    long i;

    if (p_stTexture != NULL)
    {
        if (p_stTexture->uwRealHeight && p_stTexture->uwRealWidth)
        {
            lNbValues = p_stTexture->uwRealHeight;
            p_ucBuffer = (unsigned char *)HMU_fn_p_vMalloc(p_stTexture->uwRealHeight * p_stTexture->uwRealWidth * 4, 1);
            FUN_00471260(p_stTexture, p_stTexture->szFileName, p_ucBuffer);
            if (p_stTexture->uwRealHeight > 512 || p_stTexture->uwRealWidth > 512)
            {
                __asm int 3
            }
        }
        else
            FUN_00401100("Missing light map texture ...\n");
        for (i = 0; i < lNbValues; i++)
        {
            float xValue;

            if (p_ucBuffer != NULL)
                xValue = p_ucBuffer[i * p_stTexture->uwRealWidth * 4] * (1.0f / 255.0f);
            else
                xValue = i * (1.0f / 512.0f);
            DAT_007eb220[i] = xValue * 2.0f;
        }
        if (p_ucBuffer != NULL)
            HMU_fn_vFree((void **)&p_ucBuffer, 1);
        FUN_00485940(p_stTexture, 1);
    }
}
