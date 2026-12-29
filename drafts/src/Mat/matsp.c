#include <stddef.h>
#include "AI.h"
#include "MTH.h"
#include "MAT.h"
#include "GAM.h"

static __inline void MTH4D_vMulTransposedMatrixMatrix(struct MTH4D_tdstMatrix_* _p_stDest, struct MTH4D_tdstMatrix_* _p_stA, struct MTH4D_tdstMatrix_* _p_stB)
{
    _p_stDest->stCol_0.xX = MTH_M_xMulAddMulAddMul(_p_stA->stCol_0.xX, _p_stB->stCol_0.xX, _p_stA->stCol_0.xY, _p_stB->stCol_0.xY, _p_stA->stCol_0.xZ, _p_stB->stCol_0.xZ);
    _p_stDest->stCol_0.xY = MTH_M_xMulAddMulAddMul(_p_stA->stCol_1.xX, _p_stB->stCol_0.xX, _p_stA->stCol_1.xY, _p_stB->stCol_0.xY, _p_stA->stCol_1.xZ, _p_stB->stCol_0.xZ);
    _p_stDest->stCol_0.xZ = MTH_M_xMulAddMulAddMul(_p_stA->stCol_2.xX, _p_stB->stCol_0.xX, _p_stA->stCol_2.xY, _p_stB->stCol_0.xY, _p_stA->stCol_2.xZ, _p_stB->stCol_0.xZ);
    _p_stDest->stCol_1.xX = MTH_M_xMulAddMulAddMul(_p_stA->stCol_0.xX, _p_stB->stCol_1.xX, _p_stA->stCol_0.xY, _p_stB->stCol_1.xY, _p_stA->stCol_0.xZ, _p_stB->stCol_1.xZ);
    _p_stDest->stCol_1.xY = MTH_M_xMulAddMulAddMul(_p_stA->stCol_1.xX, _p_stB->stCol_1.xX, _p_stA->stCol_1.xY, _p_stB->stCol_1.xY, _p_stA->stCol_1.xZ, _p_stB->stCol_1.xZ);
    _p_stDest->stCol_1.xZ = MTH_M_xMulAddMulAddMul(_p_stA->stCol_2.xX, _p_stB->stCol_1.xX, _p_stA->stCol_2.xY, _p_stB->stCol_1.xY, _p_stA->stCol_2.xZ, _p_stB->stCol_1.xZ);
    _p_stDest->stCol_2.xX = MTH_M_xMulAddMulAddMul(_p_stA->stCol_0.xX, _p_stB->stCol_2.xX, _p_stA->stCol_0.xY, _p_stB->stCol_2.xY, _p_stA->stCol_0.xZ, _p_stB->stCol_2.xZ);
    _p_stDest->stCol_2.xY = MTH_M_xMulAddMulAddMul(_p_stA->stCol_1.xX, _p_stB->stCol_2.xX, _p_stA->stCol_1.xY, _p_stB->stCol_2.xY, _p_stA->stCol_1.xZ, _p_stB->stCol_2.xZ);
    _p_stDest->stCol_2.xZ = MTH_M_xMulAddMulAddMul(_p_stA->stCol_2.xX, _p_stB->stCol_2.xX, _p_stA->stCol_2.xY, _p_stB->stCol_2.xY, _p_stA->stCol_2.xZ, _p_stB->stCol_2.xZ);
    _p_stDest->stCol_0.xW = _p_stDest->stCol_1.xW = _p_stDest->stCol_2.xW = 0.0f;
    _p_stDest->stCol_3.xW = 1.0f;
}
static __inline void MTH4D_vScaleVector(struct MTH4D_tdstVector_* _p_stDest, struct MTH4D_tdstVector_* _p_stA, struct MTH4D_tdstVector_* _p_stB)
{
    MTH3D_M_vScaleVectorORG(_p_stDest, _p_stA, _p_stB);
    _p_stDest->xW = 1.0f;
}

#define MTH4D_M_vSetVectorXZYW(_p_stDest, _xX, _xY, _xZ, _xW) { \
    (_p_stDest)->xX = _xX; \
    (_p_stDest)->xZ = _xZ; \
    (_p_stDest)->xY = _xY; \
    (_p_stDest)->xW = _xW; }
static __inline float MTH4D_fn_xSqrVector(struct MTH4D_tdstVector_ *_p_stVector)
{
    return MTH3D_M_xSqrVector(_p_stVector);
}
static __inline void MTH4D_vSetVector(struct MTH4D_tdstVector_ *_p_stDest, float _xX, float _xY, float _xZ, float _xW)
{
    _p_stDest->xX = _xX;
    _p_stDest->xY = _xY;
    _p_stDest->xZ = _xZ;
    _p_stDest->xW = _xW;
}
__inline int MTH4D_bEqualVectorWithEpsilon(struct MTH4D_tdstVector_* _p_stA, struct MTH4D_tdstVector_* _p_stB, float _xEps)
{
    return MTH_M_bEqualWithEpsilon(_p_stA->xX, _p_stB->xX, _xEps) &&
        MTH_M_bEqualWithEpsilon(_p_stA->xY, _p_stB->xY, _xEps) &&
        MTH_M_bEqualWithEpsilon(_p_stA->xX, _p_stB->xZ, _xEps);
}

void FUN_00588de0(struct MTH4D_tdstMatrix_ *MatDest, struct MTH4D_tdstMatrix_ *MatA);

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

void FUN_005886f0(struct MTH3D_tdstVector_ *VectDest, struct MTH4D_tdstMatrix_ *MatA, struct MTH3D_tdstVector_ *VectA);
void FUN_00588d50(struct MTH4D_tdstVector_ *VectDest, float Coef, struct MTH4D_tdstVector_ *VectA);
void FUN_00589020(struct MTH4D_tdstMatrix_ *Mat);

#define MTH4D_M_vResetW(Mat) \
    { \
        (Mat)->stCol_0.xW = (Mat)->stCol_1.xW = (Mat)->stCol_2.xW = 0.0f; \
    }
__inline void MTH4D_M_vInvertRotationMatrix(struct MTH4D_tdstMatrix_ *MatDest, struct MTH4D_tdstMatrix_ *MatA)
{
    if (MatDest == MatA)
        FUN_00589020(MatA);
    else
        MTH4D_fn_vInvertRotationMatrix2(MatDest, MatA);
}

__inline void MTH4D_M_vMulMatrixVector4WithoutBuffer(struct MTH4D_tdstVector_ *VectDest, struct MTH4D_tdstMatrix_ *MatA, struct MTH4D_tdstVector_ *VectA)
{
    VectDest->xX = MTH_M_xAdd3(MTH_M_xMul(MatA->stCol_0.xX, VectA->xX), MTH_M_xMul(MatA->stCol_1.xX, VectA->xY), MTH_M_xMul(MatA->stCol_2.xX, VectA->xZ));
    VectDest->xY = MTH_M_xAdd3(MTH_M_xMul(MatA->stCol_0.xY, VectA->xX), MTH_M_xMul(MatA->stCol_1.xY, VectA->xY), MTH_M_xMul(MatA->stCol_2.xY, VectA->xZ));
    VectDest->xZ = MTH_M_xAdd3(MTH_M_xMul(MatA->stCol_0.xZ, VectA->xX), MTH_M_xMul(MatA->stCol_1.xZ, VectA->xY), MTH_M_xMul(MatA->stCol_2.xZ, VectA->xZ));
    VectDest->xW = 1.0f;
}

__inline void MTH4D_M_vMulMatrixVector4(struct MTH4D_tdstVector_ *VectDest, struct MTH4D_tdstMatrix_ *MatA, struct MTH4D_tdstVector_ *VectA)
{
    struct MTH4D_tdstVector_ Vtmp;

    Vtmp = *VectA;
    MTH4D_M_vMulMatrixVector4WithoutBuffer(VectDest, MatA, &Vtmp);
}

__inline void MTH4D_M_vMulMatrixVector4NoInline(struct MTH4D_tdstVector_ *VectDest, struct MTH4D_tdstMatrix_ *MatA, struct MTH4D_tdstVector_ *VectA)
{
    struct MTH4D_tdstVector_ Vtmp;

    Vtmp = *VectA;
    MTH4D_fn_vMulMatrixVectorWithoutBuffer(VectDest, MatA, &Vtmp);
}

__inline void MTH4D_M_vMulVectorVector(struct MTH4D_tdstVector_ *VectDest, struct MTH4D_tdstVector_ *VectA, struct MTH4D_tdstVector_ *VectB)
{
    VectDest->xX = MTH_M_xMul(VectA->xX, VectB->xX);
    VectDest->xY = MTH_M_xMul(VectA->xY, VectB->xY);
    VectDest->xZ = MTH_M_xMul(VectA->xZ, VectB->xZ);
    VectDest->xW = 1.0f;
}

__inline void MTH4D_M_vNegVector(struct MTH4D_tdstVector_ *VectDest, struct MTH4D_tdstVector_ *VectA)
{
    VectDest->xX = MTH_M_xNeg(VectA->xX);
    VectDest->xY = MTH_M_xNeg(VectA->xY);
    VectDest->xZ = MTH_M_xNeg(VectA->xZ);
    VectDest->xW = 1.0f;
}

__inline void MTH4D_M_vScaleMatrix(struct MTH4D_tdstMatrix_ *MatDest, struct MTH3D_tdstVector_ *Scale, struct MTH4D_tdstMatrix_ *MatA)
{
    FUN_00588d50(&MatDest->stCol_0, Scale->xX, &MatA->stCol_0);
    FUN_00588d50(&MatDest->stCol_1, Scale->xY, &MatA->stCol_1);
    FUN_00588d50(&MatDest->stCol_2, Scale->xZ, &MatA->stCol_2);
    MatDest->stCol_3 = MatA->stCol_3;
    MTH4D_M_vResetW(MatDest);
}

__inline void MTH4D_M_vScaleVector(struct MTH4D_tdstVector_ *VectDest, float Coef, struct MTH4D_tdstVector_ *VectA)
{
    VectDest->xX = MTH_M_xMul(Coef, VectA->xX);
    VectDest->xY = MTH_M_xMul(Coef, VectA->xY);
    VectDest->xZ = MTH_M_xMul(Coef, VectA->xZ);
    VectDest->xW = 1.0f;
}

__inline void MTH4D_M_vSetVectorElements(struct MTH4D_tdstVector_ *VectDest, float xX, float xY, float xZ, float xW)
{
    VectDest->xX = xX;
    VectDest->xY = xY;
    VectDest->xZ = xZ;
    VectDest->xW = xW;
}

