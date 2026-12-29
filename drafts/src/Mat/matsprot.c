#include <math.h>
#include "ERM.h"
#include "MatPriv.h"
#include "MTH.h"

unsigned char g_ucMATModuleId = C_ucModuleNotInitialized;

#define MTH3D_M_vSetIdentityMatrix(MatDest)                                     \
        {   (MatDest)->stCol_0.xX = MTH_C_ONE;                                  \
            (MatDest)->stCol_0.xY = MTH_C_ZERO;                                 \
            (MatDest)->stCol_0.xZ = MTH_C_ZERO;                                 \
            (MatDest)->stCol_1.xX = MTH_C_ZERO;                                 \
            (MatDest)->stCol_1.xY = MTH_C_ONE;                                  \
            (MatDest)->stCol_1.xZ = MTH_C_ZERO;                                 \
            (MatDest)->stCol_2.xX = MTH_C_ZERO;                                 \
            (MatDest)->stCol_2.xY = MTH_C_ZERO;                                 \
            (MatDest)->stCol_2.xZ = MTH_C_ONE; }

__inline unsigned char MAT_bIsScaled(struct MAT_tdstTransformation_* _hTransform)
{
    return (unsigned char)(_hTransform->eType == MAT_eTransform_Scale || _hTransform->eType == MAT_eTransform_Zoom || _hTransform->eType == MAT_eTransform_RotationScale || _hTransform->eType == MAT_eTransform_RotationZoom || _hTransform->eType == MAT_eTransform_ComplexRotationScale);
}

__inline void MTH4D_vCrossProductVector(struct MTH4D_tdstVector_ *_p_stDest, struct MTH4D_tdstVector_ *_p_stA, struct MTH4D_tdstVector_ *_p_stB)
{
    _p_stDest->xX = MTH_M_xMulSubMul(_p_stA->xY, _p_stB->xZ, _p_stA->xZ, _p_stB->xY);
    _p_stDest->xY = MTH_M_xMulSubMul(_p_stA->xZ, _p_stB->xX, _p_stA->xX, _p_stB->xZ);
    _p_stDest->xZ = MTH_M_xMulSubMul(_p_stA->xX, _p_stB->xY, _p_stA->xY, _p_stB->xX);
    _p_stDest->xW = 1.0f;
}
__inline float MTH4D_fn_xNorm(struct MTH4D_tdstVector_ *_p_stVector)
{
    return MTH_M_xSqrt(MTH4D_fn_xSqrVector(_p_stVector));
}
__inline void MTH4D_vMulScalarVector3(struct MTH4D_tdstVector_ *_p_stDest, float _xScalar, struct MTH4D_tdstVector_ *_p_stVector)
{
    MTH3D_M_vMulScalarVector(_p_stDest, _xScalar, _p_stVector);
    _p_stDest->xW = 1.0f;
}
__inline void MTH4D_vNormalizeVector(struct MTH4D_tdstVector_ *_p_stVector)
{
    MTH4D_vMulScalarVector3(_p_stVector, 1.0f / MTH4D_fn_xNorm(_p_stVector), _p_stVector);
}
__inline void MAT_vSetUnitScale(struct MAT_tdstTransformation_* _hTransform)
{
    _hTransform->stScaleVector.xX = 1.0f;
    _hTransform->stScaleVector.xY = 1.0f;
    _hTransform->stScaleVector.xZ = 1.0f;
    _hTransform->stScaleVector.xW = 1.0f;
}
void MAT_fn_vNormalize(struct MAT_tdstTransformation_* _hTransform)
{
    struct MTH4D_tdstMatrix_ TmpMat;
    struct MTH4D_tdstMatrix_* p_stMatrix;

    switch (_hTransform->eType)
    {
    case MAT_eTransform_Uninitialized:
    case MAT_eTransform_Identity:
    case MAT_eTransform_Translation:
        break;
    case MAT_eTransform_Zoom:
    case MAT_eTransform_Scale:
        _hTransform->eType = MAT_eTransform_Translation;
        MAT_vSetIdentityRotation(_hTransform);
        MAT_vSetUnitScale(_hTransform);
        break;
    case MAT_eTransform_RotationZoom:
    case MAT_eTransform_RotationScale:
        MAT_fn_vRemoveScale(_hTransform, _hTransform);
    case MAT_eTransform_Rotation:
        p_stMatrix = &_hTransform->stTransformMatrix;
        MTH4D_vCrossProductVector(&p_stMatrix->stCol_1, &p_stMatrix->stCol_2, &p_stMatrix->stCol_0);
        MTH4D_vNormalizeVector(&p_stMatrix->stCol_0);
        MTH4D_vNormalizeVector(&p_stMatrix->stCol_1);
        MTH4D_vCrossProductVector(&p_stMatrix->stCol_2, &p_stMatrix->stCol_0, &p_stMatrix->stCol_1);
        p_stMatrix->stCol_0.xW = p_stMatrix->stCol_1.xW = p_stMatrix->stCol_2.xW = 0.0f;
        break;
    case MAT_eTransform_ComplexRotationScale:
        p_stMatrix = &_hTransform->stTransformMatrix;
        MAT_vQuatToMatrix(&TmpMat, &_hTransform->stScaleVector);
        MTH4D_vCopyVector(&TmpMat.stCol_3, &p_stMatrix->stCol_3);
        MTH4D_vCopyVector(&p_stMatrix->stCol_0, &TmpMat.stCol_0);
        MTH4D_vCopyVector(&p_stMatrix->stCol_1, &TmpMat.stCol_1);
        MTH4D_vCopyVector(&p_stMatrix->stCol_2, &TmpMat.stCol_2);
        MTH4D_vCopyVector(&p_stMatrix->stCol_3, &TmpMat.stCol_3);
        MTH4D_vCrossProductVector(&p_stMatrix->stCol_1, &p_stMatrix->stCol_2, &p_stMatrix->stCol_0);
        MTH4D_vNormalizeVector(&p_stMatrix->stCol_0);
        MTH4D_vNormalizeVector(&p_stMatrix->stCol_1);
        MTH4D_vCrossProductVector(&p_stMatrix->stCol_2, &p_stMatrix->stCol_0, &p_stMatrix->stCol_1);
        p_stMatrix->stCol_0.xW = p_stMatrix->stCol_1.xW = p_stMatrix->stCol_2.xW = 0.0f;
        MAT_vSetUnitScale(_hTransform);
        _hTransform->eType = MAT_eTransform_Rotation;
        break;
    }
}

