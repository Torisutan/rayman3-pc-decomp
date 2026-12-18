#include <stddef.h>
#include "MTH.h"
#include "AI.h"
#include "MAT.h"
#include "GAM.h"
#include "IPT.h"
#include "MEC.h"

#define MAT_COPY_ROTATION_AND_SCALE(_hDest, _hSource) do { \
    MAT_COPY_VECTOR((_hDest)->stTransformMatrix.stCol_0, (_hSource)->stTransformMatrix.stCol_0); \
    MAT_COPY_VECTOR((_hDest)->stTransformMatrix.stCol_1, (_hSource)->stTransformMatrix.stCol_1); \
    MAT_COPY_VECTOR((_hDest)->stTransformMatrix.stCol_2, (_hSource)->stTransformMatrix.stCol_2); \
    MAT_COPY_VECTOR((_hDest)->stScaleVector, (_hSource)->stScaleVector); \
} while (0)

#define MAT_COPY_TRANSFORMATION(_hDest, _hSource) (*(_hDest) = *(_hSource))

#define MAT_MULTIPLY_SCALES(_hDest, _hA, _hB) do { \
    (_hDest)->stScaleVector.xX = (_hA)->stScaleVector.xX * (_hB)->stScaleVector.xX; \
    (_hDest)->stScaleVector.xY = (_hA)->stScaleVector.xY * (_hB)->stScaleVector.xY; \
    (_hDest)->stScaleVector.xZ = (_hA)->stScaleVector.xZ * (_hB)->stScaleVector.xZ; \
    (_hDest)->stScaleVector.xW = 1.0f; \
} while (0)

#define MAT_SCALE_COLUMN(_stDest, _stSource, _xScale) do { \
    float _xS = (_xScale); \
    (_stDest).xX = _xS * (_stSource).xX; \
    (_stDest).xY = _xS * (_stSource).xY; \
    (_stDest).xZ = _xS * (_stSource).xZ; \
    (_stDest).xW = 1.0f; \
} while (0)

#define MAT_SCALE_MATRIX(_hDest, _hMatrix, _hScale) do { \
    MAT_SCALE_COLUMN((_hDest)->stTransformMatrix.stCol_0, (_hMatrix)->stTransformMatrix.stCol_0, (_hScale)->stScaleVector.xX); \
    MAT_SCALE_COLUMN((_hDest)->stTransformMatrix.stCol_1, (_hMatrix)->stTransformMatrix.stCol_1, (_hScale)->stScaleVector.xY); \
    MAT_SCALE_COLUMN((_hDest)->stTransformMatrix.stCol_2, (_hMatrix)->stTransformMatrix.stCol_2, (_hScale)->stScaleVector.xZ); \
    MAT_COPY_VECTOR((_hDest)->stTransformMatrix.stCol_3, (_hMatrix)->stTransformMatrix.stCol_3); \
    (_hDest)->stTransformMatrix.stCol_2.xW = 0.0f; \
    (_hDest)->stTransformMatrix.stCol_1.xW = 0.0f; \
    (_hDest)->stTransformMatrix.stCol_0.xW = 0.0f; \
} while (0)

#define MAT_SWAP_FLOATS(_xA, _xB) do { \
    float _xTemp1 = (_xA); \
    float _xTemp2 = (_xB); \
    (_xA) = _xTemp2; \
    (_xB) = _xTemp1; \
} while (0)

#define MAT_TRANSPOSE_3X3(_hMat) do { \
    MAT_SWAP_FLOATS((_hMat)->stTransformMatrix.stCol_0.xY, (_hMat)->stTransformMatrix.stCol_1.xX); \
    MAT_SWAP_FLOATS((_hMat)->stTransformMatrix.stCol_0.xZ, (_hMat)->stTransformMatrix.stCol_2.xX); \
    MAT_SWAP_FLOATS((_hMat)->stTransformMatrix.stCol_1.xZ, (_hMat)->stTransformMatrix.stCol_2.xY); \
} while (0)

#define MAT_INVERT_TRANSLATION(_hDest, _hSource) do { \
    (_hDest)->stTransformMatrix.stCol_3.xX = -(_hSource)->stTransformMatrix.stCol_3.xX; \
    (_hDest)->stTransformMatrix.stCol_3.xY = -(_hSource)->stTransformMatrix.stCol_3.xY; \
    (_hDest)->stTransformMatrix.stCol_3.xZ = -(_hSource)->stTransformMatrix.stCol_3.xZ; \
    (_hDest)->stTransformMatrix.stCol_3.xW = 1.0f; \
    MTH4D_fn_vMulMatrixVectorWithoutBuffer(&(_hDest)->stTransformMatrix.stCol_3, &(_hDest)->stTransformMatrix, &(_hDest)->stTransformMatrix.stCol_3); \
} while (0)

struct MAT_v4 { float a, b, c, d; };

union MTH_tduVectorWords {
    struct MTH3D_tdstVector_ stVector;
    unsigned int auWords[3];
};

union MTH_tduVector4Words {
    struct MTH4D_tdstVector_ st;
    unsigned int auWords[4];
};

__inline void MTH4D_fn_vCopy3DTo4DVector(struct MTH4D_tdstVector_* VectDest, struct MTH3D_tdstVector_* VectA)
{
    ((union MTH_tduVectorWords*)VectDest)->auWords[0] = ((union MTH_tduVectorWords*)VectA)->auWords[0];
    ((union MTH_tduVectorWords*)VectDest)->auWords[1] = ((union MTH_tduVectorWords*)VectA)->auWords[1];
    ((union MTH_tduVectorWords*)VectDest)->auWords[2] = ((union MTH_tduVectorWords*)VectA)->auWords[2];
    VectDest->xW = 1.0f;
}

__inline void MAT_vSetS(struct MTH4D_tdstVector_* d, float x, float y, float z) { d->xX=x; d->xY=y; d->xZ=z; d->xW=1.0f; }

void MAT_fn_vTranslate(struct MAT_tdstTransformation_* _hTransform, struct MTH3D_tdstVector_* _p_stTranslation)
{
    switch (_hTransform->eType)
    {
    case MAT_eTransform_Identity:
        _hTransform->eType = MAT_eTransform_Translation;
        MTH3D_M_vCopyVector(&_hTransform->stTransformMatrix.stCol_3, _p_stTranslation); _hTransform->stTransformMatrix.stCol_3.xW = 1.0f;
        break;
    case MAT_eTransform_Translation:
    case MAT_eTransform_Zoom:
    case MAT_eTransform_Scale:
    case MAT_eTransform_Rotation:
    case MAT_eTransform_RotationZoom:
    case MAT_eTransform_RotationScale:
    case MAT_eTransform_ComplexRotationScale:
        MTH3D_M_vAddVector(&_hTransform->stTransformMatrix.stCol_3, &_hTransform->stTransformMatrix.stCol_3, _p_stTranslation);
        break;
    }
}