__inline void MTH4D_fn_vCopy3DTo4DVector(struct MTH4D_tdstVector_* VectDest, struct MTH3D_tdstVector_* VectA)
{
    ((union MTH_tduVectorWords*)VectDest)->auWords[0] = ((union MTH_tduVectorWords*)VectA)->auWords[0];
    ((union MTH_tduVectorWords*)VectDest)->auWords[1] = ((union MTH_tduVectorWords*)VectA)->auWords[1];
    ((union MTH_tduVectorWords*)VectDest)->auWords[2] = ((union MTH_tduVectorWords*)VectA)->auWords[2];
    VectDest->xW = 1.0f;
}

__inline void MAT_vSetS(struct MTH4D_tdstVector_* d, float x, float y, float z) { d->xX=x; d->xY=y; d->xZ=z; d->xW=1.0f; }

void MAT_fn_vApplyOnVertex(struct MTH3D_tdstVector_ *VectDest, struct MAT_tdstTransformation_ *_hTransform, struct MTH3D_tdstVector_ *VectA)
{
    switch (_hTransform->eType)
    {
    case MAT_eTransform_Identity:
        if (VectDest != VectA)
            MTH3D_M_vCopyVector(VectDest, VectA);
        break;

    case MAT_eTransform_Translation:
        MTH3D_M_vAddVector(VectDest, (struct MTH3D_tdstVector_ *)&_hTransform->stTransformMatrix.stCol_3, VectA);
        break;

    case MAT_eTransform_Zoom:
    case MAT_eTransform_Scale:
        MTH3D_M_vScaleVector(VectDest, VectA, (struct MTH3D_tdstVector_ *)&_hTransform->stScaleVector);
        MTH3D_M_vAddVector(VectDest, (struct MTH3D_tdstVector_ *)&_hTransform->stTransformMatrix.stCol_3, VectDest);
        break;

    case MAT_eTransform_Rotation:
    case MAT_eTransform_RotationZoom:
    case MAT_eTransform_RotationScale:
    case MAT_eTransform_ComplexRotationScale:
        MTH4D_M_vMulMatrixVertex(VectDest, &_hTransform->stTransformMatrix, VectA);
        break;
    }
}

void MAT_fn_vApplyOnVector(struct MTH3D_tdstVector_ *VectDest, struct MAT_tdstTransformation_ *_hTransform, struct MTH3D_tdstVector_ *VectA)
{
    switch (_hTransform->eType)
    {
    case MAT_eTransform_Identity:
    case MAT_eTransform_Translation:
        if (VectDest != VectA)
            MTH3D_M_vCopyVector(VectDest, VectA);
        break;

    case MAT_eTransform_Zoom:
    case MAT_eTransform_Scale:
        MTH3D_M_vScaleVector(VectDest, VectA, (struct MTH3D_tdstVector_ *)&_hTransform->stScaleVector);
        break;

    case MAT_eTransform_Rotation:
    case MAT_eTransform_RotationZoom:
    case MAT_eTransform_RotationScale:
    case MAT_eTransform_ComplexRotationScale:
        MTH4D_M_vMulMatrixVector(VectDest, &_hTransform->stTransformMatrix, VectA);
        break;
    }
}

void MAT_fn_vRotateVector(struct MTH3D_tdstVector_ *VectDest, struct MAT_tdstTransformation_ *_hTransform, struct MTH3D_tdstVector_ *VectA)
{
    switch (_hTransform->eType)
    {
    case MAT_eTransform_Identity:
    case MAT_eTransform_Translation:
    case MAT_eTransform_Zoom:
    case MAT_eTransform_Scale:
        if (VectDest != VectA)
            MTH3D_M_vCopyVector(VectDest, VectA);
        break;

    case MAT_eTransform_Rotation:
        {
            struct MTH4D_tdstMatrix_ *p_stMatrix = &_hTransform->stTransformMatrix;

            if (VectA == VectDest)
            {
                struct MTH3D_tdstVector_ Vtmp;

                MTH3D_M_vCopyVector(&Vtmp, VectA);
                FUN_005886f0(VectDest, p_stMatrix, &Vtmp);
            }
            else
                FUN_005886f0(VectDest, p_stMatrix, VectA);
        }
        break;

    case MAT_eTransform_RotationZoom:
    case MAT_eTransform_RotationScale:
        {
            struct MAT_tdstTransformation_ stTemp;

            MAT_fn_vRemoveScale(&stTemp, _hTransform);
            if (VectA == VectDest)
            {
                struct MTH3D_tdstVector_ Vtmp;

                MTH3D_M_vCopyVector(&Vtmp, VectA);
                FUN_005886f0(VectDest, &stTemp.stTransformMatrix, &Vtmp);
            }
            else
                FUN_005886f0(VectDest, &stTemp.stTransformMatrix, VectA);
        }
        break;

    case MAT_eTransform_ComplexRotationScale:
        {
            struct MTH4D_tdstMatrix_ TmpMat;
            float xQX, xQY, xQZ, xQW;

            xQX = _hTransform->stScaleVector.xX;
            xQY = _hTransform->stScaleVector.xY;
            xQZ = _hTransform->stScaleVector.xZ;
            xQW = _hTransform->stScaleVector.xW;
            MAT_fn_vQuatToMatrix(&TmpMat, xQX, xQY, xQZ, xQW);
            MTH4D_M_vMulMatrixVector(VectDest, &TmpMat, VectA);
        }
        break;
    }
}

void FUN_005886f0(struct MTH3D_tdstVector_ *VectDest, struct MTH4D_tdstMatrix_ *MatA, struct MTH3D_tdstVector_ *VectA)
{
    VectDest->xX = MTH_M_xAdd3(MTH_M_xMul(MatA->stCol_0.xX, VectA->xX), MTH_M_xMul(MatA->stCol_1.xX, VectA->xY), MTH_M_xMul(MatA->stCol_2.xX, VectA->xZ));
    VectDest->xY = MTH_M_xAdd3(MTH_M_xMul(MatA->stCol_0.xY, VectA->xX), MTH_M_xMul(MatA->stCol_1.xY, VectA->xY), MTH_M_xMul(MatA->stCol_2.xY, VectA->xZ));
    VectDest->xZ = MTH_M_xAdd3(MTH_M_xMul(MatA->stCol_0.xZ, VectA->xX), MTH_M_xMul(MatA->stCol_1.xZ, VectA->xY), MTH_M_xMul(MatA->stCol_2.xZ, VectA->xZ));
}

void MAT_fn_vInvert(struct MAT_tdstTransformation_ *_hDest, struct MAT_tdstTransformation_ *_hSource)
{
    float xQX, xQY, xQZ, xQW;

    switch (_hSource->eType)
    {
    case MAT_eTransform_Identity:
        if (_hDest != _hSource)
            MAT_fn_vSetIdentity(_hDest);
        break;

    case MAT_eTransform_Translation:
        if (_hDest != _hSource)
        {
            MAT_fn_vSetIdentity(_hDest);
            _hDest->eType = MAT_eTransform_Translation;
        }
        MTH4D_M_vNegVector(&_hDest->stTransformMatrix.stCol_3, &_hSource->stTransformMatrix.stCol_3);
        break;

    case MAT_eTransform_Zoom:
    case MAT_eTransform_Scale:
        {
            struct MTH4D_tdstMatrix_ *p_stMatrixDest = &_hDest->stTransformMatrix;
            struct MTH4D_tdstMatrix_ *p_stMatrixSource = &_hSource->stTransformMatrix;
            struct MTH4D_tdstVector_ *p_stScale = &_hDest->stScaleVector;

            if (_hDest != _hSource)
                *_hDest = *_hSource;
            p_stScale->xX = p_stMatrixDest->stCol_0.xX = MTH_M_xDiv(1.0f, p_stMatrixSource->stCol_0.xX);
            p_stScale->xY = p_stMatrixDest->stCol_1.xY = MTH_M_xDiv(1.0f, p_stMatrixSource->stCol_1.xY);
            p_stScale->xZ = p_stMatrixDest->stCol_2.xZ = MTH_M_xDiv(1.0f, p_stMatrixSource->stCol_2.xZ);
            MTH4D_M_vNegVector(&_hDest->stTransformMatrix.stCol_3, &_hSource->stTransformMatrix.stCol_3);
            MTH4D_M_vMulVectorVector(&_hDest->stTransformMatrix.stCol_3, p_stScale, &_hDest->stTransformMatrix.stCol_3);
        }
        break;

    case MAT_eTransform_Rotation:
        {
            struct MTH4D_tdstVector_ *p_stTrans = &_hDest->stTransformMatrix.stCol_3;

            _hDest->eType = MAT_eTransform_Rotation;
            MTH4D_M_vInvertRotationMatrix(&_hDest->stTransformMatrix, &_hSource->stTransformMatrix);
            MTH4D_M_vNegVector(p_stTrans, &_hSource->stTransformMatrix.stCol_3);
            MTH4D_M_vMulMatrixVector4NoInline(p_stTrans, &_hDest->stTransformMatrix, p_stTrans);
            _hDest->stScaleVector.xX = 1.0f;
            _hDest->stScaleVector.xY = 1.0f;
            _hDest->stScaleVector.xZ = 1.0f;
            _hDest->stScaleVector.xW = 1.0f;
        }
        break;

    case MAT_eTransform_RotationZoom:
        {
            struct MTH4D_tdstMatrix_ *p_stMatrix = &_hDest->stTransformMatrix;
            struct MTH4D_tdstVector_ *p_stTrans = &_hDest->stTransformMatrix.stCol_3;
            float xZoom;

            _hDest->eType = MAT_eTransform_RotationZoom;
            MTH4D_M_vInvertRotationMatrix(p_stMatrix, &_hSource->stTransformMatrix);
            xZoom = MTH_M_xDiv(1.0f, MTH_M_xSqr(_hSource->stScaleVector.xX));
            MTH4D_M_vScaleVector(&p_stMatrix->stCol_0, xZoom, &p_stMatrix->stCol_0);
            MTH4D_M_vScaleVector(&p_stMatrix->stCol_1, xZoom, &p_stMatrix->stCol_1);
            MTH4D_M_vScaleVector(&p_stMatrix->stCol_2, xZoom, &p_stMatrix->stCol_2);
            MTH4D_M_vResetW(p_stMatrix);
            xZoom = MTH_M_xDiv(1.0f, _hSource->stScaleVector.xX);
            _hDest->stScaleVector.xX = xZoom;
            _hDest->stScaleVector.xY = xZoom;
            _hDest->stScaleVector.xZ = xZoom;
            _hDest->stScaleVector.xW = 1.0f;
            MTH4D_M_vNegVector(p_stTrans, &_hSource->stTransformMatrix.stCol_3);
            MTH4D_M_vMulMatrixVector4NoInline(p_stTrans, p_stMatrix, p_stTrans);
        }
        break;

    case MAT_eTransform_RotationScale:
        {
            struct MTH4D_tdstMatrix_ *p_stMatrix;
            struct MTH3D_tdstVector_ stScale;

            MAT_fn_vInvertRotation(_hDest, _hSource);
            p_stMatrix = &_hDest->stTransformMatrix;
            MAT_fn_v_MatrixToQuat(p_stMatrix, &xQX, &xQY, &xQZ, &xQW);
            _hDest->eType = MAT_eTransform_ComplexRotationScale;
            stScale.xX = MTH_M_xDiv(1.0f, MTH_M_xSqr(_hSource->stScaleVector.xX));
            stScale.xY = MTH_M_xDiv(1.0f, MTH_M_xSqr(_hSource->stScaleVector.xY));
            stScale.xZ = MTH_M_xDiv(1.0f, MTH_M_xSqr(_hSource->stScaleVector.xZ));
            MTH4D_M_vScaleMatrix(p_stMatrix, &stScale, &_hSource->stTransformMatrix);
            MTH4D_M_vInvertRotationMatrix(&_hDest->stTransformMatrix, p_stMatrix);
            MTH4D_M_vNegVector(&_hDest->stTransformMatrix.stCol_3, &_hSource->stTransformMatrix.stCol_3);
            MTH4D_M_vMulMatrixVector4NoInline(&_hDest->stTransformMatrix.stCol_3, p_stMatrix, &_hDest->stTransformMatrix.stCol_3);
            MTH4D_M_vSetVectorElements(&_hDest->stScaleVector, xQX, xQY, xQZ, xQW);
        }
        break;

    case MAT_eTransform_ComplexRotationScale:
        {
            _hDest->eType = MAT_eTransform_ComplexRotationScale;
            FUN_00588de0(&_hDest->stTransformMatrix, &_hSource->stTransformMatrix);
            MTH4D_M_vNegVector(&_hDest->stTransformMatrix.stCol_3, &_hSource->stTransformMatrix.stCol_3);
            MTH4D_M_vMulMatrixVector4(&_hDest->stTransformMatrix.stCol_3, &_hDest->stTransformMatrix, &_hDest->stTransformMatrix.stCol_3);
        }
        break;
    }
}