void MAT_fn_vInvertRotation(struct MAT_tdstTransformation_* _hDest, struct MAT_tdstTransformation_* _hSource)
{
    struct MTH4D_tdstVector_* p_stVec;
    struct MTH4D_tdstMatrix_* p_stTranspMatrix;

    switch (_hSource->eType)
    {
    case MAT_eTransform_Uninitialized:
        break;
    case MAT_eTransform_Identity:
        if (_hDest != _hSource)
            MAT_fn_vSetIdentity(_hDest);
        break;
    case MAT_eTransform_Translation:
        if (_hDest == _hSource)
        {
            MTH4D_vNegVector(&_hDest->stTransformMatrix.stCol_3, &_hSource->stTransformMatrix.stCol_3);
            break;
        }
    case MAT_eTransform_Zoom:
    case MAT_eTransform_Scale:
        _hDest->eType = MAT_eTransform_Translation;
        MAT_vSetIdentityRotation(_hDest);
        MTH4D_vSetVector(&_hDest->stScaleVector, 1.0f, 1.0f, 1.0f, 1.0f);
        MTH4D_vNegVector(&_hDest->stTransformMatrix.stCol_3, &_hSource->stTransformMatrix.stCol_3);
        break;
    case MAT_eTransform_RotationZoom:
    case MAT_eTransform_RotationScale:
        MAT_fn_vRemoveScale(_hDest, _hSource);
        _hSource = _hDest;
    case MAT_eTransform_Rotation:
        p_stTranspMatrix = &_hDest->stTransformMatrix;
        p_stVec = &_hDest->stTransformMatrix.stCol_3;
        _hDest->eType = MAT_eTransform_Rotation;
        MTH4D_vInvertRotationMatrix(p_stTranspMatrix, &_hSource->stTransformMatrix);
        MTH4D_vNegVector(p_stVec, &_hSource->stTransformMatrix.stCol_3);
        MTH4D_vMulMatrixVector(p_stVec, p_stTranspMatrix, p_stVec);
        MTH4D_vSetVector(&_hDest->stScaleVector, 1.0f, 1.0f, 1.0f, 1.0f);
        break;
    case MAT_eTransform_ComplexRotationScale:
        Erm_fn_v_UpdateLastError(4, g_ucMATModuleId, C_ucErmDefaultChannel, 5, C_lErmNoDebugData, C_ucErmOpenInfoWindow, 0xFF, 0);
        Erm_M_ClearLastError(C_ucErmDefaultChannel);
        if (_hDest != _hSource)
            MAT_fn_vSetIdentity(_hDest);
        break;
    }
}

