#include <stddef.h>
#include <string.h>
#include <math.h>
#include "AI.h"
#include "MTH.h"
#include "AI/AIBase/ActParam.h"
#include "MAT.h"
#include "GAM.h"
#include "COL.h"
#include "GEO.h"
#include "TMR.h"
#include "GMT.h"
#include "IPT.h"
#include "MEC.h"
#include "MOR.h"
#include "PO.h"
#include "SCT.h"
#include "SPO.h"
#include "AI/AIBase/Specif/ActTable.h"
#include "PLD.h"

#define min(a,b)            (((a) < (b)) ? (a) : (b))
#define CONSTANT_CUT_COL		(CAM_g_stCameraConstants.wFlags & 0x0001)

#define CAM_MTH_SQR3_TO(_result, _x, _y, _z) \
    _result = _x * _x + _y * _y + _z * _z;

#define CAM_MTH_SQRT_TO(_result, _value) \
    _result = (float)sqrt((double)(_value));

#define CAM_MTH_NORM3_TO(_result, _vector) \
    do { \
        float _mthX = (_vector)->xX; \
        float _mthY = (_vector)->xY; \
        float _mthZ = (_vector)->xZ; \
        float _mthSqr; \
        CAM_MTH_SQR3_TO(_mthSqr, _mthX, _mthY, _mthZ); \
        CAM_MTH_SQRT_TO(_result, _mthSqr); \
    } while (0)

#define CAM_MTH_COPY3_TO(_destination, _source) \
    do { \
        struct MTH3D_tdstVector_* _mthSource = (_source); \
        *(_destination) = *_mthSource; \
    } while (0)

#define CAM_MTH_NORM3X_TO(_result, _x, _y, _z) \
    do { \
        float _mthX = (_x); \
        float _mthY = (_y); \
        float _mthZ = (_z); \
        float _mthSqr; \
        CAM_MTH_SQR3_TO(_mthSqr, _mthX, _mthY, _mthZ); \
        CAM_MTH_SQRT_TO(_result, _mthSqr); \
    } while (0)

#define CAM_MTH_DOT3_TO(_result, _a, _b) \
    do { \
        float _mthAX, _mthBX, _mthAY, _mthBY, _mthAZ, _mthBZ; \
        _mthBX = (_b)->xX; _mthAX = (_a)->xX; \
        _mthBY = (_b)->xY; _mthAY = (_a)->xY; \
        _mthBZ = (_b)->xZ; _mthAZ = (_a)->xZ; \
        _mthAX = _mthAX * _mthBX + _mthAY * _mthBY + _mthAZ * _mthBZ; \
        (_result) = _mthAX; \
    } while (0)

#define CAM_MTH_WORDCOPY3(_d, _s) \
    ((int*)(_d))[0] = ((int*)(_s))[0]; \
    ((int*)(_d))[1] = ((int*)(_s))[1]; \
    ((int*)(_d))[2] = ((int*)(_s))[2]

#define CAM_M_vOppositeCutAngle(_xAngle, _p_stStruct) \
    do { \
        _xAngle = 2.0f * CAM_g_stCameraConstants.xBaseCutAngle; \
        if ((_p_stStruct)->xAngleDeltaAlphaCut > 0.0f) \
            _xAngle = -_xAngle; \
        _xAngle = CAM_fn_xSetAngleInInterval02Pi((_p_stStruct)->xAngleAlphaCut + _xAngle); \
    } while (0)

void CAM_fn_vComputeMovePosWithDynTheta(struct CAM_tdstUpdateCamera_* _p_stStruct);

__inline float CAM_xSqr3(float _x, float _y, float _z)
{
    float _s;
    CAM_MTH_SQR3_TO(_s, _x, _y, _z);
    return _s;
}

__inline float CAM_xDot3(float _xAX, float _xBX, float _xAY, float _xBY, float _xAZ, float _xBZ)
{
    float _xResult;
    _xResult = _xAX * _xBX + _xAY * _xBY + _xAZ * _xBZ;
    return _xResult;
}

__inline void CAM_vSubVector(struct MTH3D_tdstVector_* _d, struct MTH3D_tdstVector_* _a, struct MTH3D_tdstVector_* _b)
{
    MTH3D_M_vSubVector(_d, _a, _b);
}

