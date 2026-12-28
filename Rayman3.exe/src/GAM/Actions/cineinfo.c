#include <stddef.h>
#include <string.h>
#include "AI.h"
#include "SPO.h"
#include "MAT.h"
#include "MTH.h"
#include "ERM.h"
#include "GAM.h"
#include "HMU.h"
#include "IPT.h"
#include "LST.h"
#include "MEC.h"
#include "LDR/Specif/u_memory.h"

#define MAXF(a, b) ((a) > (b) ? (a) : (b))

#define MINF(a, b) ((a) < (b) ? (a) : (b))

#define CAM_M_vCopyHistoryVector(dst, src) do { \
    *(unsigned int*)&(dst).xX = *(unsigned int*)&(src).xX; \
    *(unsigned int*)&(dst).xY = *(unsigned int*)&(src).xY; \
    *(unsigned int*)&(dst).xZ = *(unsigned int*)&(src).xZ; \
} while (0)

MS_tdxHandleToCineinfo CAM_fn_hCineinfoRealAlloc(void);
struct tdstInternalStructurCineinfo_* CAM_fn_hCineinfoInternalRealAlloc(void);
void __cdecl CAM_fn_vUpdateTargetPosition(struct tdstCineinfo_ *hCineinfo);
void CAM_fn_vSetCineinfoCurrentFromInit(struct tdstCineinfo_* _hCineinfo);
void CAM_fn_vSetCameraInList(struct HIE_tdstSuperObject_* _hSupObjectCamera);
void fn_vCineinfoSetSightAxis(struct tdstCineinfo_* _hCineinfo,struct MTH3D_tdstVector_ *p_stVector);
void fn_vCineinfoSetFirstComplementaryAxis(struct tdstCineinfo_* _hCineinfo,struct MTH3D_tdstVector_ *p_stVector);
void fn_vCineinfoSetSecondComplementaryAxis(struct tdstCineinfo_* _hCineinfo,struct MTH3D_tdstVector_ *p_stVector);
void CAM_fn_vCineInfoSetSuperObjectTargeted(struct tdstInternalStructurCineinfo_* _hIntCineinfo, struct HIE_tdstSuperObject_* _hSuperObject);
void FUN_004602e0(struct tdstCineinfo_* _hCineinfo);

unsigned char g_ucIsEdInGhostMode;

unsigned int CAM_fn_ulCineinfoSizeOf(void)
{
    return(sizeof(struct tdstCineinfo_));
}