void MAT_fn_vRotateAroundAxis(struct MAT_tdstTransformation_* _hTransform, struct MTH3D_tdstVector_* _p_stAxisVector, float _xAngle)
{
    struct MTH4D_tdstMatrix_ stMatrix;
    float xSinAngle;
    float xCosAngle;
    struct MTH3D_tdstVector_ stQuat;
    float xScale;

    _xAngle = 0.5f * _xAngle;
    xCosAngle = (float)cos(_xAngle);
    xSinAngle = (float)sin(_xAngle);
    MTH3D_M_vMulScalarVector(&stQuat, xSinAngle, _p_stAxisVector);

    switch (_hTransform->eType)
    {
    case MAT_eTransform_Identity:
        _hTransform->eType = MAT_eTransform_Rotation;
        MAT_fn_vQuatToMatrix(&_hTransform->stTransformMatrix, stQuat.xX, stQuat.xY, stQuat.xZ, xCosAngle);
        break;
    case MAT_eTransform_Translation:
        _hTransform->eType = MAT_eTransform_Rotation;
        MAT_fn_vQuatToMatrix(&_hTransform->stTransformMatrix, stQuat.xX, stQuat.xY, stQuat.xZ, xCosAngle);
        MTH4D_vMulMatrixVector(&_hTransform->stTransformMatrix.stCol_3, &_hTransform->stTransformMatrix, &_hTransform->stTransformMatrix.stCol_3);
        break;
    case MAT_eTransform_Zoom:
        xScale = _hTransform->stScaleVector.xX;
        _hTransform->eType = MAT_eTransform_RotationZoom;
        MAT_fn_vQuatToMatrix(&stMatrix, stQuat.xX, stQuat.xY, stQuat.xZ, xCosAngle);
        MTH4D_vMulScalarVector(&_hTransform->stTransformMatrix.stCol_0, xScale, &stMatrix.stCol_0);
        MTH4D_vMulScalarVector(&_hTransform->stTransformMatrix.stCol_1, xScale, &stMatrix.stCol_1);
        MTH4D_vMulScalarVector(&_hTransform->stTransformMatrix.stCol_2, xScale, &stMatrix.stCol_2);
        MTH4D_vMulMatrixVector(&_hTransform->stTransformMatrix.stCol_3, &_hTransform->stTransformMatrix, &_hTransform->stTransformMatrix.stCol_3);
        break;
    case MAT_eTransform_Scale:
        _hTransform->eType = MAT_eTransform_RotationScale;
        MAT_fn_vQuatToMatrix(&stMatrix, stQuat.xX, stQuat.xY, stQuat.xZ, xCosAngle);
        MTH4D_vMulScalarVector(&_hTransform->stTransformMatrix.stCol_0, _hTransform->stScaleVector.xX, &stMatrix.stCol_0);
        MTH4D_vMulScalarVector(&_hTransform->stTransformMatrix.stCol_1, _hTransform->stScaleVector.xY, &stMatrix.stCol_1);
        MTH4D_vMulScalarVector(&_hTransform->stTransformMatrix.stCol_2, _hTransform->stScaleVector.xZ, &stMatrix.stCol_2);
        MTH4D_vMulMatrixVector(&_hTransform->stTransformMatrix.stCol_3, &_hTransform->stTransformMatrix, &_hTransform->stTransformMatrix.stCol_3);
        break;
    case MAT_eTransform_RotationScale:
        {
            struct MTH3D_tdstVector_ stScale;

            stScale = *(struct MTH3D_tdstVector_*)&_hTransform->stScaleVector;
            MAT_fn_vRemoveScale(_hTransform, _hTransform);
            MAT_fn_vQuatToMatrix(&stMatrix, stQuat.xX, stQuat.xY, stQuat.xZ, xCosAngle);
            MTH4D_vMulMatrixMatrix(&_hTransform->stTransformMatrix, &_hTransform->stTransformMatrix, &stMatrix);
            MAT_fn_vScale(_hTransform, &stScale);
        }
        break;
    case MAT_eTransform_Rotation:
    case MAT_eTransform_RotationZoom:
    case MAT_eTransform_ComplexRotationScale:
        MAT_fn_vQuatToMatrix(&stMatrix, stQuat.xX, stQuat.xY, stQuat.xZ, xCosAngle);
        MTH4D_vMulMatrixMatrix(&_hTransform->stTransformMatrix, &_hTransform->stTransformMatrix, &stMatrix);
        break;
    }
}

