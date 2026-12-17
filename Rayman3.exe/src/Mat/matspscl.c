#include "AI.h"
#include "MTH.h"
#include "IPT.h"
#include "MAT.h"
#include "MEC.h"

__inline void MAT_vCopyVec4(struct MTH4D_tdstVector_* _p_stDest, struct MTH4D_tdstVector_* _p_stSrc)
{
    *(MAT_tdstVec4U_*)_p_stDest = *(MAT_tdstVec4U_*)_p_stSrc;
}

__inline float MTH4D_xSqr3(float xX, float yY, float zZ)
{
    float xResult;

    xResult = xX * xX + yY * yY + zZ * zZ;
    return xResult;
}

void MAT_fn_vSetIdentity(struct MAT_tdstTransformation_* _hTransform)
{
    _hTransform->eType = MAT_eTransform_Identity;
    _hTransform->stTransformMatrix.stCol_0.xX = 1.0f; _hTransform->stTransformMatrix.stCol_0.xY = 0.0f; _hTransform->stTransformMatrix.stCol_0.xZ = 0.0f; _hTransform->stTransformMatrix.stCol_0.xW = 0.0f; _hTransform->stTransformMatrix.stCol_1.xX = 0.0f; _hTransform->stTransformMatrix.stCol_1.xY = 1.0f; _hTransform->stTransformMatrix.stCol_1.xZ = 0.0f; _hTransform->stTransformMatrix.stCol_1.xW = 0.0f; _hTransform->stTransformMatrix.stCol_2.xX = 0.0f; _hTransform->stTransformMatrix.stCol_2.xY = 0.0f; _hTransform->stTransformMatrix.stCol_2.xZ = 1.0f; _hTransform->stTransformMatrix.stCol_2.xW = 0.0f; _hTransform->stTransformMatrix.stCol_3.xX = 0.0f; _hTransform->stTransformMatrix.stCol_3.xY = 0.0f; _hTransform->stTransformMatrix.stCol_3.xZ = 0.0f; _hTransform->stTransformMatrix.stCol_3.xW = 1.0f;
    _hTransform->stScaleVector.xX = 1.0f; _hTransform->stScaleVector.xY = 1.0f; _hTransform->stScaleVector.xZ = 1.0f; _hTransform->stScaleVector.xW = 1.0f;
}