void FUN_00588d50(struct MTH4D_tdstVector_ *VectDest, float Coef, struct MTH4D_tdstVector_ *VectA)
{
    VectDest->xX = MTH_M_xMul(Coef, VectA->xX);
    VectDest->xY = MTH_M_xMul(Coef, VectA->xY);
    VectDest->xZ = MTH_M_xMul(Coef, VectA->xZ);
    VectDest->xW = 1.0f;
}

__inline void MTH4D_fn_vMulMatrixVectorWithoutBuffer(struct MTH4D_tdstVector_ *VectDest, struct MTH4D_tdstMatrix_ *MatA, struct MTH4D_tdstVector_ *VectA)
{
    VectDest->xX = MTH_M_xAdd3(MTH_M_xMul(MatA->stCol_0.xX, VectA->xX), MTH_M_xMul(MatA->stCol_1.xX, VectA->xY), MTH_M_xMul(MatA->stCol_2.xX, VectA->xZ));
    VectDest->xY = MTH_M_xAdd3(MTH_M_xMul(MatA->stCol_0.xY, VectA->xX), MTH_M_xMul(MatA->stCol_1.xY, VectA->xY), MTH_M_xMul(MatA->stCol_2.xY, VectA->xZ));
    VectDest->xZ = MTH_M_xAdd3(MTH_M_xMul(MatA->stCol_0.xZ, VectA->xX), MTH_M_xMul(MatA->stCol_1.xZ, VectA->xY), MTH_M_xMul(MatA->stCol_2.xZ, VectA->xZ));
    VectDest->xW = 1.0f;
}

void FUN_00589020(struct MTH4D_tdstMatrix_ *Mat)
{
    float xTemp;

    xTemp = Mat->stCol_0.xY;
    Mat->stCol_0.xY = Mat->stCol_1.xX;
    Mat->stCol_1.xX = xTemp;
    xTemp = Mat->stCol_0.xZ;
    Mat->stCol_0.xZ = Mat->stCol_2.xX;
    Mat->stCol_2.xX = xTemp;
    xTemp = Mat->stCol_1.xZ;
    Mat->stCol_1.xZ = Mat->stCol_2.xY;
    Mat->stCol_2.xY = xTemp;
}

__inline void MTH4D_fn_vSpecializedMulMatrixMatrixWithoutBuffer(struct MTH4D_tdstMatrix_ *_p_stDest, struct MTH4D_tdstMatrix_ *_p_stA, struct MTH4D_tdstMatrix_ *_p_stB)
{
    _p_stDest->stCol_0.xX = MTH_M_xMulAddMulAddMul(_p_stA->stCol_0.xX, _p_stB->stCol_0.xX, _p_stA->stCol_1.xX, _p_stB->stCol_0.xY, _p_stA->stCol_2.xX, _p_stB->stCol_0.xZ);
    _p_stDest->stCol_0.xY = MTH_M_xMulAddMulAddMul(_p_stA->stCol_0.xY, _p_stB->stCol_0.xX, _p_stA->stCol_1.xY, _p_stB->stCol_0.xY, _p_stA->stCol_2.xY, _p_stB->stCol_0.xZ);
    _p_stDest->stCol_0.xZ = MTH_M_xMulAddMulAddMul(_p_stA->stCol_0.xZ, _p_stB->stCol_0.xX, _p_stA->stCol_1.xZ, _p_stB->stCol_0.xY, _p_stA->stCol_2.xZ, _p_stB->stCol_0.xZ);
    _p_stDest->stCol_0.xW = 0.0f;
    _p_stDest->stCol_1.xX = MTH_M_xMulAddMulAddMul(_p_stA->stCol_0.xX, _p_stB->stCol_1.xX, _p_stA->stCol_1.xX, _p_stB->stCol_1.xY, _p_stA->stCol_2.xX, _p_stB->stCol_1.xZ);
    _p_stDest->stCol_1.xY = MTH_M_xMulAddMulAddMul(_p_stA->stCol_0.xY, _p_stB->stCol_1.xX, _p_stA->stCol_1.xY, _p_stB->stCol_1.xY, _p_stA->stCol_2.xY, _p_stB->stCol_1.xZ);
    _p_stDest->stCol_1.xZ = MTH_M_xMulAddMulAddMul(_p_stA->stCol_0.xZ, _p_stB->stCol_1.xX, _p_stA->stCol_1.xZ, _p_stB->stCol_1.xY, _p_stA->stCol_2.xZ, _p_stB->stCol_1.xZ);
    _p_stDest->stCol_1.xW = 0.0f;
    _p_stDest->stCol_2.xX = MTH_M_xMulAddMulAddMul(_p_stA->stCol_0.xX, _p_stB->stCol_2.xX, _p_stA->stCol_1.xX, _p_stB->stCol_2.xY, _p_stA->stCol_2.xX, _p_stB->stCol_2.xZ);
    _p_stDest->stCol_2.xY = MTH_M_xMulAddMulAddMul(_p_stA->stCol_0.xY, _p_stB->stCol_2.xX, _p_stA->stCol_1.xY, _p_stB->stCol_2.xY, _p_stA->stCol_2.xY, _p_stB->stCol_2.xZ);
    _p_stDest->stCol_2.xZ = MTH_M_xMulAddMulAddMul(_p_stA->stCol_0.xZ, _p_stB->stCol_2.xX, _p_stA->stCol_1.xZ, _p_stB->stCol_2.xY, _p_stA->stCol_2.xZ, _p_stB->stCol_2.xZ);
    _p_stDest->stCol_2.xW = 0.0f;
    _p_stDest->stCol_3.xX = MTH_M_xMulAddMulAddMul(_p_stA->stCol_0.xX, _p_stB->stCol_3.xX, _p_stA->stCol_1.xX, _p_stB->stCol_3.xY, _p_stA->stCol_2.xX, _p_stB->stCol_3.xZ);
    _p_stDest->stCol_3.xY = MTH_M_xMulAddMulAddMul(_p_stA->stCol_0.xY, _p_stB->stCol_3.xX, _p_stA->stCol_1.xY, _p_stB->stCol_3.xY, _p_stA->stCol_2.xY, _p_stB->stCol_3.xZ);
    _p_stDest->stCol_3.xZ = MTH_M_xMulAddMulAddMul(_p_stA->stCol_0.xZ, _p_stB->stCol_3.xX, _p_stA->stCol_1.xZ, _p_stB->stCol_3.xY, _p_stA->stCol_2.xZ, _p_stB->stCol_3.xZ);
    _p_stDest->stCol_3.xX += _p_stA->stCol_3.xX;
    _p_stDest->stCol_3.xY += _p_stA->stCol_3.xY;
    _p_stDest->stCol_3.xZ += _p_stA->stCol_3.xZ;
    _p_stDest->stCol_3.xW = 1.0f;
}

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

__inline void MTH4D_M_vMulMatrixVector4Buffered(struct MTH4D_tdstVector_ *VectDest, struct MTH4D_tdstMatrix_ *MatA, struct MTH4D_tdstVector_ *VectA)
{
    if (VectA == VectDest)
    {
        struct MTH4D_tdstVector_ Vtmp;

        Vtmp = *VectA;
        MTH4D_M_vMulMatrixVector4WithoutBuffer(VectDest, MatA, &Vtmp);
    }
    else
        MTH4D_M_vMulMatrixVector4WithoutBuffer(VectDest, MatA, VectA);
}
#define MAT_vCopyRotationAndScale(_hDest, _hSource) \
    { \
        MTH4D_M_vCopyMatrixWithoutTranslation(&(_hDest)->stTransformMatrix, &(_hSource)->stTransformMatrix); \
        (_hDest)->stScaleVector = (_hSource)->stScaleVector; \
    }