void MAT_fn_vRotateAroundAxisNoTranslation(struct MAT_tdstTransformation_* _hTransform, struct MTH3D_tdstVector_* _p_stAxisVector, float _xAngle)
{
    struct MTH4D_tdstMatrix_ stMatrix;
    float xSinAngle;
    float xCosAngle;
    struct MTH3D_tdstVector_ stQuat;
    float xScale;

    _xAngle = 0.5f * _xAngle;
    xCosAngle = (float)cos(_xAngle);
    xSinAngle = (float)sin(_xAngle);
    MTH3D_M_vMulScalarVector(&stQuat, xSinAngle, _p_stAxisVector);

    switch (_hTransform->eType)
    {
    case MAT_eTransform_Identity:
    case MAT_eTransform_Translation:
        _hTransform->eType = MAT_eTransform_Rotation;
        {
            struct MTH4D_tdstVector_ stTranslation;

            stTranslation = _hTransform->stTransformMatrix.stCol_3;
            MAT_fn_vQuatToMatrix(&_hTransform->stTransformMatrix, stQuat.xX, stQuat.xY, stQuat.xZ, xCosAngle);
            _hTransform->stTransformMatrix.stCol_3 = stTranslation;
        }
        break;
    case MAT_eTransform_Zoom:
        xScale = _hTransform->stScaleVector.xX;
        _hTransform->eType = MAT_eTransform_RotationZoom;
        MAT_fn_vQuatToMatrix(&stMatrix, stQuat.xX, stQuat.xY, stQuat.xZ, xCosAngle);
        MTH4D_vMulScalarVector(&_hTransform->stTransformMatrix.stCol_0, xScale, &stMatrix.stCol_0);
        MTH4D_vMulScalarVector(&_hTransform->stTransformMatrix.stCol_1, xScale, &stMatrix.stCol_1);
        MTH4D_vMulScalarVector(&_hTransform->stTransformMatrix.stCol_2, xScale, &stMatrix.stCol_2);
        break;
    case MAT_eTransform_Scale:
        _hTransform->eType = MAT_eTransform_RotationScale;
        MAT_fn_vQuatToMatrix(&stMatrix, stQuat.xX, stQuat.xY, stQuat.xZ, xCosAngle);
        MTH4D_vMulScalarVector(&_hTransform->stTransformMatrix.stCol_0, _hTransform->stScaleVector.xX, &stMatrix.stCol_0);
        MTH4D_vMulScalarVector(&_hTransform->stTransformMatrix.stCol_1, _hTransform->stScaleVector.xY, &stMatrix.stCol_1);
        MTH4D_vMulScalarVector(&_hTransform->stTransformMatrix.stCol_2, _hTransform->stScaleVector.xZ, &stMatrix.stCol_2);
        break;
    case MAT_eTransform_RotationScale:
        {
            struct MTH3D_tdstVector_ stScale;

            stScale = *(struct MTH3D_tdstVector_*)&_hTransform->stScaleVector;
            MAT_fn_vRemoveScale(_hTransform, _hTransform);
            MAT_fn_vQuatToMatrix(&stMatrix, stQuat.xX, stQuat.xY, stQuat.xZ, xCosAngle);
            MTH4D_vMulMatrixMatrix(&_hTransform->stTransformMatrix, &_hTransform->stTransformMatrix, &stMatrix);
            MAT_fn_vScale(_hTransform, &stScale);
        }
        break;
    case MAT_eTransform_Rotation:
    case MAT_eTransform_RotationZoom:
    case MAT_eTransform_ComplexRotationScale:
        {
            struct MTH4D_tdstVector_ stTranslation;

            stTranslation = _hTransform->stTransformMatrix.stCol_3;
            MAT_fn_vQuatToMatrix(&stMatrix, stQuat.xX, stQuat.xY, stQuat.xZ, xCosAngle);
            MTH4D_vMulMatrixMatrix(&_hTransform->stTransformMatrix, &_hTransform->stTransformMatrix, &stMatrix);
            _hTransform->stTransformMatrix.stCol_3 = stTranslation;
        }
        break;
    }
}

void MAT_fn_vSetXRotation(struct MAT_tdstTransformation_* _hTransform, float _xXAngle)
{
    float xSin = (float)sin(_xXAngle);
    float xCos = (float)cos(_xXAngle);

    _hTransform->eType = MAT_eTransform_Rotation;
    MTH4D_vSetVector(&_hTransform->stTransformMatrix.stCol_0, 1.0f, 0.0f, 0.0f, 0.0f);
    MTH4D_vSetVector(&_hTransform->stTransformMatrix.stCol_1, 0.0f, xCos, xSin, 0.0f);
    MTH4D_vSetVector(&_hTransform->stTransformMatrix.stCol_2, 0.0f, MTH_M_xNeg(xSin), xCos, 0.0f);
    MTH4D_vSetVector(&_hTransform->stTransformMatrix.stCol_3, 0.0f, 0.0f, 0.0f, 1.0f);
    MTH4D_vSetVector(&_hTransform->stScaleVector, 1.0f, 1.0f, 1.0f, 1.0f);
}

void MAT_fn_vSetZRotation(struct MAT_tdstTransformation_* _hTransform, float _xXAngle)
{
    float xSin = (float)sin(_xXAngle);
    float xCos = (float)cos(_xXAngle);

    _hTransform->eType = MAT_eTransform_Rotation;
    MTH4D_vSetVector(&_hTransform->stTransformMatrix.stCol_0, xCos, xSin, 0.0f, 0.0f);
    MTH4D_vSetVector(&_hTransform->stTransformMatrix.stCol_1, MTH_M_xNeg(xSin), xCos, 0.0f, 0.0f);
    MTH4D_vSetVector(&_hTransform->stTransformMatrix.stCol_2, 0.0f, 0.0f, 1.0f, 0.0f);
    MTH4D_vSetVector(&_hTransform->stTransformMatrix.stCol_3, 0.0f, 0.0f, 0.0f, 1.0f);
    MTH4D_vSetVector(&_hTransform->stScaleVector, 1.0f, 1.0f, 1.0f, 1.0f);
}

