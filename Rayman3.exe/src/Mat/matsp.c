#include <stddef.h>
#include "AI.h"
#include "MTH.h"
#include "MAT.h"
#include "GAM.h"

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
void FUN_00588d80(struct MTH4D_tdstVector_ *VectDest, struct MTH4D_tdstMatrix_ *MatA, struct MTH4D_tdstVector_ *VectA);
void FUN_00589020(struct MTH4D_tdstMatrix_ *Mat);

#define MTH4D_M_vResetW(Mat) \
    { \
        (Mat)->stCol_0.xW = (Mat)->stCol_1.xW = (Mat)->stCol_2.xW = 0.0f; \
    }
void FUN_00588de0(struct MTH4D_tdstMatrix_ *MatDest, struct MTH4D_tdstMatrix_ *MatA);
void FUN_0058b360(struct MTH4D_tdstMatrix_ *_p_stMatrix, float *_xX, float *_xY, float *_xZ, float *_xW);
void FUN_0058ba40(struct MAT_tdstTransformation_ *_hDest, struct MAT_tdstTransformation_ *_hSource);
void FUN_00589020(struct MTH4D_tdstMatrix_ *Mat);
void FUN_0058d3c0(struct MTH4D_tdstMatrix_ *MatDest, struct MTH4D_tdstMatrix_ *MatA);
__inline void MTH4D_M_vInvertRotationMatrix(struct MTH4D_tdstMatrix_ *MatDest, struct MTH4D_tdstMatrix_ *MatA)
{
    if (MatDest == MatA)
        FUN_00589020(MatA);
    else
        FUN_0058d3c0(MatDest, MatA);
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

void FUN_00588d80(struct MTH4D_tdstVector_ *VectDest, struct MTH4D_tdstMatrix_ *MatA, struct MTH4D_tdstVector_ *VectA);
__inline void MTH4D_M_vMulMatrixVector4NoInline(struct MTH4D_tdstVector_ *VectDest, struct MTH4D_tdstMatrix_ *MatA, struct MTH4D_tdstVector_ *VectA)
{
    struct MTH4D_tdstVector_ Vtmp;

    Vtmp = *VectA;
    FUN_00588d80(VectDest, MatA, &Vtmp);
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

void FUN_00588d50(struct MTH4D_tdstVector_ *VectDest, float Coef, struct MTH4D_tdstVector_ *VectA);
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

            FUN_0058ba40(_hDest, _hSource);
            p_stMatrix = &_hDest->stTransformMatrix;
            FUN_0058b360(p_stMatrix, &xQX, &xQY, &xQZ, &xQW);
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

void FUN_00588d80(struct MTH4D_tdstVector_ *VectDest, struct MTH4D_tdstMatrix_ *MatA, struct MTH4D_tdstVector_ *VectA)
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