void CAM_fn_vCineinfoAlloc(struct tdstEngineObject_ *_p_stObject)
{
	if (_p_stObject==NULL)
		M_GameFatalError(E_uwGameMiniStructObjectNull);

	if (_p_stObject->h_Cineinfo!=NULL)
		M_GameFatalError(E_uwGameMiniStructAllocAlreadyAlloc);


	_p_stObject->h_Cineinfo = CAM_fn_hCineinfoRealAlloc();
	_p_stObject->h_Cineinfo->hInit = CAM_fn_hCineinfoInternalRealAlloc();
	_p_stObject->h_Cineinfo->hCurrent = CAM_fn_hCineinfoInternalRealAlloc();
	_p_stObject->h_Cineinfo->hVisibility = CAM_fn_hCineinfoInternalRealAlloc();
	_p_stObject->h_Cineinfo->hWork = CAM_fn_hCineinfoInternalRealAlloc();


	MTH3D_M_vNullVector(&_p_stObject->h_Cineinfo->hInit->stShiftTarget);
	MTH3D_M_vNullVector(&_p_stObject->h_Cineinfo->hInit->stShiftPos);

	_p_stObject->h_Cineinfo->hInit->xDistMin = (MTH_tdxReal)6.0f;
	_p_stObject->h_Cineinfo->hInit->xDistMax = (MTH_tdxReal)6.0f;
	_p_stObject->h_Cineinfo->hInit->xBoundDistMin = (MTH_tdxReal)2.0f;
	_p_stObject->h_Cineinfo->hInit->xBoundDistMax = (MTH_tdxReal)10.0f;

	_p_stObject->h_Cineinfo->hInit->xAngleAlpha = MTH_C_ZERO;
	_p_stObject->h_Cineinfo->hInit->xAngleShiftAlpha = MTH_C_ZERO;
	_p_stObject->h_Cineinfo->hInit->xAngleTheta = MTH_C_ZERO;
	_p_stObject->h_Cineinfo->hInit->xAngleShiftTheta = MTH_C_ZERO;

	_p_stObject->h_Cineinfo->hInit->xLinearSpeed = (MTH_tdxReal)200.0f;
	_p_stObject->h_Cineinfo->hInit->xLinearIncreaseSpeed = (MTH_tdxReal)1.0f;
	_p_stObject->h_Cineinfo->hInit->xLinearDecreaseSpeed = MTH_C_ZERO;

	_p_stObject->h_Cineinfo->hInit->xAngularSpeed = (MTH_tdxReal)3.14f;
	_p_stObject->h_Cineinfo->hInit->xAngularIncreaseSpeed = (MTH_tdxReal)1.0f;
	_p_stObject->h_Cineinfo->hInit->xAngularDecreaseSpeed = MTH_C_ZERO;

	_p_stObject->h_Cineinfo->hInit->xTargetSpeed = (MTH_tdxReal)200.0f;
	_p_stObject->h_Cineinfo->hInit->xTargetIncreaseSpeed = (MTH_tdxReal)1.0f;
	_p_stObject->h_Cineinfo->hInit->xTargetDecreaseSpeed = MTH_C_ZERO;

	_p_stObject->h_Cineinfo->hInit->xFocal = (MTH_tdxReal)1.5f;

	_p_stObject->h_Cineinfo->hInit->xZMin = MTH_C_InfinitMinus;
	_p_stObject->h_Cineinfo->hInit->xZMax = MTH_C_InfinitPlus;

	_p_stObject->h_Cineinfo->hInit->hSuperObjectTargeted = NULL;
	_p_stObject->h_Cineinfo->hInit->hSecondSuperObjectTargeted = NULL;

	_p_stObject->h_Cineinfo->hInit->uwDNMFlags = 0;
	_p_stObject->h_Cineinfo->hInit->uwIAFlags = 0;

	_p_stObject->h_Cineinfo->hInit->eTypeOfViewport = CAM_e_NoViewport;
	_p_stObject->h_Cineinfo->hInit->cChannel = -1;
	_p_stObject->h_Cineinfo->hInit->bIsActive = 0;

	FUN_004602e0(_p_stObject->h_Cineinfo);
	_p_stObject->h_Cineinfo->fTransparency = 128.0f;
	_p_stObject->h_Cineinfo->fTransparencySpeed = 1.0f;
	_p_stObject->h_Cineinfo->bLightComputation = 0;
}

MS_tdxHandleToCineinfo CAM_fn_hCineinfoRealAlloc(void)
{
	return((MS_tdxHandleToCineinfo)M_p_GameMallocInHLM(sizeof(struct tdstCineinfo_)));
}

struct tdstInternalStructurCineinfo_* CAM_fn_hCineinfoInternalRealAlloc(void)
{
	return((struct tdstInternalStructurCineinfo_*)M_p_GameMallocInHLM(sizeof(struct tdstInternalStructurCineinfo_)));
}