void MAT_fn_vGetRotationMatrix(struct MAT_tdstTransformation_* _hTransform, struct MTH3D_tdstMatrix_* _p_stRotationMatrix)
{
    struct MTH4D_tdstMatrix_ TmpMat;

    switch (_hTransform->eType)
    {
    case MAT_eTransform_Identity:
    case MAT_eTransform_Translation:
    case MAT_eTransform_Zoom:
    case MAT_eTransform_Scale:
        MTH3D_M_vSetIdentityMatrix(_p_stRotationMatrix);
        break;
    case MAT_eTransform_Rotation:
        MTH3D_M_vCopyVector(&_p_stRotationMatrix->stCol_0, &_hTransform->stTransformMatrix.stCol_0);
        MTH3D_M_vCopyVector(&_p_stRotationMatrix->stCol_1, &_hTransform->stTransformMatrix.stCol_1);
        MTH3D_M_vCopyVector(&_p_stRotationMatrix->stCol_2, &_hTransform->stTransformMatrix.stCol_2);
        break;
    case MAT_eTransform_RotationZoom:
    case MAT_eTransform_RotationScale:
        MTH4D_vMulScalarVector3D(&_p_stRotationMatrix->stCol_0, 1.0f / _hTransform->stScaleVector.xX, &_hTransform->stTransformMatrix.stCol_0);
        MTH3D_M_vDivScalarVector(&_p_stRotationMatrix->stCol_1, &_hTransform->stTransformMatrix.stCol_1, _hTransform->stScaleVector.xY);
        MTH3D_M_vDivScalarVector(&_p_stRotationMatrix->stCol_2, &_hTransform->stTransformMatrix.stCol_2, _hTransform->stScaleVector.xZ);
        break;
    case MAT_eTransform_ComplexRotationScale:
        MAT_vQuatToMatrix(&TmpMat, &_hTransform->stScaleVector);
        MTH3D_M_vCopyVector(&_p_stRotationMatrix->stCol_0, &TmpMat.stCol_0);
        MTH3D_M_vCopyVector(&_p_stRotationMatrix->stCol_1, &TmpMat.stCol_1);
        MTH3D_M_vCopyVector(&_p_stRotationMatrix->stCol_2, &TmpMat.stCol_2);
        break;
    }
}

void MAT_fn_vGetRotationVectors(struct MAT_tdstTransformation_* _hTransform, struct MTH3D_tdstVector_* _p_stVecI, struct MTH3D_tdstVector_* _p_stVecJ, struct MTH3D_tdstVector_* _p_stVecK)
{
    struct MTH4D_tdstMatrix_ TmpMat;

    switch (_hTransform->eType)
    {
    case MAT_eTransform_Identity:
    case MAT_eTransform_Translation:
    case MAT_eTransform_Zoom:
    case MAT_eTransform_Scale:
        MTH3D_M_vSetVectorElements(_p_stVecI, 1.0f, 0.0f, 0.0f);
        MTH3D_M_vSetVectorElements(_p_stVecJ, 0.0f, 1.0f, 0.0f);
        MTH3D_M_vSetVectorElements(_p_stVecK, 0.0f, 0.0f, 1.0f);
        break;
    case MAT_eTransform_Rotation:
        MTH3D_M_vCopyVector(_p_stVecI, &_hTransform->stTransformMatrix.stCol_0);
        MTH3D_M_vCopyVector(_p_stVecJ, &_hTransform->stTransformMatrix.stCol_1);
        MTH3D_M_vCopyVector(_p_stVecK, &_hTransform->stTransformMatrix.stCol_2);
        break;
    case MAT_eTransform_RotationZoom:
    case MAT_eTransform_RotationScale:
        MTH4D_vMulScalarVector3D(_p_stVecI, 1.0f / _hTransform->stScaleVector.xX, &_hTransform->stTransformMatrix.stCol_0);
        MTH3D_M_vDivScalarVector(_p_stVecJ, &_hTransform->stTransformMatrix.stCol_1, _hTransform->stScaleVector.xY);
        MTH3D_M_vDivScalarVector(_p_stVecK, &_hTransform->stTransformMatrix.stCol_2, _hTransform->stScaleVector.xZ);
        break;
    case MAT_eTransform_ComplexRotationScale:
        MAT_vQuatToMatrix(&TmpMat, &_hTransform->stScaleVector);
        MTH3D_M_vCopyVector(_p_stVecI, &TmpMat.stCol_0);
        MTH3D_M_vCopyVector(_p_stVecJ, &TmpMat.stCol_1);
        MTH3D_M_vCopyVector(_p_stVecK, &TmpMat.stCol_2);
        break;
    }
}

