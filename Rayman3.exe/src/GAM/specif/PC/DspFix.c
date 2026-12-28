#include <stddef.h>
#include "AI.h"
#include "MAT.h"
#include "GAM.h"
#include "MEC.h"
#include "PLD.h"
#include "GAM/TTrouble/Specif/DspFix.h"

#include "ago.h"
#include "ERM.h"
#include "GEO.h"
#include "SPO.h"
#include "GLI/Specif/PC_DrawList.h"
#include "GLI/Specif/PC_DrawObj.h"
#include "VIG/Specif/PC_Vignette.h"

int FUN_004012e0(void);


void GLI_vRemoveScissors(void);

unsigned int GAM_g_dwClipping_Top = 0;
unsigned int GAM_g_dwClipping_Left = 0;
unsigned int GAM_g_dwClipping_Right = 0;
unsigned int GAM_g_dwClipping_Bottom = 0;
unsigned int GAM_g_dwOldRight;
unsigned int GAM_g_dwOldBottom;
unsigned int GAM_g_dwOldLeft;
unsigned int GAM_g_dwOldTop;
struct tdstDisplayVignetteDuringPlaying_ g_stDisplayVignetteDuringPlaying;

void fn_vDisplayFix(unsigned char _ucVPIndex)
{
    int bWriteEnabled;

    if (FUN_004012e0())
    {
        if (g_stDisplayVignetteDuringPlaying.bAskToDisplayVignette)
            GLI_RefreshUiSurfaceUnsynchronized();
        FUN_00494a30();
        GEO_fn_vComputeCameraParametersForCulling(&g_stEngineStructure.a_stFixViewportAttr[_ucVPIndex], 0.0f);
        if (!GLD_bRequestWriteToViewport(g_stEngineStructure.hGLDDevice, g_stEngineStructure.a_hGLDFixViewport[_ucVPIndex], &g_stEngineStructure.a_stFixViewportAttr[_ucVPIndex], &bWriteEnabled))
        {
            M_GameFatalError(E_uwGameCantWriteToViewPort);
        }
        HIE_fn_bSendSPOToFixViewport(&g_stEngineStructure.a_stFixViewportAttr[_ucVPIndex], g_stEngineStructure.ulDisplayMode);
        if (g_bCinemascopeOn)
            FUN_0047a6e0(&g_stEngineStructure.a_stFixViewportAttr[_ucVPIndex], g_a2_ulPos[1], g_a2_ulSize[1]);
        AGO_vDisplayGAUGES(&g_stEngineStructure.a_stFixViewportAttr[_ucVPIndex]);
        AGO_fn_vDisplayBitmaps(&g_stEngineStructure.a_stFixViewportAttr[_ucVPIndex]);
        if (g_InGameMenu2DActivated)
            fn_vDisplayInGameMenu2D(&g_stEngineStructure.a_stViewportAttr[_ucVPIndex]);
        GLI_xSendListToViewport(&g_stEngineStructure.a_stFixViewportAttr[_ucVPIndex]);
        if (!GLD_bWriteToViewportFinished(g_stEngineStructure.hGLDDevice, g_stEngineStructure.a_hGLDFixViewport[_ucVPIndex]))
        {
            M_GameFatalError(E_uwGameCantWriteToViewPortFinished);
        }
        FUN_0047b600(&g_stEngineStructure.a_stFixViewportAttr[_ucVPIndex]);
    }
}

void fn_vAskToDisplayVignette(char *_szName)
{
    if (_szName)
    {
        g_stDisplayVignetteDuringPlaying.bAskToDisplayVignette = 1;
        VIG_fn_vLoadVignetteInStructure(_szName);
    }
    else
    {
        g_stDisplayVignetteDuringPlaying.bAskToDisplayVignette = 0;
        VIG_fn_vFreeVignette();
    }
}

void GAM_fn_vSetFixClippingCoordinates(int _lTop, int _lLeft, int _lBottom, int _lRight)
{
    GAM_g_dwClipping_Top = _lTop;
    GAM_g_dwClipping_Left = _lLeft;
    GAM_g_dwClipping_Right = _lBottom;
    GAM_g_dwClipping_Bottom = _lRight;
}

void GAM_fn_vClipFixObject(struct GLD_tdstViewportAttributes_* _p_stFixViewportAttr)
{
    unsigned int ulClipValue;

    ulClipValue = _p_stFixViewportAttr->dwClipTopInPix;
    GAM_g_dwOldTop = ulClipValue;
    ulClipValue = _p_stFixViewportAttr->dwClipLeftInPix;
    GAM_g_dwOldLeft = ulClipValue;
    ulClipValue = _p_stFixViewportAttr->dwClipBottomInPix;
    GAM_g_dwOldBottom = ulClipValue;
    ulClipValue = _p_stFixViewportAttr->dwClipRightInPix;
    GAM_g_dwOldRight = ulClipValue;
    _p_stFixViewportAttr->dwClipTopInPix = GAM_g_dwClipping_Top;
    _p_stFixViewportAttr->dwClipLeftInPix = GAM_g_dwClipping_Left;
    _p_stFixViewportAttr->dwClipBottomInPix = GAM_g_dwClipping_Right;
    _p_stFixViewportAttr->dwClipRightInPix = GAM_g_dwClipping_Bottom;
    GLI_vSetScissors(_p_stFixViewportAttr);
}

void GAM_fn_vResetClipFixObject(struct GLD_tdstViewportAttributes_* _p_stFixViewportAttr)
{
    _p_stFixViewportAttr->dwClipTopInPix = GAM_g_dwOldTop;
    _p_stFixViewportAttr->dwClipLeftInPix = GAM_g_dwOldLeft;
    _p_stFixViewportAttr->dwClipBottomInPix = GAM_g_dwOldBottom;
    _p_stFixViewportAttr->dwClipRightInPix = GAM_g_dwOldRight;
    GLI_vRemoveScissors();
}