void CAM_fn_vCineinfoFree(struct tdstEngineObject_* _p_stObject)
{
    if (!_p_stObject) {
        Erm_fn_ClearLastError(0); Erm_fn_v_UpdateLastError(48, g_ucGameModuleId, 0, 14, -1, 255, 255, NULL);
    }
    if (!_p_stObject->h_Cineinfo) {
        Erm_fn_ClearLastError(0); Erm_fn_v_UpdateLastError(48, g_ucGameModuleId, 0, 15, -1, 255, 255, NULL);
    }
    if (!_p_stObject->h_Cineinfo->hInit) {
        Erm_fn_ClearLastError(0); Erm_fn_v_UpdateLastError(48, g_ucGameModuleId, 0, 15, -1, 255, 255, NULL);
    }
    if (!_p_stObject->h_Cineinfo->hCurrent) {
        Erm_fn_ClearLastError(0); Erm_fn_v_UpdateLastError(48, g_ucGameModuleId, 0, 15, -1, 255, 255, NULL);
    }
    if (!_p_stObject->h_Cineinfo->hVisibility) {
        Erm_fn_ClearLastError(0); Erm_fn_v_UpdateLastError(48, g_ucGameModuleId, 0, 15, -1, 255, 255, NULL);
    }
    if (!_p_stObject->h_Cineinfo->hWork) {
        Erm_fn_ClearLastError(0); Erm_fn_v_UpdateLastError(48, g_ucGameModuleId, 0, 15, -1, 255, 255, NULL);
    }
}

void CAM_fn_vInitCompleteCineinfo(struct tdstCineinfo_ *hCineinfo)
{
    if (g_ucIsEdInGhostMode)
        return;

    MTH3D_M_vNullVector(&hCineinfo->stLastFailedOrigin);
    MTH3D_M_vNullVector(&hCineinfo->stLastFailedWanted);

    MTH3D_M_vNullVector(&hCineinfo->stForceTarget);
    MTH3D_M_vNullVector(&hCineinfo->stForcePosition);
    MTH3D_M_vNullVector(&hCineinfo->stForceRefAxisY);
    MTH3D_M_vNullVector(&hCineinfo->stForceRefAxisZ);

    hCineinfo->xApexRatio = MTH_C_ZERO;
    hCineinfo->xLastDeltaCut = MTH_C_ZERO;

    hCineinfo->eState = CAM_e_State_GoToOptimal;

    hCineinfo->xCounter1 = MTH_C_ZERO;
    hCineinfo->xCounter2 = MTH_C_ZERO;
    hCineinfo->xCounter3 = MTH_C_ZERO;
    hCineinfo->xCounter4 = MTH_C_ZERO;

    hCineinfo->ucVolIAFlags = 0;
    hCineinfo->ucPerIAFlags = 0;

    hCineinfo->cLastCutAngleSens = 0;

    hCineinfo->bCanDoBestPos = TRUE;

    CAM_fn_vUpdateTargetPosition(hCineinfo);

    FUN_004602e0(hCineinfo);


    CAM_fn_vSetCineinfoCurrentFromInit(hCineinfo);
}

void __cdecl CAM_fn_vUpdateTargetPosition(struct tdstCineinfo_ *hCineinfo)
{
    struct HIE_tdstSuperObject_ *hSuperObj;
    struct MTH3D_tdstVector_ Axis;

    hSuperObj = hCineinfo->hWork->hSuperObjectTargeted;
    if (hSuperObj != NULL)
    {

        memset( hCineinfo->AveragePosition.a_CheckedSpeed , 0 , C_ucNbOfCheckedSpeeds * sizeof(struct MTH3D_tdstVector_) );
        memset( hCineinfo->AveragePosition.a_CheckedPos   , 0 , C_ucNbOfCheckedSpeeds * sizeof(struct MTH3D_tdstVector_) );
        memset( hCineinfo->AveragePosition.a_CheckedTime  , 0 , C_ucNbOfCheckedSpeeds * sizeof(MTH_tdxReal) );

        MTH3D_M_vSetVectorElements( &Axis, MTH_C_ZERO, MTH_C_MinusONE, MTH_C_ZERO);
        fn_vCineinfoSetSightAxis(hCineinfo,&Axis);
        MTH3D_M_vSetVectorElements( &Axis, MTH_C_MinusONE, MTH_C_ZERO, MTH_C_ZERO);
        fn_vCineinfoSetFirstComplementaryAxis(hCineinfo,&Axis);
        MTH3D_M_vSetVectorElements( &Axis, MTH_C_ZERO,MTH_C_ZERO,MTH_C_MinusONE);
        fn_vCineinfoSetSecondComplementaryAxis(hCineinfo,&Axis);
    }
}