void MAT_fn_vGetRotationVectorBaseI(struct MAT_tdstTransformation_* _hTransform, struct MTH3D_tdstVector_* _p_stVecI)
{
    float xInv;

    switch (_hTransform->eType)
    {
    case MAT_eTransform_Identity:
    case MAT_eTransform_Translation:
    case MAT_eTransform_Zoom:
    case MAT_eTransform_Scale:
        _p_stVecI->xX = 1.0f;
        _p_stVecI->xY = 0.0f;
        _p_stVecI->xZ = 0.0f;
        break;
    case MAT_eTransform_Rotation:
        MTH3D_M_vCopyVector(_p_stVecI, &_hTransform->stTransformMatrix.stCol_0);
        break;
    case MAT_eTransform_RotationZoom:
    case MAT_eTransform_RotationScale:
        xInv = _hTransform->stScaleVector.xX;
        xInv = 1.0f / xInv;
        _p_stVecI->xX = MTH_M_xMul(xInv, _hTransform->stTransformMatrix.stCol_0.xX);
        _p_stVecI->xY = MTH_M_xMul(xInv, _hTransform->stTransformMatrix.stCol_0.xY);
        _p_stVecI->xZ = MTH_M_xMul(xInv, _hTransform->stTransformMatrix.stCol_0.xZ);
        break;
    case MAT_eTransform_ComplexRotationScale:
        Erm_fn_v_UpdateLastError(4, g_ucMATModuleId, C_ucErmDefaultChannel, 5, C_lErmNoDebugData, C_ucErmOpenInfoWindow, 0xFF, 0); Erm_M_ClearLastError(C_ucErmDefaultChannel);
        _p_stVecI->xX = 1.0f;
        _p_stVecI->xY = 0.0f;
        _p_stVecI->xZ = 0.0f;
        break;
    }
}

void MAT_fn_vGetRotationVectorBaseJ(struct MAT_tdstTransformation_* _hTransform, struct MTH3D_tdstVector_* _p_stVecJ)
{
    struct MTH4D_tdstMatrix_ TmpMat;
    float xInv;

    switch (_hTransform->eType)
    {
    case MAT_eTransform_Identity:
    case MAT_eTransform_Translation:
    case MAT_eTransform_Zoom:
    case MAT_eTransform_Scale:
        _p_stVecJ->xX = 0.0f;
        _p_stVecJ->xY = 1.0f;
        _p_stVecJ->xZ = 0.0f;
        break;
    case MAT_eTransform_Rotation:
        MTH3D_M_vCopyVector(_p_stVecJ, &_hTransform->stTransformMatrix.stCol_1);
        break;
    case MAT_eTransform_RotationZoom:
    case MAT_eTransform_RotationScale:
        xInv = _hTransform->stScaleVector.xY;
        xInv = 1.0f / xInv;
        _p_stVecJ->xX = MTH_M_xMul(xInv, _hTransform->stTransformMatrix.stCol_1.xX);
        _p_stVecJ->xY = MTH_M_xMul(xInv, _hTransform->stTransformMatrix.stCol_1.xY);
        _p_stVecJ->xZ = MTH_M_xMul(xInv, _hTransform->stTransformMatrix.stCol_1.xZ);
        break;
    case MAT_eTransform_ComplexRotationScale:
        MAT_fn_vQuatToMatrix(&TmpMat, MAT_xComponent(_hTransform->stScaleVector.xX), MAT_xComponent(_hTransform->stScaleVector.xY), MAT_xComponent(_hTransform->stScaleVector.xZ), MAT_xComponent(_hTransform->stScaleVector.xW));
        MTH3D_M_vCopyVector(_p_stVecJ, &TmpMat.stCol_1);
        break;
    }
}

void MAT_fn_vGetRotationVectorBaseK(struct MAT_tdstTransformation_* _hTransform, struct MTH3D_tdstVector_* _p_stVecK)
{
    float xInv;

    switch (_hTransform->eType)
    {
    case MAT_eTransform_Identity:
    case MAT_eTransform_Translation:
    case MAT_eTransform_Zoom:
    case MAT_eTransform_Scale:
        _p_stVecK->xX = 0.0f;
        _p_stVecK->xY = 0.0f;
        _p_stVecK->xZ = 1.0f;
        break;
    case MAT_eTransform_Rotation:
        MTH3D_M_vCopyVector(_p_stVecK, &_hTransform->stTransformMatrix.stCol_2);
        break;
    case MAT_eTransform_RotationZoom:
    case MAT_eTransform_RotationScale:
        xInv = _hTransform->stScaleVector.xZ;
        xInv = 1.0f / xInv;
        _p_stVecK->xX = MTH_M_xMul(xInv, _hTransform->stTransformMatrix.stCol_2.xX);
        _p_stVecK->xY = MTH_M_xMul(xInv, _hTransform->stTransformMatrix.stCol_2.xY);
        _p_stVecK->xZ = MTH_M_xMul(xInv, _hTransform->stTransformMatrix.stCol_2.xZ);
        break;
    case MAT_eTransform_ComplexRotationScale:
        Erm_fn_v_UpdateLastError(4, g_ucMATModuleId, C_ucErmDefaultChannel, 5, C_lErmNoDebugData, C_ucErmOpenInfoWindow, 0xFF, 0); Erm_M_ClearLastError(C_ucErmDefaultChannel);
        _p_stVecK->xX = 0.0f;
        _p_stVecK->xY = 0.0f;
        _p_stVecK->xZ = 1.0f;
        break;
    }
}

