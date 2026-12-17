#include "AI.h"
#include "GAM.h"
#include "MAT.h"
#include "HMU.h"
#include "IPT.h"
#include "SPO.h"

void HIE_fn_vInitMatrixStack(void)
{
    HIE_g_lNbMatrixInStack = 0;
    MAT_fn_vSetIdentity((struct MAT_tdstTransformation_*)HIE_g_a_hMatrixStack[0]);
    HIE_g_lNbMatrixInStack++;
    g_p_stCurrentMatrix = (struct MAT_tdstTransformation_*)(HIE_g_hCurrentMatrix = HIE_g_a_hMatrixStack[HIE_g_lNbMatrixInStack - 1]);
}

unsigned char HIE_fn_bLoadIdentity(void)
{
    unsigned int uIndex;
    struct MAT_tdstTransformation_* p_stMatrix;
    if (HIE_g_lNbMatrixInStack == 50) return 0;

    HIE_g_a_hMatrixStack[HIE_g_lNbMatrixInStack] = HIE_g_a_hMatrixStack[0];
    HIE_g_lNbMatrixInStack++;
    g_p_stCurrentMatrix = (struct MAT_tdstTransformation_*)(HIE_g_hCurrentMatrix = HIE_g_a_hMatrixStack[HIE_g_lNbMatrixInStack - 1]);
    return 1;
}

unsigned char HIE_fn_bInitCameraMatrixStack(struct GLD_tdstViewportAttributes_* _hVpt)
{
    HIE_g_lNbMatrixInCameraStack = 0;
    HIE_g_a_stCameraMatrixStack[0] = ((struct GLI_tdstSpecificAttributesFor3D_*)_hVpt->p_vSpecificToXD)->p_stCam->stMatrix;
    HIE_g_lNbMatrixInCameraStack++;
    g_p_stCurrentInCamCoordsMatrix = (int)((unsigned char *)&HIE_g_a_stCameraMatrixStack[HIE_g_lNbMatrixInCameraStack - 1]);
    return 1;
}
