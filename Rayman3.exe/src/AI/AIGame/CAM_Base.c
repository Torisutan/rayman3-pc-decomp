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
#include "POS.h"

#define CONSTANT_NORMALIFJOIN	(CAM_g_stCameraConstants.wFlags & 0x0010)

#define CAM_C_xEpsilonRefAxis  ((MTH_tdxReal)1.0e-4f)
#define CONSTANT_NOVISPROJ		(CAM_g_stCameraConstants.wFlags & 0x0008)
#define C_mode_MUSTGO					2
#define C_mode_MUSTSEE					1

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

void POS_fn_vRotateVector ( struct MTH3D_tdstVector_ *_p_stDest , struct MAT_tdstTransformation_* _hMatrix , struct MTH3D_tdstVector_ *_p_stSource );

char cCanTestStatic = 1;
char cJustBetterPos = 0;
char cNoDynChangeTheta;
char cRefAxisIsAlreadyComputed;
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

void CAM_fn_vComputeRefAxis(struct CAM_tdstUpdateCamera_ *_p_stStruct, struct MTH3D_tdstVector_	*_p_stRefAxis)
{

	if (cRefAxisIsAlreadyComputed)
	{
		struct MTH3D_tdstVector_ stVectorNull;
		MTH3D_M_vNullVector(&stVectorNull);

		if (CAM_fn_bEqualVectorWithEpsilon(&_p_stStruct->hCineinfo->stForceRefAxisY, &stVectorNull, CAM_C_xEpsilonRefAxis))
		{
			MTH3D_M_vSetVectorElements(&_p_stStruct->hCineinfo->stForceRefAxisY, MTH_C_ZERO, -MTH_C_ONE, MTH_C_ZERO);
			MTH3D_M_vCopyVector(_p_stRefAxis, &_p_stStruct->hCineinfo->stForceRefAxisY);
		}
		else
		{
			MTH3D_M_vNormalizeVector(_p_stRefAxis, &_p_stStruct->hCineinfo->stForceRefAxisY);
		}

		if (CAM_fn_bEqualVectorWithEpsilon(&_p_stStruct->hCineinfo->stForceRefAxisZ, &stVectorNull, CAM_C_xEpsilonRefAxis))
		{
			MTH3D_M_vSetVectorElements(&_p_stStruct->hCineinfo->stForceRefAxisZ, MTH_C_ZERO, MTH_C_ZERO, MTH_C_ONE);
		}
		else
		{
			MTH3D_M_vNormalizeVector(&_p_stStruct->stCptPos.stRefAxisZ, &_p_stStruct->hCineinfo->stForceRefAxisZ);
		}
	}

	else if(_p_stStruct->hCineinfoWork->hSecondSuperObjectTargeted)
	{
		MTH3D_M_vSubVector(_p_stRefAxis, &_p_stStruct->stSecondTargetedPersoPos, &_p_stStruct->stTargetedPersoPos);
		MTH3D_M_vNormalizeVector(_p_stRefAxis, _p_stRefAxis);
		MTH3D_M_vSetVectorElements(&_p_stStruct->stCptPos.stRefAxisZ, MTH_C_ZERO, MTH_C_ZERO, MTH_C_ONE);
	}

	else
	{
		CAM_fn_vGetPersoSightAxis(_p_stStruct, _p_stRefAxis, &_p_stStruct->stCptPos.stRefAxisZ);
		MTH3D_M_vSetVectorElements(&_p_stStruct->stCptPos.stRefAxisZ, MTH_C_ZERO, MTH_C_ZERO, MTH_C_ONE);
		MTH3D_M_vNegVector(_p_stRefAxis, _p_stRefAxis);
	}
}

void CAM_fn_vComputeTargetedPersoPos(
	struct CAM_tdstUpdateCamera_		*_p_stStruct,
	struct HIE_tdstSuperObject_			*_hPerso,
	struct MTH3D_tdstVector_			*_p_stTargetedPersoPos,
	struct MTH3D_tdstVector_			*_p_stTargetedPersoRealPos)
{

	struct MTH3D_tdstVector_			stTempVector;
	unsigned char				ucChannel;

	if(_hPerso == NULL)
	{
		MTH3D_M_vNullVector(_p_stTargetedPersoPos);
		MTH3D_M_vNullVector(_p_stTargetedPersoRealPos);
		return;
	}