void CAM_fn_vCineinfoInit(struct tdstEngineObject_* _p_stObject, enum tdeObjectTreeInit_ eObjectInit)
{
    struct HIE_tdstSuperObject_* hSupObjectCamera;
    struct HIE_tdstSuperObject_* hTarget;
    struct tdstCineinfo_* hCineinfo;

    if (!_p_stObject)
    {
        Erm_fn_ClearLastError(0); Erm_fn_v_UpdateLastError(48, g_ucGameModuleId, 0, 14, -1, 255, 255, NULL);
    }
    hCineinfo = _p_stObject->h_Cineinfo;
    if (!hCineinfo)
    {
        Erm_fn_ClearLastError(0); Erm_fn_v_UpdateLastError(48, g_ucGameModuleId, 0, 15, -1, 255, 255, NULL);
    }

    switch (eObjectInit)
    {
    case OTI_WhenGameStart:
        break;

    case OTI_ReinitTheMap:
    case OTI_LoadSavedGame:
    case OTI_PlayerDead:
    case OTI_AlwaysCreated:
        hTarget = MC_fn_hGetCharacterInMainCharacterNode(MC_fn_hGetFirstMainCharNode());
        hCineinfo->hInit->hSuperObjectTargeted = hTarget;
        CAM_fn_vInitCompleteCineinfo(hCineinfo);
        break;

    case OTI_MapLoaded:
        hSupObjectCamera = fn_h_StandardGameGetSuperObject(_p_stObject->h_StandardGame);
        if (!hSupObjectCamera)
        {
            Erm_fn_ClearLastError(0); Erm_fn_v_UpdateLastError(48, g_ucGameModuleId, 0, 16, -1, 255, 255, NULL);
        }
        CAM_fn_vSetCameraInList(hSupObjectCamera);

        hTarget = MC_fn_hGetCharacterInMainCharacterNode(MC_fn_hGetFirstMainCharNode());
        hCineinfo->hInit->hSuperObjectTargeted = hTarget;
        CAM_fn_vInitCompleteCineinfo(hCineinfo);
        break;
    }
}

void CAM_fn_vCineinfoDesinit(struct tdstEngineObject_* _p_stObject)
{
    if (!_p_stObject) {
        Erm_fn_ClearLastError(0); Erm_fn_v_UpdateLastError(48, g_ucGameModuleId, 0, 14, -1, 255, 255, NULL);
    }
    if (!_p_stObject->h_Cineinfo) {
        Erm_fn_ClearLastError(0); Erm_fn_v_UpdateLastError(48, g_ucGameModuleId, 0, 15, -1, 255, 255, NULL);
    }
}

void CAM_fn_vCineinfoCopyClone(struct tdstEngineObject_* _p_stObjectDest, struct tdstEngineObject_* _p_stObjectSrc)
{
    memcpy(_p_stObjectDest->h_Cineinfo->hInit, _p_stObjectSrc->h_Cineinfo->hInit, sizeof(struct tdstInternalStructurCineinfo_));
}

struct HIE_tdstSuperObject_* CAM_fn_hCineInfoGetSuperObjectTargeted(struct tdstInternalStructurCineinfo_* _hIntCineinfo)
{
    return _hIntCineinfo->hSuperObjectTargeted;
}

char CAM_fn_cCineInfoGetChannel(struct tdstInternalStructurCineinfo_* _hIntCineinfo)
{
    return _hIntCineinfo->cChannel;
}

unsigned char CAM_fn_bCineInfoGetIsDebugCamera(struct tdstInternalStructurCineinfo_* _hIntCineinfo)
{
    return _hIntCineinfo->bDebugCamera;
}