void MAT_fn_vSetRotationMatrix(struct MAT_tdstTransformation_* _hTransform, struct MTH3D_tdstMatrix_* _p_stRotationMatrix)
{
    struct MTH4D_tdstMatrix_ TmpMat;
    struct MTH4D_tdstMatrix_* p_stMatrix;
    float xZoom;
    float xQX, xQY, xQZ, xQW;

    switch (_hTransform->eType)
    {
    case MAT_eTransform_Identity:
    case MAT_eTransform_Translation:
        _hTransform->eType = MAT_eTransform_Rotation;
    case MAT_eTransform_Rotation:
        MTH4D_fn_vCopy3DTo4DVector(&_hTransform->stTransformMatrix.stCol_0, &_p_stRotationMatrix->stCol_0);
        MTH4D_fn_vCopy3DTo4DVector(&_hTransform->stTransformMatrix.stCol_1, &_p_stRotationMatrix->stCol_1);
        MTH4D_fn_vCopy3DTo4DVector(&_hTransform->stTransformMatrix.stCol_2, &_p_stRotationMatrix->stCol_2);
        _hTransform->stTransformMatrix.stCol_0.xW = 0.0f;
        _hTransform->stTransformMatrix.stCol_1.xW = 0.0f;
        _hTransform->stTransformMatrix.stCol_2.xW = 0.0f;
        break;
    case MAT_eTransform_Zoom:
        _hTransform->eType = MAT_eTransform_RotationZoom;
    case MAT_eTransform_RotationZoom:
        xZoom = _hTransform->stScaleVector.xX;
        MTH3D_M_vMulScalarVector(&_hTransform->stTransformMatrix.stCol_0, xZoom, &_p_stRotationMatrix->stCol_0);
        MTH3D_M_vMulScalarVector(&_hTransform->stTransformMatrix.stCol_1, xZoom, &_p_stRotationMatrix->stCol_1);
        MTH3D_M_vMulScalarVector(&_hTransform->stTransformMatrix.stCol_2, xZoom, &_p_stRotationMatrix->stCol_2);
        break;
    case MAT_eTransform_Scale:
        _hTransform->eType = MAT_eTransform_RotationScale;
    case MAT_eTransform_RotationScale:
        MTH3D_M_vMulScalarVector(&_hTransform->stTransformMatrix.stCol_0, _hTransform->stScaleVector.xX, &_p_stRotationMatrix->stCol_0);
        MTH3D_M_vMulScalarVector(&_hTransform->stTransformMatrix.stCol_1, _hTransform->stScaleVector.xY, &_p_stRotationMatrix->stCol_1);
        MTH3D_M_vMulScalarVector(&_hTransform->stTransformMatrix.stCol_2, _hTransform->stScaleVector.xZ, &_p_stRotationMatrix->stCol_2);
        break;
    case MAT_eTransform_ComplexRotationScale:
        p_stMatrix = &_hTransform->stTransformMatrix;
        MAT_vQuatToMatrix(&TmpMat, &_hTransform->stScaleVector);
        MTH4D_vTransposeRotationMatrix(&TmpMat);
        MTH4D_vMulMatrixMatrixWithBuffer(p_stMatrix, &TmpMat, p_stMatrix);
        MTH4D_fn_vCopy3DTo4DVector(&TmpMat.stCol_0, &_p_stRotationMatrix->stCol_0);
        MTH4D_fn_vCopy3DTo4DVector(&TmpMat.stCol_1, &_p_stRotationMatrix->stCol_1);
        MTH4D_fn_vCopy3DTo4DVector(&TmpMat.stCol_2, &_p_stRotationMatrix->stCol_2);
        MTH4D_vSetVector(&TmpMat.stCol_3, 0.0f, 0.0f, 0.0f, 1.0f);
        MTH4D_vMulMatrixMatrixWithBuffer(p_stMatrix, &TmpMat, p_stMatrix);
        MAT_fn_v_MatrixToQuat(&TmpMat, &xQX, &xQY, &xQZ, &xQW);
        MTH4D_vSetVector(&_hTransform->stScaleVector, xQX, xQY, xQZ, xQW);
        break;
    }
}