__inline unsigned char MTH4D_M_bIsUniform(struct MTH4D_tdstVector_ *VectA, float Eps)
{
    if (MTH_M_bEqualWithEpsilon(VectA->xX, VectA->xY, Eps) && MTH_M_bEqualWithEpsilon(VectA->xX, VectA->xZ, Eps))
        return 1;
    else
        return 0;
}
__inline void MTH4D_M_vAddVector(struct MTH4D_tdstVector_ *VectDest, struct MTH4D_tdstVector_ *VectA, struct MTH4D_tdstVector_ *VectB)
{
    VectDest->xX = MTH_M_xAdd(VectA->xX, VectB->xX);
    VectDest->xY = MTH_M_xAdd(VectA->xY, VectB->xY);
    VectDest->xZ = MTH_M_xAdd(VectA->xZ, VectB->xZ);
    VectDest->xW = 1.0f;
}
__inline void MTH4D_M_vCopyMatrixWithoutTranslation(struct MTH4D_tdstMatrix_ *MatDest, struct MTH4D_tdstMatrix_ *MatA)
{
    MatDest->stCol_0 = MatA->stCol_0;
    MatDest->stCol_1 = MatA->stCol_1;
    MatDest->stCol_2 = MatA->stCol_2;
}
__inline void MTH4D_M_vCopyVector(struct MTH4D_tdstVector_ *VectDest, struct MTH4D_tdstVector_ *VectA)
{
    *VectDest = *VectA;
}
__inline void MTH4D_M_vCopyMatrix(struct MTH4D_tdstMatrix_ *MatDest, struct MTH4D_tdstMatrix_ *MatA)
{
    MatDest->stCol_0 = MatA->stCol_0;
    MatDest->stCol_1 = MatA->stCol_1;
    MatDest->stCol_2 = MatA->stCol_2;
    MatDest->stCol_3 = MatA->stCol_3;
}
__inline void MTH4D_M_vMulMatrixMatrix(struct MTH4D_tdstMatrix_ *MatDest, struct MTH4D_tdstMatrix_ *MatA, struct MTH4D_tdstMatrix_ *MatB)
{
    if (MatDest == MatA || MatDest == MatB)
    {
        struct MTH4D_tdstMatrix_ Mtemp;

        MTH4D_fn_vSpecializedMulMatrixMatrixWithoutBuffer(&Mtemp, MatA, MatB);
        MTH4D_M_vCopyMatrix(MatDest, &Mtemp);
    }
    else
        MTH4D_fn_vSpecializedMulMatrixMatrixWithoutBuffer(MatDest, MatA, MatB);
}
__inline void MTH4D_M_vMulMatrixVertex4(struct MTH4D_tdstVector_ *VectDest, struct MTH4D_tdstMatrix_ *MatA, struct MTH4D_tdstVector_ *VectA)
{
    if (VectA == VectDest)
    {
        struct MTH4D_tdstVector_ Vtmp;

        Vtmp = *VectA;
        MTH4D_fn_vMulMatrixVertexWithoutBuffer(VectDest, MatA, &Vtmp);
    }
    else
        MTH4D_fn_vMulMatrixVertexWithoutBuffer(VectDest, MatA, VectA);
}

void FUN_00588de0(struct MTH4D_tdstMatrix_ *MatDest, struct MTH4D_tdstMatrix_ *MatA)
{
    float xDet;

    MatDest->stCol_0.xX = MTH_M_xMulSubMul(MatA->stCol_1.xY, MatA->stCol_2.xZ, MatA->stCol_1.xZ, MatA->stCol_2.xY);
    xDet = MTH_M_xMul(MatA->stCol_0.xX, MatDest->stCol_0.xX);
    MatDest->stCol_1.xX = MTH_M_xMulSubMul(MatA->stCol_1.xZ, MatA->stCol_2.xX, MatA->stCol_1.xX, MatA->stCol_2.xZ);
    xDet = MTH_M_xAdd(xDet, MTH_M_xMul(MatA->stCol_0.xY, MatDest->stCol_1.xX));
    MatDest->stCol_2.xX = MTH_M_xMulSubMul(MatA->stCol_1.xX, MatA->stCol_2.xY, MatA->stCol_1.xY, MatA->stCol_2.xX);
    xDet = MTH_M_xAdd(xDet, MTH_M_xMul(MatA->stCol_0.xZ, MatDest->stCol_2.xX));
    MatDest->stCol_0.xY = MTH_M_xMulSubMul(MatA->stCol_0.xZ, MatA->stCol_2.xY, MatA->stCol_0.xY, MatA->stCol_2.xZ);
    xDet = MTH_M_xDiv(1.0f, xDet);
    MatDest->stCol_0.xZ = MTH_M_xMulSubMul(MatA->stCol_0.xY, MatA->stCol_1.xZ, MatA->stCol_0.xZ, MatA->stCol_1.xY);
    MatDest->stCol_1.xY = MTH_M_xMulSubMul(MatA->stCol_0.xX, MatA->stCol_2.xZ, MatA->stCol_0.xZ, MatA->stCol_2.xX);
    MatDest->stCol_1.xZ = MTH_M_xMulSubMul(MatA->stCol_0.xZ, MatA->stCol_1.xX, MatA->stCol_0.xX, MatA->stCol_1.xZ);
    MatDest->stCol_2.xY = MTH_M_xMulSubMul(MatA->stCol_0.xY, MatA->stCol_2.xX, MatA->stCol_0.xX, MatA->stCol_2.xY);
    MatDest->stCol_2.xZ = MTH_M_xMulSubMul(MatA->stCol_0.xX, MatA->stCol_1.xY, MatA->stCol_0.xY, MatA->stCol_1.xX);
    MTH4D_M_vScaleVector(&MatDest->stCol_0, xDet, &MatDest->stCol_0);
    MTH4D_M_vScaleVector(&MatDest->stCol_1, xDet, &MatDest->stCol_1);
    MTH4D_M_vScaleVector(&MatDest->stCol_2, xDet, &MatDest->stCol_2);
    MTH4D_M_vResetW(MatDest);
    MTH4D_M_vNegVector(&MatDest->stCol_3, &MatA->stCol_3);
    MTH4D_M_vMulMatrixVector4Buffered(&MatDest->stCol_3, MatDest, &MatDest->stCol_3);
}

void MAT_fn_vFastInvert(struct MAT_tdstTransformation_ *_hDest, struct MAT_tdstTransformation_ *_hSource)
{
    switch (_hSource->eType)
    {
    case MAT_eTransform_Identity:
        if (_hDest != _hSource)
            MAT_fn_vSetIdentity(_hDest);
        break;

    case MAT_eTransform_Translation:
        if (_hDest != _hSource)
        {
            MAT_fn_vSetIdentity(_hDest);
            _hDest->eType = MAT_eTransform_Translation;
        }
        MTH4D_M_vNegVector(&_hDest->stTransformMatrix.stCol_3, &_hSource->stTransformMatrix.stCol_3);
        break;

    case MAT_eTransform_Zoom:
    case MAT_eTransform_Scale:
        {
            struct MTH4D_tdstMatrix_ *p_stMatrixDest = &_hDest->stTransformMatrix;
            struct MTH4D_tdstMatrix_ *p_stMatrixSource = &_hSource->stTransformMatrix;
            struct MTH4D_tdstVector_ *p_stScale = &_hDest->stScaleVector;

            if (_hDest != _hSource)
                *_hDest = *_hSource;
            p_stScale->xX = p_stMatrixDest->stCol_0.xX = MTH_M_xDiv(1.0f, p_stMatrixSource->stCol_0.xX);
            p_stScale->xY = p_stMatrixDest->stCol_1.xY = MTH_M_xDiv(1.0f, p_stMatrixSource->stCol_1.xY);
            p_stScale->xZ = p_stMatrixDest->stCol_2.xZ = MTH_M_xDiv(1.0f, p_stMatrixSource->stCol_2.xZ);
            MTH4D_M_vNegVector(&_hDest->stTransformMatrix.stCol_3, &_hSource->stTransformMatrix.stCol_3);
            MTH4D_M_vMulVectorVector(&_hDest->stTransformMatrix.stCol_3, &_hDest->stTransformMatrix.stCol_3, p_stScale);
        }
        break;

    case MAT_eTransform_Rotation:
        {
            struct MTH4D_tdstVector_ *p_stTrans = &_hDest->stTransformMatrix.stCol_3;

            _hDest->eType = MAT_eTransform_Rotation;
            MTH4D_M_vInvertRotationMatrix(&_hDest->stTransformMatrix, &_hSource->stTransformMatrix);
            MTH4D_M_vNegVector(p_stTrans, &_hSource->stTransformMatrix.stCol_3);
            MTH4D_M_vMulMatrixVector4NoInline(p_stTrans, &_hDest->stTransformMatrix, p_stTrans);
            _hDest->stScaleVector.xX = 1.0f;
            _hDest->stScaleVector.xY = 1.0f;
            _hDest->stScaleVector.xZ = 1.0f;
            _hDest->stScaleVector.xW = 1.0f;
        }
        break;

    case MAT_eTransform_RotationZoom:
        {
            struct MTH4D_tdstMatrix_ *p_stMatrix = &_hDest->stTransformMatrix;
            struct MTH4D_tdstVector_ *p_stTrans = &_hDest->stTransformMatrix.stCol_3;
            float xZoom;

            _hDest->eType = MAT_eTransform_RotationZoom;
            MTH4D_M_vInvertRotationMatrix(p_stMatrix, &_hSource->stTransformMatrix);
            xZoom = MTH_M_xDiv(1.0f, MTH_M_xSqr(_hSource->stScaleVector.xX));
            MTH4D_M_vScaleVector(&p_stMatrix->stCol_0, xZoom, &p_stMatrix->stCol_0);
            MTH4D_M_vScaleVector(&p_stMatrix->stCol_1, xZoom, &p_stMatrix->stCol_1);
            MTH4D_M_vScaleVector(&p_stMatrix->stCol_2, xZoom, &p_stMatrix->stCol_2);
            MTH4D_M_vResetW(p_stMatrix);
            xZoom = MTH_M_xDiv(1.0f, _hSource->stScaleVector.xX);
            _hDest->stScaleVector.xX = xZoom;
            _hDest->stScaleVector.xY = xZoom;
            _hDest->stScaleVector.xZ = xZoom;
            _hDest->stScaleVector.xW = 1.0f;
            MTH4D_M_vNegVector(p_stTrans, &_hSource->stTransformMatrix.stCol_3);
            MTH4D_M_vMulMatrixVector4NoInline(p_stTrans, p_stMatrix, p_stTrans);
        }
        break;

    case MAT_eTransform_RotationScale:
        {
            struct MTH4D_tdstMatrix_ *p_stMatrix;
            struct MTH3D_tdstVector_ stScale;

            p_stMatrix = &_hDest->stTransformMatrix;
            _hDest->eType = MAT_eTransform_ComplexRotationScale;
            stScale.xX = MTH_M_xDiv(1.0f, MTH_M_xSqr(_hSource->stScaleVector.xX));
            stScale.xY = MTH_M_xDiv(1.0f, MTH_M_xSqr(_hSource->stScaleVector.xY));
            stScale.xZ = MTH_M_xDiv(1.0f, MTH_M_xSqr(_hSource->stScaleVector.xZ));
            MTH4D_M_vScaleMatrix(p_stMatrix, &stScale, &_hSource->stTransformMatrix);
            MTH4D_M_vInvertRotationMatrix(&_hDest->stTransformMatrix, p_stMatrix);
            MTH4D_M_vNegVector(&_hDest->stTransformMatrix.stCol_3, &_hSource->stTransformMatrix.stCol_3);
            MTH4D_M_vMulMatrixVector4NoInline(&_hDest->stTransformMatrix.stCol_3, p_stMatrix, &_hDest->stTransformMatrix.stCol_3);
        }
        break;

    case MAT_eTransform_ComplexRotationScale:
        {
            _hDest->eType = MAT_eTransform_ComplexRotationScale;
            FUN_00588de0(&_hDest->stTransformMatrix, &_hSource->stTransformMatrix);
            MTH4D_M_vNegVector(&_hDest->stTransformMatrix.stCol_3, &_hSource->stTransformMatrix.stCol_3);
            MTH4D_M_vMulMatrixVector4NoInline(&_hDest->stTransformMatrix.stCol_3, &_hDest->stTransformMatrix, &_hDest->stTransformMatrix.stCol_3);
        }
        break;
    }
}

