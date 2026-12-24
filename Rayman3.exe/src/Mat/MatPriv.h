#ifndef __MATPRIV_H__
#define __MATPRIV_H__

#include <math.h>
#include "MTH.h"
#include "MAT.h"

void MAT_fn_vQuatToMatrix(struct MTH4D_tdstMatrix_* _p_stMatrix, float _xX, float _xY, float _xZ, float _xW);
void MAT_fn_vRemoveScale(struct MAT_tdstTransformation_* _hDest, struct MAT_tdstTransformation_* _hSource);

#define MTH3D_M_xSqrVector( VectA)                                              \
                MTH_M_xAdd(                                                     \
                 MTH_M_xAdd(                                                    \
                        MTH_M_xSqr((VectA)->xX),                                \
            MTH_M_xSqr((VectA)->xY)                                             \
                           ),                                                   \
                MTH_M_xSqr((VectA)->xZ) )

__inline void MTH4D_vSetVector(struct MTH4D_tdstVector_ *_p_stDest, float _xX, float _xY, float _xZ, float _xW)
{
    _p_stDest->xX = _xX;
    _p_stDest->xY = _xY;
    _p_stDest->xZ = _xZ;
    _p_stDest->xW = _xW;
}

__inline float MTH4D_fn_xSqrVector(struct MTH4D_tdstVector_ *_p_stVector)
{
    return MTH3D_M_xSqrVector(_p_stVector);
}

__inline void MTH4D_vMulScalarVector(struct MTH4D_tdstVector_ *_p_stDest, float _xScalar, struct MTH4D_tdstVector_ *_p_stVector)
{
    MTH3D_M_vMulScalarVector(_p_stDest, _xScalar, _p_stVector);
    _p_stDest->xW = 1.0f;
}

__inline void MTH4D_vDivScalarVector(struct MTH4D_tdstVector_ *_p_stDest, struct MTH4D_tdstVector_ *_p_stVector, float _xScalar)
{
    MTH4D_vMulScalarVector(_p_stDest, MTH_M_xInv(_xScalar), _p_stVector);
}

__inline void MTH4D_vNegVector(struct MTH4D_tdstVector_ *_p_stDest, struct MTH4D_tdstVector_ *_p_stVector)
{
    _p_stDest->xX = MTH_M_xNeg(_p_stVector->xX);
    _p_stDest->xY = MTH_M_xNeg(_p_stVector->xY);
    _p_stDest->xZ = MTH_M_xNeg(_p_stVector->xZ);
    _p_stDest->xW = 1.0f;
}

__inline void MTH4D_vCopyVector(struct MTH4D_tdstVector_ *_p_stDest, struct MTH4D_tdstVector_ *_p_stVector)
{
    *_p_stDest = *_p_stVector;
}

__inline void MTH4D_vCopyMatrix(struct MTH4D_tdstMatrix_ *_p_stDest, struct MTH4D_tdstMatrix_ *_p_stSource)
{
    _p_stDest->stCol_0 = _p_stSource->stCol_0;
    _p_stDest->stCol_1 = _p_stSource->stCol_1;
    _p_stDest->stCol_2 = _p_stSource->stCol_2;
    _p_stDest->stCol_3 = _p_stSource->stCol_3;
}

__inline void MTH4D_fn_vMulMatrixVectorWithoutBuffer(struct MTH4D_tdstVector_ *_p_stDest, struct MTH4D_tdstMatrix_ *_p_stMatrix, struct MTH4D_tdstVector_ *_p_stVector)
{
    _p_stDest->xX = MTH_M_xAdd3(MTH_M_xMul(_p_stMatrix->stCol_0.xX, _p_stVector->xX), MTH_M_xMul(_p_stMatrix->stCol_1.xX, _p_stVector->xY), MTH_M_xMul(_p_stMatrix->stCol_2.xX, _p_stVector->xZ));
    _p_stDest->xY = MTH_M_xAdd3(MTH_M_xMul(_p_stMatrix->stCol_0.xY, _p_stVector->xX), MTH_M_xMul(_p_stMatrix->stCol_1.xY, _p_stVector->xY), MTH_M_xMul(_p_stMatrix->stCol_2.xY, _p_stVector->xZ));
    _p_stDest->xZ = MTH_M_xAdd3(MTH_M_xMul(_p_stMatrix->stCol_0.xZ, _p_stVector->xX), MTH_M_xMul(_p_stMatrix->stCol_1.xZ, _p_stVector->xY), MTH_M_xMul(_p_stMatrix->stCol_2.xZ, _p_stVector->xZ));
    _p_stDest->xW = 1.0f;
}

