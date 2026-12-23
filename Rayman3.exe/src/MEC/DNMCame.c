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

#define MTH3D_M_vNormalizeVector(VectDest, VectA)                                  \
         {																		   \
			register MTH_tdxReal inv_norm= MTH3D_M_xInvNormVector( VectA);         \
			MTH3D_M_vMulScalarVector(VectDest, (inv_norm), VectA );                \
         }
#define MTH3D_M_xInvNormVector( VectA )                                         \
                        MTH_M_xInvSqrt( MTH3D_M_xSqrVector( VectA ) )
#define MTH3D_M_xSqrVector( VectA)                                              \
                MTH_M_xAdd(                                                     \
                 MTH_M_xAdd(                                                    \
                        MTH_M_xSqr((VectA)->xX),                                \
            MTH_M_xSqr((VectA)->xY)                                             \
                           ),                                                   \
                MTH_M_xSqr((VectA)->xZ) )
#define MTH3D_M_xNormVector( VectA )                                            \
                        MTH_M_xSqrt( MTH3D_M_xSqrVector( VectA ) )

static __inline
void POS_fn_vGetTranslationVector( struct MAT_tdstTransformation_* _hMatrix, struct MTH3D_tdstVector_ *_p_stTrs )
{
	struct MTH3D_tdstVector_ *p_stColumn = POS_fn_p_stGetTranslationVector( _hMatrix );
	MTH3D_M_vCopyVector( _p_stTrs, p_stColumn );
}

static __inline GEO_tdxHandleToMatrix HIE_fn_hGetSuperObjectGlobalMatrix(struct HIE_tdstSuperObject_ *_hSprObj)
{
	return HIE_M_xGetSuperObjectMember(_hSprObj,hGlobalMatrix);
}

MTH_tdxReal CAM_fn_xComputeHorizontalAngle(
	struct MTH3D_tdstVector_	*_p_stOrgVector,
	struct MTH3D_tdstVector_	*_p_stDestVector,
	struct MTH3D_tdstVector_	*_p_stAxisZ)
{

	struct MTH3D_tdstVector_	stVect1, stVect2, stAxisZ;
	struct MTH_stRotation	stRotation;
	MTH_tdxReal			xAngle;

	MTH3D_M_vCopyVector(&stVect1,_p_stOrgVector);
	MTH3D_M_vCopyVector(&stVect2,_p_stDestVector);
	MTH3D_M_vCopyVector(&stAxisZ,_p_stAxisZ);

	MTH_fn_vVectorPlaneProjection(&stVect1, &stVect1, &stAxisZ, &stAxisZ);

	if (!MEC_fn_bIsNullVector(&stVect1))
	{
		MTH3D_M_vNormalizeVector(&stVect1, &stVect1);
	}
	else
	{
		return(MTH_C_ZERO);
	}

	MTH_fn_vVectorPlaneProjection(&stVect2, &stVect2, &stAxisZ, &stAxisZ);

	if (!MEC_fn_bIsNullVector(&stVect2))
	{
		MTH3D_M_vNormalizeVector(&stVect2, &stVect2);
	}
	else
	{
		return(MTH_C_ZERO);
	}

	MTH_p_stRotationComputeRotationWith2Vectors(&stRotation, &stVect1, &stVect2);

	xAngle = MTH_M_xRotationGetAngle(&stRotation);

	if(MTH_M_bLessZero(MTH3D_M_xDotProductVector(MTH_M_p_stRotationGetAxis(&stRotation), &stAxisZ)))
		xAngle = MTH_M_xNeg(xAngle);

	return (xAngle);
}

