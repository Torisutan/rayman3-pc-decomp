#include "GLI.h"
#include "GLI/GLI_BigGlobals.h"
#include "GLI/Init_Gli.h"
#include "HMU.h"
#include "GAM.h"
#include "TMR.h"
#include "GLI/Specif/DispMode.h"
#include "GLI/Specif/d3d8.h"

long                     g_lGliInit;
long                     DAT_005bf71c = 1;
unsigned long            DAT_005e6b0c;
extern long              DAT_007eba20;
extern struct GLI_tdstMaterial_ *DAT_007eb180;

HWND FUN_00401300(void);
void FUN_00401100(void);
void FUN_0046f6f0(HWND hWnd, long bFullScreen, unsigned long ulWidth, unsigned long ulHeight, unsigned long ulBPP);
void FUN_0046fd60(void);
void FUN_00471100(void);
void FUN_00485180(void);
void FUN_004852f0(void);
void FUN_0048ace0(void);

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
            GLI_BIG_GLOBALS->pvUnknown_5A58C = NULL;
            DAT_007eba20 = 0;
            GLI_xCreateMaterial(&DAT_007eb180);
            GLI_Material_fn_lSetTextureOp(DAT_007eb180, 0, 2);
            FUN_00471100();
            FUN_0048ace0();
            FUN_00401100();
            GLI_xInitMatrixStack();
            FUN_00470b60(-1, TRUE);
            FUN_00470ba0(-1, TRUE);
        }
        FUN_0046f6f0(FUN_00401300(), GLI_fn_lIsFullScreenMode(), GLI_fn_lDisplayModeWidth(), GLI_fn_lDisplayModeHeight(), GLI_fn_lDisplayModeBPP());
        DAT_005bf71c = 0;
        if (DAT_007e5aa0.xRefreshRate < 40.0f || DAT_007e5aa0.xRefreshRate >= 210.0f)
        {
            DAT_007e5aa0.xRefreshRate = 60.0f;
            DAT_007e5aa0.ulFlags |= 0x40;
        }
        DAT_005e6b0c = (unsigned long)(fn_ulTimerTickPerSecond(1) / DAT_007e5aa0.xRefreshRate);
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
