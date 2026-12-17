#include <stddef.h>
#include <math.h>
#include "AI.h"
#include "MTH.h"
#include "MAT.h"
#include "GAM.h"
#include "IPT.h"
#include "MEC.h"

#define CAM_PROC_FP_HELPERS

__inline void CAM_vSetTranslation(struct MAT_tdstTransformation_* _hMatrix, struct MTH3D_tdstVector_* _p_stVector)
{
    if (_hMatrix->eType == MAT_eTransform_Identity)
        _hMatrix->eType = MAT_eTransform_Translation;
    *(int*)&_hMatrix->stTransformMatrix.stCol_3.xX = ((int*)_p_stVector)[0];
    *(int*)&_hMatrix->stTransformMatrix.stCol_3.xY = ((int*)_p_stVector)[1];
    *(int*)&_hMatrix->stTransformMatrix.stCol_3.xZ = ((int*)_p_stVector)[2];
    _hMatrix->stTransformMatrix.stCol_3.xW = 1.0f;
}

__inline float CAM_xAbs(float _xValue)
{
    float _xResult;
    _xResult = (float)fabs((double)(_xValue));
    return _xResult;
}

#define CAM_M_vCopyWords(_d, _s) \
    { \
        int _iZ, _iY, _iX; \
        _iX = ((int*)(_s))[0]; \
        _iY = ((int*)(_s))[1]; \
        _iZ = ((int*)(_s))[2]; \
        ((int*)(_d))[2] = _iZ; \
        ((int*)(_d))[0] = _iX; \
        ((int*)(_d))[1] = _iY; \
    }

void CAM_fn_vChangeARealParameter(struct tdstCineinfo_* _hCineInfo, float* _p_xInitialValue, float* _p_xCurrentValue, float* _p_xVisibilityValue, float* _p_xWorkValue, int _lTypeOfChange, int _lChangingMode, float _xValue)
{
    float xActualValue = 0.0f;

    if (_lTypeOfChange == 1)
    {
        CAM_fn_vSetCineinfoWorkFromCurrent(_hCineInfo);
        _p_xCurrentValue = _p_xWorkValue;
    }
    switch (_lChangingMode)
    {
    case -1:
        xActualValue = *_p_xInitialValue;
        break;
    case 0:
        if (_hCineInfo->ucVolIAFlags & 1)
            xActualValue = *_p_xWorkValue + _xValue;
        else
            xActualValue = *_p_xCurrentValue + _xValue;
        break;
    case 1:
        xActualValue = _xValue;
        break;
    }
    *_p_xCurrentValue = xActualValue;
    if (_lTypeOfChange != 1)
    {
        *_p_xVisibilityValue = xActualValue;
        *_p_xWorkValue = xActualValue;
    }
}