void CAM_fn_vSetCineinfoCurrentFromInit(struct tdstCineinfo_* _hCineinfo)
{
	struct HIE_tdstSuperObject_ *hSave = NULL;

	if (g_ucIsEdInGhostMode)
		hSave = CAM_fn_hCineInfoGetSuperObjectTargeted(_hCineinfo->hCurrent);

	memcpy(_hCineinfo->hCurrent, _hCineinfo->hInit, sizeof(struct tdstInternalStructurCineinfo_));
	_hCineinfo->ucVolIAFlags |= 2;

	if (g_ucIsEdInGhostMode)
		CAM_fn_vCineInfoSetSuperObjectTargeted(_hCineinfo->hCurrent, hSave);
}

void CAM_fn_vSetCineinfoWorkFromCurrent(struct tdstCineinfo_* _hCineinfo)
{
    if (!(_hCineinfo->ucVolIAFlags & 1)) {
        _hCineinfo->ucVolIAFlags |= 1;
        memcpy(_hCineinfo->hWork, _hCineinfo->hCurrent, sizeof(struct tdstInternalStructurCineinfo_));
    }
}

void CAM_fn_vSetCineinfoVisibilityFromCurrent(struct tdstCineinfo_* _hCineinfo)
{
    if (!(_hCineinfo->ucPerIAFlags & 2)) {
        memcpy(_hCineinfo->hVisibility, _hCineinfo->hCurrent, sizeof(struct tdstInternalStructurCineinfo_));
        _hCineinfo->ucPerIAFlags |= 2;
    }
}

void CAM_fn_vSetCineinfoCurrentFromVisibility(struct tdstCineinfo_* _hCineinfo)
{
    memcpy(_hCineinfo->hCurrent, _hCineinfo->hVisibility, sizeof(struct tdstInternalStructurCineinfo_));
    _hCineinfo->ucPerIAFlags &= 0xfd;
}

void CAM_fn_vSetCineinfoWorkFromVisibility(struct tdstCineinfo_* param0)
{
    memcpy(param0->hWork, param0->hVisibility, sizeof(struct tdstInternalStructurCineinfo_));
}

void CAM_fn_vSetCameraInList(struct HIE_tdstSuperObject_* _hSupObjectCamera)
{
    struct tdstNodeCamera_* p_stTempNodeCamera;

    p_stTempNodeCamera = (struct tdstNodeCamera_*)HMU_fn_p_vMalloc(sizeof(struct tdstNodeCamera_), 0);
    p_stTempNodeCamera->p_stSuperObjectCamera = _hSupObjectCamera;
    LST2_M_DynamicInitElement(p_stTempNodeCamera);
    LST2_M_DynamicAddTail(&g_stEngineStructure.hCameraList, p_stTempNodeCamera);
}

struct MTH3D_tdstVector_ *fn_p_CineinfoGetSightAxis(struct tdstCineinfo_* _hCineinfo)
{
	return (&(_hCineinfo->stSightAxisSystem.SightAxis));
}

void fn_vCineinfoSetSightAxis(struct tdstCineinfo_* _hCineinfo,struct MTH3D_tdstVector_ *p_stVector)
{
	MTH3D_M_vCopyVector(&(_hCineinfo->stSightAxisSystem.SightAxis), p_stVector);
}

struct MTH3D_tdstVector_ *fn_p_CineinfoGetFirstComplementaryAxis(struct tdstCineinfo_* _hCineinfo)
{
	return (&(_hCineinfo->stSightAxisSystem.FirstComplementaryAxis));
}

void fn_vCineinfoSetFirstComplementaryAxis(struct tdstCineinfo_* _hCineinfo,struct MTH3D_tdstVector_ *p_stVector)
{
	MTH3D_M_vCopyVector(&(_hCineinfo->stSightAxisSystem.FirstComplementaryAxis), p_stVector);
}

struct MTH3D_tdstVector_ *fn_p_CineinfoGetSecondComplementaryAxis(struct tdstCineinfo_* _hCineinfo)
{
	return (&(_hCineinfo->stSightAxisSystem.SecondComplementaryAxis));
}

void fn_vCineinfoSetSecondComplementaryAxis(struct tdstCineinfo_* _hCineinfo,struct MTH3D_tdstVector_ *p_stVector)
{
	MTH3D_M_vCopyVector(&(_hCineinfo->stSightAxisSystem.SecondComplementaryAxis), p_stVector);
}