void __cdecl DNM_fn_vDynamicsTakeCareOfLastMove (struct MTH3D_tdstVector_ *_p_stShiftingResult, struct MTH3D_tdstVector_ *_p_stLastShifting, MTH_tdxReal _xCutAngleFactor)
{
	struct MTH3D_tdstVector_ stTempVector, stTempVector1;
	struct MTH_stRotation stRotation;
	MTH_tdxReal xNormShiftingResult, xNormLastShiftingResult;

	if(_xCutAngleFactor == MTH_C_ONE)
		return;

	xNormShiftingResult = MTH3D_M_xNormVector(_p_stShiftingResult);
	xNormLastShiftingResult = MTH3D_M_xNormVector(_p_stLastShifting);

	if ((MTH_M_bGreater(xNormShiftingResult, MTH_M_xConstFloatToReal(0.1f))) &&
	    (MTH_M_bGreater(xNormLastShiftingResult, MTH_M_xConstFloatToReal(0.1f))) &&
	    (MTH_M_bGreater(_xCutAngleFactor, MTH_C_ZERO)))
	{
		MTH3D_M_vDivScalarVector(&stTempVector, _p_stShiftingResult, xNormShiftingResult);
		MTH3D_M_vDivScalarVector(&stTempVector1, _p_stLastShifting, xNormLastShiftingResult);

		MTH_p_stRotationComputeRotationWith2Vectors(&stRotation, &stTempVector1, &stTempVector);

		stRotation.m_xAngle = MTH_M_xDiv(stRotation.m_xAngle, _xCutAngleFactor);
		MTH_p_stRotationMulVector(&stRotation, &stTempVector1, &stTempVector);
		MTH3D_M_vNormalizeVector(&stTempVector, &stTempVector);

		MTH3D_M_vMulScalarVector(_p_stShiftingResult, xNormShiftingResult, &stTempVector);
	}
}

void __cdecl DNM_fn_vDynamicsCameraPositionParsing (
	MTH_tdxReal _xSpeed, MTH_tdxReal _xIncSpeed, MTH_tdxReal _xDecSpeed, MTH_tdxReal _xLastNorm,
	char _cIgnoreParsing, char _cIgnoreInertia,
	struct MTH3D_tdstVector_ *_p_stActualPos, struct MTH3D_tdstVector_ *_p_stShiftingSrc,
	struct MTH3D_tdstVector_ *_p_stDestPos, struct MTH3D_tdstVector_ *_p_stShiftingResult)
{
	MTH_tdxReal xNorm, xNormSrc, xTmpNorm;
	MTH_tdxReal xFactAccel, xInt;
	MTH_tdxReal xNormWanted;
	ACP_tdxBool bNormWantedIsModified = FALSE;
	MTH_tdxReal xScale;

	xNormWanted = xNormSrc = MTH3D_M_xNormVector(_p_stShiftingSrc);

	if((_cIgnoreParsing) || (MTH_M_bLessEqual(xNormSrc, MTH_M_xConstFloatToReal(0.001f))))
	{
		MTH3D_M_vAddVector(_p_stDestPos, _p_stActualPos, _p_stShiftingSrc);
		MTH3D_M_vCopyVector(_p_stShiftingResult, _p_stShiftingSrc);
		return;
	}

	if (MTH_M_bEqualZero(_xSpeed))
	{
		MTH3D_M_vCopyVector(_p_stDestPos, _p_stActualPos);
		MTH3D_M_vNullVector(_p_stShiftingSrc);
		return;
	}

	MTH3D_M_vCopyVector(_p_stShiftingResult, _p_stShiftingSrc);

	if (MTH_M_bGreater(xNormSrc, _xSpeed))
	{
		xNormWanted = _xSpeed;
		bNormWantedIsModified = TRUE;
	}

	if (!_cIgnoreInertia)
	{

		xNorm = xNormSrc;
		if (!MTH_M_bIsNull(_xDecSpeed))
		{
			xInt = MTH_M_xMul(_xSpeed, _xDecSpeed);
			if (MTH_M_bLess(xNorm, xInt))
			{
				xNorm = MTH_M_xDiv(xNorm, _xDecSpeed);
				if (MTH_M_bGreater(xNorm, MTH_M_xConstFloatToReal(0.001f)) && MTH_M_bLess(xNorm, xNormWanted))
				{
					bNormWantedIsModified = TRUE;
					xNormWanted = xNorm;
				}
			}
		}

		if (!MTH_M_bIsNull(_xIncSpeed))
		{
			xFactAccel = MTH_M_xDiv(_xSpeed, _xIncSpeed);
			if (MTH_M_bGreater(xNormWanted, (xTmpNorm = MTH_M_xAdd(_xLastNorm, xFactAccel))))
			{
				bNormWantedIsModified = TRUE;
				xNormWanted = xTmpNorm;
			}
		}
	}

	if (bNormWantedIsModified)
	{

		xScale = MTH_M_xDiv(xNormWanted, xNormSrc);
		MTH3D_M_vMulScalarVector(_p_stShiftingResult, xScale, _p_stShiftingResult);
	}

	MTH3D_M_vAddVector(_p_stDestPos, _p_stActualPos, _p_stShiftingResult);
}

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