void CAM_fn_vComputeReferencePoint(struct CAM_tdstUpdateCamera_ *_p_stStruct)
{

	if(_p_stStruct->hCineinfoWork->hSecondSuperObjectTargeted)
		_p_stStruct->hCineinfoWork->uwIAFlags |= C_IAFlags_NoAverageMoveTgtPerso;

	CAM_fn_vComputeTargetedPersoPos(_p_stStruct, _p_stStruct->hCineinfoWork->hSuperObjectTargeted,
			&_p_stStruct->stTargetedPersoPos, &_p_stStruct->stTargetedPersoRealPos);

	if(_p_stStruct->hCineinfoWork->hSecondSuperObjectTargeted)
	{
		CAM_fn_vComputeTargetedPersoPos(
			_p_stStruct,
			_p_stStruct->hCineinfoWork->hSecondSuperObjectTargeted,
			&_p_stStruct->stSecondTargetedPersoPos,
			&_p_stStruct->stSecondTargetedPersoRealPos);

		MTH3D_M_vLinearInterpolVector(
			&_p_stStruct->stTargetedPersoPos,
			&_p_stStruct->stTargetedPersoPos,
			&_p_stStruct->stSecondTargetedPersoPos,
			MTH_M_xFloatToReal(_p_stStruct->hCineinfo->xApexRatio));
		MTH3D_M_vLinearInterpolVector(
			&_p_stStruct->stTargetedPersoRealPos,
			&_p_stStruct->stTargetedPersoRealPos,
			&_p_stStruct->stSecondTargetedPersoRealPos,
			MTH_M_xFloatToReal(_p_stStruct->hCineinfo->xApexRatio));
	}
}

void CAM_fn_vComputeTarget(struct CAM_tdstUpdateCamera_* _p_stStruct)
{
    unsigned char ucChannel;
    struct HIE_tdstSuperObject_* h_Perso;
    tduCamWordVector stTempLook;

    if (_p_stStruct->hCineinfoWork->uwIAFlags & 0x1000)
    {
        CAM_MTH_WORDCOPY3(&_p_stStruct->stCptPos.stTarget, &_p_stStruct->hCineinfo->stForceTarget);
        return;
    }

    h_Perso = _p_stStruct->hCineinfoWork->hSuperObjectTargeted;
    if (h_Perso == NULL)
    {
        _p_stStruct->stCptPos.stTarget.xX = 0.0f;
        _p_stStruct->stCptPos.stTarget.xY = 0.0f;
        _p_stStruct->stCptPos.stTarget.xZ = 0.0f;
        return;
    }

    if (_p_stStruct->hCineinfoWork->hSecondSuperObjectTargeted != NULL)
    {
        CAM_MTH_WORDCOPY3(&_p_stStruct->stCptPos.stTarget, &_p_stStruct->stTargetedPersoPos);
        return;
    }

    ucChannel = CAM_fn_cCineInfoGetChannel(_p_stStruct->hCineinfoWork);
    if (ucChannel != 0xFF)
    {
        h_Perso = h_Perso->hLinkedObject.p_stCharacter->h_3dData->hArrayOfChannels != NULL
            ? h_Perso->hLinkedObject.p_stCharacter->h_3dData->hArrayOfChannels[(unsigned short)ucChannel].hSupObject
            : NULL;
    }

    stTempLook.i[0] = ((int*)&_p_stStruct->hCineinfoWork->stShiftTarget)[0];
    stTempLook.i[1] = ((int*)&_p_stStruct->hCineinfoWork->stShiftTarget)[1];
    stTempLook.i[2] = ((int*)&_p_stStruct->hCineinfoWork->stShiftTarget)[2];
    MAT_fn_vRotateVector(&stTempLook.v, h_Perso->hGlobalMatrix, &stTempLook.v);
    MTH3D_M_vAddVector(&_p_stStruct->stCptPos.stTarget, &_p_stStruct->stTargetedPersoPos, &stTempLook.v);
    MTH3D_M_vAddVector(&_p_stStruct->stCptPos.stTarget, &_p_stStruct->stTargetedPersoPos, &stTempLook.v);
}