__inline void MTH4D_vMulMatrixVector(struct MTH4D_tdstVector_ *_p_stDest, struct MTH4D_tdstMatrix_ *_p_stMatrix, struct MTH4D_tdstVector_ *_p_stVector)
{
    if (_p_stDest == _p_stVector)
    {
        struct MTH4D_tdstVector_ stBuffer;

        stBuffer = *_p_stVector;
        MTH4D_fn_vMulMatrixVectorWithoutBuffer(_p_stDest, _p_stMatrix, &stBuffer);
    }
    else
        MTH4D_fn_vMulMatrixVectorWithoutBuffer(_p_stDest, _p_stMatrix, _p_stVector);
}

__inline void MTH4D_fn_vSpecializedMulMatrixMatrixWithoutBuffer(struct MTH4D_tdstMatrix_ *_p_stDest, struct MTH4D_tdstMatrix_ *_p_stA, struct MTH4D_tdstMatrix_ *_p_stB)
{
    _p_stDest->stCol_0.xX = MTH_M_xAdd3(MTH_M_xMul(_p_stA->stCol_0.xX, _p_stB->stCol_0.xX), MTH_M_xMul(_p_stA->stCol_1.xX, _p_stB->stCol_0.xY), MTH_M_xMul(_p_stA->stCol_2.xX, _p_stB->stCol_0.xZ));
    _p_stDest->stCol_0.xY = MTH_M_xAdd3(MTH_M_xMul(_p_stA->stCol_0.xY, _p_stB->stCol_0.xX), MTH_M_xMul(_p_stA->stCol_1.xY, _p_stB->stCol_0.xY), MTH_M_xMul(_p_stA->stCol_2.xY, _p_stB->stCol_0.xZ));
    _p_stDest->stCol_0.xZ = MTH_M_xAdd3(MTH_M_xMul(_p_stA->stCol_0.xZ, _p_stB->stCol_0.xX), MTH_M_xMul(_p_stA->stCol_1.xZ, _p_stB->stCol_0.xY), MTH_M_xMul(_p_stA->stCol_2.xZ, _p_stB->stCol_0.xZ));
    _p_stDest->stCol_0.xW = 0.0f;
    _p_stDest->stCol_1.xX = MTH_M_xAdd3(MTH_M_xMul(_p_stA->stCol_0.xX, _p_stB->stCol_1.xX), MTH_M_xMul(_p_stA->stCol_1.xX, _p_stB->stCol_1.xY), MTH_M_xMul(_p_stA->stCol_2.xX, _p_stB->stCol_1.xZ));
    _p_stDest->stCol_1.xY = MTH_M_xAdd3(MTH_M_xMul(_p_stA->stCol_0.xY, _p_stB->stCol_1.xX), MTH_M_xMul(_p_stA->stCol_1.xY, _p_stB->stCol_1.xY), MTH_M_xMul(_p_stA->stCol_2.xY, _p_stB->stCol_1.xZ));
    _p_stDest->stCol_1.xZ = MTH_M_xAdd3(MTH_M_xMul(_p_stA->stCol_0.xZ, _p_stB->stCol_1.xX), MTH_M_xMul(_p_stA->stCol_1.xZ, _p_stB->stCol_1.xY), MTH_M_xMul(_p_stA->stCol_2.xZ, _p_stB->stCol_1.xZ));
    _p_stDest->stCol_1.xW = 0.0f;
    _p_stDest->stCol_2.xX = MTH_M_xAdd3(MTH_M_xMul(_p_stA->stCol_0.xX, _p_stB->stCol_2.xX), MTH_M_xMul(_p_stA->stCol_1.xX, _p_stB->stCol_2.xY), MTH_M_xMul(_p_stA->stCol_2.xX, _p_stB->stCol_2.xZ));
    _p_stDest->stCol_2.xY = MTH_M_xAdd3(MTH_M_xMul(_p_stA->stCol_0.xY, _p_stB->stCol_2.xX), MTH_M_xMul(_p_stA->stCol_1.xY, _p_stB->stCol_2.xY), MTH_M_xMul(_p_stA->stCol_2.xY, _p_stB->stCol_2.xZ));
    _p_stDest->stCol_2.xZ = MTH_M_xAdd3(MTH_M_xMul(_p_stA->stCol_0.xZ, _p_stB->stCol_2.xX), MTH_M_xMul(_p_stA->stCol_1.xZ, _p_stB->stCol_2.xY), MTH_M_xMul(_p_stA->stCol_2.xZ, _p_stB->stCol_2.xZ));
    _p_stDest->stCol_2.xW = 0.0f;
    _p_stDest->stCol_3.xX = MTH_M_xAdd3(MTH_M_xMul(_p_stA->stCol_0.xX, _p_stB->stCol_3.xX), MTH_M_xMul(_p_stA->stCol_1.xX, _p_stB->stCol_3.xY), MTH_M_xMul(_p_stA->stCol_2.xX, _p_stB->stCol_3.xZ));
    _p_stDest->stCol_3.xY = MTH_M_xAdd3(MTH_M_xMul(_p_stA->stCol_0.xY, _p_stB->stCol_3.xX), MTH_M_xMul(_p_stA->stCol_1.xY, _p_stB->stCol_3.xY), MTH_M_xMul(_p_stA->stCol_2.xY, _p_stB->stCol_3.xZ));
    _p_stDest->stCol_3.xZ = MTH_M_xAdd3(MTH_M_xMul(_p_stA->stCol_0.xZ, _p_stB->stCol_3.xX), MTH_M_xMul(_p_stA->stCol_1.xZ, _p_stB->stCol_3.xY), MTH_M_xMul(_p_stA->stCol_2.xZ, _p_stB->stCol_3.xZ));
    _p_stDest->stCol_3.xX += _p_stA->stCol_3.xX;
    _p_stDest->stCol_3.xY += _p_stA->stCol_3.xY;
    _p_stDest->stCol_3.xZ += _p_stA->stCol_3.xZ;
    _p_stDest->stCol_3.xW = 1.0f;
}

