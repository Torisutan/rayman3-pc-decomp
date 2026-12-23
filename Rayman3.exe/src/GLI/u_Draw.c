#include "GLI.h"

#include "ago.h"
#include "GAM.h"

void FUN_0047cc80(MTH_tdxReal xAlpha);
MTH_tdxReal FUN_0047cd00(void);
extern struct GLI_tdstMaterial_ *gs_hDefaultMaterial;

void GLI_vDisplayFrame(struct MTH3D_tdstVector_ *pPosition,
                       struct MTH3D_tdstVector_ *pDirection,
                       MTH_tdxReal Transparency,
                       struct GLD_tdstViewportAttributes_ *_p_stViewport)
{
    MTH_tdxReal xSavedAlpha;

    xSavedAlpha = FUN_0047cd00();
    GLI_vSetGlobalAlpha(Transparency);

    gs_hDefaultMaterial->stAmbient.xB = 0.0f;
    gs_hDefaultMaterial->stAmbient.xG = 0.0f;
    gs_hDefaultMaterial->stAmbient.xR = 0.0f;

    GLI_vDraw2DSpriteWithPercent(
        _p_stViewport,
        pPosition->xX,  pPosition->xY,
        pDirection->xX, pDirection->xY,
        gs_hDefaultMaterial);

    FUN_0047cc80(xSavedAlpha);
}