void fn_vGetPersoSightAxisSystem
(
	struct tdstCineinfo_*		_hCineinfo,
	struct MTH3D_tdstVector_			*_p_stSightAxis,
	struct MTH3D_tdstVector_			*_p_stFirstComplementaryAxis,
	struct MTH3D_tdstVector_			*_p_stSecondComplementaryAxis
)
{
	MTH3D_M_vCopyVector(_p_stSightAxis , fn_p_CineinfoGetSightAxis(_hCineinfo));
	MTH3D_M_vCopyVector(_p_stFirstComplementaryAxis , fn_p_CineinfoGetFirstComplementaryAxis(_hCineinfo));
	MTH3D_M_vCopyVector(_p_stSecondComplementaryAxis , fn_p_CineinfoGetSecondComplementaryAxis(_hCineinfo));
}

void fn_vInitAveragePositionDatasIfNecessary(struct tdstCineinfo_* _hCineinfo)
{
    unsigned int ulIndex;
    float xBaseTime;
    struct MTH4D_tdstVector_* p_stVectorPos;

    for (ulIndex = 0; ulIndex < 8; ulIndex++)
        if (_hCineinfo->AveragePosition.a_CheckedTime[ulIndex])
            break;

    if (ulIndex < 8)
        return;

    p_stVectorPos = &_hCineinfo->hWork->hSuperObjectTargeted->hGlobalMatrix->stTransformMatrix.stCol_3;
    xBaseTime = 0.03f;

    for (ulIndex = 0; ulIndex < 8; ulIndex++)
    {
        _hCineinfo->AveragePosition.a_CheckedTime[ulIndex] = xBaseTime;
        _hCineinfo->AveragePosition.a_CheckedSpeed[ulIndex].xX = 0.0f; _hCineinfo->AveragePosition.a_CheckedSpeed[ulIndex].xY = 0.0f; _hCineinfo->AveragePosition.a_CheckedSpeed[ulIndex].xZ = 0.0f;
        CAM_M_vCopyHistoryVector(_hCineinfo->AveragePosition.a_CheckedPos[ulIndex], *p_stVectorPos);
    }
}

void CAM_fn_vRemindSpeed(struct tdstCineinfo_* _hCineinfo, struct MTH_stMove* _p_Speed)
{
    memcpy(&_hCineinfo->AveragePosition.a_CheckedSpeed[0], &_hCineinfo->AveragePosition.a_CheckedSpeed[1], 7 * sizeof(struct MTH3D_tdstVector_));
    CAM_M_vCopyHistoryVector(_hCineinfo->AveragePosition.a_CheckedSpeed[7], _p_Speed->m_stLinear);
}

void CAM_fn_vRemindPos(struct tdstCineinfo_* _hCineinfo, struct MTH_stMove* _p_Pos)
{
    memcpy(&_hCineinfo->AveragePosition.a_CheckedPos[0], &_hCineinfo->AveragePosition.a_CheckedPos[1], 7 * sizeof(struct MTH3D_tdstVector_));
    CAM_M_vCopyHistoryVector(_hCineinfo->AveragePosition.a_CheckedPos[7], _p_Pos->m_stLinear);
}

void CAM_fn_vRemindTime(struct tdstCineinfo_* _hCineinfo, float _dt)
{
    memcpy(&_hCineinfo->AveragePosition.a_CheckedTime[0], &_hCineinfo->AveragePosition.a_CheckedTime[1], 7 * sizeof(float));
    _hCineinfo->AveragePosition.a_CheckedTime[7] = _dt;
}

