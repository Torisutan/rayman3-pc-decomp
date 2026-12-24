#include "MatPriv.h"

void MAT_fn_vInitTransformationWithNormQuaternion(struct MAT_tdstTransformation_* _hTransform, struct MTH4D_tdstVector_* _p_stQuat)
{
    _hTransform->eType = MAT_eTransform_Rotation;
    MTH4D_vSetVector(&_hTransform->stScaleVector, 1.0f, 1.0f, 1.0f, 1.0f);
    MAT_fn_vNormQuatToMatrix(&_hTransform->stTransformMatrix, _p_stQuat->xX, _p_stQuat->xY, _p_stQuat->xZ, _p_stQuat->xW);
}