struct DNM_stDynamics * __cdecl DNM_p_stDynamicsCameraParsing (
	struct DNM_stDynamics *_p_stDynamics,
	struct HIE_tdstSuperObject_* _h_SupObj,
	struct DNM_stParsingDatas *_p_stExternData,
	DNM_tdxHandleToMecIdentityCard _h_MecIdCard,
	MTH_tdxReal _xDT)
{
	struct DNM_stReport *p_stReport;
	struct stMACDPID *p_stDNMMACDPID;
	struct MTH3D_tdstVector_ stPreviousPos;
	struct MTH3D_tdstVector_ stShiftingSrc, stShiftingResult;
	struct MTH3D_tdstVector_ stTempVector, stYVector;
	struct MAT_tdstTransformation_ *p_stGlobalMatrix;
	MTH_tdxReal xSpeed, xAngle, xNorm;
	struct MTH3D_tdstVector_ stTempVector1, stTempVector2;
	struct MTH_stRotation stRotation;
	struct MTH3D_tdstVector_ stDNMTempVector;

	p_stReport = DNM_M_p_stDynamicsGetReport(_p_stDynamics);
	p_stDNMMACDPID = DNM_M_p_stDynamicsGetExternalDatas(_p_stDynamics);

	p_stGlobalMatrix = HIE_fn_hGetSuperObjectGlobalMatrix(_h_SupObj);
	MTH3D_M_vCopyVector(&stPreviousPos, (struct MTH3D_tdstVector_ *)&p_stGlobalMatrix->stTransformMatrix.stCol_3);

	MTH3D_M_vCopyVector(&stShiftingSrc, M_p_stMACDPIDGetMovePos(p_stDNMMACDPID));

	xSpeed = M_xMACDPIDGetLinearSpeed(p_stDNMMACDPID);
	xSpeed = MTH_M_xMul(xSpeed, _xDT);

	MTH3D_M_vCopyVector(&stTempVector, DNM_M_p_stReportGetLastMove(p_stReport));
	MTH3D_M_vCopyVector(&stTempVector1, DNM_M_p_stCPDGetPosition(_p_stExternData));

	DNM_fn_vDynamicsCameraPositionParsing
	(
		xSpeed,
		M_xMACDPIDGetLinearIncreaseSpeed(p_stDNMMACDPID),
		M_xMACDPIDGetLinearDecreaseSpeed(p_stDNMMACDPID),

		MTH3D_M_xNormVector(&stTempVector),
		(char) (M_uwMACDPIDGetFlags(p_stDNMMACDPID) & DNM_CAM_C_NoLinearParsing),
		(char) (M_uwMACDPIDGetFlags(p_stDNMMACDPID) & DNM_CAM_C_NoLinearInertia),
		&stPreviousPos,
		&stShiftingSrc,
		&stTempVector1,
		&stShiftingResult
	);
	MTH3D_M_vCopyVector(DNM_M_p_stCPDGetPosition(_p_stExternData), &stTempVector1);

	if(!(M_uwMACDPIDGetFlags(p_stDNMMACDPID) & DNM_CAM_C_NoAngularParsing))
	{
		xSpeed = M_xMACDPIDGetAngularSpeed(p_stDNMMACDPID);
		xSpeed = MTH_M_xMul(xSpeed, _xDT);

		MTH3D_M_vSubVector(&stTempVector, M_p_stMACDPIDGetPosReferencePoint(p_stDNMMACDPID), &stPreviousPos);
		if (!MEC_fn_bIsNullVector(&stTempVector))
			MTH3D_M_vNormalizeVector(&stTempVector, &stTempVector);

		MTH3D_M_vCopyVector(&stTempVector1, M_p_stMACDPIDGetPosReferencePoint(p_stDNMMACDPID));
		MTH3D_M_vCopyVector(&stTempVector2, DNM_M_p_stCPDGetPosition(_p_stExternData));

		MTH3D_M_vSubVector(&stTempVector1, &stTempVector1, &stTempVector2);
		xNorm = MTH3D_M_xNormVector(&stTempVector1);
		if (!MTH_M_bEqualZero(xNorm))
			MTH3D_M_vDivScalarVector(&stTempVector1, &stTempVector1, xNorm);

		MTH_p_stRotationComputeRotationWith2Vectors(&stRotation, &stTempVector, &stTempVector1);
		xAngle = MTH_M_xRotationGetAngle(&stRotation);

		DNM_M_xCPDGetLastAngleMoveCam(_p_stExternData) =
			DNM_fn_xDynamicsCameraAngleParsing
			(
				xSpeed,
				M_xMACDPIDGetAngularIncreaseSpeed(p_stDNMMACDPID),
				M_xMACDPIDGetAngularDecreaseSpeed(p_stDNMMACDPID),
				xAngle,
				DNM_M_xCPDGetLastAngleMoveCam(_p_stExternData),
				(char) (M_uwMACDPIDGetFlags(p_stDNMMACDPID) & DNM_CAM_C_NoAngularParsing),
				(char) (M_uwMACDPIDGetFlags(p_stDNMMACDPID) & DNM_CAM_C_NoAngularInertia)
			);

		if(DNM_M_xCPDGetLastAngleMoveCam(_p_stExternData))
		{
			stRotation.m_xAngle = DNM_M_xCPDGetLastAngleMoveCam(_p_stExternData);
			MTH_p_stRotationMulVector(&stRotation, &stTempVector, &stTempVector);
		}

		MTH3D_M_vMulScalarVector(&stTempVector, xNorm, &stTempVector);
		MTH3D_M_vNegVector(&stTempVector, &stTempVector);

		MTH3D_M_vAddVector(DNM_M_p_stCPDGetPosition(_p_stExternData), &stTempVector, M_p_stMACDPIDGetPosReferencePoint(p_stDNMMACDPID));
	}

	if
	(
		(!(M_uwMACDPIDGetFlags(p_stDNMMACDPID) & DNM_CAM_C_NoLinearParsing))
	||	(!(M_uwMACDPIDGetFlags(p_stDNMMACDPID) & DNM_CAM_C_NoAngularParsing))
	)
	{
		MTH3D_M_vSubVector(&stTempVector, DNM_M_p_stCPDGetPosition(_p_stExternData), &stPreviousPos);
		DNM_fn_vDynamicsTakeCareOfLastMove(&stTempVector, DNM_M_p_stReportGetLastMove(p_stReport), M_xMACDPIDGetCutAngleFactorPos(p_stDNMMACDPID));
		MTH3D_M_vAddVector(DNM_M_p_stCPDGetPosition(_p_stExternData), &stTempVector, &stPreviousPos);
	}

	if(M_uwMACDPIDGetFlags(p_stDNMMACDPID) & DNM_CAM_C_FixedOrientation)
	{

		MAT_fn_vGetRotationVectorBaseJ(p_stGlobalMatrix, &stYVector);
		MTH3D_M_vNegVector(&stYVector, &stYVector);
		MTH3D_M_vCopyVector(&stTempVector, (struct MTH3D_tdstVector_ *)&p_stGlobalMatrix->stTransformMatrix.stCol_3);

		MTH3D_M_vAddVector(DNM_M_p_stCPDGetTarget(_p_stExternData), &stYVector, &stTempVector);

		MTH3D_M_vNullVector(&stShiftingResult);
		MTH3D_M_vCopyVector(&stDNMTempVector, &stShiftingResult);
		DNM_M_vReportSetLastTgtMove(p_stReport, &stDNMTempVector);
	}

	else
	{

		MTH3D_M_vCopyVector(&stPreviousPos, DNM_M_p_stCPDGetTarget(_p_stExternData));

		MTH3D_M_vSubVector(&stShiftingSrc, M_p_stMACDPIDGetTarget(p_stDNMMACDPID), &stPreviousPos);

		xSpeed = M_xMACDPIDGetTargetSpeed(p_stDNMMACDPID);
		xSpeed = MTH_M_xMul(xSpeed, _xDT);

		MTH3D_M_vCopyVector(&stTempVector, DNM_M_p_stReportGetLastTgtMove(p_stReport));
		MTH3D_M_vCopyVector(&stTempVector1, DNM_M_p_stCPDGetTarget(_p_stExternData));
		DNM_fn_vDynamicsCameraPositionParsing
		(
			xSpeed,
			M_xMACDPIDGetTargetIncreaseSpeed(p_stDNMMACDPID),
			M_xMACDPIDGetTargetDecreaseSpeed(p_stDNMMACDPID),
			MTH3D_M_xNormVector(&stTempVector),
			(char) (M_uwMACDPIDGetFlags(p_stDNMMACDPID) & DNM_CAM_C_NoTargetParsing),
			(char) (M_uwMACDPIDGetFlags(p_stDNMMACDPID) & DNM_CAM_C_NoTargetInertia),
			&stPreviousPos,
			&stShiftingSrc,
			&stTempVector1,
			&stShiftingResult
		);

		DNM_fn_vDynamicsTakeCareOfLastMove(&stShiftingResult, DNM_M_p_stReportGetLastTgtMove(p_stReport), M_xMACDPIDGetCutAngleFactorTgt(p_stDNMMACDPID));
		MTH3D_M_vAddVector(DNM_M_p_stCPDGetTarget(_p_stExternData), &stShiftingResult, &stPreviousPos);
		DNM_M_vReportSetLastTgtMove(p_stReport, &stShiftingResult);
	}

	return _p_stDynamics;
}

