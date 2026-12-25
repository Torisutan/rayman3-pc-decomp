#include "MatPriv.h"
#include "MTH.h"

void MAT_fn_v_MatrixToQuat(struct MTH4D_tdstMatrix_* _p_stMatrix, float* _xX, float* _xY, float* _xZ, float* _xW)
{
    float xTrace;
    float xS;
    float xNum1;
    float xNum2;
    float xNum3;

    xTrace = MTH_M_xAdd3(_p_stMatrix->stCol_0.xX, _p_stMatrix->stCol_1.xY, _p_stMatrix->stCol_2.xZ);

    if (xTrace > 0.0f)
    {
        xS = MTH_M_xSqrt(1.0f + xTrace);
        *_xW = 0.5f * xS;
        xS = 0.5f / xS;
        *_xX = xS * (_p_stMatrix->stCol_2.xY - _p_stMatrix->stCol_1.xZ);
        *_xY = xS * (_p_stMatrix->stCol_0.xZ - _p_stMatrix->stCol_2.xX);
        *_xZ = xS * (_p_stMatrix->stCol_1.xX - _p_stMatrix->stCol_0.xY);
    }
    else
    {
        xNum1 = _p_stMatrix->stCol_0.xX;
        xNum2 = _p_stMatrix->stCol_1.xY;
        xNum3 = _p_stMatrix->stCol_2.xZ;
        if (_p_stMatrix->stCol_1.xY > xNum1)
        {
            xNum1 = _p_stMatrix->stCol_1.xY;
            xNum2 = _p_stMatrix->stCol_2.xZ;
            xNum3 = _p_stMatrix->stCol_0.xX;
        }
        if (_p_stMatrix->stCol_2.xZ > xNum1)
        {
            xNum1 = _p_stMatrix->stCol_2.xZ;
            xNum2 = _p_stMatrix->stCol_0.xX;
            xNum3 = _p_stMatrix->stCol_1.xY;
        }

        xS = MTH_M_xSqrt((1.0f + xNum1) - (xNum2 + xNum3));

        if (xNum1 == _p_stMatrix->stCol_0.xX)
        {
            *_xX = 0.5f * xS;
            xS = 0.5f / xS;
            *_xY = xS * (_p_stMatrix->stCol_0.xY + _p_stMatrix->stCol_1.xX);
            *_xZ = xS * (_p_stMatrix->stCol_0.xZ + _p_stMatrix->stCol_2.xX);
            *_xW = xS * (_p_stMatrix->stCol_2.xY - _p_stMatrix->stCol_1.xZ);
        }
        else if (xNum1 == _p_stMatrix->stCol_1.xY)
        {
            *_xY = 0.5f * xS;
            xS = 0.5f / xS;
            *_xZ = xS * (_p_stMatrix->stCol_1.xZ + _p_stMatrix->stCol_2.xY);
            *_xX = xS * (_p_stMatrix->stCol_1.xX + _p_stMatrix->stCol_0.xY);
            *_xW = xS * (_p_stMatrix->stCol_0.xZ - _p_stMatrix->stCol_2.xX);
        }
        else
        {
            *_xZ = 0.5f * xS;
            xS = 0.5f / xS;
            *_xX = xS * (_p_stMatrix->stCol_2.xX + _p_stMatrix->stCol_0.xZ);
            *_xY = xS * (_p_stMatrix->stCol_2.xY + _p_stMatrix->stCol_1.xZ);
            *_xW = xS * (_p_stMatrix->stCol_1.xX - _p_stMatrix->stCol_0.xY);
        }
    }
}

