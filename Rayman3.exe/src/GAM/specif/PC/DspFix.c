#include <stddef.h>
#include "AI.h"
#include "MAT.h"
#include "GAM.h"
#include "MEC.h"
#include "PLD.h"
#include "GAM/TTrouble/Specif/DspFix.h"

void GLI_vRemoveScissors(void);

void fn_vAskToDisplayVignette(char *_szName)
{
    if (_szName)
    {
        g_stDisplayVignetteDuringPlaying.bAskToDisplayVignette = 1;
        FUN_004fb2f0(_szName);
    }
    else
    {
        g_stDisplayVignetteDuringPlaying.bAskToDisplayVignette = 0;
        FUN_004fb300();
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