	ucChannel = CAM_fn_cCineInfoGetChannel(_p_stStruct->hCineinfoWork);
	if(ucChannel != C_ucUnknownChannel)
	{
		_hPerso = fn_hGetSuperObjectInChannel(fn_h3dDataGetChannelSOList(M_GetMSHandle(_hPerso, 3dData)),(short) ucChannel);
	}

	POS_fn_vGetTranslationVector(HIE_fn_hGetSuperObjectGlobalMatrix(_hPerso), _p_stTargetedPersoRealPos);

	if ((_p_stStruct->hCineinfo->ucVolIAFlags & C_VolIAFlags_InitJustCopiedInCurrent) ||
		(_p_stStruct->hCineinfoWork->uwIAFlags & C_IAFlags_NoAverageMoveTgtPerso) ||
		((ucChannel == C_ucUnknownChannel) && (!M_GetMSHandle(_hPerso, Dynam))) ||
		(ucChannel != C_ucUnknownChannel))
	{
		MTH3D_M_vCopyVector(_p_stTargetedPersoPos, _p_stTargetedPersoRealPos);
	}
	else
	{
		CAM_fn_vAveragePosition(_p_stStruct->hCineinfo, CAM_C_xAverageForComputePos, _p_stTargetedPersoPos);
	}

	MTH3D_M_vCopyVector(&stTempVector, &_p_stStruct->hCineinfoWork->stShiftPos);
	POS_fn_vRotateVector(&stTempVector, HIE_fn_hGetSuperObjectGlobalMatrix(_hPerso), &stTempVector);