long CAM_lHaveITakeSThgIntoTheMug(
	struct DNM_stMecObstacle			*_p_stResultObstacle,
	struct HIE_tdstSuperObject_ *_p_stSupObj,
	struct MAT_tdstTransformation_	*_p_stStartPosition,
	struct MAT_tdstTransformation_	*_p_stEndPosition)
{
	long lCounter;
	long lCollision;
	struct DNM_stMecObstacle *p_stObstacle;
	struct DNM_stMecObstacle *p_stReturnObstacle = NULL;
	struct GMT_tdstGameMaterial_* hGameMat;
	struct GMT_tdstCollideMaterial_* hCollMat;
	GMT_tdxMask xCollMask;
	ACP_tdxBool bWater;
	char bLessDetected = 0;
	struct MTH3D_tdstVector_ stStartVec, stTempVec;

	POS_fn_vGetTranslationVector(_p_stStartPosition, &stStartVec);
	POS_fn_vGetTranslationVector(_p_stEndPosition, &stTempVec);

	lCollision = COL_lHaveITakeSThgIntoTheMug ( g_a_stObstacle, _p_stSupObj, _p_stStartPosition, _p_stEndPosition );

	for (lCounter=0; lCounter<lCollision; lCounter++)
	{
		bWater = FALSE;

		p_stObstacle = g_a_stObstacle+lCounter;

		hGameMat = DNM_M_hObstacleGetCollidedMaterial(p_stObstacle);
		if (GMT_fn_b_ulIsValid(hGameMat))
		{
			hCollMat = GMT_fn_hGetCollideMaterial(hGameMat);
			if (hCollMat != (struct GMT_tdstCollideMaterial_*)GMT_C_InvalidCollideMaterial)
			{
				xCollMask = GMT_fn_hGetCollideMaterialIdentifier(hCollMat);
				bWater = ((xCollMask & 0xC000) != 0);
			}
		}

		if (!bWater)
		{
			MTH3D_M_vSubVector(&stTempVec, DNM_M_p_stObstacleGetContact(p_stObstacle), &stStartVec);
			if(MTH_M_bLessEqual(MTH3D_M_xDotProductVector(&stTempVec, DNM_M_p_stObstacleGetNorm(p_stObstacle)), MTH_C_ZERO))
			{
				if(MTH_M_bGreaterEqual(DNM_M_xObstacleGetRate(p_stObstacle),MTH_C_ZERO))
				{
					if
					(

						MTH_M_bLessEqual(MTH3D_M_xDotProductVector(DNM_M_pObstacleGetZoneMove(p_stObstacle), DNM_M_p_stObstacleGetNorm(p_stObstacle)), MTH_M_xConstFloatToReal(-0.005f)
					))
					{
						*_p_stResultObstacle = *p_stObstacle;
						return 1;
					}
				}
				else
				{
					bLessDetected = 1;
					p_stReturnObstacle = p_stObstacle;
				}
			}
		}
	}

	if(bLessDetected)
	{
		*_p_stResultObstacle = *p_stReturnObstacle;
		return 1;
	}
	return 0;
}

ACP_tdxBool CAM_fn_bVectorIsNull(struct MTH3D_tdstVector_ *_p_stVector, MTH_tdxReal _xEpsilon)
{
	register MTH_tdxReal xX,xY,xZ,xVal;

	xX = MTH_M_xAbs(MTH3D_M_xGetXofVector(_p_stVector));
	xY = MTH_M_xAbs(MTH3D_M_xGetYofVector(_p_stVector));
	xZ = MTH_M_xAbs(MTH3D_M_xGetZofVector(_p_stVector));

	xVal = MTH_M_xAdd(xX,MTH_M_xAdd(xY,xZ));

	return (MTH_M_bIsNullWithEpsilon(xVal,_xEpsilon));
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
