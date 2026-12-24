#include "GLI.h"

#include "MAT.h"
#include "GLD.h"

extern struct MTH4D_tdstVector_ DAT_0080F490, DAT_0080F4A0;
extern struct MAT_tdstTransformation_ GLI_g_stInvertedCameraMatrix;

void GLI_vPrepareDisplayingAGOs(struct GLD_tdstViewportAttributes_ *_p_stViewport)
{
    MAT_fn_vInvert(&GLI_g_stInvertedCameraMatrix, &(*(struct GLI_tdstCamera_ **)_p_stViewport->p_vSpecificToXD)->stMatrix);
    DAT_0080F4A0.xX = GLI_g_stInvertedCameraMatrix.stTransformMatrix.stCol_0.xX;
    DAT_0080F4A0.xY = GLI_g_stInvertedCameraMatrix.stTransformMatrix.stCol_0.xY;
    DAT_0080F4A0.xZ = GLI_g_stInvertedCameraMatrix.stTransformMatrix.stCol_0.xZ;
    DAT_0080F490.xX = GLI_g_stInvertedCameraMatrix.stTransformMatrix.stCol_1.xX;
    DAT_0080F490.xY = GLI_g_stInvertedCameraMatrix.stTransformMatrix.stCol_1.xY;
    DAT_0080F490.xZ = GLI_g_stInvertedCameraMatrix.stTransformMatrix.stCol_1.xZ;
    DAT_0080F490.xW = 0.0f;
    DAT_0080F4A0.xW = 0.0f;
}