void CAM_fn_vBoundAngleWithTolerance
(
	struct CAM_tdstUpdateCamera_	*_p_stStruct,
	MTH_tdxReal				*_p_xAngleToBound,
	MTH_tdxReal				*_p_xCutAngle,
	MTH_tdxReal				*_p_xDeltaAngle,
	MTH_tdxReal				_xRequestAngle,
	MTH_tdxReal				_xTolerance
)
{

	MTH_tdxReal	xAngleMin;
	MTH_tdxReal	xAngleMax;
	MTH_tdxReal	xDelta;
	MTH_tdxReal	xNewAngle;
	BOOL		bInTolerance;

	if (MTH_M_bGreaterEqual(_xTolerance, MTH_C_Pi))
	{
		*_p_xCutAngle = *_p_xAngleToBound;
		return;
	}

	xNewAngle = _xRequestAngle;
	if (MTH_M_bGreater(_xTolerance, MTH_C_ZERO))
	{

		_xTolerance = MTH_M_xAdd(_xTolerance, MTH_C_EpsilonPlus);
		xAngleMin = MTH_M_xSub(_xRequestAngle, _xTolerance);
		if (MTH_M_bLessZero(xAngleMin))
			xAngleMin = MTH_M_xAdd(xAngleMin, MTH_C_2Pi);

		xAngleMax = MTH_M_xAdd(_xRequestAngle, _xTolerance);
		if (MTH_M_bGreater(xAngleMax, MTH_C_2Pi))
			xAngleMax = MTH_M_xSub(xAngleMax, MTH_C_2Pi);

		if (MTH_M_bGreater(xAngleMax, xAngleMin))
			bInTolerance = MTH_M_bInRangeEqual(*_p_xAngleToBound, xAngleMin, xAngleMax);
		else
			bInTolerance = !MTH_M_bInRange(*_p_xAngleToBound, xAngleMax, xAngleMin);

		if (!bInTolerance)
		{
			xDelta = MTH_M_xSub(*_p_xAngleToBound, _xRequestAngle);
			xDelta = CAM_fn_xSetAngleInIntervalPiPi(xDelta);

			if (MTH_M_bGreater(xDelta, MTH_C_ZERO))
				xNewAngle = xAngleMax;
			else
				xNewAngle = xAngleMin;
		}
		else
			xNewAngle = *_p_xAngleToBound;
	}

	xDelta = MTH_M_xSub(xNewAngle, *_p_xAngleToBound);
	xDelta = CAM_fn_xSetAngleInIntervalPiPi(xDelta);
	*_p_xDeltaAngle = xDelta;
	if(MTH_M_bGreaterEqual(MTH_M_xAbs(xDelta), CAM_C_xBaseCutAngle))
	{
		if (MTH_M_bGreaterZero(xDelta))
			*_p_xCutAngle = MTH_M_xAdd(*_p_xAngleToBound, CAM_C_xBaseCutAngle);
		else
			*_p_xCutAngle = MTH_M_xSub(*_p_xAngleToBound, CAM_C_xBaseCutAngle);
		*_p_xCutAngle  = CAM_fn_xSetAngleInInterval02Pi(*_p_xCutAngle);
	}
	else
		*_p_xCutAngle = xNewAngle;

	*_p_xAngleToBound = xNewAngle;
}

void CAM_fn_vComputeCameraAxisAngles
(
	struct CAM_tdstUpdateCamera_	*_p_stStruct,
	struct MTH3D_tdstVector_		*_p_stCameraAxis,
	struct MTH3D_tdstVector_		*_p_stCamTargetAxis,
	MTH_tdxReal				*_p_xHorAngle,
	MTH_tdxReal				*_p_xVerAngle
)
{

	MTH_tdxReal							xTemp, xShiftAlpha, xShiftTheta;
	MTH_tdxReal							xAngleTheta;
	struct tdstInternalStructurCineinfo_*		hCineInfoWork;

	hCineInfoWork = _p_stStruct->hCineinfoWork;

	CAM_fn_vComputeAnglesBetweenTwoVectors(hCineInfoWork, _p_stCameraAxis, _p_stCamTargetAxis,
			_p_xHorAngle, _p_xVerAngle, &_p_stStruct->stCptPos.stRefAxisZ);

	if ((_p_stStruct->hCineinfo->ucPerIAFlags & C_PerIAFlags_NoShift) ||
		(_p_stStruct->hCineinfoWork->uwIAFlags & C_IAFlags_NoShiftUntilPosReached))
	{
		xShiftAlpha = MTH_C_ZERO;
		xShiftTheta = MTH_C_ZERO;
	}
	else
	{
		xShiftAlpha = _p_stStruct->hCineinfoWork->xAngleShiftAlpha;
		xShiftTheta = _p_stStruct->hCineinfoWork->xAngleShiftTheta;
	}

	_p_stStruct->cHasCutAlpha = 0;

	CAM_fn_vBoundAngleWithTolerance(_p_stStruct, _p_xHorAngle, &_p_stStruct->xAngleAlphaCut,
			&_p_stStruct->xAngleDeltaAlphaCut, _p_stStruct->hCineinfoWork->xAngleAlpha, xShiftAlpha);

	if(!(MTH_M_bEqual(*_p_xHorAngle, _p_stStruct->xAngleAlphaCut)))
		_p_stStruct->cHasCutAlpha = 1;

	if(_p_stStruct->hCineinfo->eState == CAM_e_State_GoToComputedOptimal)
		xAngleTheta = _p_stStruct->hCineinfoCurrent->xAngleTheta;
	else
		xAngleTheta = _p_stStruct->hCineinfoWork->xAngleTheta;

	CAM_fn_vBoundAngleWithTolerance(_p_stStruct, _p_xVerAngle, &xTemp, &xTemp,
					xAngleTheta, xShiftTheta);
}