void MAT_fn_vCompose(struct MAT_tdstTransformation_* _hDest, struct MAT_tdstTransformation_* _hA, struct MAT_tdstTransformation_* _hB)
{
    struct MAT_tdstTransformation_* hResult;
    unsigned char bComposeMatrixes;
    unsigned char bComposeTranslations;
    unsigned char bTestScale;
    struct MAT_tdstTransformation_ stTemp;
    static unsigned int uiSimplification;
    static unsigned int uiTotal;

    if (_hA->eType == MAT_eTransform_Identity)
    {
        *_hDest = *_hB;
        return;
    }

    if (_hB->eType == MAT_eTransform_Identity)
    {
        *_hDest = *_hA;
        return;
    }

    if ((_hDest == _hA) || (_hDest == _hB))
    {
        stTemp.eType = MAT_eTransform_Identity;
        hResult = &stTemp;
    }
    else
    {
        hResult = _hDest;
    }

    bComposeMatrixes = 0;
    bComposeTranslations = 0;
    bTestScale = 0;

    switch (_hA->eType)
    {
    case MAT_eTransform_Translation:
        hResult->eType = _hB->eType;
        MTH4D_M_vAddVector(&hResult->stTransformMatrix.stCol_3, &_hA->stTransformMatrix.stCol_3, &_hB->stTransformMatrix.stCol_3);
        MAT_vCopyRotationAndScale(hResult, _hB);
        break;

    case MAT_eTransform_Rotation:
    case MAT_eTransform_RotationZoom:
        bComposeTranslations = 1;
        switch (_hB->eType)
        {
        case MAT_eTransform_Translation:
            hResult->eType = _hA->eType;
            MAT_vCopyRotationAndScale(hResult, _hA);
            break;

        case MAT_eTransform_Rotation:
            hResult->eType = _hA->eType;
            bComposeMatrixes = 1;
            MTH4D_M_vCopyVector(&hResult->stScaleVector, &_hA->stScaleVector);
            break;

        case MAT_eTransform_Zoom:
        case MAT_eTransform_RotationZoom:
            hResult->eType = MAT_eTransform_RotationZoom;
            bComposeMatrixes = 1;
            bTestScale = 1;
            MTH4D_M_vMulVectorVector(&hResult->stScaleVector, &_hA->stScaleVector, &_hB->stScaleVector);
            break;

        case MAT_eTransform_Scale:
        case MAT_eTransform_RotationScale:
            hResult->eType = MAT_eTransform_RotationScale;
            bComposeMatrixes = 1;
            bTestScale = 1;
            MTH4D_M_vMulVectorVector(&hResult->stScaleVector, &_hA->stScaleVector, &_hB->stScaleVector);
            break;

        case MAT_eTransform_ComplexRotationScale:
            hResult->eType = MAT_eTransform_ComplexRotationScale;
            bComposeMatrixes = 1;
            MTH4D_M_vCopyVector(&hResult->stScaleVector, &_hB->stScaleVector);
            break;

        default:
            break;
        }
        break;

    case MAT_eTransform_Zoom:
        bComposeTranslations = 1;
        switch (_hB->eType)
        {
        case MAT_eTransform_Translation:
            hResult->eType = _hA->eType;
            MAT_vCopyRotationAndScale(hResult, _hA);
            break;

        case MAT_eTransform_Rotation:
            hResult->eType = MAT_eTransform_RotationZoom;
            bComposeMatrixes = 1;
            MTH4D_M_vCopyVector(&hResult->stScaleVector, &_hA->stScaleVector);
            break;

        case MAT_eTransform_Zoom:
        case MAT_eTransform_Scale:
        case MAT_eTransform_RotationZoom:
        case MAT_eTransform_RotationScale:
            bTestScale = 1;
        case MAT_eTransform_ComplexRotationScale:
            hResult->eType = _hB->eType;
            bComposeMatrixes = 1;
            MTH4D_M_vCopyVector(&hResult->stScaleVector, &_hB->stScaleVector);
            break;

        default:
            break;
        }
        break;

    case MAT_eTransform_Scale:
    case MAT_eTransform_RotationScale:
    case MAT_eTransform_ComplexRotationScale:
        bComposeTranslations = 1;
        switch (_hB->eType)
        {
        case MAT_eTransform_Translation:
            hResult->eType = _hA->eType;
            MAT_vCopyRotationAndScale(hResult, _hA);
            break;

        case MAT_eTransform_Zoom:
        case MAT_eTransform_Scale:
            hResult->eType = _hA->eType;
            bComposeMatrixes = 1;
            bTestScale = 1;
            MTH4D_M_vMulVectorVector(&hResult->stScaleVector, &_hA->stScaleVector, &_hB->stScaleVector);
            break;

        case MAT_eTransform_Rotation:
        case MAT_eTransform_RotationZoom:
        case MAT_eTransform_RotationScale:
            bTestScale = 1;
        case MAT_eTransform_ComplexRotationScale:
            hResult->eType = MAT_eTransform_ComplexRotationScale;
            bComposeMatrixes = 1;
            MTH4D_M_vCopyVector(&hResult->stScaleVector, &_hB->stScaleVector);
            break;

        default:
            break;
        }
        break;

    default:
        break;
    }

    if (bComposeMatrixes)
    {
        MTH4D_M_vMulMatrixMatrix(&hResult->stTransformMatrix,
                                                         &_hA->stTransformMatrix,
                                                         &_hB->stTransformMatrix);
    }
    else if (bComposeTranslations)
    {
        MTH4D_M_vMulMatrixVertex4(&hResult->stTransformMatrix.stCol_3,
                                               &_hA->stTransformMatrix,
                                               &_hB->stTransformMatrix.stCol_3);
        hResult->stTransformMatrix.stCol_3.xW = 1.0f;
    }

    if (bTestScale)
    {
        uiTotal++;
        switch (hResult->eType)
        {
        case MAT_eTransform_Scale:
            if (!MTH4D_M_bIsUniform(&hResult->stScaleVector, 0.0001f))
            {
                break;
            }
            hResult->eType = MAT_eTransform_Zoom;
            uiSimplification++;
        case MAT_eTransform_Zoom:
            if (MTH_M_xAbs(hResult->stScaleVector.xX - 1.0f) < 0.0001f)
            {
                hResult->eType = MAT_eTransform_Translation;
                uiSimplification++;
            }
            break;

        case MAT_eTransform_RotationScale:
            if (!MTH4D_M_bIsUniform(&hResult->stScaleVector, 0.0001f))
            {
                break;
            }
            hResult->eType = MAT_eTransform_RotationZoom;
            uiSimplification++;
        case MAT_eTransform_RotationZoom:
            if (MTH_M_xAbs(hResult->stScaleVector.xX - 1.0f) < 0.0001f)
            {
                uiSimplification++;
                hResult->eType = MAT_eTransform_Rotation;
            }
            break;

        case MAT_eTransform_Uninitialized:
        case MAT_eTransform_Identity:
        case MAT_eTransform_Translation:
        case MAT_eTransform_Rotation:
        case MAT_eTransform_ComplexRotationScale:
        default:
            break;
        }
    }

    if (_hDest != hResult)
    {
        *_hDest = *hResult;
    }
}

void MTH4D_fn_vMulMatrixVertexWithoutBuffer(struct MTH4D_tdstVector_ *_p_stResult, struct MTH4D_tdstMatrix_ *_p_stMatrix, struct MTH4D_tdstVector_ *_p_stVertex)
{
    _p_stResult->xX = MTH_M_xAdd(MTH_M_xAdd3(MTH_M_xMul(_p_stMatrix->stCol_1.xX, _p_stVertex->xY), MTH_M_xMul(_p_stMatrix->stCol_2.xX, _p_stVertex->xZ), MTH_M_xMul(_p_stMatrix->stCol_3.xX, _p_stVertex->xW)), MTH_M_xMul(_p_stMatrix->stCol_0.xX, _p_stVertex->xX));
    _p_stResult->xY = MTH_M_xAdd(MTH_M_xAdd3(MTH_M_xMul(_p_stMatrix->stCol_1.xY, _p_stVertex->xY), MTH_M_xMul(_p_stMatrix->stCol_2.xY, _p_stVertex->xZ), MTH_M_xMul(_p_stMatrix->stCol_3.xY, _p_stVertex->xW)), MTH_M_xMul(_p_stMatrix->stCol_0.xY, _p_stVertex->xX));
    _p_stResult->xZ = MTH_M_xAdd(MTH_M_xAdd3(MTH_M_xMul(_p_stMatrix->stCol_1.xZ, _p_stVertex->xY), MTH_M_xMul(_p_stMatrix->stCol_2.xZ, _p_stVertex->xZ), MTH_M_xMul(_p_stMatrix->stCol_3.xZ, _p_stVertex->xW)), MTH_M_xMul(_p_stMatrix->stCol_0.xZ, _p_stVertex->xX));
    _p_stResult->xW = MTH_M_xAdd(MTH_M_xAdd3(MTH_M_xMul(_p_stMatrix->stCol_1.xW, _p_stVertex->xY), MTH_M_xMul(_p_stMatrix->stCol_2.xW, _p_stVertex->xZ), MTH_M_xMul(_p_stMatrix->stCol_3.xW, _p_stVertex->xW)), MTH_M_xMul(_p_stMatrix->stCol_0.xW, _p_stVertex->xX));
}