void MAT_fn_vSetRotationVectors(struct MAT_tdstTransformation_* _hTransform, struct MTH3D_tdstVector_* _p_stVecI, struct MTH3D_tdstVector_* _p_stVecJ, struct MTH3D_tdstVector_* _p_stVecK)
{
    float xZoom;

    switch (_hTransform->eType)
    {
    case MAT_eTransform_Identity:
    case MAT_eTransform_Translation:
        _hTransform->eType = MAT_eTransform_Rotation;
    case MAT_eTransform_Rotation:
        MTH4D_fn_vCopy3DTo4DVector(&_hTransform->stTransformMatrix.stCol_0, _p_stVecI);
        MTH4D_fn_vCopy3DTo4DVector(&_hTransform->stTransformMatrix.stCol_1, _p_stVecJ);
        MTH4D_fn_vCopy3DTo4DVector(&_hTransform->stTransformMatrix.stCol_2, _p_stVecK);
        _hTransform->stTransformMatrix.stCol_0.xW = 0.0f;
        _hTransform->stTransformMatrix.stCol_1.xW = 0.0f;
        _hTransform->stTransformMatrix.stCol_2.xW = 0.0f;
        break;
    case MAT_eTransform_Zoom:
        _hTransform->eType = MAT_eTransform_RotationZoom;
    case MAT_eTransform_RotationZoom:
        xZoom = _hTransform->stScaleVector.xX;
        MTH3D_M_vMulScalarVector(&_hTransform->stTransformMatrix.stCol_0, xZoom, _p_stVecI);
        MTH3D_M_vMulScalarVector(&_hTransform->stTransformMatrix.stCol_1, xZoom, _p_stVecJ);
        MTH3D_M_vMulScalarVector(&_hTransform->stTransformMatrix.stCol_2, xZoom, _p_stVecK);
        break;
    case MAT_eTransform_Scale:
        _hTransform->eType = MAT_eTransform_RotationScale;
    case MAT_eTransform_RotationScale:
        MTH3D_M_vMulScalarVector(&_hTransform->stTransformMatrix.stCol_0, _hTransform->stScaleVector.xX, _p_stVecI);
        MTH3D_M_vMulScalarVector(&_hTransform->stTransformMatrix.stCol_1, _hTransform->stScaleVector.xY, _p_stVecJ);
        MTH3D_M_vMulScalarVector(&_hTransform->stTransformMatrix.stCol_2, _hTransform->stScaleVector.xZ, _p_stVecK);
        break;
    case MAT_eTransform_ComplexRotationScale:
        _hTransform->eType = MAT_eTransform_RotationScale;
        _hTransform->stScaleVector.xX = (float)sqrt((double)MTH4D_fn_xSqrVector(&_hTransform->stTransformMatrix.stCol_0));
        MTH3D_M_vMulScalarVector(&_hTransform->stTransformMatrix.stCol_0, _hTransform->stScaleVector.xX, _p_stVecI);
        _hTransform->stScaleVector.xY = (float)sqrt((double)MTH4D_fn_xSqrVector(&_hTransform->stTransformMatrix.stCol_1));
        MTH3D_M_vMulScalarVector(&_hTransform->stTransformMatrix.stCol_1, _hTransform->stScaleVector.xY, _p_stVecJ);
        _hTransform->stScaleVector.xZ = (float)sqrt((double)MTH4D_fn_xSqrVector(&_hTransform->stTransformMatrix.stCol_2));
        MTH3D_M_vMulScalarVector(&_hTransform->stTransformMatrix.stCol_2, _hTransform->stScaleVector.xZ, _p_stVecK);
        break;
    }
}

unsigned char MAT_fn_bAreRotationEquivalent(struct MAT_tdstTransformation_* _hTransform1, struct MAT_tdstTransformation_* _hTransform2)
{
    struct MAT_tdstTransformation_* hSource1;
    struct MAT_tdstTransformation_* hSource2;
    struct MAT_tdstTransformation_ stTemp1;
    struct MAT_tdstTransformation_ stTemp2;
    unsigned char bUseEps = 0;

    if (MAT_bIsScaled(_hTransform1))
    {
        hSource1 = &stTemp1;
        MAT_fn_vRemoveScale(hSource1, _hTransform1);
        bUseEps = 1;
    }
    else
        hSource1 = _hTransform1;

    if (MAT_bIsScaled(_hTransform2))
    {
        hSource2 = &stTemp2;
        MAT_fn_vRemoveScale(hSource2, _hTransform2);
        bUseEps = 1;
    }
    else
        hSource2 = _hTransform2;

    if (bUseEps)
        return MAT_fn_bAreEquivalentWithEps(hSource1, hSource2, 0.0001f);
    else
        return MAT_fn_bAreEquivalent(hSource1, hSource2);
}
