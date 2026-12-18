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