void CAM_fn_vComputeRealWantedPos(struct CAM_tdstUpdateCamera_ *_p_stStruct)
{
    struct CAM_tdstUpdateCamera_    stTempStruct;

    stTempStruct = *_p_stStruct;

    if(_p_stStruct->hCineinfo->ucPerIAFlags & C_PerIAFlags_VisibilityCopied)
    {
        gst_Ideal = *_p_stStruct->hCineinfoVisibility;

        gst_Ideal.xDistMin = _p_stStruct->hCineinfoWork->xDistMin;
        gst_Ideal.xDistMax = _p_stStruct->hCineinfoWork->xDistMax;
    }
    else
        gst_Ideal = *_p_stStruct->hCineinfoWork;

    gst_Ideal.uwIAFlags |= C_IAFlags_NoShiftUntilPosReached;
    stTempStruct.hCineinfoWork = &gst_Ideal;
    CAM_fn_vComputeMovePosWithDynTheta(&stTempStruct);
    MTH3D_M_vCopyVector(&_p_stStruct->stRealWantedCameraPos, &stTempStruct.stWantedCameraPos);
}

void CAM_fn_vTakeCareOfCameraAltitude(struct tdstCineinfo_* _hCineinfo, struct MTH3D_tdstVector_ *_p_stNewCameraPosition)
{
	struct tdstInternalStructurCineinfo_ *pWork = _hCineinfo->hWork;
	MTH_tdxReal		xZCamera;

	xZCamera = _p_stNewCameraPosition->xZ;

	if (MTH_M_bGreater(xZCamera, _hCineinfo->hWork->xZMax))
		_p_stNewCameraPosition->xZ = _hCineinfo->hWork->xZMax;

	if (MTH_M_bLess(xZCamera, _hCineinfo->hWork->xZMin))
		_p_stNewCameraPosition->xZ = _hCineinfo->hWork->xZMin;
}

void CAM_fn_vComputeMovePosWithDynTheta(struct CAM_tdstUpdateCamera_* _p_stStruct)
{
    CAM_fn_vComputeMovePos(_p_stStruct);
    if (((_p_stStruct->hCineinfo->ucVolIAFlags & 2) == 0) &&
        (_p_stStruct->hCineinfoWork->hSuperObjectTargeted != NULL) &&
        (cNoDynChangeTheta == 0) &&
        CAM_fn_cDynChangeTheta(_p_stStruct, &_p_stStruct->stWantedCameraPos)) {
        CAM_fn_vComputeMovePos(_p_stStruct);
    }
}

MTH_tdxReal CAM_fn_xOppositeAngle(struct CAM_tdstUpdateCamera_ *_p_stStruct)
{

	MTH_tdxReal		xNewAngle;

	xNewAngle = MTH_M_xMul(CAM_C_xBaseCutAngle, MTH_C_2);
	if(MTH_M_bGreater(_p_stStruct->xAngleDeltaAlphaCut, MTH_C_ZERO))
		xNewAngle = MTH_M_xNeg(xNewAngle);
	xNewAngle = MTH_M_xAdd(_p_stStruct->xAngleAlphaCut, xNewAngle);
	xNewAngle = CAM_fn_xSetAngleInInterval02Pi(xNewAngle);
	return xNewAngle;
}