__inline void MAT_vSetIdentityRotation(struct MAT_tdstTransformation_* _hTransform)
{
    MTH4D_vSetVector(&_hTransform->stTransformMatrix.stCol_0, 1.0f, 0.0f, 0.0f, 0.0f);
    MTH4D_vSetVector(&_hTransform->stTransformMatrix.stCol_1, 0.0f, 1.0f, 0.0f, 0.0f);
    MTH4D_vSetVector(&_hTransform->stTransformMatrix.stCol_2, 0.0f, 0.0f, 1.0f, 0.0f);
}

__inline void MTH4D_vSetScaleAndGet(struct MTH4D_tdstVector_* _p_stDest, float* _p_xX, float* _p_xY, float* _p_xZ, float _xX, float _xY, float _xZ)
{
    *_p_xX = _xX;
    _p_stDest->xX = *_p_xX;
    *_p_xY = _xY;
    _p_stDest->xY = *_p_xY;
    *_p_xZ = _xZ;
    _p_stDest->xZ = *_p_xZ;
    _p_stDest->xW = 1.0f;
}

__inline void MTH4D_vSetZoom(struct MTH4D_tdstVector_* _p_stDest, float _xZoom)
{
    _p_stDest->xZ = _p_stDest->xY = _p_stDest->xX = _xZoom;
    _p_stDest->xW = 1.0f;
}

__inline void MTH4D_M_vScaleMatrixB(struct MTH4D_tdstMatrix_ *MatDest, struct MTH4D_tdstVector_ *Scale, struct MTH4D_tdstMatrix_ *MatA)
{
    FUN_00588d50(&MatDest->stCol_0, Scale->xX, &MatA->stCol_0);
    FUN_00588d50(&MatDest->stCol_1, Scale->xY, &MatA->stCol_1);
    FUN_00588d50(&MatDest->stCol_2, Scale->xZ, &MatA->stCol_2);
    MatDest->stCol_3 = MatA->stCol_3;
    MTH4D_M_vResetW(MatDest);
}
void MAT_fn_vComposeWithoutTranslation(struct MAT_tdstTransformation_* _hDest, struct MAT_tdstTransformation_* _hA, struct MAT_tdstTransformation_* _hB)
{
    struct MAT_tdstTransformation_* hResult;
    unsigned char bComposeMatrixes;
    unsigned char bTestScale;
    struct MAT_tdstTransformation_ stTemp;
    static unsigned int uiSimplification;
    static unsigned int uiTotal;

    if ((_hA->eType == MAT_eTransform_Identity) ||
        (_hA->eType == MAT_eTransform_Translation))
    {
        if (_hDest != _hB)
        {
            *_hDest = *_hB;
        }
        return;
    }

    if (_hB->eType == MAT_eTransform_Identity)
    {
        if (_hDest != _hA)
        {
            *_hDest = *_hA;
        }
        return;
    }

    if ((_hDest == _hA) || (_hDest == _hB))
    {
        stTemp.eType = MAT_eTransform_Identity;
        hResult = &stTemp;
    }
    else
    {
        hResult = _hDest;
    }

    MTH4D_M_vSetVectorElements(&hResult->stScaleVector, 1.0f, 1.0f, 1.0f, 1.0f);
    bComposeMatrixes = 0;
    bTestScale = 0;

    switch (_hA->eType)
    {
    case MAT_eTransform_Rotation:
    case MAT_eTransform_RotationZoom:
        switch (_hB->eType)
        {
        case MAT_eTransform_Translation:
            hResult->eType = _hA->eType;
            MAT_vCopyRotationAndScale(hResult, _hA);
            break;

        case MAT_eTransform_Rotation:
            hResult->eType = MAT_eTransform_Rotation;
            bComposeMatrixes = 1;
            MTH4D_M_vSetVectorElements(&hResult->stScaleVector, 1.0f, 1.0f, 1.0f, 1.0f);
            break;

        case MAT_eTransform_Zoom:
            hResult->eType = MAT_eTransform_RotationZoom;
            MTH4D_M_vScaleMatrixB(&hResult->stTransformMatrix, &_hB->stScaleVector, &_hA->stTransformMatrix);
            bTestScale = 1;
            MTH4D_M_vMulVectorVector(&hResult->stScaleVector, &_hA->stScaleVector, &_hB->stScaleVector);
            break;

        case MAT_eTransform_RotationZoom:
            hResult->eType = MAT_eTransform_RotationZoom;
            bComposeMatrixes = 1;
            bTestScale = 1;
            MTH4D_M_vMulVectorVector(&hResult->stScaleVector, &_hA->stScaleVector, &_hB->stScaleVector);
            break;

        case MAT_eTransform_Scale:
        case MAT_eTransform_RotationScale:
            hResult->eType = MAT_eTransform_RotationScale;
            bComposeMatrixes = 1;
            bTestScale = 1;
            MTH4D_M_vMulVectorVector(&hResult->stScaleVector, &_hA->stScaleVector, &_hB->stScaleVector);
            break;

        case MAT_eTransform_ComplexRotationScale:
            hResult->eType = MAT_eTransform_ComplexRotationScale;
            bComposeMatrixes = 1;
            MTH4D_M_vCopyVector(&hResult->stScaleVector, &_hB->stScaleVector);
            break;

        default:
            break;
        }
        break;

    case MAT_eTransform_Zoom:
        switch (_hB->eType)
        {
        case MAT_eTransform_Translation:
            hResult->eType = _hA->eType;
            MAT_vCopyRotationAndScale(hResult, _hA);
            break;

        case MAT_eTransform_Rotation:
            hResult->eType = MAT_eTransform_RotationZoom;
            MTH4D_M_vScaleMatrixB(&hResult->stTransformMatrix, &_hA->stScaleVector, &_hB->stTransformMatrix);
            MTH4D_M_vCopyVector(&hResult->stScaleVector, &_hA->stScaleVector);
            break;

        case MAT_eTransform_Zoom:
        case MAT_eTransform_Scale:
        case MAT_eTransform_RotationZoom:
        case MAT_eTransform_RotationScale:
        case MAT_eTransform_ComplexRotationScale:
            hResult->eType = _hB->eType;
            MTH4D_M_vScaleMatrixB(&hResult->stTransformMatrix, &_hA->stScaleVector, &_hB->stTransformMatrix);
            bTestScale = 1;
            if (_hB->eType != MAT_eTransform_ComplexRotationScale)
            {
                MTH4D_M_vMulVectorVector(&hResult->stScaleVector, &_hA->stScaleVector, &_hB->stScaleVector);
            }
            break;

        default:
            break;
        }
        break;

    case MAT_eTransform_Scale:
    case MAT_eTransform_RotationScale:
    case MAT_eTransform_ComplexRotationScale:
        switch (_hB->eType)
        {
        case MAT_eTransform_Translation:
            hResult->eType = _hA->eType;
            MAT_vCopyRotationAndScale(hResult, _hA);
            break;

        case MAT_eTransform_Zoom:
        case MAT_eTransform_Scale:
            hResult->eType = _hA->eType;
            bComposeMatrixes = 1;
            bTestScale = 1;
            MTH4D_M_vMulVectorVector(&hResult->stScaleVector, &_hA->stScaleVector, &_hB->stScaleVector);
            break;

        case MAT_eTransform_Rotation:
        case MAT_eTransform_RotationZoom:
        case MAT_eTransform_RotationScale:
        case MAT_eTransform_ComplexRotationScale:
            hResult->eType = MAT_eTransform_ComplexRotationScale;
            bComposeMatrixes = 1;
            bTestScale = 1;
            MTH4D_M_vCopyVector(&hResult->stScaleVector, &_hB->stScaleVector);
            break;

        default:
            break;
        }
        break;

    default:
        break;
    }

    if (bComposeMatrixes)
    {
        MTH4D_M_vMulMatrixMatrix(&hResult->stTransformMatrix,
                                                         &_hA->stTransformMatrix,
                                                         &_hB->stTransformMatrix);
    }

    MTH4D_M_vCopyVector(&hResult->stTransformMatrix.stCol_3, &_hB->stTransformMatrix.stCol_3);

    if (bTestScale)
    {
        uiTotal++;
        switch (hResult->eType)
        {
        case MAT_eTransform_Scale:
            if (!MTH4D_M_bIsUniform(&hResult->stScaleVector, 0.0001f))
            {
                break;
            }
            hResult->eType = MAT_eTransform_Zoom;
            uiSimplification++;
        case MAT_eTransform_Zoom:
            if (MTH_M_xAbs(hResult->stScaleVector.xX - 1.0f) < 0.0001f)
            {
                hResult->eType = MAT_eTransform_Translation;
                uiSimplification++;
            }
            break;

        case MAT_eTransform_RotationScale:
            if (!MTH4D_M_bIsUniform(&hResult->stScaleVector, 0.0001f))
            {
                break;
            }
            hResult->eType = MAT_eTransform_RotationZoom;
            uiSimplification++;
        case MAT_eTransform_RotationZoom:
            if (MTH_M_xAbs(hResult->stScaleVector.xX - 1.0f) < 0.0001f)
            {
                uiSimplification++;
                hResult->eType = MAT_eTransform_Rotation;
            }
            break;

        case MAT_eTransform_Uninitialized:
        case MAT_eTransform_Identity:
        case MAT_eTransform_Translation:
        case MAT_eTransform_Rotation:
        case MAT_eTransform_ComplexRotationScale:
        default:
            break;
        }
    }

    if (_hDest != hResult)
    {
        *_hDest = *hResult;
    }
}

