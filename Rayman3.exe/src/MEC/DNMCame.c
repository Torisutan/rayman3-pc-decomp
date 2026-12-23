#include <stddef.h>
#include <math.h>
#include "MTH.h"
#include "AI.h"
#include "GAM.h"
#include "HDL.h"
#include "MAT.h"
#include "COL.h"
#include "GEO.h"
#include "GMT.h"
#include "IPT.h"
#include "MEC.h"
#include "SCT.h"
#include "GMT/GmtMacro.h"

ACP_tdxBool __cdecl CAM_fn_bVectorIsNull (struct MTH3D_tdstVector_ *_p_stVector, MTH_tdxReal _xEpsilon);

float DNM_fn_xDynamicsCameraAngleParsing(float _xSpeed, float _xIncSpeed, float _xDecSpeed, float _xRequestAngle, float _xLastAngle, char _cIgnoreParsing, char _cIgnoreInertia)
{
    float xAngle;
    float xRetAngle;

    if (_cIgnoreParsing || _xRequestAngle < 0.001f)
    {
        return _xRequestAngle;
    }
    xAngle = _xRequestAngle;
    if (_xRequestAngle > _xSpeed)
        xAngle = _xSpeed;
    if (!_cIgnoreInertia)
    {
        if (_xRequestAngle < _xSpeed * _xDecSpeed)
        {
            xRetAngle = _xRequestAngle / _xDecSpeed;
            if (xAngle > xRetAngle)
                xAngle = xRetAngle;
        }
        xRetAngle = _xLastAngle + _xSpeed / _xIncSpeed; if (xAngle > xRetAngle)
        {
            xAngle = xRetAngle;
        }
    }
    return xAngle;
}

char __cdecl MTH_bCompareVectors (struct MTH3D_tdstVector_ *_p_stFirst, struct MTH3D_tdstVector_ *_p_stSecond, MTH_tdxReal _xEpsilon)
{
	struct MTH3D_tdstVector_ stTempPoint;

	MTH3D_M_vCopyVector(&stTempPoint, _p_stFirst);
	MTH3D_M_vSubVector(&stTempPoint, &stTempPoint, _p_stSecond);
	return CAM_fn_bVectorIsNull(&stTempPoint, _xEpsilon);
}

char __cdecl CAM_fn_cNormalHere (struct MTH3D_tdstVector_ *_p_stArray, struct MTH3D_tdstVector_ *_p_stVector, unsigned int uiNum)
{
	unsigned int uiIndex;

	for(uiIndex = 0; uiIndex < uiNum; uiIndex++)
	{
		if(MTH3D_M_bEqualVector(_p_stArray + uiIndex, _p_stVector))
			return 1;
	}
	return 0;
}