__inline void MTH4D_vMulMatrixMatrix(struct MTH4D_tdstMatrix_ *_p_stDest, struct MTH4D_tdstMatrix_ *_p_stA, struct MTH4D_tdstMatrix_ *_p_stB)
{
    if (_p_stDest == _p_stA || _p_stDest == _p_stB)
    {
        struct MTH4D_tdstMatrix_ stBuffer;

        MTH4D_fn_vSpecializedMulMatrixMatrixWithoutBuffer(&stBuffer, _p_stA, _p_stB);
        MTH4D_vCopyMatrix(_p_stDest, &stBuffer);
    }
    else
        MTH4D_fn_vSpecializedMulMatrixMatrixWithoutBuffer(_p_stDest, _p_stA, _p_stB);
}

__inline void MTH4D_vMulMatrixMatrixWithBuffer(struct MTH4D_tdstMatrix_ *_p_stDest, struct MTH4D_tdstMatrix_ *_p_stA, struct MTH4D_tdstMatrix_ *_p_stB)
{
    struct MTH4D_tdstMatrix_ stBuffer;

    MTH4D_fn_vSpecializedMulMatrixMatrixWithoutBuffer(&stBuffer, _p_stA, _p_stB);
    MTH4D_vCopyMatrix(_p_stDest, &stBuffer);
}