void CAM_fn_vAverageSpeed(struct tdstCineinfo_* _hCineinfo,MTH_tdxReal xTimeWindow,struct MTH3D_tdstVector_ *p_result)
{
	MTH_tdxReal				xCurrentTime,tmpTime;
	unsigned long			ulIndex;
	struct MTH3D_tdstVector_		*p_stTmp;

	fn_vInitAveragePositionDatasIfNecessary(_hCineinfo);

	xCurrentTime = 0;
	MTH3D_M_vNullVector(p_result);

	for ( ulIndex = 0; ulIndex < C_ucNbOfCheckedSpeeds; ulIndex ++ )
	{
		tmpTime = _hCineinfo ->AveragePosition.a_CheckedTime[ulIndex];

		p_stTmp = &(_hCineinfo ->AveragePosition.a_CheckedSpeed[ulIndex]);

		if(tmpTime && !MTH3D_M_bIsNullVector(p_stTmp))
		{
			xCurrentTime += tmpTime;
			MTH3D_M_vMulAddVector( p_result, tmpTime , p_stTmp , p_result );

			if(xCurrentTime >= xTimeWindow)
				break;
		}
	}
	if ( xCurrentTime )
		MTH3D_M_vDivScalarVector( p_result , p_result , xCurrentTime);
}

void CAM_fn_vAveragePosition(struct tdstCineinfo_* _hCineinfo,MTH_tdxReal xTimeWindow,struct MTH3D_tdstVector_ *p_result)
{
	MTH_tdxReal				xCurrentTime,tmpTime;
	unsigned long			ulIndex;
	struct MTH3D_tdstVector_		*p_stTmp;

	fn_vInitAveragePositionDatasIfNecessary(_hCineinfo);

	xCurrentTime = 0;
    MTH3D_M_vNullVector(p_result);

	for ( ulIndex = 0; ulIndex < C_ucNbOfCheckedSpeeds; ulIndex ++ )
	{
		tmpTime = _hCineinfo ->AveragePosition.a_CheckedTime[ulIndex];
			p_stTmp = &(_hCineinfo ->AveragePosition.a_CheckedPos[ulIndex]);

			if(tmpTime && !MTH3D_M_bIsNullVector(p_stTmp))
			{
				xCurrentTime += tmpTime;



				MTH3D_M_vMulAddVector( p_result, tmpTime , p_stTmp , p_result );

				if(xCurrentTime >= xTimeWindow)
					break;
			}
	}
	if(xCurrentTime)
        MTH3D_M_vDivScalarVector( p_result, p_result, xCurrentTime);
}

void CAM_fn_vCineInfoSetSuperObjectTargeted(struct tdstInternalStructurCineinfo_* _hIntCineinfo, struct HIE_tdstSuperObject_* _hSuperObject)
{
    _hIntCineinfo->hSuperObjectTargeted = _hSuperObject;
}

void FUN_004602e0(struct tdstCineinfo_* _hCineinfo)
{
	struct tdstTransparentSuperObjectForCamera_ *p_stElement, *p_stEnd;

	p_stElement = _hCineinfo->a10_stTransparentSuperObjectForCamera;
	p_stEnd = p_stElement + 10;
	for (; p_stElement < p_stEnd; p_stElement++)
	{
		p_stElement->hSuperObject = NULL;
		p_stElement->lInitialDrawMask = 0;
		p_stElement->fInitialTransparenceLevel = 0.0f;
		p_stElement->fCurrentTransparencyLevel = 255.0f;
		p_stElement->bIncrease = FALSE;
	}
	_hCineinfo->xNumberOfTransparentSuperObjectForCamera = 0;
}

void CAM_fn_vResetArrayOfTransparentSuperObject(struct tdstCineinfo_* _hCineinfo)
{
    struct tdstTransparentSuperObjectForCamera_* param0;
    struct tdstTransparentSuperObjectForCamera_* p_stFirst;
    p_stFirst = _hCineinfo->a10_stTransparentSuperObjectForCamera;
    param0 = p_stFirst + _hCineinfo->xNumberOfTransparentSuperObjectForCamera;
    if (p_stFirst < param0) {
        do {
            p_stFirst->bIncrease = 0;
            p_stFirst++;
        } while (p_stFirst < param0);
    }
}