void FUN_0058a480(struct MAT_tdstTransformation_* _hTransform)
{
    unsigned char bDiagonal;
    unsigned char bIdentity;
    unsigned char bNullTranslation;
    struct MTH4D_tdstMatrix_* p_stMatrix;
    struct MTH4D_tdstVector_* p_stScale;
    float xSqrX, xSqrY, xSqrZ, xMax;

    p_stMatrix = &_hTransform->stTransformMatrix;
    bDiagonal = MTH_M_bIsNullWithEpsilon(p_stMatrix->stCol_0.xY, 0.0001f) && MTH_M_bIsNullWithEpsilon(p_stMatrix->stCol_0.xZ, 0.0001f)
        && MTH_M_bIsNullWithEpsilon(p_stMatrix->stCol_1.xX, 0.0001f) && MTH_M_bIsNullWithEpsilon(p_stMatrix->stCol_1.xZ, 0.0001f)
        && MTH_M_bIsNullWithEpsilon(p_stMatrix->stCol_2.xX, 0.0001f) && MTH_M_bIsNullWithEpsilon(p_stMatrix->stCol_2.xY, 0.0001f);
    bIdentity = bDiagonal && MTH_M_bEqualWithEpsilon(p_stMatrix->stCol_0.xX, 1.0f, 0.0001f) && MTH_M_bEqualWithEpsilon(p_stMatrix->stCol_1.xY, 1.0f, 0.0001f)
        && MTH_M_bEqualWithEpsilon(p_stMatrix->stCol_2.xZ, 1.0f, 0.0001f);
    bNullTranslation = MTH_M_bEqualZero(p_stMatrix->stCol_3.xX) && MTH_M_bEqualZero(p_stMatrix->stCol_3.xY) && MTH_M_bEqualZero(p_stMatrix->stCol_3.xZ);

    if (bIdentity)
    {
        if (bNullTranslation)
            MAT_fn_vSetIdentity(_hTransform);
        else
        {
            _hTransform->eType = MAT_eTransform_Translation;
            MAT_vSetIdentityRotation(_hTransform);
        }
    }
    else if (bDiagonal)
    {
        if (MTH_M_bEqualWithEpsilon(p_stMatrix->stCol_0.xX, p_stMatrix->stCol_1.xY, 0.0001f) && MTH_M_bEqualWithEpsilon(p_stMatrix->stCol_0.xX, p_stMatrix->stCol_2.xZ, 0.0001f))
        {
            _hTransform->eType = MAT_eTransform_Zoom;
            _hTransform->stScaleVector.xZ = _hTransform->stScaleVector.xY = _hTransform->stScaleVector.xX = p_stMatrix->stCol_0.xX;
            _hTransform->stScaleVector.xW = 1.0f;
        }
        else if (MTH_M_bEqualWithEpsilon(MTH_M_xAbs(p_stMatrix->stCol_0.xX), MTH_M_xAbs(p_stMatrix->stCol_1.xY), 0.0001f) && MTH_M_bEqualWithEpsilon(MTH_M_xAbs(p_stMatrix->stCol_1.xY), MTH_M_xAbs(p_stMatrix->stCol_2.xZ), 0.0001f))
        {
            xMax = MTH_M_xAbs(p_stMatrix->stCol_0.xX);
            if (p_stMatrix->stCol_0.xX * p_stMatrix->stCol_1.xY * p_stMatrix->stCol_2.xZ > 0.0f)
            {
                if (!MTH_M_bEqualWithEpsilon(xMax, 1.0f, 0.0001f))
                {
                    _hTransform->eType = MAT_eTransform_RotationZoom;
                    MTH4D_vSetVector(&_hTransform->stScaleVector, xMax, xMax, xMax, 1.0f);
                }
                else
                {
                    _hTransform->eType = MAT_eTransform_Rotation;
                    MTH4D_vSetVector(&_hTransform->stScaleVector, 1.0f, 1.0f, 1.0f, 1.0f);
                }
            }
            else
            {
                _hTransform->eType = MAT_eTransform_Scale;
                MTH4D_vSetVector(&_hTransform->stScaleVector, p_stMatrix->stCol_0.xX, p_stMatrix->stCol_1.xY, p_stMatrix->stCol_2.xZ, 1.0f);
            }
        }
    }
    else
    {
        p_stScale = &_hTransform->stScaleVector;
        MTH4D_vSetScaleAndGet(&_hTransform->stScaleVector, &xSqrX, &xSqrY, &xSqrZ, MTH4D_fn_xSqrVector(&p_stMatrix->stCol_0), MTH4D_fn_xSqrVector(&p_stMatrix->stCol_1), MTH4D_fn_xSqrVector(&p_stMatrix->stCol_2));
        xMax = MTH_M_xMax(xSqrX, xSqrY);
        xMax = MTH_M_xMax(xMax, xSqrZ);
        if (MTH_M_bEqualWithEpsilon(xMax, 1.0f, 0.0001f))
        {
            _hTransform->eType = MAT_eTransform_Rotation;
            MTH4D_vSetVector(&_hTransform->stScaleVector, 1.0f, 1.0f, 1.0f, 1.0f);
        }
        else if (MTH_M_bIsNullWithEpsilon(MTH3D_M_xDotProductVector(&p_stMatrix->stCol_0, &p_stMatrix->stCol_1), 0.0001f)
            && MTH_M_bIsNullWithEpsilon(MTH3D_M_xDotProductVector(&p_stMatrix->stCol_0, &p_stMatrix->stCol_2), 0.0001f)
            && MTH_M_bIsNullWithEpsilon(MTH3D_M_xDotProductVector(&p_stMatrix->stCol_1, &p_stMatrix->stCol_2), 0.0001f))
        {
            if (MTH_M_bEqualWithEpsilon(xSqrX, xSqrY, 0.0001f) && MTH_M_bEqualWithEpsilon(xSqrX, xSqrZ, 0.0001f))
            {
                _hTransform->eType = MAT_eTransform_RotationZoom;
                xMax = MTH_M_xSqrt(p_stScale->xX);
                MTH4D_vSetZoom(&_hTransform->stScaleVector, xMax);
            }
            else
            {
                _hTransform->eType = MAT_eTransform_RotationScale;
                p_stScale->xX = MTH_M_xSqrt(p_stScale->xX);
                p_stScale->xY = MTH_M_xSqrt(p_stScale->xY);
                p_stScale->xZ = MTH_M_xSqrt(p_stScale->xZ);
                p_stScale->xW = 1.0f;
            }
        }
        else
            _hTransform->eType = MAT_eTransform_ComplexRotationScale;
    }
}

void FUN_0058ab20(struct MAT_tdstTransformation_* _hTransform, struct MTH3D_tdstMatrix_* _p_stMatrix, struct MTH3D_tdstVector_* _p_stTranslation)
{
    MTH4D_fn_vCopy3DTo4DVector(&_hTransform->stTransformMatrix.stCol_0, &_p_stMatrix->stCol_0);
    MTH4D_fn_vCopy3DTo4DVector(&_hTransform->stTransformMatrix.stCol_1, &_p_stMatrix->stCol_1);
    MTH4D_fn_vCopy3DTo4DVector(&_hTransform->stTransformMatrix.stCol_2, &_p_stMatrix->stCol_2);
    MTH4D_vSetVector(&_hTransform->stTransformMatrix.stCol_3, 0.0f, 0.0f, 0.0f, 1.0f);
    MTH4D_fn_vCopy3DTo4DVector(&_hTransform->stTransformMatrix.stCol_3, _p_stTranslation);
    FUN_0058a480(_hTransform);
}

void MAT_fn_vInitTransformationAndType(struct MAT_tdstTransformation_* _hTransform, enum MAT_tdeTranformationType_ _eType, struct MTH3D_tdstVector_* _p_stI, struct MTH3D_tdstVector_* _p_stJ, struct MTH3D_tdstVector_* _p_stK, struct MTH3D_tdstVector_* _p_stTranslation)
{
    _hTransform->eType = _eType;

    if (_p_stI != 0)
        MTH4D_fn_vCopy3DTo4DVector(&_hTransform->stTransformMatrix.stCol_0, _p_stI);
    else
        MTH4D_M_vSetVectorXZYW(&_hTransform->stTransformMatrix.stCol_0, 1.0f, 0.0f, 0.0f, 1.0f)
    _hTransform->stTransformMatrix.stCol_0.xW = 0.0f;

    if (_p_stJ != 0)
        MTH4D_fn_vCopy3DTo4DVector(&_hTransform->stTransformMatrix.stCol_1, _p_stJ);
    else
        MTH4D_M_vSetVectorXZYW(&_hTransform->stTransformMatrix.stCol_1, 0.0f, 0.0f, 1.0f, 1.0f)
    _hTransform->stTransformMatrix.stCol_1.xW = 0.0f;

    if (_p_stK != 0)
        MTH4D_fn_vCopy3DTo4DVector(&_hTransform->stTransformMatrix.stCol_2, _p_stK);
    else
        MTH4D_M_vSetVectorXZYW(&_hTransform->stTransformMatrix.stCol_2, 0.0f, 1.0f, 0.0f, 1.0f)
    _hTransform->stTransformMatrix.stCol_2.xW = 0.0f;

    if (_p_stTranslation != 0)
        MTH4D_fn_vCopy3DTo4DVector(&_hTransform->stTransformMatrix.stCol_3, _p_stTranslation);
    else
        MTH4D_vSetVector(&_hTransform->stTransformMatrix.stCol_3, 0.0f, 0.0f, 0.0f, 1.0f);

    switch (_eType)
    {
    case MAT_eTransform_Identity:
    case MAT_eTransform_Translation:
    case MAT_eTransform_Rotation:
        MTH4D_vSetVector(&_hTransform->stScaleVector, 1.0f, 1.0f, 1.0f, 1.0f);
        break;
    case MAT_eTransform_Zoom:
    case MAT_eTransform_Scale:
        MTH4D_vSetVector(&_hTransform->stScaleVector, _hTransform->stTransformMatrix.stCol_0.xX, _hTransform->stTransformMatrix.stCol_1.xY, _hTransform->stTransformMatrix.stCol_2.xZ, 1.0f);
        break;
    case MAT_eTransform_RotationZoom:
    case MAT_eTransform_RotationScale:
        MTH4D_vSetVector(&_hTransform->stScaleVector, MTH_M_xQuickSqrt(MTH4D_fn_xSqrVector(&_hTransform->stTransformMatrix.stCol_0)), MTH_M_xQuickSqrt(MTH4D_fn_xSqrVector(&_hTransform->stTransformMatrix.stCol_1)), MTH_M_xQuickSqrt(MTH4D_fn_xSqrVector(&_hTransform->stTransformMatrix.stCol_2)), 1.0f);
        break;
    }
}