void MAT_fn_vQuatToMatrix(struct MTH4D_tdstMatrix_* _p_stMatrix, float _xX, float _xY, float _xZ, float _xW)
{
    float xXs;
    float xYs;
    float xZs;
    float xWx;
    float xWy;
    float xWz;
    float xXx;
    float xXy;
    float xXz;
    float xYy;
    float xYz;
    float xZz;
    float xInvNorm;

    xInvNorm = MTH_M_xInvSqrt(MTH_M_xAdd(MTH_M_xSqrAddSqrAddSqr(_xX, _xY, _xZ), MTH_M_xSqr(_xW)));
    _xX = MTH_M_xMul(_xX, xInvNorm);
    _xY = MTH_M_xMul(_xY, xInvNorm);
    _xZ = MTH_M_xMul(_xZ, xInvNorm);
    _xW = MTH_M_xMul(_xW, xInvNorm);
    xXs = MTH_M_xAdd(_xX, _xX);
    xYs = MTH_M_xAdd(_xY, _xY);
    xZs = MTH_M_xAdd(_xZ, _xZ);
    xWx = MTH_M_xMul(_xW, xXs);
    xWy = MTH_M_xMul(_xW, xYs);
    xWz = MTH_M_xMul(_xW, xZs);
    xXx = MTH_M_xMul(_xX, xXs);
    xXy = MTH_M_xMul(_xX, xYs);
    xXz = MTH_M_xMul(_xX, xZs);
    xYy = MTH_M_xMul(_xY, xYs);
    xYz = MTH_M_xMul(_xY, xZs);
    xZz = MTH_M_xMul(_xZ, xZs);

    _p_stMatrix->stCol_0.xX = MTH_M_xSub(1.0f, MTH_M_xAdd(xYy, xZz));
    _p_stMatrix->stCol_1.xX = MTH_M_xAdd(xXy, xWz);
    _p_stMatrix->stCol_2.xX = MTH_M_xSub(xXz, xWy);
    _p_stMatrix->stCol_3.xX = 0.0f;

    _p_stMatrix->stCol_0.xY = MTH_M_xSub(xXy, xWz);
    _p_stMatrix->stCol_1.xY = MTH_M_xSub(1.0f, MTH_M_xAdd(xXx, xZz));
    _p_stMatrix->stCol_2.xY = MTH_M_xAdd(xYz, xWx);
    _p_stMatrix->stCol_3.xY = 0.0f;

    _p_stMatrix->stCol_0.xZ = MTH_M_xAdd(xXz, xWy);
    _p_stMatrix->stCol_1.xZ = MTH_M_xSub(xYz, xWx);
    _p_stMatrix->stCol_2.xZ = MTH_M_xSub(1.0f, MTH_M_xAdd(xXx, xYy));
    _p_stMatrix->stCol_3.xZ = 0.0f;

    _p_stMatrix->stCol_0.xW = 0.0f;
    _p_stMatrix->stCol_1.xW = 0.0f;
    _p_stMatrix->stCol_2.xW = 0.0f;
    _p_stMatrix->stCol_3.xW = 1.0f;
}