void CAM_fn_vApplyTransparencyOnSuperObject(struct tdstCineinfo_* _hCineinfo)
{
    float fDelta;
    struct tdstTransparentSuperObjectForCamera_* p_stFirst;
    struct tdstTransparentSuperObjectForCamera_* p_stEnd;

    p_stFirst = _hCineinfo->a10_stTransparentSuperObjectForCamera;
    p_stEnd = p_stFirst + _hCineinfo->xNumberOfTransparentSuperObjectForCamera;
    fDelta = (float)g_stEngineStructure.stEngineTimer.ulUsefulDeltaTime;
    fDelta *= _hCineinfo->fTransparencySpeed;

    while (p_stFirst < p_stEnd)
    {
        if (p_stFirst->hSuperObject)
        {
            if (p_stFirst->bIncrease)
                p_stFirst->fCurrentTransparencyLevel = MAXF(p_stFirst->fCurrentTransparencyLevel - fDelta, _hCineinfo->fTransparency);
            else
            {
                p_stFirst->fCurrentTransparencyLevel = MINF(p_stFirst->fCurrentTransparencyLevel + fDelta, 255.0f);
                if (p_stFirst->fCurrentTransparencyLevel >= 255.0)
                {
                    p_stFirst->hSuperObject = NULL;
                    break;
                }
            }
            p_stFirst->lInitialDrawMask = p_stFirst->hSuperObject->lDrawModeMask;
            p_stFirst->fInitialTransparenceLevel = HIE_fn_fGetSuperObjectTransparenceLevel(p_stFirst->hSuperObject);
            p_stFirst->hSuperObject->lDrawModeMask &= ~8;
            HIE_fn_vSetSuperObjectTransparenceLevel(p_stFirst->hSuperObject, p_stFirst->fCurrentTransparencyLevel);
        }
        p_stFirst++;
    }
}

void CAM_fn_vRestoreTransparencyOnSuperObject(struct tdstCineinfo_* _hCineinfo)
{
    struct tdstTransparentSuperObjectForCamera_* p_stTransparent;
    struct tdstTransparentSuperObjectForCamera_* p_stLast;

    p_stTransparent = _hCineinfo->a10_stTransparentSuperObjectForCamera;
    p_stLast = p_stTransparent + _hCineinfo->xNumberOfTransparentSuperObjectForCamera;
    for (; p_stTransparent < p_stLast; p_stTransparent++)
    {
        if (p_stTransparent->hSuperObject)
        {
            HIE_fn_vSetSuperObjectDrawMask(p_stTransparent->hSuperObject, p_stTransparent->lInitialDrawMask);
            HIE_fn_vSetSuperObjectTransparenceLevel(p_stTransparent->hSuperObject, p_stTransparent->fInitialTransparenceLevel);
        }
    }
}

void CAM_fn_vSetTransparencyFlag(struct tdstCineinfo_* _hCineinfo, unsigned char _ucValue)
{
    _hCineinfo->ucTransparencyFlag = _ucValue;
}

unsigned char CAM_fn_ucGetTransparencyFlag(struct tdstCineinfo_* _hCineinfo)
{
    return _hCineinfo->ucTransparencyFlag;
}

void CAM_fn_vSetMirrorFlag(struct tdstCineinfo_* _hCineinfo, unsigned char _bFlag)
{
    _hCineinfo->bCameraIsMirrored = _bFlag;
}

unsigned char CAM_fn_bGetMirrorFlag(struct tdstCineinfo_* _hCineinfo)
{
    return _hCineinfo->bCameraIsMirrored;
}

unsigned char CAM_fn_bGetLightComputation(struct tdstCineinfo_* _hCineinfo)
{
    return _hCineinfo->bLightComputation;
}

void CAM_fn_vSetLightComputation(struct tdstCineinfo_* _hCineinfo, unsigned char _bLightComputation)
{
    _hCineinfo->bLightComputation = _bLightComputation;
}

unsigned int fn_ulBrainSizeOf(void)
{
    return(sizeof(struct tdstBrain_));
}