__inline void MTH4D_fn_vInvertRotationMatrix2(struct MTH4D_tdstMatrix_ *_p_stDest, struct MTH4D_tdstMatrix_ *_p_stA)
{
    _p_stDest->stCol_0.xX = _p_stA->stCol_0.xX;
    _p_stDest->stCol_0.xY = _p_stA->stCol_1.xX;
    _p_stDest->stCol_0.xZ = _p_stA->stCol_2.xX;
    _p_stDest->stCol_0.xW = _p_stA->stCol_0.xW;
    _p_stDest->stCol_1.xX = _p_stA->stCol_0.xY;
    _p_stDest->stCol_1.xY = _p_stA->stCol_1.xY;
    _p_stDest->stCol_1.xZ = _p_stA->stCol_2.xY;
    _p_stDest->stCol_1.xW = _p_stA->stCol_1.xW;
    _p_stDest->stCol_2.xX = _p_stA->stCol_0.xZ;
    _p_stDest->stCol_2.xY = _p_stA->stCol_1.xZ;
    _p_stDest->stCol_2.xZ = _p_stA->stCol_2.xZ;
    _p_stDest->stCol_2.xW = _p_stA->stCol_2.xW;
    _p_stDest->stCol_3.xX = _p_stA->stCol_3.xX;
    _p_stDest->stCol_3.xY = _p_stA->stCol_3.xY;
    _p_stDest->stCol_3.xZ = _p_stA->stCol_3.xZ;
    _p_stDest->stCol_3.xW = _p_stA->stCol_3.xW;
}

__inline void MTH4D_vTransposeRotationMatrix(struct MTH4D_tdstMatrix_ *_p_stMatrix)
{
    float xTemp;

    xTemp = _p_stMatrix->stCol_0.xY; _p_stMatrix->stCol_0.xY = _p_stMatrix->stCol_1.xX; _p_stMatrix->stCol_1.xX = xTemp;
    xTemp = _p_stMatrix->stCol_0.xZ; _p_stMatrix->stCol_0.xZ = _p_stMatrix->stCol_2.xX; _p_stMatrix->stCol_2.xX = xTemp;
    xTemp = _p_stMatrix->stCol_1.xZ; _p_stMatrix->stCol_1.xZ = _p_stMatrix->stCol_2.xY; _p_stMatrix->stCol_2.xY = xTemp;
}

__inline void MTH4D_vInvertRotationMatrix(struct MTH4D_tdstMatrix_ *_p_stDest, struct MTH4D_tdstMatrix_ *_p_stA)
{
    if (_p_stDest == _p_stA)
        MTH4D_vTransposeRotationMatrix(_p_stA);
    else
        MTH4D_fn_vInvertRotationMatrix2(_p_stDest, _p_stA);
}

__inline void MTH4D_vMulScalarVector3D(struct MTH3D_tdstVector_* _p_stDest, float _xScalar, struct MTH4D_tdstVector_* _p_stVector)
{
    MTH3D_M_vMulScalarVector(_p_stDest, _xScalar, _p_stVector);
}

__inline float MAT_xComponent(float _xValue) { return _xValue; }

__inline void MAT_vQuatToMatrix(struct MTH4D_tdstMatrix_* _p_stMatrix, struct MTH4D_tdstVector_* _p_stQuat)
{
    MAT_fn_vQuatToMatrix(_p_stMatrix, MAT_xComponent(_p_stQuat->xX), MAT_xComponent(_p_stQuat->xY), MAT_xComponent(_p_stQuat->xZ), MAT_xComponent(_p_stQuat->xW));
}

__inline void MAT_vSetIdentityRotation(struct MAT_tdstTransformation_* _hTransform)
{
    MTH4D_vSetVector(&_hTransform->stTransformMatrix.stCol_0, 1.0f, 0.0f, 0.0f, 0.0f);
    MTH4D_vSetVector(&_hTransform->stTransformMatrix.stCol_1, 0.0f, 1.0f, 0.0f, 0.0f);
    MTH4D_vSetVector(&_hTransform->stTransformMatrix.stCol_2, 0.0f, 0.0f, 1.0f, 0.0f);
}

__inline void MTH4D_fn_vCopy3DTo4DVector(struct MTH4D_tdstVector_* _p_stDest, struct MTH3D_tdstVector_* _p_stVector)
{
    MTH3D_M_vCopyVector(_p_stDest, _p_stVector);
    _p_stDest->xW = 1.0f;
}

#define MTH4D_vCopyRotationMatrix(_p_stDest, _p_stSource) { \
    (_p_stDest)->stCol_0 = (_p_stSource)->stCol_0; \
    (_p_stDest)->stCol_1 = (_p_stSource)->stCol_1; \
    (_p_stDest)->stCol_2 = (_p_stSource)->stCol_2; }

#endif