void CAM_fn_vConstraintMoveCutAngles(struct CAM_tdstUpdateCamera_ *_p_stStruct)
{

	MTH_tdxReal		xNewAngle;
	char			cWantedSens;

	if(_p_stStruct->hCineinfo->cLastCutAngleSens == -2)
		return;

	if(DNM_M_bReportCollision(_p_stStruct->p_stReport) && (!(CONSTANT_CUT_COL)))
	{
		_p_stStruct->hCineinfo->cLastCutAngleSens = -2;
		return;
	}

	if ((MTH_M_bLess(MTH_M_xMul(_p_stStruct->hCineinfo->xLastDeltaCut, _p_stStruct->xAngleDeltaAlphaCut), MTH_C_ZERO)) &&
		(MTH_M_bLess(MTH_M_xAbs(_p_stStruct->xAngleDeltaAlphaCut), MTH_M_xSub(MTH_C_Pi, CAM_C_xBaseCutAngle))))
	{
		_p_stStruct->hCineinfo->cLastCutAngleSens = 0;
	}

	if(_p_stStruct->hCineinfo->cLastCutAngleSens == 0)
		_p_stStruct->hCineinfo->xLastDeltaCut = _p_stStruct->xAngleDeltaAlphaCut;

	xNewAngle = _p_stStruct->xAngleAlphaCut;
	if((_p_stStruct->hCineinfo->cLastCutAngleSens == -1) && (MTH_M_bGreater(_p_stStruct->xAngleDeltaAlphaCut, MTH_C_ZERO)))
		xNewAngle = CAM_fn_xOppositeAngle(_p_stStruct);
	if((_p_stStruct->hCineinfo->cLastCutAngleSens == 1) && (MTH_M_bLess(_p_stStruct->xAngleDeltaAlphaCut, MTH_C_ZERO)))
		xNewAngle = CAM_fn_xOppositeAngle(_p_stStruct);

	if(CAM_fn_cConstraintMoveCutTestAngle(_p_stStruct, xNewAngle))
	{
		cWantedSens = _p_stStruct->hCineinfo->cLastCutAngleSens;
		if(cWantedSens == 0)
		{

			if(MTH_M_bGreater(_p_stStruct->xAngleDeltaAlphaCut, MTH_C_ZERO))
				_p_stStruct->hCineinfo->cLastCutAngleSens = 1;
			else
				_p_stStruct->hCineinfo->cLastCutAngleSens = -1;
		}
		return;
	}

	if(_p_stStruct->hCineinfo->cLastCutAngleSens == 0)
	{
		if(MTH_M_bGreaterEqual(MTH_M_xAbs(_p_stStruct->xAngleDeltaAlphaCut), MTH_M_xSub(MTH_C_Pi, CAM_C_xBaseCutAngle)))
		{
			xNewAngle = CAM_fn_xOppositeAngle(_p_stStruct);
			if(CAM_fn_cConstraintMoveCutTestAngle(_p_stStruct, xNewAngle))
			{

				if(MTH_M_bGreater(_p_stStruct->xAngleDeltaAlphaCut, MTH_C_ZERO))
					_p_stStruct->hCineinfo->cLastCutAngleSens = -1;
				else
					_p_stStruct->hCineinfo->cLastCutAngleSens = 1;
				return;
			}
		}
	}

	_p_stStruct->hCineinfo->cLastCutAngleSens = -2;
}

void CAM_fn_vConstraintMove(struct CAM_tdstUpdateCamera_* _p_stStruct)
{
    if ((_p_stStruct->hCineinfo->ucVolIAFlags & 2) || (_p_stStruct->hCineinfoWork->uwIAFlags & 0x2000) || _p_stStruct->hCineinfoWork->hSuperObjectTargeted == NULL)
        return;

    if (CAM_fn_cCanResetConstraintMoveVisFailure(_p_stStruct, &_p_stStruct->stWantedCameraPos))
        _p_stStruct->hCineinfo->ucPerIAFlags &= ~8;

    if (_p_stStruct->hCineinfo->ucPerIAFlags & 8)
        CAM_fn_vConstraintMoveAfterVisFailure(_p_stStruct);
    else if (_p_stStruct->cHasCutAlpha && !(_p_stStruct->hCineinfoWork->uwIAFlags & 4))
        CAM_fn_vConstraintMoveCutAngles(_p_stStruct);
    else
        _p_stStruct->hCineinfo->cLastCutAngleSens = 0;
}