unsigned char MAT_fn_bAreEquivalent(struct MAT_tdstTransformation_* _hTransform1, struct MAT_tdstTransformation_* _hTransform2)
{
    unsigned char bEquivalent;

    if (_hTransform1->eType != _hTransform2->eType)
        return 0;

    switch (_hTransform1->eType)
    {
    case MAT_eTransform_Identity:
        bEquivalent = 1;
        break;
    case MAT_eTransform_Zoom:
    case MAT_eTransform_Scale:
        if (!(MTH_M_bEqual(_hTransform1->stScaleVector.xX, _hTransform2->stScaleVector.xX) &&
            MTH_M_bEqual(_hTransform1->stScaleVector.xY, _hTransform2->stScaleVector.xY) &&
            MTH_M_bEqual(_hTransform1->stScaleVector.xZ, _hTransform2->stScaleVector.xZ)))
            return 0;
    case MAT_eTransform_Translation:
        bEquivalent = (MTH_M_bEqual(_hTransform1->stTransformMatrix.stCol_3.xX, _hTransform2->stTransformMatrix.stCol_3.xX) &&
            MTH_M_bEqual(_hTransform1->stTransformMatrix.stCol_3.xY, _hTransform2->stTransformMatrix.stCol_3.xY) &&
            MTH_M_bEqual(_hTransform1->stTransformMatrix.stCol_3.xZ, _hTransform2->stTransformMatrix.stCol_3.xZ));
        break;
    case MAT_eTransform_Rotation:
    case MAT_eTransform_RotationZoom:
    case MAT_eTransform_RotationScale:
    case MAT_eTransform_ComplexRotationScale:
        bEquivalent = (_hTransform1->stTransformMatrix.stCol_0.xX == _hTransform2->stTransformMatrix.stCol_0.xX &&
            MTH_M_bEqual(_hTransform1->stTransformMatrix.stCol_0.xY, _hTransform2->stTransformMatrix.stCol_0.xY) &&
            MTH_M_bEqual(_hTransform1->stTransformMatrix.stCol_0.xZ, _hTransform2->stTransformMatrix.stCol_0.xZ) &&
            MTH_M_bEqual(_hTransform1->stTransformMatrix.stCol_0.xW, _hTransform2->stTransformMatrix.stCol_0.xW) &&
            MTH_M_bEqual(_hTransform1->stTransformMatrix.stCol_1.xX, _hTransform2->stTransformMatrix.stCol_1.xX) &&
            MTH_M_bEqual(_hTransform1->stTransformMatrix.stCol_1.xY, _hTransform2->stTransformMatrix.stCol_1.xY) &&
            MTH_M_bEqual(_hTransform1->stTransformMatrix.stCol_1.xZ, _hTransform2->stTransformMatrix.stCol_1.xZ) &&
            MTH_M_bEqual(_hTransform1->stTransformMatrix.stCol_1.xW, _hTransform2->stTransformMatrix.stCol_1.xW) &&
            MTH_M_bEqual(_hTransform1->stTransformMatrix.stCol_2.xX, _hTransform2->stTransformMatrix.stCol_2.xX) &&
            MTH_M_bEqual(_hTransform1->stTransformMatrix.stCol_2.xY, _hTransform2->stTransformMatrix.stCol_2.xY) &&
            MTH_M_bEqual(_hTransform1->stTransformMatrix.stCol_2.xZ, _hTransform2->stTransformMatrix.stCol_2.xZ) &&
            MTH_M_bEqual(_hTransform1->stTransformMatrix.stCol_2.xW, _hTransform2->stTransformMatrix.stCol_2.xW) &&
            MTH_M_bEqual(_hTransform1->stTransformMatrix.stCol_3.xX, _hTransform2->stTransformMatrix.stCol_3.xX) &&
            MTH_M_bEqual(_hTransform1->stTransformMatrix.stCol_3.xY, _hTransform2->stTransformMatrix.stCol_3.xY) &&
            MTH_M_bEqual(_hTransform1->stTransformMatrix.stCol_3.xZ, _hTransform2->stTransformMatrix.stCol_3.xZ) &&
            MTH_M_bEqual(_hTransform1->stTransformMatrix.stCol_3.xW, _hTransform2->stTransformMatrix.stCol_3.xW));
        break;
    default:
        bEquivalent = 0;
        break;
    }
    return bEquivalent;
}

unsigned char MAT_fn_bAreEquivalentWithEps(struct MAT_tdstTransformation_* _hTransform1, struct MAT_tdstTransformation_* _hTransform2, float _xEps)
{
    unsigned char bEquivalent;

    if (_hTransform1->eType != _hTransform2->eType)
        return 0;

    switch (_hTransform1->eType)
    {
    case MAT_eTransform_Identity:
        bEquivalent = 1;
        break;
    case MAT_eTransform_Zoom:
    case MAT_eTransform_Scale:
        if (!(MTH4D_bEqualVectorWithEpsilon(&_hTransform1->stScaleVector, &_hTransform2->stScaleVector, _xEps)))
            return 0;
    case MAT_eTransform_Translation:
        bEquivalent = (MTH4D_bEqualVectorWithEpsilon(&_hTransform1->stTransformMatrix.stCol_3, &_hTransform2->stTransformMatrix.stCol_3, _xEps));
        break;
    case MAT_eTransform_Rotation:
    case MAT_eTransform_RotationZoom:
    case MAT_eTransform_RotationScale:
    case MAT_eTransform_ComplexRotationScale:
        bEquivalent = (MTH_M_bEqualWithEpsilon(_hTransform1->stTransformMatrix.stCol_0.xX, _hTransform2->stTransformMatrix.stCol_0.xX, _xEps) &&
            MTH_M_bEqualWithEpsilon(_hTransform1->stTransformMatrix.stCol_0.xY, _hTransform2->stTransformMatrix.stCol_0.xY, _xEps) &&
            MTH_M_bEqualWithEpsilon(_hTransform1->stTransformMatrix.stCol_0.xZ, _hTransform2->stTransformMatrix.stCol_0.xZ, _xEps) &&
            MTH_M_bEqualWithEpsilon(_hTransform1->stTransformMatrix.stCol_0.xW, _hTransform2->stTransformMatrix.stCol_0.xW, _xEps) &&
            MTH_M_bEqualWithEpsilon(_hTransform1->stTransformMatrix.stCol_1.xX, _hTransform2->stTransformMatrix.stCol_1.xX, _xEps) &&
            MTH_M_bEqualWithEpsilon(_hTransform1->stTransformMatrix.stCol_1.xY, _hTransform2->stTransformMatrix.stCol_1.xY, _xEps) &&
            MTH_M_bEqualWithEpsilon(_hTransform1->stTransformMatrix.stCol_1.xZ, _hTransform2->stTransformMatrix.stCol_1.xZ, _xEps) &&
            MTH_M_bEqualWithEpsilon(_hTransform1->stTransformMatrix.stCol_1.xW, _hTransform2->stTransformMatrix.stCol_1.xW, _xEps) &&
            MTH_M_bEqualWithEpsilon(_hTransform1->stTransformMatrix.stCol_2.xX, _hTransform2->stTransformMatrix.stCol_2.xX, _xEps) &&
            MTH_M_bEqualWithEpsilon(_hTransform1->stTransformMatrix.stCol_2.xY, _hTransform2->stTransformMatrix.stCol_2.xY, _xEps) &&
            MTH_M_bEqualWithEpsilon(_hTransform1->stTransformMatrix.stCol_2.xZ, _hTransform2->stTransformMatrix.stCol_2.xZ, _xEps) &&
            MTH_M_bEqualWithEpsilon(_hTransform1->stTransformMatrix.stCol_2.xW, _hTransform2->stTransformMatrix.stCol_2.xW, _xEps) &&
            MTH_M_bEqualWithEpsilon(_hTransform1->stTransformMatrix.stCol_3.xX, _hTransform2->stTransformMatrix.stCol_3.xX, _xEps) &&
            MTH_M_bEqualWithEpsilon(_hTransform1->stTransformMatrix.stCol_3.xY, _hTransform2->stTransformMatrix.stCol_3.xY, _xEps) &&
            MTH_M_bEqualWithEpsilon(_hTransform1->stTransformMatrix.stCol_3.xZ, _hTransform2->stTransformMatrix.stCol_3.xZ, _xEps) &&
            MTH_M_bEqualWithEpsilon(_hTransform1->stTransformMatrix.stCol_3.xW, _hTransform2->stTransformMatrix.stCol_3.xW, _xEps));
        break;
    default:
        bEquivalent = 0;
        break;
    }
    return bEquivalent;
}

void MAT_fn_vInitTransformationWithNonDiagonalScale(struct MAT_tdstTransformation_* _hTransform, struct MTH3D_tdstVector_* _p_stScale, struct MTH4D_tdstVector_* _p_stQuat)
{
    struct MTH4D_tdstVector_ stScale;
    struct MTH4D_tdstMatrix_ stRotation;
    struct MTH4D_tdstMatrix_ stTemp;
    struct MTH4D_tdstMatrix_* p_stResult;

    p_stResult = &_hTransform->stTransformMatrix;
    MTH4D_fn_vCopy3DTo4DVector(&stScale, _p_stScale);
    MAT_fn_vQuatToMatrix(&stRotation, _p_stQuat->xX, _p_stQuat->xY, _p_stQuat->xZ, _p_stQuat->xW);
    MTH4D_vScaleVector(&stTemp.stCol_0, &stRotation.stCol_0, &stScale);
    MTH4D_vScaleVector(&stTemp.stCol_1, &stRotation.stCol_1, &stScale);
    MTH4D_vScaleVector(&stTemp.stCol_2, &stRotation.stCol_2, &stScale);
    MTH4D_vMulTransposedMatrixMatrix(p_stResult, &stTemp, &stRotation);
    MTH4D_vSetVector(&p_stResult->stCol_3, 0.0f, 0.0f, 0.0f, 1.0f);
    _hTransform->eType = MAT_eTransform_ComplexRotationScale;
    MTH4D_vSetVector(&_hTransform->stScaleVector, _p_stQuat->xX, _p_stQuat->xY, _p_stQuat->xZ, _p_stQuat->xW);
}
