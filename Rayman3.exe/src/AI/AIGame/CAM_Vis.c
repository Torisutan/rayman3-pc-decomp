#include <stddef.h>
#include <string.h>
#include <stdlib.h>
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

#define CONSTANT_NOBETTERPOS	(CAM_g_stCameraConstants.wFlags & 0x0020)

unsigned short guw_NbVectorArrayCpt = 0;

#define M_Trunc(Vector, Type)\
{\
	int _iTemp_;\
	_iTemp_ = MTH_M_xRealToLong(MTH_M_xMul(MTH3D_M_xGet##Type##ofVector(&Vector), MTH_M_xLongToReal(1000)));\
	MTH3D_M_vSet##Type##ofVector(&Vector, MTH_M_xDiv(MTH_M_xLongToReal(_iTemp_), MTH_M_xLongToReal(1000)));\
}

#define C_mode_MUSTGO					2
#define CONSTANT_NODISTVIS		(CAM_g_stCameraConstants.wFlags & 0x0040)

#define CONSTANT_FORCEBESTPOS	(CAM_g_stCameraConstants.wFlags & 0x0004)
#define C_mode_FAILURE					4
#define C_mode_MORE_CORRECT				8
#define C_mode_MUSTSEE					1

#define CAM_M_lRound(_x) (MTH_M_xRealToLong(2.0f * (_x)) - MTH_M_xRealToLong(_x))

void CAM_fn_vComputeCineinfoWorkForAPosition(struct CAM_tdstUpdateCamera_ *_p_stStruct, struct MTH3D_tdstVector_ *_p_stPosition);
void CAM_fn_vMakeAsNewIdealPosition(struct CAM_tdstUpdateCamera_* _p_stStruct, struct MTH3D_tdstVector_* _p_stPosition);
char CAM_fn_cCanResetConstraintMoveVisFailure(struct CAM_tdstUpdateCamera_ *_p_stStruct, struct MTH3D_tdstVector_ *_p_stWanted);

__inline float MTH3D_xVectorGap(struct MTH3D_tdstVector_* _p_stA, struct MTH3D_tdstVector_* _p_stB)
{
    float xX, xY, xZ, xResult;
    xX = _p_stA->xX - _p_stB->xX; xY = _p_stA->xY - _p_stB->xY; xZ = _p_stA->xZ - _p_stB->xZ;
    xResult = xX * xX + xY * xY + xZ * xZ;
    return MTH_xSqrt(xResult);
}

char CAM_fn_cIsSectorInCollisionList(struct HIE_tdstSuperObject_*	_hFirstSector, struct HIE_tdstSuperObject_* _hTestSector)
{

	int												i;
	struct SECT_tdstListOfSOSectorsInCollisionInteraction_*	hList;

	SECT_M_ForEachCollisionNodeInCollisionInteractionList(_hFirstSector, hList, i)
	{
		if(SECT_GetSectorInCollisionList(hList) == _hTestSector)
			return 1;
	}
	return 0;
}

char CAM_fn_cSendSegmentInDynamicWorld
(
	struct MTH3D_tdstVector_			*_p_stSource,
	struct MTH3D_tdstVector_			*_p_stDest,
	struct HIE_tdstSuperObject_*  _hSector,
	struct HIE_tdstSuperObject_*  _hCamera
)
{

	long								j;
	struct SECT_tdstListOfSOCharacters_* hCharacterList;
	struct HIE_tdstSuperObject_*			hTreatCharacter;
	unsigned char						ucCameraPriority;
	struct MTH3D_tdstVector_					stTempVector;
	struct tdstCollSet_*				hCollset;
	struct tdstStandardGame_*			hStdGame;

	ucCameraPriority = CS_fn_ucGetCharacterPriority(M_GetMSHandle(_hCamera, CollSet));
	MTH3D_M_vSubVector(&stTempVector, _p_stDest, _p_stSource);
	SECT_M_ForEachCharListInSector(_hSector, hCharacterList, j)
	{
		hTreatCharacter = SECT_GetCharacterInList(hCharacterList);
		hCollset = M_GetMSHandle(hTreatCharacter, CollSet);
		hStdGame = M_GetMSHandle(hTreatCharacter, StandardGame);

		if ( (hCollset && (CS_fn_ucGetCharacterPriority(hCollset) == ucCameraPriority)) ||
			 (hStdGame && (fn_ulStandardGameGetCustomBits(hStdGame) & GAM_C_CustBitCameraHit)) )

		{

			{

				if(HIE_M_lGetNumberOfChildren(hTreatCharacter))
				{
					if
					(
						HIE_bDetectIntersectSegmentWithSuperObject
						(
							_p_stSource,

							&stTempVector,
							hTreatCharacter
						)
					)
						return 1;
				}
			}
		}
	}
	return 0;
}

char CAM_fn_cSendSegment
(
	struct CAM_tdstUpdateCamera_	*_p_stStruct,
	struct MTH3D_tdstVector_		*_p_stSource,
	struct MTH3D_tdstVector_		*_p_stDest,
	struct tdstCineinfo_*	_hCineinfo
)
{

	struct MTH3D_tdstVector_								stTempVector;
	int												i;
	struct tdstSectInfo_*							hPersoCineinfo;
	struct tdstSectInfo_*							hCamCineinfo;
	struct SECT_tdstListOfSOSectorsInCollisionInteraction_*	hList;
	struct MTH3D_tdstVector_								stSource, stDest;
	struct HIE_tdstSuperObject_*						hPersoTargeted;
	struct HIE_tdstSuperObject_*						hCamera;
	struct HIE_tdstSuperObject_*						hCurrentSectorPerso;
	struct HIE_tdstSuperObject_*						hCurrentSectorCamera;
	struct HIE_tdstSuperObject_*						hSectorInCollision;
	char											cVisibilityWithDynWorld;

	if(MTH3D_M_bEqualVector(_p_stSource, _p_stDest))
		return 0;

	cVisibilityWithDynWorld = _p_stStruct->hCineinfoWork->uwIAFlags & C_IAFlags_NoVisibilityWithDynHie ? 0 : 1;

	stSource = *_p_stSource;
	stDest = *_p_stDest;
	M_Trunc(stSource, X);
	M_Trunc(stSource, Y);
	M_Trunc(stSource, Z);
	M_Trunc(stDest, X);
	M_Trunc(stDest, Y);
	M_Trunc(stDest, Z);

	hCamera = _p_stStruct->hSuperObjCamera;
	hCamCineinfo = M_GetMSHandle(hCamera, SectInfo);
	hCurrentSectorPerso = hCurrentSectorCamera = fn_h_SectInfoGetCurrentSector(hCamCineinfo);

	hPersoTargeted = _p_stStruct->hCineinfoWork->hSuperObjectTargeted;
	if(hPersoTargeted)
	{
		hPersoCineinfo = M_GetMSHandle(hPersoTargeted, SectInfo);
		hCurrentSectorPerso = fn_h_SectInfoGetCurrentSector(hPersoCineinfo);
	}

	MTH3D_M_vSubVector(&stTempVector, &stDest, &stSource);

	if
	(
		cCanTestStatic
	&&	HIE_bDetectIntersectSegmentWithSuperObject
		(
			&stSource,

			&stTempVector,
			hCurrentSectorPerso
		)
	)
		return 1;

	if
	(
		(cVisibilityWithDynWorld)
	&&	CAM_fn_cSendSegmentInDynamicWorld
		(
			&stSource,
			&stDest,
			hCurrentSectorPerso,
			hCamera,
			_hCineinfo
		)
	)
		return 1;

	if(hCurrentSectorPerso != hCurrentSectorCamera)
	{

		if
		(
			cCanTestStatic
		&&	HIE_bDetectIntersectSegmentWithSuperObject
			(
				&stSource,

				&stTempVector,
				hCurrentSectorCamera
			)
		)
			return 1;

		if
		(
			(cVisibilityWithDynWorld)
		&&	CAM_fn_cSendSegmentInDynamicWorld
			(
				&stSource,
				&stDest,
				hCurrentSectorCamera,
				hCamera,
				_hCineinfo
			)
		)
			return 1;
	}

	SECT_M_ForEachCollisionNodeInCollisionInteractionList
	(
		hCurrentSectorPerso,
		hList,
		i
	)
	{
		hSectorInCollision = SECT_GetSectorInCollisionList(hList);

		if(hSectorInCollision != hCurrentSectorCamera)
		{

			if
			(
				cCanTestStatic
			&&	HIE_bDetectIntersectSegmentWithSuperObject
				(
					&stSource,

					&stTempVector,
					hSectorInCollision
				)
			)
				return 1;

			if
			(
				(cVisibilityWithDynWorld)
			&&	CAM_fn_cSendSegmentInDynamicWorld
				(
					&stSource,
					&stDest,
					hSectorInCollision,
					hCamera,
					_hCineinfo
				)
			)
				return 1;
		}
	}

	if(hCurrentSectorPerso != hCurrentSectorCamera)
	{
		SECT_M_ForEachCollisionNodeInCollisionInteractionList
		(
			hCurrentSectorCamera,
			hList,
			i
		)
		{
			hSectorInCollision = SECT_GetSectorInCollisionList(hList);
			if
			(

				!CAM_fn_cIsSectorInCollisionList
				(
					hCurrentSectorPerso,
					hSectorInCollision
				)

			&&	(hSectorInCollision != hCurrentSectorPerso)
			)
			{

				if
				(
					cCanTestStatic
				&&	HIE_bDetectIntersectSegmentWithSuperObject
					(
						&stSource,

						&stTempVector,
						hSectorInCollision
					)
				)
					return 1;

				if
				(
					(cVisibilityWithDynWorld)
				&&	CAM_fn_cSendSegmentInDynamicWorld
					(
						&stSource,
						&stDest,
						hSectorInCollision,
						hCamera,
						_hCineinfo
					)
				)
					return 1;
			}
		}
	}

	return 0;
}

char CAM_fn_cSendMultiSegment
(
struct CAM_tdstUpdateCamera_	*_p_stStruct,
struct MTH3D_tdstVector_		*_p_stSourcePos,
struct MTH3D_tdstVector_		*_p_stTargetPos,
MTH_tdxReal				_xRadiusCamera,
MTH_tdxReal				_xRadiusTarget,
long					_lNbRay,
struct tdstCineinfo_*	_hCineinfo
)
{

    struct MTH3D_tdstVector_		stDirection;
    struct MTH3D_tdstVector_		stPositionSource, stPositionSource1;
    struct MTH3D_tdstVector_		stPositionTarget, stPositionTarget1;
    struct MTH_stRotation		stRotation;
    struct MTH3D_tdstVector_		stAxisZ, stVector;
    long					i;

    if(_lNbRay == 1)
    {
        return CAM_fn_cSendSegment
        (
        _p_stStruct,
        _p_stSourcePos,
        _p_stTargetPos,
        _hCineinfo
        );
    }

    MTH3D_M_vSubVector(&stDirection, _p_stTargetPos, _p_stSourcePos);
    MTH3D_M_vNormalizeVector(&stDirection, &stDirection);

    MTH3D_M_vSetBaseKVector(&stAxisZ);
    MTH3D_M_vCrossProductVectorWithoutBuffer(&stVector, &stDirection, &stAxisZ);
    if(MTH3D_M_bIsNullVector(&stVector))
    {
        MTH3D_M_vSetBaseIVector(&stAxisZ);
        MTH3D_M_vCrossProductVectorWithoutBuffer(&stVector, &stDirection, &stAxisZ);
    }
    MTH3D_M_vNormalizeVector(&stVector, &stVector);
    MTH3D_M_vMulScalarVector(&stVector, _xRadiusCamera, &stVector);

    MTH_M_RotationSetAxis(&stRotation, &stDirection);

    MTH_M_xRotationSetAngle(&stRotation, MTH_M_xDiv(MTH_C_2Pi, _lNbRay));

    for(i = 0; i < _lNbRay; i++)
    {

        MTH3D_M_vMulScalarVector(&stPositionSource, _xRadiusCamera, &stVector);
        MTH3D_M_vAddVector(&stPositionSource1, &stPositionSource, _p_stSourcePos);

        MTH3D_M_vMulScalarVector(&stPositionTarget, _xRadiusTarget, &stVector);
        MTH3D_M_vAddVector(&stPositionTarget1, &stPositionTarget, _p_stTargetPos);

        if
        (
        CAM_fn_cSendSegment
        (
        _p_stStruct,
        &stPositionSource1,
        &stPositionTarget1,
        _hCineinfo
        )
        )
        return 1;

        MTH_p_stRotationMulVector(&stRotation, &stVector, &stVector);
    }
    return 0;
}

char CAM_fn_cCameraCantGo
(
	struct CAM_tdstUpdateCamera_	*_p_stStruct,
	struct MTH3D_tdstVector_		*_p_stSourcePos,
	struct MTH3D_tdstVector_		*_p_stTargetPos
)
{
	return CAM_fn_cSendMultiSegment
	(
		_p_stStruct,
		_p_stSourcePos,
		_p_stTargetPos,
		CAM_C_xRayCameraSphereToGo1,
		CAM_C_xRayCameraSphereToGo2,
		CAM_C_xNumRayCameraCanGo,
		FALSE
	);
}

char CAM_fn_cCameraCantGoFailure
(
struct CAM_tdstUpdateCamera_	*_p_stStruct,
struct MTH3D_tdstVector_		*_p_stSourcePos,
struct MTH3D_tdstVector_		*_p_stTargetPos
)
{

    struct MTH3D_tdstVector_	stTempVector;
    MTH_tdxReal			xNorm;

    MTH3D_M_vSubVector(&stTempVector, _p_stTargetPos, _p_stSourcePos);
    xNorm = MTH3D_M_xNormVector(&stTempVector);
    xNorm = MTH_M_xAdd(xNorm, MTH_M_xConstFloatToReal(0.35f));
    MTH3D_M_vNormalizeVector(&stTempVector, &stTempVector);
    MTH3D_M_vMulScalarVector(&stTempVector, xNorm, &stTempVector);
    MTH3D_M_vAddVector(&stTempVector, &stTempVector, _p_stSourcePos);

    return CAM_fn_cSendMultiSegment
    (
    _p_stStruct,
    _p_stSourcePos,
    &stTempVector,
    CAM_C_xRayCameraSphereToGo1,
    CAM_C_xRayCameraSphereToGo2,
    CAM_C_xNumRayCameraCanGo,
    0
    );
}

char CAM_fn_cCameraCantSee(struct CAM_tdstUpdateCamera_* _p_stStruct, struct MTH3D_tdstVector_* _p_stSourcePos, struct MTH3D_tdstVector_* _p_stTargetPos)
{
    if (cCanTestStatic)
    {
        CAM_fn_vResetArrayOfTransparentSuperObject(_p_stStruct->hCineinfo);
    }
    return CAM_fn_cSendMultiSegment(_p_stStruct, _p_stSourcePos, _p_stTargetPos, CAM_g_stCameraConstants.xRayCameraSphereToSee1, CAM_g_stCameraConstants.xRayCameraSphereToSee2, CAM_g_stCameraConstants.xNumRayCameraCanSee, _p_stStruct->hCineinfo);
}

char CAM_fn_cIsWantedPosIncorrect
(
	struct CAM_tdstUpdateCamera_	*_p_stStruct,
	struct MTH3D_tdstVector_		*_p_stWantedPos,
	char					_cMode
)
{

	struct MTH3D_tdstVector_	stTempVector;
	char				cCant;

	MTH3D_M_vSubVector(&stTempVector, _p_stWantedPos, &_p_stStruct->stTargetedPersoRealPos);
	if(MTH_M_bLess(MTH3D_M_xNormVector(&stTempVector), CAM_C_xMinDistPersoToComputePos))
		return 1;

	if(_cMode & C_mode_MUSTSEE)
	{

		cCant = ((_cMode & C_mode_FAILURE) ? CAM_fn_cCameraCantGoFailure : CAM_fn_cCameraCantSee) (_p_stStruct, &_p_stStruct->stTargetedPersoRealPos, _p_stWantedPos);

		if(cCant)
			return 1;
	}

	if(_cMode & C_mode_MUSTGO)
	{
		cCant = CAM_fn_cCameraCantGo(_p_stStruct, &_p_stStruct->stCurrentCameraPos, _p_stWantedPos);

		if(cCant)
			return 1;
	}

	return 0;
}

char CAM_fn_cFindCorrectPosWithDir
(
	struct CAM_tdstUpdateCamera_	*_p_stStruct,
	struct MTH3D_tdstVector_		*_p_stDir,
	struct MTH3D_tdstVector_		*_p_stCompute,
	char					_cMode
)
{

	struct MTH3D_tdstVector_	stTestedPos;

	MTH3D_M_vAddVector(&stTestedPos, _p_stDir, &_p_stStruct->stTargetedPersoPos);

	if(CAM_fn_cIsWantedPosIncorrect(_p_stStruct, &stTestedPos, _cMode))
		return 0;

	else
	{
		MTH3D_M_vCopyVector(_p_stCompute, &stTestedPos);
		return 1;
	}
}

float CAM_fnx_ComputePosPound(struct CAM_tdstUpdateCamera_* _pst_Struct, struct MTH3D_tdstVector_* _pst_Dir)
{
    struct tdstInternalStructurCineinfo_ st_Temp;
    struct tdstInternalStructurCineinfo_* pst_Memo;
    float x_P3;
    float x_P2;
    float x_P1;
    float x_Pound;
    struct MTH3D_tdstVector_ stPos;

    MTH3D_M_vAddVector(&stPos, &_pst_Struct->stTargetedPersoPos, _pst_Dir);

    pst_Memo = _pst_Struct->hCineinfoWork;

    st_Temp.hSuperObjectTargeted = _pst_Struct->hCineinfoWork->hSuperObjectTargeted;
    st_Temp.hSecondSuperObjectTargeted = _pst_Struct->hCineinfoWork->hSecondSuperObjectTargeted;
    st_Temp.cChannel = _pst_Struct->hCineinfoWork->cChannel;

    _pst_Struct->hCineinfoWork = &st_Temp;
    CAM_fn_vComputeCineinfoWorkForAPosition(_pst_Struct, &stPos);
    _pst_Struct->hCineinfoWork = pst_Memo;

    x_P1 = (gst_Ideal.xAngleAlpha > 3.1415927f) ? 6.2831855f - gst_Ideal.xAngleAlpha : gst_Ideal.xAngleAlpha;
    x_P2 = (st_Temp.xAngleAlpha > 3.1415927f) ? 6.2831855f - st_Temp.xAngleAlpha : st_Temp.xAngleAlpha;
    x_P1 = MTH_M_xAbs(x_P1 - x_P2);

    x_P1 = 0.01f * (float)CAM_M_lRound(100.0f * x_P1);

    x_P2 = (gst_Ideal.xAngleTheta > 3.1415927f) ? 6.2831855f - gst_Ideal.xAngleTheta : gst_Ideal.xAngleTheta;
    x_P3 = (st_Temp.xAngleTheta > 3.1415927f) ? st_Temp.xAngleTheta - 6.2831855f : st_Temp.xAngleTheta;
    x_P2 = MTH_M_xAbs(x_P2 - x_P3);

    x_P2 = (float)CAM_M_lRound(100.0f * x_P2);

    x_P2 = 0.1f * x_P2;

    x_P3 = MTH_M_xAbs(gst_Ideal.xDistMin - st_Temp.xDistMin);

    x_P3 = (float)CAM_M_lRound(100.0f * x_P3);
    x_P3 = 0.01f * x_P3;

    x_Pound = x_P1 + x_P2;
    x_Pound += 0.1f * x_P3;

    return x_Pound;
}

char CAM_fnc_IsDirectionCorrect
(
	struct CAM_tdstUpdateCamera_	*_p_stStruct,
	struct MTH3D_tdstVector_		*_pst_Dir,
	MTH_tdxReal				_x_Pound,
	MTH_tdxReal				_x_PoundRef,
	char					_c_Mode
)
{

	struct MTH3D_tdstVector_	stTempVector;

	MTH3D_M_vAddVector(&stTempVector, _pst_Dir, &_p_stStruct->stTargetedPersoRealPos);

	if(_c_Mode & C_mode_MORE_CORRECT)
	{

		if(MTH_M_bGreaterEqual(_x_Pound, _x_PoundRef))
			return 0;

		_x_PoundRef = MTH_M_xSub(_x_PoundRef, _x_Pound);
		if(MTH_M_bLess(_x_PoundRef, MTH_M_xConstFloatToReal(0.05f)))
			return 0;

		if(!CAM_fn_cCanResetConstraintMoveVisFailure(_p_stStruct, &stTempVector))
			return 0;
	}

	if(MTH_M_bLess(MTH3D_M_xNormVector(_pst_Dir), CAM_C_xMinDistPersoToComputePos))
		return 0;

	if
	(
		(!(_c_Mode & C_mode_FAILURE))
	&&	CAM_fn_bEqualVectorWithEpsilon
		(
			&stTempVector,
			&_p_stStruct->stWantedCameraPos,
			CAM_C_xEpsilonForEqualVectors
		)
	)
		return 0;

	if
	(
		((!(_c_Mode & C_mode_FAILURE)) || (_c_Mode & C_mode_MORE_CORRECT))
	&&	CAM_fn_bEqualVectorWithEpsilon
		(
			&stTempVector,
			&_p_stStruct->stCurrentCameraPos,
			CAM_C_xEpsilonForEqualVectors
		)
	)
		return 0;

	return 1;
}

int CAM_fni_ComparePositions(void* _pv_Elem1, void* _pv_Elem2)
{
    float xPound1;
    float xPound2;
    xPound1 = *((float*)_pv_Elem1 + 3);
    xPound2 = *((float*)_pv_Elem2 + 3);
    return (xPound2 > xPound1) ? -1 : ((xPound2 == xPound1) ? 0 : 1);
}

void CAM_fn_vFillVectorArray(struct CAM_tdstUpdateCamera_ *_p_stStruct, char _cMode)
{

	struct MTH3D_tdstVector_						stAxis, stTempVector, *p_stDir;
	MTH_tdxReal								xAngle, xBaseAngle, xNormIdeal, xSaveTheta;
	unsigned long							ulCounter, ulMax, ulAngle;
	struct tdstInternalStructurCineinfo_	stTemp;
	struct CAM_tdstUpdateCamera_					stStruct;
	int										eState;

	CAM_fn_vInitCameraStructure(_p_stStruct->hSuperObjCamera, &stStruct);
	stStruct.hCineinfoWork = &stTemp;
	memcpy(&stTemp, &gst_Ideal, sizeof(struct tdstInternalStructurCineinfo_));
	CAM_fn_vComputeReferencePoint(&stStruct);

	MTH3D_M_vSubVector(&stTempVector, &_p_stStruct->stRealWantedCameraPos, &_p_stStruct->stTargetedPersoPos);
	xNormIdeal = MTH3D_M_xNormVector(&stTempVector);

	if(!CAM_fn_bPersoOnFace(_p_stStruct->hCineinfoWork->hSuperObjectTargeted, &stAxis))
	{
		MTH3D_M_vSetVectorElements(&stAxis, MTH_C_ZERO, MTH_C_ZERO, MTH_C_ONE);
	}

	xBaseAngle = (_cMode & C_mode_FAILURE) ? CAM_C_xBaseAngleComputePosFailure : CAM_C_xBaseAngleComputePosNormal;

	ulCounter = 0;
	ulMax = MTH_M_xRealToLong(MTH_M_xDiv(MTH_C_2Pi, xBaseAngle));
	xAngle = stTemp.xAngleAlpha;

	eState = stStruct.hCineinfo->eState;
	stStruct.hCineinfo->eState = CAM_e_State_GoToOptimal;

	xSaveTheta = stTemp.xAngleTheta;
	for ( ulAngle = 0; ulAngle < ulMax; ulAngle ++ )
	{

		stTemp.xAngleAlpha = xAngle;
		stTemp.xAngleAlpha = CAM_fn_xSetAngleInInterval02Pi(stTemp.xAngleAlpha);
		stTemp.xAngleTheta = xSaveTheta;
		stStruct.hCineinfoWork->uwIAFlags |= C_IAFlags_NoShiftUntilPosReached;
		CAM_fn_vComputeMovePosWithDynTheta(&stStruct);

		p_stDir = &gast_VectorArrayCpt[ulCounter].stDir;
		MTH3D_M_vSubVector(p_stDir, &stStruct.stWantedCameraPos, &stStruct.stTargetedPersoPos);
		gast_VectorArrayCpt[ulCounter].xPound = CAM_fnx_ComputePosPound(_p_stStruct, p_stDir);
		ulCounter++;

		if(!CONSTANT_NODISTVIS)
		{
			if(_cMode & C_mode_FAILURE)
			{
				p_stDir = &gast_VectorArrayCpt[ulCounter].stDir;
				MTH3D_M_vSubVector(p_stDir, &stStruct.stWantedCameraPos, &stStruct.stTargetedPersoPos);
				MTH3D_M_vNormalizeVector(p_stDir, p_stDir);
				MTH3D_M_vMulScalarVector(p_stDir, MTH_M_xMul(xNormIdeal, MTH_C_Inv2), p_stDir);
				gast_VectorArrayCpt[ulCounter].xPound = CAM_fnx_ComputePosPound(_p_stStruct, p_stDir);
				ulCounter++;
				if(_cMode & C_mode_MORE_CORRECT)
				{
					p_stDir = &gast_VectorArrayCpt[ulCounter].stDir;
					MTH3D_M_vSubVector(p_stDir, &stStruct.stWantedCameraPos, &stStruct.stTargetedPersoPos);
					MTH3D_M_vNormalizeVector(p_stDir, p_stDir);
					MTH3D_M_vMulScalarVector(p_stDir, MTH_M_xMul(xNormIdeal, MTH_M_xConstFloatToReal(0.33f)), p_stDir);
					gast_VectorArrayCpt[ulCounter].xPound = CAM_fnx_ComputePosPound(_p_stStruct, p_stDir);
					ulCounter++;
				}
			}
		}

		stTemp.xAngleTheta = MTH_C_ZERO;
		stStruct.hCineinfoWork->uwIAFlags |= C_IAFlags_NoShiftUntilPosReached;
		CAM_fn_vComputeMovePosWithDynTheta(&stStruct);

		p_stDir = &gast_VectorArrayCpt[ulCounter].stDir;
		MTH3D_M_vSubVector(p_stDir, &stStruct.stWantedCameraPos, &stStruct.stTargetedPersoPos);
		gast_VectorArrayCpt[ulCounter].xPound = CAM_fnx_ComputePosPound(_p_stStruct, p_stDir);
		ulCounter++;

		stTemp.xAngleTheta = MTH_C_PiBy4;
		stStruct.hCineinfoWork->uwIAFlags |= C_IAFlags_NoShiftUntilPosReached;
		CAM_fn_vComputeMovePosWithDynTheta(&stStruct);

		p_stDir = &gast_VectorArrayCpt[ulCounter].stDir;
		MTH3D_M_vSubVector(p_stDir, &stStruct.stWantedCameraPos, &stStruct.stTargetedPersoPos);
		gast_VectorArrayCpt[ulCounter].xPound = CAM_fnx_ComputePosPound(_p_stStruct, p_stDir);
		ulCounter++;

		stTemp.xAngleTheta = -MTH_C_PiBy4;
		stStruct.hCineinfoWork->uwIAFlags |= C_IAFlags_NoShiftUntilPosReached;
		CAM_fn_vComputeMovePosWithDynTheta(&stStruct);

		p_stDir = &gast_VectorArrayCpt[ulCounter].stDir;
		MTH3D_M_vSubVector(p_stDir, &stStruct.stWantedCameraPos, &stStruct.stTargetedPersoPos);
		gast_VectorArrayCpt[ulCounter].xPound = CAM_fnx_ComputePosPound(_p_stStruct, p_stDir);
		ulCounter++;

		xAngle += xBaseAngle;
	}
	guw_NbVectorArrayCpt = ulCounter;

	stStruct.hCineinfo->eState = eState;
}

char CAM_fn_cFindNewGoodIdealPos
(
	struct CAM_tdstUpdateCamera_ *_p_stStruct,
	struct MTH3D_tdstVector_ 	*_p_stComputeVector,
	char					_cMode
)
{
	unsigned long		ulCounter;
	struct MTH3D_tdstVector_ stTempVector, *p_stDir;
	MTH_tdxReal			xPoundRef;

	MTH3D_M_vNullVector(_p_stComputeVector);

	xPoundRef = MTH_C_ZERO;
	if(_cMode & C_mode_MORE_CORRECT)
	{
		if(_cMode & C_mode_FAILURE)
		{
			MTH3D_M_vSubVector(&stTempVector, &_p_stStruct->stCurrentCameraPos, &_p_stStruct->stTargetedPersoPos);
		}
		else
		{
			MTH3D_M_vSubVector(&stTempVector, &_p_stStruct->stWantedCameraPos, &_p_stStruct->stTargetedPersoPos);
		}
		xPoundRef = CAM_fnx_ComputePosPound(_p_stStruct, &stTempVector);
	}

	CAM_fn_vFillVectorArray(_p_stStruct, _cMode);

	qsort
	(
		gast_VectorArrayCpt,
		guw_NbVectorArrayCpt,
		sizeof(gast_VectorArrayCpt[0]),
		CAM_fni_ComparePositions
	);

	for ( ulCounter = 0; ulCounter < guw_NbVectorArrayCpt; ulCounter ++ )
	{
		p_stDir = &gast_VectorArrayCpt[ulCounter].stDir;
		if
		(
			CAM_fnc_IsDirectionCorrect
			(
				_p_stStruct,
				p_stDir,
				gast_VectorArrayCpt[ulCounter].xPound,
				xPoundRef,
				_cMode
			)
			&&
			CAM_fn_cFindCorrectPosWithDir
			(
				_p_stStruct,
				p_stDir,
				_p_stComputeVector,
				_cMode
			)
		)
		{
			if(ulCounter == 0)
				return 1;
			return 2;
		}
	}

	return 0;
}

void CAM_fn_vForceFailureVisibility(struct CAM_tdstUpdateCamera_ *_p_stStruct)
{

	struct MTH3D_tdstVector_	stComputeVector, stTempVector;
	char				cMode;

	cMode = C_mode_MUSTSEE|C_mode_FAILURE;
	if(CONSTANT_FORCEBESTPOS)
		cMode |= C_mode_MORE_CORRECT;

	if(!CAM_fn_cFindNewGoodIdealPos(_p_stStruct, &stComputeVector, cMode))
		return;

	MTH3D_M_vSubVector(&stTempVector, &stComputeVector, &_p_stStruct->stCurrentCameraPos);
	_p_stStruct->hCineinfo->eState = CAM_e_State_FailureVisibility;

	MTH3D_M_vCopyVector(&_p_stStruct->hCineinfo->stLastFailedWanted, &stComputeVector);
}

void CAM_fn_vComputeFailureVisibility(struct CAM_tdstUpdateCamera_* _p_stStruct)
{
    if (_p_stStruct->hCineinfo->eState == CAM_e_State_FailureVisibility)
    {
        CAM_fn_vForceCameraPos(_p_stStruct->hSuperObjCamera, &_p_stStruct->hCineinfo->stLastFailedWanted);
        CAM_fn_vForceCameraTgt(_p_stStruct->hSuperObjCamera, &_p_stStruct->stCptPos.stTarget, &_p_stStruct->stCptPos.stRefAxisZ);
        MTH3D_M_vCopyVector(&_p_stStruct->stCurrentCameraPos, &_p_stStruct->hCineinfo->stLastFailedWanted);
        CAM_fn_vMakeAsNewIdealPosition(_p_stStruct, &_p_stStruct->hCineinfo->stLastFailedWanted);
    }
}

void CAM_fn_vTestBadDistance(struct CAM_tdstUpdateCamera_ *_p_stStruct)
{

	struct MTH3D_tdstVector_	stTempVector, stComputeVector;
	char				cMode;

	if
	(
		(_p_stStruct->hCineinfo->eState != CAM_e_State_GoToOptimal)
	&&	(_p_stStruct->hCineinfo->eState != CAM_e_State_GoToComputedOptimal)
	)
		return;

	if
	(
		(_p_stStruct->hCineinfoWork->uwIAFlags & C_IAFlags_TargetIsAlreadyComputed)
	||	(_p_stStruct->hCineinfoWork->uwIAFlags & C_IAFlags_PositionIsAlreadyComputed)
	||	(_p_stStruct->hCineinfo->ucVolIAFlags & C_VolIAFlags_InitJustCopiedInCurrent)
	)
		return;

	MTH3D_M_vSubVector(&stTempVector, &_p_stStruct->stCurrentCameraPos, &_p_stStruct->stTargetedPersoRealPos);

	if
	(
		(MTH_M_bGreater(MTH3D_M_xNormVector(&stTempVector), CAM_C_xMinDistPerso))
	||	(
			(!(DNM_M_bReportCollision(_p_stStruct->p_stReport)))
		&&	(!(_p_stStruct->hCineinfo->ucVolIAFlags & C_VolIAFlags_CameraNotMove))
		)
	)
		return;

	if(!CAM_fn_cIsWantedPosIncorrect(_p_stStruct, &_p_stStruct->stWantedCameraPos, C_mode_MUSTGO|C_mode_MUSTSEE))
		return;

	_p_stStruct->hCineinfo->xCounter1 = MTH_C_ZERO;

	cMode = C_mode_MUSTGO|C_mode_MUSTSEE;
	if(_p_stStruct->hCineinfoWork->uwIAFlags & C_IAFlags_NoVisibility)
		cMode &= ~C_mode_MUSTSEE;

	if(!CAM_fn_cFindNewGoodIdealPos(_p_stStruct, &stComputeVector, cMode))
		CAM_fn_vForceFailureVisibility(_p_stStruct);
	else
	{
		CAM_fn_vMakeAsNewIdealPosition(_p_stStruct, &stComputeVector);
		_p_stStruct->hCineinfo->ucPerIAFlags |= C_PerIAFlags_ConstraintMoveVisFailure;
	}
}

void CAM_fn_vTestBadVisibility(struct CAM_tdstUpdateCamera_	*_p_stStruct)
{

    struct MTH3D_tdstVector_	stComputeVector, stTempVector;

    if
    (
    (_p_stStruct->hCineinfo->eState != CAM_e_State_GoToOptimal)
    &&	(_p_stStruct->hCineinfo->eState != CAM_e_State_GoToComputedOptimal)
    )
    return;

    if
    (
    (_p_stStruct->hCineinfoWork->uwIAFlags & C_IAFlags_NoVisibility)

    ||	(_p_stStruct->hCineinfo->ucVolIAFlags & C_VolIAFlags_InitJustCopiedInCurrent)
    )
    return;

        _p_stStruct->hCineinfo->xCounter2 = MTH_M_xAdd(_p_stStruct->hCineinfo->xCounter2,g_stEngineStructure.stEngineTimer.ulUsefulDeltaTime);

        if(MTH_M_bLess(_p_stStruct->hCineinfo->xCounter2 , CAM_C_xTickTimeTestVisibility))
            return;

        _p_stStruct->hCineinfo->xCounter2 = MTH_C_ZERO;

        if(MTH_M_bIsNull(_p_stStruct->hCineinfo->xCounter3))
        {

            if(MTH_M_bGreater(_p_stStruct->hCineinfo->xCounter4 , MTH_M_xMul(MTH_M_xLongToReal(10000),g_stEngineStructure.stEngineTimer.xFrameLength)))

            cCanTestStatic = 0;
            else
            {
                struct MTH3D_tdstVector_ stVectorNull;

                MTH3D_M_vNullVector(&stVectorNull);

                MTH3D_M_vCopyVector(&stComputeVector, DNM_M_p_stReportGetLastMove(_p_stStruct->p_stReport));
                MTH3D_M_vSubVector(&stTempVector, &_p_stStruct->stTargetedPersoRealPos, &_p_stStruct->stCurrentCameraPos);

                if
                (
                (!CAM_fn_bEqualVectorWithEpsilon(&stComputeVector, &stVectorNull, MTH_C_EpsilonPlus))
                &&	(!CAM_fn_bEqualVectorWithEpsilon(&stTempVector, &stVectorNull, MTH_C_EpsilonPlus))
                )
                {
                    MTH3D_M_vNormalizeVector(&stComputeVector, &stComputeVector);
                    MTH3D_M_vNormalizeVector(&stTempVector, &stTempVector);
                    if(MTH_M_bGreater(MTH_M_xAbs(MTH3D_M_xDotProductVector(&stTempVector, &stComputeVector)), MTH_M_xConstFloatToReal(0.9f)))
                        cCanTestStatic = 0;
                }
            }

    }

        if(!CAM_fn_cCameraCantSee(_p_stStruct, &_p_stStruct->stTargetedPersoRealPos, &_p_stStruct->stCurrentCameraPos))
        {

            _p_stStruct->hCineinfo->xCounter3 = MTH_C_ZERO;
            return;
        }

        _p_stStruct->hCineinfo->xCounter3 = MTH_M_xAdd(_p_stStruct->hCineinfo->xCounter3,g_stEngineStructure.stEngineTimer.ulUsefulDeltaTime);

        if(MTH_M_bGreater(_p_stStruct->hCineinfo->xCounter3 , CAM_C_xTickTimeFailureCantSee))
        {

            _p_stStruct->hCineinfo->xCounter3 = MTH_C_ZERO;
            CAM_fn_vForceFailureVisibility(_p_stStruct);
            return;
        }

    if
    (
    (_p_stStruct->hCineinfoWork->uwIAFlags & C_IAFlags_NoVisibility)
    ||	(_p_stStruct->hCineinfoWork->uwIAFlags & C_IAFlags_PositionIsAlreadyComputed)
    ||	(_p_stStruct->hCineinfo->ucVolIAFlags & C_VolIAFlags_InitJustCopiedInCurrent)
    )
    return;
    if(!CAM_fn_cIsWantedPosIncorrect(_p_stStruct, &_p_stStruct->stWantedCameraPos, C_mode_MUSTGO|C_mode_MUSTSEE))
        return;

        _p_stStruct->hCineinfo->xCounter1 = MTH_C_ZERO;
        _p_stStruct->hCineinfo->xCounter3 = MTH_C_ZERO;

    if(!CAM_fn_cFindNewGoodIdealPos(_p_stStruct, &stComputeVector, C_mode_MUSTGO|C_mode_MUSTSEE))
        CAM_fn_vForceFailureVisibility(_p_stStruct);
    else
    {
        CAM_fn_vMakeAsNewIdealPosition(_p_stStruct, &stComputeVector);
        _p_stStruct->hCineinfo->ucPerIAFlags |= C_PerIAFlags_ConstraintMoveVisFailure;
    }
}

void CAM_fn_vTestOppositeCollision(struct CAM_tdstUpdateCamera_* _p_stStruct)
{
    char cMode;
    struct MTH3D_tdstVector_ stCameraMove;

    if ((_p_stStruct->hCineinfo->eState != CAM_e_State_GoToOptimal) && (_p_stStruct->hCineinfo->eState != CAM_e_State_GoToComputedOptimal))
    {
        return;
    }
    if ((_p_stStruct->hCineinfoWork->uwIAFlags & 0x1000) || (_p_stStruct->hCineinfoWork->uwIAFlags & 0x2000) || (_p_stStruct->hCineinfo->ucVolIAFlags & 2))
    {
        return;
    }
    if (!((_p_stStruct->p_stReport->m_cBitField & 1) ? 1 : 0))
    {
        return;
    }
    if (!((_p_stStruct->p_stReport->m_cBitField & 2) ? 1 : 0))
    {
        return;
    }

    _p_stStruct->hCineinfo->xCounter1 = 0.0f;
    cMode = 3;
    if (_p_stStruct->hCineinfoWork->uwIAFlags & 8)
    {
        cMode &= ~1;
    }
    if (!CAM_fn_cFindNewGoodIdealPos(_p_stStruct, &stCameraMove, cMode))
    {
        CAM_fn_vForceFailureVisibility(_p_stStruct);
    }
    else
    {
        CAM_fn_vMakeAsNewIdealPosition(_p_stStruct, &stCameraMove);
    }
}

void CAM_fn_vComputeCineinfoWorkForAPosition(struct CAM_tdstUpdateCamera_ *_p_stStruct, struct MTH3D_tdstVector_ *_p_stPosition)
{

	struct MTH3D_tdstVector_				stDir;
	struct MTH3D_tdstVector_				stCamTargetVector;
	MTH_tdxReal						xAlphaAngle, xThetaAngle;
	MTH_tdxReal						xNorm;

	CAM_fn_vComputeRefAxis(_p_stStruct, &stDir);

	MTH3D_M_vSubVector(&stCamTargetVector, _p_stPosition, &_p_stStruct->stTargetedPersoPos);
	xNorm = MTH3D_M_xNormVector(&stCamTargetVector);

	CAM_fn_vComputeAnglesBetweenTwoVectors
	(
		_p_stStruct->hCineinfoWork,
		&stDir,
		&stCamTargetVector,
		&xAlphaAngle,
		&xThetaAngle,
		&_p_stStruct->stCptPos.stRefAxisZ
	);

	_p_stStruct->hCineinfoWork->xDistMin = xNorm;
	_p_stStruct->hCineinfoWork->xDistMax = xNorm;
	_p_stStruct->hCineinfoWork->xAngleAlpha = xAlphaAngle;
	_p_stStruct->hCineinfoWork->xAngleTheta = xThetaAngle;
}

void CAM_fn_vComputeCineinfoCurrentForAPosition(struct CAM_tdstUpdateCamera_* _p_stStruct, struct MTH3D_tdstVector_* _p_stPosition)
{
    struct tdstInternalStructurCineinfo_* p_stMemo;

    p_stMemo = _p_stStruct->hCineinfoWork;
    _p_stStruct->hCineinfoWork = _p_stStruct->hCineinfoCurrent;
    CAM_fn_vComputeCineinfoWorkForAPosition(_p_stStruct, _p_stPosition);
    _p_stStruct->hCineinfoWork = p_stMemo;
}

void CAM_fn_vMakeAsNewIdealPosition(struct CAM_tdstUpdateCamera_* _p_stStruct, struct MTH3D_tdstVector_* _p_stPosition)
{
    _p_stStruct->hCineinfo->cLastCutAngleSens = 0;
    CAM_fn_vSetCineinfoVisibilityFromCurrent(_p_stStruct->hCineinfo);
    CAM_fn_vComputeCineinfoCurrentForAPosition(_p_stStruct, _p_stPosition);
    _p_stStruct->hCineinfo->eState = 1;
    _p_stStruct->hCineinfo->ucPerIAFlags |= 4;
    _p_stStruct->hCineinfoWork->xAngleAlpha = _p_stStruct->hCineinfoCurrent->xAngleAlpha;
    _p_stStruct->hCineinfoWork->xAngleTheta = _p_stStruct->hCineinfoCurrent->xAngleTheta;
    _p_stStruct->hCineinfoWork->xDistMin = _p_stStruct->hCineinfoCurrent->xDistMin;
    _p_stStruct->hCineinfoWork->xDistMax = _p_stStruct->hCineinfoCurrent->xDistMax;
    CAM_fn_vComputeMovePos(_p_stStruct);
    MTH3D_M_vCopyVector(&_p_stStruct->hCineinfo->stLastFailedOrigin, &_p_stStruct->stCurrentCameraPos);
    MTH3D_M_vCopyVector(&_p_stStruct->hCineinfo->stLastFailedWanted, _p_stPosition);
}

char CAM_fn_cCanResetConstraintMoveVisFailure(struct CAM_tdstUpdateCamera_ *_p_stStruct, struct MTH3D_tdstVector_ *_p_stWanted)
{

	struct MTH3D_tdstVector_	stTempVector, stTempVector1;
	MTH_tdxReal			xNorm, xNorm1;

	if(_p_stStruct->hCineinfo->eState == CAM_e_State_GoToOptimal)
		return 1;

	if(MTH_M_bGreaterEqual(_p_stStruct->hCineinfo->xCounter4,CAM_C_xTickTimeFindBetterPosIfNoMove))
		return 1;

	if(!(_p_stStruct->hCineinfo->ucPerIAFlags & C_PerIAFlags_ConstraintMoveVisFailure))
		return 1;

	MTH3D_M_vSubVector
	(
		&stTempVector,
		_p_stWanted,
		&_p_stStruct->hCineinfo->stLastFailedOrigin
	);
	xNorm = MTH3D_M_xNormVector(&stTempVector);

	MTH3D_M_vSubVector
	(
		&stTempVector1,
		&_p_stStruct->hCineinfo->stLastFailedWanted,
		&_p_stStruct->hCineinfo->stLastFailedOrigin
	);
	xNorm1 = MTH3D_M_xNormVector(&stTempVector1);

	if(MTH_M_bLessEqual(xNorm, MTH_M_xAdd(xNorm1, MTH_C_Inv2)))
		return 0;

	return 1;
}

void CAM_fn_vRestoreNormalState(struct CAM_tdstUpdateCamera_ *_p_stStruct)
{

	_p_stStruct->hCineinfo->eState = CAM_e_State_GoToOptimal;

	CAM_fn_vSetCineinfoCurrentFromVisibility(_p_stStruct->hCineinfo);
	CAM_fn_vSetCineinfoWorkFromVisibility(_p_stStruct->hCineinfo);

	_p_stStruct->hCineinfo->ucPerIAFlags |= C_PerIAFlags_NoShift;
	_p_stStruct->hCineinfo->ucPerIAFlags &= ~C_PerIAFlags_ConstraintMoveVisFailure;

	CAM_fn_vComputeMovePosWithDynTheta(_p_stStruct);
}

void CAM_fn_vCheckForABetterPos(struct CAM_tdstUpdateCamera_ *_p_stStruct)
{

    struct MTH3D_tdstVector_	stComputeVector;
    char				cRes;

        _p_stStruct->hCineinfo->xCounter1 = MTH_M_xAdd(_p_stStruct->hCineinfo->xCounter1,g_stEngineStructure.stEngineTimer.ulUsefulDeltaTime);

        if(MTH_M_bGreaterEqual(_p_stStruct->hCineinfo->xCounter1 , CAM_C_xTickTimeFindBetterPos) && (!(CONSTANT_NOBETTERPOS)) && _p_stStruct->hCineinfo->bCanDoBestPos)
        {

            _p_stStruct->hCineinfo->xCounter1 = MTH_C_ZERO;

        cRes = CAM_fn_cFindNewGoodIdealPos(_p_stStruct, &stComputeVector, C_mode_MUSTGO|C_mode_MUSTSEE|C_mode_MORE_CORRECT);
        if(cRes)
        {
            if(cRes == 1)
            {
                CAM_fn_vRestoreNormalState(_p_stStruct);
            }
            else
            {
                CAM_fn_vMakeAsNewIdealPosition(_p_stStruct, &stComputeVector);
                if(_p_stStruct->hCineinfo->ucPerIAFlags & C_PerIAFlags_ConstraintMoveVisFailure)
                    cJustBetterPos = 1;
                else
                    cJustBetterPos = 0;
                _p_stStruct->hCineinfo->ucPerIAFlags &= ~C_PerIAFlags_ConstraintMoveVisFailure;
            }
            _p_stStruct->hCineinfo->bCanDoBestPos = FALSE;
        }
    }
}