void MAT_fn_vNormQuatToMatrix(struct MTH4D_tdstMatrix_* _p_stMatrix, float _xX, float _xY, float _xZ, float _xW)
{
    float xXs;
    float xYs;
    float xZs;
    float xWx;
    float xWy;
    float xWz;
    float xXx;
    float xXy;
    float xXz;
    float xYy;
    float xYz;
    float xZz;

    xXs = MTH_M_xAdd(_xX, _xX);
    xYs = MTH_M_xAdd(_xY, _xY);
    xZs = MTH_M_xAdd(_xZ, _xZ);
    xWx = MTH_M_xMul(_xW, xXs);
    xWy = MTH_M_xMul(_xW, xYs);
    xWz = MTH_M_xMul(_xW, xZs);
    xXx = MTH_M_xMul(_xX, xXs);
    xXy = MTH_M_xMul(_xX, xYs);
    xXz = MTH_M_xMul(_xX, xZs);
    xYy = MTH_M_xMul(_xY, xYs);
    xYz = MTH_M_xMul(_xY, xZs);
    xZz = MTH_M_xMul(_xZ, xZs);

    _p_stMatrix->stCol_0.xX = MTH_M_xSub(1.0f, MTH_M_xAdd(xYy, xZz));
    _p_stMatrix->stCol_1.xX = MTH_M_xAdd(xXy, xWz);
    _p_stMatrix->stCol_2.xX = MTH_M_xSub(xXz, xWy);
    _p_stMatrix->stCol_3.xX = 0.0f;

    _p_stMatrix->stCol_0.xY = MTH_M_xSub(xXy, xWz);
    _p_stMatrix->stCol_1.xY = MTH_M_xSub(1.0f, MTH_M_xAdd(xXx, xZz));
    _p_stMatrix->stCol_2.xY = MTH_M_xAdd(xYz, xWx);
    _p_stMatrix->stCol_3.xY = 0.0f;

    _p_stMatrix->stCol_0.xZ = MTH_M_xAdd(xXz, xWy);
    _p_stMatrix->stCol_1.xZ = MTH_M_xSub(xYz, xWx);
    _p_stMatrix->stCol_2.xZ = MTH_M_xSub(1.0f, MTH_M_xAdd(xXx, xYy));
    _p_stMatrix->stCol_3.xZ = 0.0f;

    _p_stMatrix->stCol_0.xW = 0.0f;
    _p_stMatrix->stCol_1.xW = 0.0f;
    _p_stMatrix->stCol_2.xW = 0.0f;
    _p_stMatrix->stCol_3.xW = 1.0f;
}

void MAT_fn_vZoom(struct MAT_tdstTransformation_* _hTransform, float _xZoomFactor)
{
    struct MTH4D_tdstMatrix_* p_stMatrix;

    if (MTH_M_bEqualWithEpsilon(_xZoomFactor, 1.0f, 0.0001f))
        return;

    p_stMatrix = &_hTransform->stTransformMatrix;
    switch (_hTransform->eType)
    {
    case MAT_eTransform_Identity:
    case MAT_eTransform_Translation:
        _hTransform->eType = MAT_eTransform_Zoom;
        p_stMatrix->stCol_0.xX = p_stMatrix->stCol_1.xY = p_stMatrix->stCol_2.xZ = _xZoomFactor;
        MTH4D_vSetVector(&_hTransform->stScaleVector, _xZoomFactor, _xZoomFactor, _xZoomFactor, 1.0f);
        break;
    case MAT_eTransform_Rotation:
        _hTransform->eType = MAT_eTransform_RotationZoom;
    case MAT_eTransform_RotationZoom:
    case MAT_eTransform_RotationScale:
        MTH3D_M_vMulScalarVector(&_hTransform->stScaleVector, _xZoomFactor, &_hTransform->stScaleVector);
    case MAT_eTransform_ComplexRotationScale:
        MTH4D_vMulScalarVector(&p_stMatrix->stCol_0, _xZoomFactor, &p_stMatrix->stCol_0);
        MTH4D_vMulScalarVector(&p_stMatrix->stCol_1, _xZoomFactor, &p_stMatrix->stCol_1);
        MTH4D_vMulScalarVector(&p_stMatrix->stCol_2, _xZoomFactor, &p_stMatrix->stCol_2);
        p_stMatrix->stCol_0.xW = p_stMatrix->stCol_1.xW = p_stMatrix->stCol_2.xW = 0.0f;
        break;
    case MAT_eTransform_Zoom:
    case MAT_eTransform_Scale:
        p_stMatrix->stCol_0.xX = MTH_M_xMul(_xZoomFactor, p_stMatrix->stCol_0.xX);
        p_stMatrix->stCol_1.xY = MTH_M_xMul(_xZoomFactor, p_stMatrix->stCol_1.xY);
        p_stMatrix->stCol_2.xZ = MTH_M_xMul(_xZoomFactor, p_stMatrix->stCol_2.xZ);
        MTH3D_M_vMulScalarVector(&_hTransform->stScaleVector, _xZoomFactor, &_hTransform->stScaleVector);
        break;
    }
}
