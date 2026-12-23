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

#define CONSTANT_FORCEBESTPOS	(CAM_g_stCameraConstants.wFlags & 0x0004)
#define C_mode_FAILURE					4
#define C_mode_MORE_CORRECT				8
#define C_mode_MUSTSEE					1

#define CAM_M_lRound(_x) (MTH_M_xRealToLong(2.0f * (_x)) - MTH_M_xRealToLong(_x))

void CAM_fn_vMakeAsNewIdealPosition(struct CAM_tdstUpdateCamera_* _p_stStruct, struct MTH3D_tdstVector_* _p_stPosition);

typedef struct tdstCollSet_* MS_tdxHandleToCollSet;
typedef struct tdstStandardGame_* MS_tdxHandleToStandardGame;
static
__inline struct HIE_tdstSuperObject_ *SECT_GetCharacterInList(struct SECT_tdstListOfSOCharacters_* hCharacterList)
    { return(hCharacterList->hPointerOfCharacter); }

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

char CAM_fn_cCameraCantSee(struct CAM_tdstUpdateCamera_* _p_stStruct, struct MTH3D_tdstVector_* _p_stSourcePos, struct MTH3D_tdstVector_* _p_stTargetPos)
{
    if (cCanTestStatic)
    {
        CAM_fn_vResetArrayOfTransparentSuperObject(_p_stStruct->hCineinfo);
    }
    return CAM_fn_cSendMultiSegment(_p_stStruct, _p_stSourcePos, _p_stTargetPos, CAM_g_stCameraConstants.xRayCameraSphereToSee1, CAM_g_stCameraConstants.xRayCameraSphereToSee2, CAM_g_stCameraConstants.xNumRayCameraCanSee, _p_stStruct->hCineinfo);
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

int CAM_fni_ComparePositions(void* _pv_Elem1, void* _pv_Elem2)
{
    float xPound1;
    float xPound2;
    xPound1 = *((float*)_pv_Elem1 + 3);
    xPound2 = *((float*)_pv_Elem2 + 3);
    return (xPound2 > xPound1) ? -1 : ((xPound2 == xPound1) ? 0 : 1);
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

void CAM_fn_vRestoreNormalState(struct CAM_tdstUpdateCamera_ *_p_stStruct)
{

	_p_stStruct->hCineinfo->eState = CAM_e_State_GoToOptimal;

	CAM_fn_vSetCineinfoCurrentFromVisibility(_p_stStruct->hCineinfo);
	CAM_fn_vSetCineinfoWorkFromVisibility(_p_stStruct->hCineinfo);

	_p_stStruct->hCineinfo->ucPerIAFlags |= C_PerIAFlags_NoShift;
	_p_stStruct->hCineinfo->ucPerIAFlags &= ~C_PerIAFlags_ConstraintMoveVisFailure;

	CAM_fn_vComputeMovePosWithDynTheta(_p_stStruct);
}