	MTH3D_M_vAddVector(_p_stTargetedPersoPos, _p_stTargetedPersoPos, &stTempVector);
	MTH3D_M_vAddVector(_p_stTargetedPersoRealPos, _p_stTargetedPersoRealPos, &stTempVector);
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

void CAM_fn_vRotateCameraAxis(struct MTH3D_tdstVector_ *_p_stCameraAxis, MTH_tdxReal _xHorAngle, MTH_tdxReal _xVerAngle, struct MTH3D_tdstVector_ *_p_stRefAxisZ)
{
	struct MTH_stRotation	stRotation;

	stRotation.m_xAngle = _xHorAngle;
	MTH3D_M_vCopyVector(&stRotation.m_stAxis, _p_stRefAxisZ);
	MTH_p_stRotationMulVector(&stRotation, _p_stCameraAxis, _p_stCameraAxis);

	MTH3D_M_vCrossProductVectorWithoutBuffer(&stRotation.m_stAxis, _p_stCameraAxis, _p_stRefAxisZ);
	MTH3D_M_vNormalizeVector(&stRotation.m_stAxis, &stRotation.m_stAxis);
	stRotation.m_xAngle = _xVerAngle;
	MTH_p_stRotationMulVector(&stRotation, _p_stCameraAxis, _p_stCameraAxis);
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

char CAM_fn_cDynChangeTheta(struct CAM_tdstUpdateCamera_ *_p_stStruct, struct MTH3D_tdstVector_ *_p_stTestedPos)
{

	struct MTH3D_tdstVector_		stMove, stRef, stSightAxis;
	struct MTH3D_tdstVector_		stNormal;
	MTH_tdxReal				xAngle, xThetaAngle;
	MTH_tdxReal				xCos;

	if(!CAM_fn_bPersoOnFace(_p_stStruct->hCineinfoWork->hSuperObjectTargeted, &stNormal))
		return 0;

	CAM_fn_vComputeRefAxis(_p_stStruct, &stSightAxis);
	CAM_fn_vComputeProjection(&stMove, &stSightAxis, &stNormal);
	MTH3D_M_vNormalizeVector(&stMove, &stMove);

	MTH3D_M_vSetVectorElements(&stRef, MTH_C_ZERO, MTH_C_ZERO, MTH_C_ONE);
	xAngle = CAM_fn_xComputeRotation(&stRef, &stMove, NULL);
	xAngle = MTH_M_xSub(xAngle, MTH_C_PiBy2);

	MTH3D_M_vSubVector(&stRef, &_p_stStruct->stTargetedPersoPos, _p_stTestedPos);
	MTH3D_M_vNormalizeVector(&stRef, &stRef);
	xCos = MTH3D_M_xDotProductVector(&stRef, &stMove);
	xAngle = MTH_M_xMul(xAngle, xCos);

	if(_p_stStruct->hCineinfo->ucPerIAFlags & C_PerIAFlags_VisibilityCopied)
		xThetaAngle = _p_stStruct->hCineinfoVisibility->xAngleTheta;
	else

		xThetaAngle = _p_stStruct->hCineinfoWork->xAngleTheta;

	if(MTH_M_bLess(MTH_M_xMul(xThetaAngle, xAngle), MTH_C_ZERO))
	{
		xAngle = xAngle;
	}
	else if (MTH_M_bLessEqual(MTH_M_xAbs(xThetaAngle), MTH_M_xAbs(xAngle)))
	{
		xAngle = MTH_M_xSub(xAngle, xThetaAngle);
	}
	else
	{
		xAngle = MTH_C_ZERO;
		return 0;
	}

	_p_stStruct->hCineinfoWork->xAngleTheta = MTH_M_xAdd(xThetaAngle, xAngle);
	return 1;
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

void CAM_fn_vComputeMovePos(struct CAM_tdstUpdateCamera_ *_p_stStruct)
{

    struct MTH3D_tdstVector_		stDir;
    struct MTH3D_tdstVector_		stCamTargetVector;
    MTH_tdxReal				xNorm;
    MTH_tdxReal				xDistMin;
    MTH_tdxReal				xDistMax;
    MTH_tdxReal				xAlphaAngle, xThetaAngle;

    if (_p_stStruct->hCineinfoWork->uwIAFlags & C_IAFlags_PositionIsAlreadyComputed)
    {
        if(cRefAxisIsAlreadyComputed)
        {
            MTH3D_M_vNormalizeVector(&_p_stStruct->stCptPos.stRefAxisZ, &_p_stStruct->hCineinfo->stForceRefAxisZ);
        }
        else
        {
            MTH3D_M_vSetVectorElements(&_p_stStruct->stCptPos.stRefAxisZ, MTH_C_ZERO, MTH_C_ZERO, MTH_C_ONE);
        }

        cNoDynChangeTheta = 1;

        MTH3D_M_vCopyVector(&_p_stStruct->stWantedCameraPos, &_p_stStruct->hCineinfo->stForcePosition);
        MTH3D_M_vSubVector(&_p_stStruct->stCptPos.stMovePos, &_p_stStruct->stWantedCameraPos, &_p_stStruct->stCurrentCameraPos);
    }

    else if(!_p_stStruct->hCineinfoWork->hSuperObjectTargeted)
    {
        if(cRefAxisIsAlreadyComputed)
        {
            MTH3D_M_vNormalizeVector(&_p_stStruct->stCptPos.stRefAxisZ, &_p_stStruct->hCineinfo->stForceRefAxisZ);
        }
        else
        {
            MTH3D_M_vSetVectorElements(&_p_stStruct->stCptPos.stRefAxisZ, MTH_C_ZERO, MTH_C_ZERO, MTH_C_ONE);
        }

        CAM_fn_vComputeRefAxis(_p_stStruct, &stDir);
        MTH3D_M_vCopyVector(&_p_stStruct->stWantedCameraPos, &_p_stStruct->stCurrentCameraPos);
        MTH3D_M_vNullVector(&_p_stStruct->stCptPos.stMovePos);
    }

    else
    {

        MTH3D_M_vSubVector(&stCamTargetVector, &_p_stStruct->stCurrentCameraPos, &_p_stStruct->stTargetedPersoPos);

        if ((stCamTargetVector.xX == _p_stStruct->stCptPos.stRefAxisZ.xX) &&
        (stCamTargetVector.xY == _p_stStruct->stCptPos.stRefAxisZ.xY))

        stCamTargetVector.xX += MTH_C_Inv2;

        CAM_fn_vComputeRefAxis(_p_stStruct, &stDir);

        CAM_fn_vComputeCameraAxisAngles(_p_stStruct, &stDir, &stCamTargetVector, &xAlphaAngle, &xThetaAngle);

        CAM_fn_vRotateCameraAxis(&stDir, xAlphaAngle, xThetaAngle, &_p_stStruct->stCptPos.stRefAxisZ);

        xNorm = MTH3D_M_xSqrVector(&stCamTargetVector);

        xDistMin = _p_stStruct->hCineinfoWork->xDistMin;
        xDistMax = _p_stStruct->hCineinfoWork->xDistMax;

        if (MTH_M_bLess(xNorm, MTH_M_xSqr(xDistMin)))
            xNorm = xDistMin;
        else if (MTH_M_bGreater(xNorm, MTH_M_xSqr(xDistMax)))
            xNorm = xDistMax;
        else
            xNorm = MTH_M_xSqrt(xNorm);

        if (MTH_M_bLessEqual(xNorm,  MTH_M_xConstFloatToReal(0.01f)))
            xNorm = MTH_M_xConstFloatToReal(0.01f);

        MTH3D_M_vMulScalarVector(&stDir, xNorm, &stDir);

        MTH3D_M_vAddVector(&_p_stStruct->stWantedCameraPos, &_p_stStruct->stTargetedPersoPos, &stDir);
        CAM_fn_vTakeCareOfCameraAltitude(_p_stStruct->hCineinfo, &_p_stStruct->stWantedCameraPos);
        MTH3D_M_vSubVector(&_p_stStruct->stCptPos.stMovePos, &_p_stStruct->stWantedCameraPos, &_p_stStruct->stCurrentCameraPos);
    }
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

void CAM_fn_vComputeSpeed(struct CAM_tdstUpdateCamera_ *_p_stStruct)
{

	struct MTH3D_tdstVector_			stTempVector, stTempVector1, stMoveTgt;
	MTH_tdxReal					xNorm, xAngle, xDot, xNorm2;

	if(_p_stStruct->hCineinfoWork->uwIAFlags & C_IAFlags_NoDynSpeed)
	{
		_p_stStruct->stCptPos.xLinearSpeed = _p_stStruct->hCineinfoWork->xLinearSpeed;
		_p_stStruct->stCptPos.xAngularSpeed = _p_stStruct->hCineinfoWork->xAngularSpeed;
		_p_stStruct->stCptPos.xTargetSpeed = _p_stStruct->hCineinfoWork->xTargetSpeed;
		return;
	}

	if ((_p_stStruct->hCineinfoWork->uwIAFlags & C_IAFlags_PositionIsAlreadyComputed) ||
		(_p_stStruct->hCineinfoWork->hSuperObjectTargeted == NULL))
	{
		_p_stStruct->stCptPos.xLinearSpeed = _p_stStruct->hCineinfoWork->xLinearSpeed;
		_p_stStruct->stCptPos.xAngularSpeed = _p_stStruct->hCineinfoWork->xAngularSpeed;
	}
	else
	{

		xNorm = MTH_C_ZERO;
		if(!(_p_stStruct->hCineinfoWork->uwDNMFlags & DNM_CAM_C_NoLinearParsing))
		{
			MTH3D_M_vSubVector(&stTempVector, &_p_stStruct->stWantedCameraPos, &_p_stStruct->stCurrentCameraPos);
			xNorm = MTH3D_M_xNormVector(&stTempVector);

			xNorm = MTH_M_xMul(xNorm, CAM_C_xDynSpeed_LinearFactNorm);
			if(MTH_M_bGreater(xNorm, CAM_C_xDynSpeed_LinearMax))
				xNorm = CAM_C_xDynSpeed_LinearMax;

			CAM_fn_bPersoIsMoving(_p_stStruct, &stTempVector);
			xNorm2 = MTH3D_M_xNormVector(&stTempVector);
			if(MTH_M_bLess(xNorm, MTH_M_xMul(xNorm2, CAM_C_xDynSpeed_LinearMulPerso)))
				xNorm = MTH_M_xMul(xNorm2, CAM_C_xDynSpeed_LinearMulPerso);
		}
		_p_stStruct->stCptPos.xLinearSpeed = xNorm;

		if(!(_p_stStruct->hCineinfoWork->uwDNMFlags & DNM_CAM_C_NoAngularParsing))
		{
			xNorm = MTH_C_ZERO;
			MTH3D_M_vSubVector(&stTempVector, &_p_stStruct->stTargetedPersoPos, &_p_stStruct->stCurrentCameraPos);
			if(!MTH3D_M_bIsNullVector(&stTempVector))
			{
				if (!MTH3D_M_bIsNullVector(&stTempVector))
					MTH3D_M_vNormalizeVector(&stTempVector, &stTempVector);
				MTH3D_M_vSubVector(&stTempVector1, &_p_stStruct->stTargetedPersoPos, &_p_stStruct->stWantedCameraPos);
				if (!MTH3D_M_bIsNullVector(&stTempVector1))
					MTH3D_M_vNormalizeVector(&stTempVector1, &stTempVector1);
				xNorm = CAM_fn_xComputeRotation(&stTempVector, &stTempVector1, NULL);
			}

			xNorm = MTH_M_xMul(xNorm, CAM_C_xDynSpeed_AngularFactNorm);
			if(MTH_M_bGreater(xNorm, CAM_C_xDynSpeed_AngularMax))
				xNorm = CAM_C_xDynSpeed_AngularMax;

			CAM_fn_bPersoIsTurning(_p_stStruct->hCineinfoWork->hSuperObjectTargeted, &xAngle);
			if(MTH_M_bLess(xNorm, MTH_M_xMul(xAngle, CAM_C_xDynSpeed_AngularMulPerso)))
				xNorm = xAngle;

			xAngle = _p_stStruct->hCineinfoWork->xDistMin;
			MTH3D_M_vSubVector(&stTempVector, &_p_stStruct->stTargetedPersoPos, &_p_stStruct->stCurrentCameraPos);
			xAngle = MTH_M_xSub(xAngle, MTH3D_M_xNormVector(&stTempVector));
			if(MTH_M_bGreater(xAngle, MTH_C_ONE))
				xNorm = MTH_M_xDiv(xNorm, xAngle);
			else if(MTH_M_bLess(xAngle, MTH_M_xNeg(MTH_C_ONE)))
				xNorm = MTH_M_xMul(xNorm, MTH_M_xAbs(xAngle));
		}
		_p_stStruct->stCptPos.xAngularSpeed = xNorm;
	}

	if ((_p_stStruct->hCineinfo->ucPerIAFlags & C_IAFlags_TargetIsAlreadyComputed) ||
		(_p_stStruct->hCineinfoWork->hSuperObjectTargeted == NULL))
	{
		_p_stStruct->stCptPos.xTargetSpeed = _p_stStruct->hCineinfoWork->xTargetSpeed;
	}
	else
	{
		xNorm = MTH_C_ZERO;
		MTH3D_M_vNullVector(&stMoveTgt);
		if(!(_p_stStruct->hCineinfoWork->uwDNMFlags & DNM_CAM_C_NoTargetParsing))
		{
			MTH3D_M_vCopyVector(&stTempVector, DNM_M_p_stCPDGetTarget((struct DNM_stParsingDatas *)fn_p_stDynamGetParsingDatas(M_GetMSHandle(_p_stStruct->hSuperObjCamera, Dynam))));
			MTH3D_M_vSubVector(&stTempVector, &_p_stStruct->stCptPos.stTarget, &stTempVector);
			xNorm = MTH3D_M_xNormVector(&stTempVector);
			MTH3D_M_vCopyVector(&stMoveTgt, &stTempVector);
		}

		xNorm = MTH_M_xMul(xNorm, CAM_C_xDynSpeed_TargetFactNorm);
		if(MTH_M_bGreater(xNorm, CAM_C_xDynSpeed_TargetMax))
			xNorm = CAM_C_xDynSpeed_TargetMax;

		CAM_fn_bPersoIsMoving(_p_stStruct, &stTempVector);
		if(MTH_M_bLess(xNorm, MTH_M_xMul(MTH3D_M_xNormVector(&stTempVector), CAM_C_xDynSpeed_TargetMulPerso)))
			xNorm = MTH_M_xMul(MTH3D_M_xNormVector(&stTempVector), CAM_C_xDynSpeed_TargetMulPerso);

		_p_stStruct->stCptPos.xTargetSpeed = xNorm;

		if((!MTH3D_M_bIsNullVector(&stMoveTgt)) && (!MTH3D_M_bIsNullVector(DNM_M_p_stReportGetLastTgtMove(_p_stStruct->p_stReport))))
		{
			xDot = MTH3D_M_xDotProductVector(&stMoveTgt, DNM_M_p_stReportGetLastTgtMove(_p_stStruct->p_stReport));
			if(MTH_M_bLess(xDot, MTH_M_xConstFloatToReal(-0.9f)))
			{
				_p_stStruct->hCineinfoWork->xTargetDecreaseSpeed = MTH_M_xLongToReal(40);
				_p_stStruct->hCineinfoWork->xTargetIncreaseSpeed = MTH_M_xLongToReal(40);
			}
		}
	}
}

void CAM_fn_vConstraintMoveAfterVisFailure(struct CAM_tdstUpdateCamera_ *_p_stStruct)
{

	struct MTH3D_tdstVector_			stTempVector, stTempVector1;

	if((_p_stStruct->cTgtPersoIsMovingRelative) && (!(CONSTANT_NOVISPROJ)))
	{
		MTH3D_M_vSubVector(&stTempVector, &_p_stStruct->stWantedCameraPos, &_p_stStruct->hCineinfo->stLastFailedWanted);
		MTH3D_M_vSubVector(&stTempVector1, &_p_stStruct->stTargetedPersoPos, &_p_stStruct->hCineinfo->stLastFailedWanted);

		if((!MTH3D_M_bIsNullVector(&stTempVector)) && (!MTH3D_M_bIsNullVector(&stTempVector1)))
		{
			MTH3D_M_vNormalizeVector(&stTempVector1, &stTempVector1);
			MTH3D_M_vMulScalarVector(&stTempVector, MTH3D_M_xDotProductVector(&stTempVector, &stTempVector1), &stTempVector1);
			MTH3D_M_vAddVector(&stTempVector, &stTempVector, &_p_stStruct->hCineinfo->stLastFailedWanted);
		}
		else
		{
			MTH3D_M_vCopyVector(&stTempVector, &_p_stStruct->hCineinfo->stLastFailedWanted);
		}
	}

	else
	{
		MTH3D_M_vCopyVector(&stTempVector, &_p_stStruct->hCineinfo->stLastFailedWanted);
	}

	MTH3D_M_vSubVector(&_p_stStruct->stCptPos.stMovePos, &stTempVector, &_p_stStruct->stCurrentCameraPos);
	MTH3D_M_vCopyVector(&_p_stStruct->stWantedCameraPos, &stTempVector);
	CAM_fn_vComputeCineinfoCurrentForAPosition(_p_stStruct, &stTempVector);

	MTH3D_M_vCopyVector(&_p_stStruct->hCineinfo->stLastFailedWanted, &_p_stStruct->stWantedCameraPos);
}

char CAM_fn_cConstraintMoveCutTestAngle(struct CAM_tdstUpdateCamera_ *_p_stStruct, MTH_tdxReal _xAngle)
{

	struct tdstInternalStructurCineinfo_	stTemp;
	struct CAM_tdstUpdateCamera_					stStruct;
	char									cMode;
	struct MTH3D_tdstVector_						stTempVector, stTempVector1;

	stTemp = *_p_stStruct->hCineinfoWork;
	stTemp.xAngleAlpha = _xAngle;
	CAM_fn_vInitCameraStructure(_p_stStruct->hSuperObjCamera, &stStruct);
	stStruct.hCineinfoWork = &stTemp;

	CAM_fn_vComputeReferencePoint(&stStruct);
	CAM_fn_vComputeMovePosWithDynTheta(&stStruct);

	if(cJustBetterPos)
	{
		MTH3D_M_vSubVector(&stTempVector, &_p_stStruct->hCineinfo->stLastFailedOrigin, &_p_stStruct->stCurrentCameraPos);
		MTH3D_M_vSubVector(&stTempVector1, &_p_stStruct->hCineinfo->stLastFailedOrigin, &stStruct.stWantedCameraPos);
		if(MTH_M_bGreater(MTH3D_M_xNormVector(&stTempVector), MTH3D_M_xNormVector(&stTempVector1)))
			return 0;
	}

	cMode = 0;
	if ((_p_stStruct->hCineinfo->ucPerIAFlags & C_PerIAFlags_NoShift) &&
		(_p_stStruct->hCineinfo->eState == CAM_e_State_GoToComputedOptimal))
	{
		cMode = C_mode_MUSTGO|C_mode_MUSTSEE;

		if(_p_stStruct->hCineinfoWork->uwIAFlags & C_IAFlags_NoVisibility)
			cMode &= ~C_mode_MUSTSEE;
	}

	if (CAM_fn_cIsWantedPosIncorrect(&stStruct, &stStruct.stWantedCameraPos, cMode))
		return 0;

	MTH3D_M_vCopyVector(&_p_stStruct->stWantedCameraPos, &stStruct.stWantedCameraPos);
	MTH3D_M_vCopyVector(&_p_stStruct->stCptPos.stMovePos, &stStruct.stCptPos.stMovePos);
	return 1;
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

void CAM_fn_vTakeCareOfFather(struct CAM_tdstUpdateCamera_ *_p_stStruct)
{
	struct HIE_tdstSuperObject_			*hFather;

	hFather = CAM_fn_hGetFather(_p_stStruct->hCineinfoWork->hSuperObjectTargeted);
}

void CAM_fn_vUpdateGeneralCamera(struct CAM_tdstUpdateCamera_ *_p_stStruct)
{

	struct MTH3D_tdstVector_	stMoveVector;

recom:

	cCanTestStatic = 1;

	CAM_fn_vTakeCareOfFather(_p_stStruct);

	MTH3D_M_vCopyVector(&stMoveVector, DNM_M_p_stReportGetLastMove(_p_stStruct->p_stReport));
	if(MTH_M_bLess(MTH3D_M_xNormVector(&stMoveVector), CAM_C_xMinLinearSpeedCamera))
	{
		_p_stStruct->hCineinfo->ucVolIAFlags |= C_VolIAFlags_CameraNotMove;

		if(MTH_M_bLess(_p_stStruct->hCineinfo->xCounter4,CAM_C_xTickTimeFindBetterPosIfNoMove))
		{
			_p_stStruct->hCineinfo->xCounter4 = MTH_M_xAdd(_p_stStruct->hCineinfo->xCounter4,MTH_M_xLongToReal(g_stEngineStructure.stEngineTimer.ulUsefulDeltaTime));
		}
	}
	else
	{
		_p_stStruct->hCineinfo->xCounter4 = MTH_C_ZERO;
	}

	if (g_ucIsEdInGhostMode)
	{
		CAM_fn_vInitCompleteCineinfo(_p_stStruct->hCineinfo);
		*_p_stStruct->hCineinfo->hWork = *_p_stStruct->hCineinfo->hCurrent;
		_p_stStruct->hCineinfoWork->xDistMin = MTH_C_2;
		_p_stStruct->hCineinfoWork->xDistMax = MTH_C_2;
		_p_stStruct->hCineinfoWork->xAngleAlpha = MTH_C_ZERO;
		_p_stStruct->hCineinfoWork->xAngleShiftAlpha = MTH_C_ZERO;
		_p_stStruct->hCineinfoWork->xAngleTheta = MTH_C_ZERO;
		_p_stStruct->hCineinfoWork->xAngleShiftTheta = MTH_C_ZERO;
		_p_stStruct->hCineinfoWork->uwDNMFlags = DNM_CAM_C_NoLinearParsing|DNM_CAM_C_NoAngularParsing|DNM_CAM_C_NoTargetParsing|DNM_CAM_C_NoObstacle;
		_p_stStruct->hCineinfoWork->uwIAFlags = C_IAFlags_NoVisibility|C_IAFlags_NoAverageMoveTgtPerso;
		_p_stStruct->hCineinfo->ucPerIAFlags = 0;
		_p_stStruct->hCineinfo->ucVolIAFlags = 0;
		_p_stStruct->hCineinfo->eState = CAM_e_TempState_GhostMode;
	}

	if ((_p_stStruct->hCineinfoWork->hSuperObjectTargeted) &&
		(_p_stStruct->hCineinfoWork->hSecondSuperObjectTargeted))
	{
		_p_stStruct->hCineinfo->ucPerIAFlags &= ~C_PerIAFlags_ConstraintMoveVisFailure;
		_p_stStruct->hCineinfoWork->uwIAFlags |= C_IAFlags_NoVisibility;
		_p_stStruct->hCineinfo->eState = CAM_e_TempState_ApexMode;
	}

	cRefAxisIsAlreadyComputed = _p_stStruct->hCineinfoWork->uwIAFlags & C_IAFlags_RefAxisIsAlreadyComputed ? 1 : 0;
	cNoDynChangeTheta = _p_stStruct->hCineinfoWork->uwIAFlags & C_IAFlags_NoDynChangeTheta ? 1 : 0;

	CAM_fn_vComputeReferencePoint(_p_stStruct);
	CAM_fn_vComputeTarget(_p_stStruct);
	CAM_fn_vComputeRealWantedPos(_p_stStruct);

	CAM_fn_vComputeMovePos(_p_stStruct);

	if ((!((_p_stStruct)->hCineinfo->ucVolIAFlags & C_VolIAFlags_InitJustCopiedInCurrent)) &&
		((_p_stStruct)->hCineinfoWork->hSuperObjectTargeted) &&
		(!cNoDynChangeTheta) &&
		(!(_p_stStruct->hCineinfo->ucPerIAFlags & C_PerIAFlags_ConstraintMoveVisFailure)) &&
		(!(_p_stStruct->hCineinfoWork->uwIAFlags & C_IAFlags_PositionIsAlreadyComputed)))
	{
		if(CAM_fn_cDynChangeTheta(_p_stStruct, &_p_stStruct->stWantedCameraPos))
			CAM_fn_vComputeMovePos(_p_stStruct);
	}

	if ((_p_stStruct->hCineinfo->ucPerIAFlags & C_PerIAFlags_NoShift) ||
		(_p_stStruct->hCineinfoWork->uwIAFlags & C_IAFlags_NoShiftUntilPosReached))
	{
		if ((_p_stStruct->hCineinfoWork->uwIAFlags & C_IAFlags_TargetIsAlreadyComputed) ||
			(_p_stStruct->hCineinfoWork->uwIAFlags & C_IAFlags_PositionIsAlreadyComputed) ||
			(_p_stStruct->hCineinfo->ucVolIAFlags & C_VolIAFlags_InitJustCopiedInCurrent) ||
			CAM_fn_bEqualVectorWithEpsilon(&_p_stStruct->stCurrentCameraPos,
												&_p_stStruct->stWantedCameraPos,
												CAM_C_xEpsilonForEqualVectors))
		{
			_p_stStruct->hCineinfoCurrent->uwIAFlags &= ~C_IAFlags_NoShiftUntilPosReached;
			_p_stStruct->hCineinfoWork->uwIAFlags &= ~C_IAFlags_NoShiftUntilPosReached;
			_p_stStruct->hCineinfo->ucPerIAFlags &= ~C_PerIAFlags_NoShift;
			_p_stStruct->hCineinfo->cLastCutAngleSens = 0;
		}
	}

	if ((CONSTANT_NORMALIFJOIN) &&
		(_p_stStruct->hCineinfo->eState == CAM_e_State_GoToComputedOptimal) &&
		(_p_stStruct->cTgtPersoIsMovingRelative))
	{
		if (CAM_fn_bEqualVectorWithEpsilon(
				&_p_stStruct->stCurrentCameraPos,
				&_p_stStruct->stWantedCameraPos,
				CAM_C_xEpsilonForEqualVectors))
		{
			if (_p_stStruct->hCineinfo->ucPerIAFlags & C_PerIAFlags_VisibilityCopied)
				CAM_fn_vSetCineinfoCurrentFromVisibility(_p_stStruct->hCineinfo);

			_p_stStruct->hCineinfo->ucPerIAFlags &= ~C_PerIAFlags_ConstraintMoveVisFailure;
			_p_stStruct->hCineinfo->ucVolIAFlags &= ~C_VolIAFlags_CurrentAlreadyCopiedInWork;
			_p_stStruct->hCineinfo->eState = CAM_e_State_GoToOptimal;

			goto recom;
		}
	}

	switch(_p_stStruct->hCineinfo->eState)
	{
		case CAM_e_State_GoToOptimal:
		case CAM_e_State_GoToComputedOptimal:

			CAM_fn_vTestBadVisibility(_p_stStruct);
			CAM_fn_vTestBadDistance(_p_stStruct);
			CAM_fn_vTestOppositeCollision(_p_stStruct);
			break;
		default:
		  break;
	}

	switch(_p_stStruct->hCineinfo->eState)
	{
		case CAM_e_State_GoToOptimal:

			CAM_fn_vConstraintMove(_p_stStruct);
			break;

		case CAM_e_State_GoToComputedOptimal:

			CAM_fn_vCheckForABetterPos(_p_stStruct);
			CAM_fn_vConstraintMove(_p_stStruct);
			break;

		case CAM_e_State_FailureVisibility:
			CAM_fn_vComputeFailureVisibility(_p_stStruct);
			break;

		case CAM_e_TempState_ApexMode:

			_p_stStruct->hCineinfo->eState = CAM_e_State_GoToOptimal;
			break;

		case CAM_e_TempState_GhostMode:

			_p_stStruct->hCineinfo->eState = CAM_e_State_GoToOptimal;
			break;

		default:
			break;
	}

	CAM_fn_vComputeSpeed(_p_stStruct);

	if ((_p_stStruct->hCineinfoWork->uwIAFlags & C_IAFlags_TargetIsAlreadyComputed) ||
		(_p_stStruct->hCineinfoWork->uwIAFlags & C_IAFlags_PositionIsAlreadyComputed) ||
		(_p_stStruct->hCineinfo->ucVolIAFlags & C_VolIAFlags_InitJustCopiedInCurrent) ||
		(_p_stStruct->hCineinfo->eState == CAM_e_State_GoToOptimal))
	{
		MTH3D_M_vNullVector(&_p_stStruct->hCineinfo->stLastFailedOrigin);
		MTH3D_M_vNullVector(&_p_stStruct->hCineinfo->stLastFailedWanted);
		_p_stStruct->hCineinfo->xCounter1 = MTH_C_ZERO;
		_p_stStruct->hCineinfo->xCounter3 = MTH_C_ZERO;
		_p_stStruct->hCineinfo->ucPerIAFlags &= ~C_PerIAFlags_ConstraintMoveVisFailure;
	}

	cJustBetterPos = 0;
}
