#include <stddef.h>
#include "MTH.h"
#include "AI.h"
#include "GAM.h"
#include "HDL.h"
#include "MAT.h"
#include "COL.h"
#include "GEO.h"
#include "TMR.h"
#include "GMT.h"
#include "IPT.h"
#include "MEC.h"
#include "SCT.h"
#include "PLD.h"
#include "SPO.h"
#include "POS.h"

#define MEC_C_lNbFrame 1

#define MEC_M_vCrossWithoutBuffer(_d, _a, _b)                                 \
    {                                                                          \
        (_d)->xX = MEC_M_xCrossComponent((_a)->xY, (_b)->xZ, (_a)->xZ, (_b)->xY); \
        (_d)->xY = MEC_M_xCrossComponent((_a)->xZ, (_b)->xX, (_a)->xX, (_b)->xZ); \
        (_d)->xZ = MEC_M_xCrossComponent((_a)->xX, (_b)->xY, (_a)->xY, (_b)->xX); \
    }

void POS_fn_vMulMatrixMatrix ( struct MAT_tdstTransformation_* _hDest , struct MAT_tdstTransformation_* _hA , struct MAT_tdstTransformation_* _hB ) ;
void POS_fn_vRotatePositionAroundAxis(struct MAT_tdstTransformation_* _hPos, struct MTH3D_tdstVector_* _p_stAxisVector, MTH_tdxReal _xAngle);
void POS_fn_vSetIdentityMatrix ( struct MAT_tdstTransformation_* _hMatrix );
void POS_fn_vSetRotationMatrix ( struct MAT_tdstTransformation_* _hMatrix , struct MTH3D_tdstVector_ *_p_stI , struct MTH3D_tdstVector_ *_p_stJ , struct MTH3D_tdstVector_ *_p_stK );

float MEC_g_xClimbSpeedLimit = MTH_M_xConstFloatToReal(0.7f);
float MEC_g_xBaseCoeff = 1.0f;
float MEC_g_xWalkCoeff = 1.0f;
int g_iNewImpulseTribe = 0;
int g_iNewMecaTribe = 0;
int g_lCallCounter = 0;
unsigned char g_bHighSpeed = FALSE;
struct DNM_stMecReport g_stReport;
__inline void MEC_vSetTranslation(struct MAT_tdstTransformation_* _hMatrix, struct MTH3D_tdstVector_* _p_stVector)
{
    if (_hMatrix->eType == MAT_eTransform_Identity)
        _hMatrix->eType = MAT_eTransform_Translation;
    MTH3D_M_vCopyVector(&_hMatrix->stTransformMatrix.stCol_3, _p_stVector);
    _hMatrix->stTransformMatrix.stCol_3.xW = 1.0f;
}

int DNM_fn_eIdentityCardGetType(DNM_tdxHandleToMecIdentityCard _hCurrent)
{
    return ((struct DNM_stDynamicsBaseBlock*)_hCurrent)->m_lObjectType;
}

long MEC_fn_lComputeCall(struct DNM_stDynamics *p_stDynamic,
struct HIE_tdstSuperObject_ *hSupObj,
MTH_tdxReal xDT, MTH_tdxReal xCoef)
{
    long lNbFrame, lCall;
    struct MAT_tdstTransformation_ *hPreviousMatrix, *hCurrentMatrix;
    struct MTH3D_tdstVector_ *p_stPreviousPosition, *p_stCurrentPosition;
    struct MTH3D_tdstVector_ stVector;

    hCurrentMatrix       = DNM_M_p_stDynamicsGetCurrentMatrix(p_stDynamic);
    hPreviousMatrix      = DNM_M_p_stDynamicsGetPreviousMatrix(p_stDynamic);
    p_stPreviousPosition = POS_fn_p_stGetTranslationVector(hPreviousMatrix);
    p_stCurrentPosition  = POS_fn_p_stGetTranslationVector(hCurrentMatrix);

    MTH3D_M_vSubVector(&stVector, p_stCurrentPosition, p_stPreviousPosition);

    if ((fn_ulStandardGameGetCustomBitsSO(hSupObj) & C_ulDNM_RAYMAN_CUSTOM_BIT)
        == C_ulDNM_RAYMAN_CUSTOM_BIT)
    {
        lCall = MTH_M_xRealToLong(MTH_M_xAdd(
        MTH_M_xMul(MTH_M_xDiv(MTH3D_M_xNormVector(&stVector),
        C_ulDNM_RAYMAN_ZDM_RADIUS),
        xCoef),
        MTH_C_ONE));
    }
    else
    {

        lNbFrame = MTH_M_xRealToLong(ceil(MTH_M_xDiv(xDT, M_xGetFrameLength(g_stEngineStructure.stEngineTimer))));
        lCall = 1;
        if (lNbFrame > 4 && MTH_M_bGreater(MTH3D_M_xNormVector(&stVector), MTH_C_Inv2))
            lCall = 2;
    }

    return lCall;
}

void MEC_fn_vBaseManager(struct DNM_stDynamics *p_stDynamic, struct HIE_tdstSuperObject_* hSupObj, MTH_tdxReal xDT)
{
	long lCall, lCounter;

	lCall = MEC_fn_lComputeCall ( p_stDynamic, hSupObj, xDT, MEC_g_xBaseCoeff );

	MEC_fn_vSlowMode (p_stDynamic,lCall);
	MEC_fn_vBaseObstacleManagement ( p_stDynamic, hSupObj, xDT );
	for (lCounter=1; lCounter<lCall; lCounter++)
	{
		MEC_fn_vRepeatMove (p_stDynamic);
		MEC_fn_vBaseObstacleManagement ( p_stDynamic, hSupObj, xDT );
	}
	MEC_fn_vNormalMode (p_stDynamic,lCall);
}

void MEC_fn_vWalkManager(struct DNM_stDynamics *p_stDynamic, struct HIE_tdstSuperObject_* hSupObj, MTH_tdxReal xDT)
{
	long lCall, lCounter;

	lCall = MEC_fn_lComputeCall ( p_stDynamic, hSupObj, xDT, MEC_g_xWalkCoeff );

	MEC_fn_vSlowMode (p_stDynamic,lCall);
	MEC_fn_vGroundObstacleManagement ( p_stDynamic, hSupObj, xDT );
	for (lCounter=1; lCounter<lCall; lCounter++)
	{
		g_lCallCounter = 0;
		MEC_fn_vRepeatMove (p_stDynamic);
		MEC_fn_vGroundObstacleManagement ( p_stDynamic, hSupObj, xDT );
	}
	MEC_fn_vNormalMode (p_stDynamic,lCall);
}

void FUN_005099c0(struct DNM_stDynamics *p_stDynamic, MTH_tdxReal xDT)
{
    if (!DNM_M_bDynamicsIsNoGravity(p_stDynamic))
        POS_fn_vSetZTranslationInlined(DNM_M_p_stDynamicsGetCurrentMatrix(p_stDynamic),
            MTH_M_xAdd(MTH_M_xMul(MTH3D_M_xGetZofVector(DNM_M_pDynamicsGetPreviousSpeed(p_stDynamic)), xDT), POS_fn_p_stGetTranslationVector(DNM_M_p_stDynamicsGetPreviousMatrix(p_stDynamic))->xZ));
}

struct DNM_stDynamics *MEC_p_stDynamicsBaseMechanics(
	struct DNM_stDynamics	*p_stDynamic,
	struct HIE_tdstSuperObject_* hSupObj,
	struct DNM_stParsingDatas *p_stParsingDatas,
	DNM_tdxHandleToMecIdentityCard h_MecIdCard,
	MTH_tdxReal		  xDT)
{
	struct MAT_tdstTransformation_ *hGlobalMatrix;
	struct MAT_tdstTransformation_ *hCurrentMatrix;
	struct MAT_tdstTransformation_ *hPreviousMatrix;
	struct MAT_tdstTransformation_ *hPrevPreviousMatrix = NULL;
	struct MAT_tdstTransformation_ *hAbsolutePreviousMatrix = NULL;
	struct MAT_tdstTransformation_ *hPreviousReferenceMatrix;
	struct MAT_tdstTransformation_ *hInvPreviousReferenceMatrix;
	struct MAT_tdstTransformation_ *hPrevPreviousReferenceMatrix;
	struct MAT_tdstTransformation_ *hRefMatrix;
	struct MAT_tdstTransformation_ *hInvRefMatrix;
	struct MAT_tdstTransformation_ stPreviousReferenceMatrix, stInvPreviousReferenceMatrix, stPrevPreviousReferenceMatrix, stInvMatrix, stRefMatrix;
	struct MTH3D_tdstVector_ *p_stCurrentTranslation, *p_stAbsolutePreviousTranslation;
	struct MTH3D_tdstVector_ stSpeed;
	struct MTH3D_tdstVector_ *p_stSpeedAnim;
	struct MTH3D_tdstVector_ stStablePreviousPosition;
	struct DNM_stReport* p_stReport=NULL;
	ACP_tdxBool bNeedToCollide;
	ACP_tdxBool bPlatform=FALSE;
	ACP_tdxBool bPlatformChange=FALSE;
	ACP_tdxBool bImposeRotation;
	struct MTH3D_tdstVector_ stI, stJ;
	long lNbFrame, lFrame;
	MTH_tdxReal xDelta;
	struct MTH_stMove stMove;
	struct MTH3D_tdstVector_ stVector;
	struct MTH3D_tdstVector_ stMatrixTranslation;
	struct DNM_stMecObstacle* p_stObstacle;
	if (DNM_M_bDynamicsIsComplexSize(p_stDynamic) && DNM_M_bDynamicsIsCollisionReport(p_stDynamic))
		MTH_M_MoveSetNull(&stMove);
	if (DNM_M_bDynamicsIsCollisionReport(p_stDynamic))
	{
		p_stReport = DNM_M_p_stDynamicsGetReport (p_stDynamic);
		if ( DNM_M_ulReportGetSurfaceState (p_stReport) & C_WOT_ulForceMobile )
			DNM_M_ulReportSetSurfaceState (p_stReport,C_WOT_ulMobile);
		else
			DNM_M_ulReportSetSurfaceState (p_stReport,C_WOT_ulNoObstacle);
	}
	DNM_M_vDynamicsSetExec ( p_stDynamic, TRUE );
	DNM_M_vDynamicsSetActorMove (p_stDynamic,FALSE);
	DNM_M_vDynamicsSetOnSlideGround (p_stDynamic,FALSE);
	if ( !fn_bGetCharacterForceCollisionWhenNotMoving(hSupObj) && MEC_fn_bNoMove(p_stDynamic) && !DNM_M_bDynamicsIsInit(p_stDynamic) && !DNM_M_bDynamicsIsChangeScale(p_stDynamic) )
	{
		return p_stDynamic;
	}
	lNbFrame = MEC_C_lNbFrame;
	xDelta = xDT * (1.0f / lNbFrame);
	hCurrentMatrix = DNM_M_p_stDynamicsGetCurrentMatrix (p_stDynamic);
	hPreviousMatrix = DNM_M_p_stDynamicsGetPreviousMatrix (p_stDynamic);
	if (DNM_M_bDynamicsIsComplexSize(p_stDynamic))
	{
		hPrevPreviousMatrix = DNM_M_p_stDynamicsGetPrevPreviousMatrix (p_stDynamic);
		hAbsolutePreviousMatrix = DNM_M_p_stDynamicsGetAbsolutePreviousMatrix (p_stDynamic);
	}
	hPreviousReferenceMatrix = &stPreviousReferenceMatrix;
	MAT_fn_vSetIdentity (hPreviousReferenceMatrix);
	hPrevPreviousReferenceMatrix = &stPrevPreviousReferenceMatrix;
	MAT_fn_vSetIdentity (hPrevPreviousReferenceMatrix);
	hGlobalMatrix = HIE_fn_hGetSuperObjectGlobalMatrix (hSupObj);
	hRefMatrix = &stRefMatrix;
	MAT_fn_vSetIdentity (hRefMatrix);
	hInvRefMatrix = &stInvMatrix;
	DNM_M_vDynamicsSetComputeInvertMatrix (p_stDynamic,TRUE);
	DNM_M_ulReportSetSurfaceState ( &g_stReport, 0 );
	g_lCallCounter = 0;
	g_bHighSpeed = FALSE;
	if (lZWaterValidity<10)
		lZWaterValidity++;
  	if ( DNM_M_bDynamicsIsInit(p_stDynamic))
	{
		POS_fn_vCopyMatrix ( hCurrentMatrix, hGlobalMatrix );
		POS_fn_vCopyMatrix ( hPreviousMatrix, hGlobalMatrix );
		if (DNM_M_bDynamicsIsComplexSize(p_stDynamic))
		{
			POS_fn_vCopyMatrix ( hPrevPreviousMatrix, hGlobalMatrix );
			POS_fn_vCopyMatrix ( hAbsolutePreviousMatrix, hGlobalMatrix );
		}
		if (DNM_M_bDynamicsIsAdvancedSize(p_stDynamic))
			MEC_fn_vRegisterCollisionTranslation ( p_stDynamic, hCurrentMatrix );
		if (!DNM_M_bDynamicsIsChangeScale(p_stDynamic))
		{
			MAT_fn_vGetScale (hGlobalMatrix, &stI);
			DNM_M_vDynamicsSetScale (p_stDynamic, MTH3D_M_xGetXofVector(&stI), MTH3D_M_xGetYofVector(&stI), MTH3D_M_xGetZofVector(&stI) );
		}
		MTH3D_M_vNullVector ( DNM_M_pDynamicsGetPreviousSpeed ( p_stDynamic ) );
		DNM_M_vDynamicsSetInit (p_stDynamic,FALSE);
	}
	if ( DNM_M_bDynamicsIsMechanicChange (p_stDynamic) && DNM_M_bDynamicsIsComplexSize(p_stDynamic))
		MEC_fn_vCancelTilt (p_stDynamic);
	POS_fn_vCopyMatrix ( hRefMatrix ,  hPreviousMatrix );
	if (DNM_M_bDynamicsIsImposeRotation(p_stDynamic))
		MAT_fn_vSetRotationMatrix ( hRefMatrix, DNM_M_p_stDynamicsGetImposeRotationMatrix(p_stDynamic) );
	if (DNM_M_bDynamicsIsAdvancedSize(p_stDynamic))
	{
		if ( DNM_M_cDynamicsGetCollideCounter(p_stDynamic) <= 0 )
			DNM_M_vDynamicsSetCollideCounter ( p_stDynamic, fn_ucCollSetGetCollComputeFrequencySO(hSupObj) );
	}
	if (DNM_M_bDynamicsIsShoot (p_stDynamic))
	{
		bImposeRotation = (ACP_tdxBool)DNM_M_bDynamicsIsImposeRotation(p_stDynamic);
		MTH3D_M_vMulScalarVector ( &stVector, xDT, DNM_M_pDynamicsGetPreviousSpeed ( p_stDynamic ) );
		MEC_fn_vSetInitialFrameTranslation ( p_stDynamic, &stVector );
		POS_fn_vCopyMatrix ( hPreviousReferenceMatrix, hPreviousMatrix );
		if (DNM_M_bDynamicsIsImposeSpeed(p_stDynamic))
		{
			MEC_fn_vImposeSpeed (p_stDynamic,xDT,hRefMatrix,hInvRefMatrix);
			DNM_M_vDynamicsSetImposeSpeedX ( p_stDynamic, FALSE );
			DNM_M_vDynamicsSetImposeSpeedY ( p_stDynamic, FALSE );
			DNM_M_vDynamicsSetImposeSpeedZ ( p_stDynamic, FALSE );
		}
		if ( bImposeRotation )
		{
			MEC_fn_vImposeRotation (p_stDynamic);
			DNM_M_vDynamicsSetImposeRotation ( p_stDynamic, FALSE );
		}
		if (DNM_M_bDynamicsIsCollide(p_stDynamic))
		{
			if (DNM_M_bDynamicsIsAdvancedSize(p_stDynamic))
			{
				DNM_M_vDynamicsDecCollideCounter (p_stDynamic);
				if ( DNM_M_cDynamicsGetCollideCounter (p_stDynamic)==0  )
				{
					MEC_fn_vBaseManager ( p_stDynamic, hSupObj, xDT );
					if (fn_ucCollSetGetCollComputeFrequencySO(hSupObj)>1)
						MEC_fn_vRegisterCollisionTranslation (p_stDynamic,hCurrentMatrix);
				}
			}
			else MEC_fn_vBaseManager ( p_stDynamic, hSupObj, xDT );
		}
		MEC_fn_vComputeSpeed ( p_stDynamic, xDT );
		MEC_fn_vCorrectMatrix ( p_stDynamic, hCurrentMatrix );
		if(!MAT_fn_bAreEquivalent (hGlobalMatrix,hCurrentMatrix))
		{
			POS_fn_vCopyMatrix ( hGlobalMatrix, hCurrentMatrix );
			HIE_fn_vComputeNewRelativeMatrix (hSupObj);
		}
		if ( fn_bStandardGameIsAPlatform(hSupObj) )
		{
			if(!MAT_fn_bAreEquivalent (hPreviousMatrix,hCurrentMatrix))
			{
				HIE_fn_vRefreshHierarchy (hSupObj);
				if (bImposeRotation)
				{
					hInvPreviousReferenceMatrix = &stInvPreviousReferenceMatrix;
					MAT_fn_vInvert (hInvPreviousReferenceMatrix,hPreviousReferenceMatrix);
				}
				else
				{
					MEC_fn_vInvertMatrix (p_stDynamic,hInvRefMatrix,hRefMatrix);
					hInvPreviousReferenceMatrix = hInvRefMatrix;
				}
				MEC_fn_vUpdatePlatform (p_stDynamic,hSupObj, hPreviousReferenceMatrix, hInvPreviousReferenceMatrix);
			}
		}
		else if ( (fn_ulStandardGameGetCustomBitsSO(hSupObj) & C_ulDNM_COMPUTE_CHANNEL) && !MAT_fn_bAreEquivalent (hPreviousMatrix,hCurrentMatrix))
		{
			HIE_fn_vRefreshHierarchy (hSupObj);
		}
		MEC_fn_vInitMatrix (p_stDynamic);
		MEC_fn_vFillCollisionReport (p_stDynamic);
		return p_stDynamic;
	}
	MTH3D_M_vCopyVector ( &stStablePreviousPosition, POS_fn_p_stGetTranslationVector(hPreviousMatrix) );
	POS_fn_vCopyMatrix ( hPreviousReferenceMatrix, hPreviousMatrix );
	if (DNM_M_bDynamicsIsComplexSize(p_stDynamic)) POS_fn_vCopyMatrix ( hPrevPreviousReferenceMatrix, hPrevPreviousMatrix );
	DNM_M_bDynamicsSetPlatformCrash (p_stDynamic,FALSE);
	DNM_M_bDynamicsSetCanFall (p_stDynamic,FALSE);
	if ( DNM_M_bDynamicsIsScale(p_stDynamic) && MEC_fn_bIsScale(p_stDynamic)  )
		MEC_fn_vAdjustScaleData (p_stDynamic,hRefMatrix,hInvRefMatrix);
	MTH3D_M_vMulScalarVector ( DNM_M_p_stDynamicsGetSpeedAnim(p_stDynamic), M_xGetFrameLength(g_stEngineStructure.stEngineTimer), DNM_M_p_stDynamicsGetSpeedAnim(p_stDynamic) );
	MAT_fn_vRotateVector ( DNM_M_p_stDynamicsGetSpeedAnim(p_stDynamic), hCurrentMatrix, DNM_M_p_stDynamicsGetSpeedAnim(p_stDynamic) );
	MTH3D_M_vDivScalarVector (DNM_M_pDynamicsGetAddTranslation(p_stDynamic),DNM_M_pDynamicsGetAddTranslation(p_stDynamic), MTH_M_xLongToReal(lNbFrame));
	MEC_fn_vTranslateMatrixOn (p_stDynamic,&stMatrixTranslation);
	for (lFrame=0; lFrame<lNbFrame; lFrame++)
	{
		if (DNM_M_bDynamicsIsAnimation(p_stDynamic))
		{
			p_stSpeedAnim = DNM_M_p_stDynamicsGetSpeedAnim(p_stDynamic);
			MTH3D_M_vMulScalarVector ( p_stSpeedAnim, MTH_M_xDiv(xDelta,M_xGetFrameLength(g_stEngineStructure.stEngineTimer)), p_stSpeedAnim );
			MEC_fn_vSetInitialFrameTranslation (p_stDynamic,p_stSpeedAnim);
		}
		if (DNM_M_bDynamicsIsProposeSpeed(p_stDynamic))
			MEC_fn_vProposeSpeed (p_stDynamic, xDelta, hRefMatrix, hInvRefMatrix);
		if ( DNM_M_bDynamicsIsStream(p_stDynamic) )
		{
			if ( DNM_M_xDynamicsGetStreamPriority(p_stDynamic) == MTH_C_ZERO )
				MEC_fn_vAddStream (p_stDynamic, xDelta, TRUE);
		}
		MEC_fn_vInertia (p_stDynamic, xDelta, hRefMatrix, hInvRefMatrix);
		if (!g_iNewMecaTribe)
		{
			if ( DNM_M_bDynamicsIsGravity(p_stDynamic) )
				MEC_fn_vGravitySpeed (p_stDynamic,xDelta);
		}
		else if ( DNM_M_bDynamicsIsGravity(p_stDynamic) )
			FUN_005099c0 (p_stDynamic,xDelta);
		if (DNM_M_bDynamicsIsImposeSpeed(p_stDynamic))
		{
			MEC_fn_vImposeSpeed (p_stDynamic,xDelta,hRefMatrix,hInvRefMatrix);
			if (g_iNewMecaTribe && lFrame)
				FUN_005099c0 (p_stDynamic,xDelta);
		}
		if (g_iNewMecaTribe)
		{
			MEC_fn_vComputeSpeed (p_stDynamic,xDelta);
			if ( DNM_M_bDynamicsIsGravity(p_stDynamic) )
				MEC_fn_vGravitySpeed (p_stDynamic,xDelta);
		}
		if(DNM_M_bDynamicsIsAddSpeed(p_stDynamic))
			MEC_fn_vAddSpeed (p_stDynamic,xDelta,hRefMatrix,hInvRefMatrix);
		if ( DNM_M_bDynamicsIsImposeRotation(p_stDynamic) )
		{
			MEC_fn_vImposeRotation (p_stDynamic);
			MEC_fn_vAdditionnalTranslation (p_stDynamic);
		}
		else if (DNM_M_bDynamicsIsImposeTranslation(p_stDynamic))
			MEC_fn_vAdditionnalTranslation (p_stDynamic);
		if (DNM_M_bDynamicsIsStream(p_stDynamic))
		{
			if ( DNM_M_xDynamicsGetStreamPriority(p_stDynamic) == MTH_C_ONE )
				MEC_fn_vAddStream (p_stDynamic,xDelta,FALSE);
		}
		if (DNM_M_bDynamicsIsSpeedLimit(p_stDynamic))
			MEC_fn_vSpeedLimit ( p_stDynamic, xDelta, hRefMatrix, hInvRefMatrix );
		MEC_fn_vComputeSpeed (p_stDynamic,xDelta);
		if (DNM_M_bDynamicsIsAdvancedSize(p_stDynamic))
			MEC_fn_vComputeInertiaTranslation ( p_stDynamic, xDelta );
		if (DNM_M_bDynamicsIsComplexSize(p_stDynamic))
			POS_fn_vCopyMatrix ( hPrevPreviousMatrix, hPreviousMatrix );
		POS_fn_vCopyMatrix ( hPreviousMatrix, hCurrentMatrix );
		if ( MTH3D_M_bIsNullVector (DNM_M_pDynamicsGetPreviousSpeed(p_stDynamic)) )
			lFrame = lNbFrame;
	}
	if (DNM_M_bDynamicsIsComplexSize(p_stDynamic))
		POS_fn_vCopyMatrix ( hPrevPreviousMatrix, hPrevPreviousReferenceMatrix );
	POS_fn_vCopyMatrix ( hPreviousMatrix, hPreviousReferenceMatrix );
	MEC_fn_vTranslateMatrixOff (p_stDynamic,&stMatrixTranslation);
	MEC_fn_vAdjustSpeed (p_stDynamic, xDT);
	if (DNM_M_bDynamicsIsTilt(p_stDynamic))
		MEC_fn_vAddTiltSpeed (p_stDynamic,xDT);
	bNeedToCollide = (ACP_tdxBool)MEC_fn_bDynamicsNeedCollide(p_stDynamic);
	if (DNM_M_bDynamicsIsComplexSize(p_stDynamic)) bPlatform = MEC_fn_bIsPlatform(p_stDynamic);
	DNM_M_vDynamicsSetNoGravity (p_stDynamic,FALSE);
	if (DNM_M_bDynamicsIsAdvancedSize(p_stDynamic))
	{
		DNM_M_vDynamicsDecCollideCounter (p_stDynamic);
		if (DNM_M_cDynamicsGetCollideCounter (p_stDynamic)==0)
		{
			if ( bNeedToCollide || bPlatform || fn_bGetCharacterForceCollisionWhenNotMoving(hSupObj) )
			{
				if (DNM_M_bDynamicsIsGi (p_stDynamic))
					MEC_fn_vGiObstacleManagement ( p_stDynamic, hSupObj, xDT );
				else if (DNM_M_bDynamicsIsClimb (p_stDynamic))
				{
					MEC_fn_vClimbObstacleManagement ( p_stDynamic, hSupObj, xDT );
					if (MTH_M_bLess ( MTH3D_M_xNormVector(DNM_M_pDynamicsGetPreviousSpeed(p_stDynamic)), MEC_g_xClimbSpeedLimit))
					{
						POS_fn_vSetTranslationVector ( hCurrentMatrix, POS_fn_p_stGetTranslationVector(hPreviousMatrix) );
						MTH3D_M_vNullVector ( DNM_M_pDynamicsGetPreviousSpeed(p_stDynamic) );
					}
				}
				else if (DNM_M_bDynamicsIsOnGround (p_stDynamic))
					MEC_fn_vWalkManager ( p_stDynamic, hSupObj, xDT );
				else if (DNM_M_bDynamicsIsSwim (p_stDynamic))
					MEC_fn_vSwimObstacleManagement ( p_stDynamic, hSupObj, xDT );
				else if (DNM_M_bDynamicsIsCollide(p_stDynamic))
					MEC_fn_vBaseManager ( p_stDynamic, hSupObj, xDT );
			}
			if (fn_ucCollSetGetCollComputeFrequencySO(hSupObj)>1)
				MEC_fn_vRegisterCollisionTranslation (p_stDynamic,hCurrentMatrix);
		}
		else
		{
			if (DNM_M_bDynamicsIsOnGround (p_stDynamic))
				MEC_fn_vGroundGuess (p_stDynamic,xDT);
			if (DNM_M_bDynamicsIsCollisionReport(p_stDynamic))
				DNM_M_ulReportSetSurfaceState ( p_stReport, DNM_M_ulReportGetPrevSurfaceState (p_stReport) );
		}
	}
	else
	{
		if ( bNeedToCollide || fn_bGetCharacterForceCollisionWhenNotMoving(hSupObj) )
		{
			if (DNM_M_bDynamicsIsGi (p_stDynamic))
				MEC_fn_vGiObstacleManagement ( p_stDynamic, hSupObj, xDT );
			else if (DNM_M_bDynamicsIsClimb (p_stDynamic))
			{
				MEC_fn_vClimbObstacleManagement ( p_stDynamic, hSupObj, xDT );
				if (MTH_M_bLess ( MTH3D_M_xNormVector(DNM_M_pDynamicsGetPreviousSpeed(p_stDynamic)), MEC_g_xClimbSpeedLimit ))
				{
					POS_fn_vSetTranslationVector ( hCurrentMatrix, POS_fn_p_stGetTranslationVector(hPreviousMatrix) );
					MTH3D_M_vNullVector ( DNM_M_pDynamicsGetPreviousSpeed(p_stDynamic) );
				}
			}
			else if (DNM_M_bDynamicsIsOnGround (p_stDynamic))
				MEC_fn_vWalkManager ( p_stDynamic, hSupObj, xDT );
			else if (DNM_M_bDynamicsIsSwim (p_stDynamic))
				MEC_fn_vSwimObstacleManagement ( p_stDynamic, hSupObj, xDT );
			else if (DNM_M_bDynamicsIsCollide(p_stDynamic))
				MEC_fn_vBaseManager ( p_stDynamic, hSupObj, xDT );
		}
	}
	MEC_fn_vPositionLimit ( p_stDynamic, &stStablePreviousPosition );
	if (DNM_M_bDynamicsIsComplexSize(p_stDynamic)) bPlatformChange = MEC_fn_vBasePlatformManagement ( p_stDynamic, hSupObj );
	MEC_fn_vCorrectMatrix ( p_stDynamic, hCurrentMatrix );
	p_stCurrentTranslation = POS_fn_p_stGetTranslationVector (hCurrentMatrix);
	if (DNM_M_bDynamicsIsComplexSize(p_stDynamic) && DNM_M_bDynamicsIsCollisionReport(p_stDynamic))
	{
		p_stAbsolutePreviousTranslation = POS_fn_p_stGetTranslationVector (hAbsolutePreviousMatrix);
		MTH3D_M_vSubVector (&stSpeed,p_stCurrentTranslation,p_stAbsolutePreviousTranslation);
		MTH3D_M_vDivScalarVector (&stSpeed, &stSpeed, xDT);
		MAT_fn_vGetRotationVectorBaseJ ( hAbsolutePreviousMatrix, &stJ );
		MTH_M_MoveSetAngularPosition ( &stMove, MTH_C_ONE, &stJ );
		MTH_M_MoveSetLinear ( &stMove, &stSpeed );
		DNM_M_ReportSetAbsoluteCurrSpeed ( DNM_M_p_stDynamicsGetReport (p_stDynamic), &stMove );
	}
	if(!MAT_fn_bAreEquivalent (hGlobalMatrix,hCurrentMatrix) || bPlatformChange)
	{
		POS_fn_vCopyMatrix ( hGlobalMatrix, hCurrentMatrix );
		HIE_fn_vComputeNewRelativeMatrix (hSupObj);
		DNM_M_vDynamicsSetActorMove (p_stDynamic,TRUE);
	}
	if ( fn_bStandardGameIsAPlatform(hSupObj) )
	{
		if(!MAT_fn_bAreEquivalent (hPreviousMatrix,hCurrentMatrix))
		{
			HIE_fn_vRefreshHierarchy (hSupObj);
			if (DNM_M_bDynamicsIsImposeRotation(p_stDynamic))
			{
				hInvPreviousReferenceMatrix = &stInvPreviousReferenceMatrix;
				MAT_fn_vInvert (hInvPreviousReferenceMatrix,hPreviousReferenceMatrix);
			}
			else
			{
				MEC_fn_vInvertMatrix (p_stDynamic,hInvRefMatrix,hRefMatrix);
				hInvPreviousReferenceMatrix = hInvRefMatrix;
			}
			MEC_fn_vUpdatePlatform (p_stDynamic,hSupObj, hPreviousReferenceMatrix, hInvPreviousReferenceMatrix);
		}
	}
	else if ( (fn_ulStandardGameGetCustomBitsSO(hSupObj) & C_ulDNM_COMPUTE_CHANNEL) && !MAT_fn_bAreEquivalent (hPreviousMatrix,hCurrentMatrix))
	{
		HIE_fn_vRefreshHierarchy (hSupObj);
	}
	MEC_fn_vInitMatrix (p_stDynamic);
	if (DNM_M_bDynamicsIsComplexSize(p_stDynamic) && DNM_M_bDynamicsIsCollisionReport(p_stDynamic))
	{
		MTH3D_M_vCopyVector ( &stVector, p_stCurrentTranslation );
		MTH_M_MoveSetAngularToNull ( &stMove );
		MTH_M_MoveSetLinear ( &stMove, &stVector );
		DNM_M_ReportSetAbsoluteCurrPosition (DNM_M_p_stDynamicsGetReport (p_stDynamic),&stMove);
	}
	MEC_fn_vFillCollisionReport (p_stDynamic);
	if (DNM_M_bDynamicsIsCollisionReport(p_stDynamic))
		DNM_M_ulReportSetPrevSurfaceState ( p_stReport, DNM_M_ulReportGetSurfaceState (p_stReport) );
	DNM_M_vDynamicsSetNbFrame ( p_stDynamic, (unsigned char)lNbFrame );
	MTH3D_M_vNullVector ( DNM_M_pDynamicsGetImposeSpeed (p_stDynamic) );
	MTH3D_M_vNullVector ( DNM_M_pDynamicsGetProposeSpeed (p_stDynamic) );
	MTH3D_M_vNullVector ( DNM_M_p_stDynamicsGetSpeedAnim(p_stDynamic) );
	MTH3D_M_vNullVector ( DNM_M_pDynamicsGetAddTranslation(p_stDynamic) );
	DNM_M_bDynamicsSetAbsoluteImposeSpeed ( p_stDynamic, FALSE );
	DNM_M_bDynamicsSetAbsoluteProposeSpeed ( p_stDynamic, FALSE );
	DNM_M_bDynamicsSetAbsoluteAddSpeed ( p_stDynamic, FALSE );
	DNM_M_vDynamicsSetImposeSpeedX ( p_stDynamic, FALSE );
	DNM_M_vDynamicsSetImposeSpeedY ( p_stDynamic, FALSE );
	DNM_M_vDynamicsSetImposeSpeedZ ( p_stDynamic, FALSE );
	DNM_M_vDynamicsSetProposeSpeedX ( p_stDynamic, FALSE );
	DNM_M_vDynamicsSetProposeSpeedY ( p_stDynamic, FALSE );
	DNM_M_vDynamicsSetProposeSpeedZ ( p_stDynamic, FALSE );
	DNM_M_vDynamicsSetAddSpeedX ( p_stDynamic, FALSE );
	DNM_M_vDynamicsSetAddSpeedY ( p_stDynamic, FALSE );
	DNM_M_vDynamicsSetAddSpeedZ ( p_stDynamic, FALSE );
	DNM_M_vDynamicsSetImposeRotation ( p_stDynamic, FALSE );
	DNM_M_vDynamicsSetImposeTranslation ( p_stDynamic, FALSE );
	DNM_M_bDynamicsSetMechanicChange( p_stDynamic,FALSE);
	DNM_M_vDynamicsSetChangeScale( p_stDynamic, FALSE );
	if (DNM_M_bDynamicsIsAdvancedSize(p_stDynamic))
	{
		p_stObstacle = DNM_M_p_stReportGetObstacle (&g_stReport);
		if ( p_stObstacle && ((DNM_M_ulReportGetSurfaceState(&g_stReport))!=C_WOT_ulNoObstacle) )
			DNM_M_vDynamicsSetPreviousSlide(p_stDynamic,MEC_fn_xGetSlide (p_stDynamic,p_stObstacle));
		else
			DNM_M_vDynamicsSetPreviousSlide(p_stDynamic,MTH_C_ZERO);
	}
	p_stObstacle = DNM_M_p_stReportGetGround(&g_stReport);
	if
	(
		p_stObstacle
	&&	((DNM_M_ulReportGetSurfaceState(&g_stReport)&C_WOT_ulGround)==C_WOT_ulGround)
	&&	MTH_M_bDifferent(MEC_fn_xGetSlide (p_stDynamic,p_stObstacle),MTH_C_ZERO)
	)
		DNM_M_vDynamicsSetSlidingGround(p_stDynamic,TRUE);
	else
		DNM_M_vDynamicsSetSlidingGround(p_stDynamic,FALSE);
	if (DNM_M_bDynamicsIsAdvancedSize(p_stDynamic))
	{
		MTH3D_M_vNullVector ( DNM_M_pDynamicsGetAddSpeed (p_stDynamic) );
		MTH3D_M_vNullVector ( DNM_M_pDynamicsGetStreamSpeed (p_stDynamic) );
	}
	return p_stDynamic;
}

void MEC_vImposeRotationMatrix(struct DNM_stDynamics* p_stDynamic, struct MAT_tdstTransformation_* hRotationMatrix)
{
    typedef union { struct MTH3D_tdstVector_ v; unsigned int auWords[3]; } UV3;
    UV3 stDelta;
    unsigned int ulFlags;
    if (p_stDynamic != NULL)
    {
        if (!((p_stDynamic->m_tdstDynamicsBaseBlock.ulEndFlags & 0x80) ? 1 : 0))
        {
            p_stDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x20000000;
            MAT_fn_vGetRotationMatrix(hRotationMatrix, &p_stDynamic->m_tdstDynamicsBaseBlock.m_stImposeRotationMatrix);
            MTH3D_M_vSubVector(&stDelta.v, &hRotationMatrix->stTransformMatrix.stCol_3, &p_stDynamic->m_tdstDynamicsBaseBlock.m_stCurrentMatrix.stTransformMatrix.stCol_3);
            ((UV3*)&p_stDynamic->m_tdstDynamicsBaseBlock.m_stAddTranslation)->auWords[0] = stDelta.auWords[0]; ((UV3*)&p_stDynamic->m_tdstDynamicsBaseBlock.m_stAddTranslation)->auWords[1] = stDelta.auWords[1]; ((UV3*)&p_stDynamic->m_tdstDynamicsBaseBlock.m_stAddTranslation)->auWords[2] = stDelta.auWords[2];
            if ((p_stDynamic->m_tdstDynamicsBaseBlock.ulEndFlags & 4) ? 1 : 0) { MEC_fn_vCancelTilt(p_stDynamic); }
        }
    }
}

void MEC_vImposeRotationVector(struct DNM_stDynamics* p_stDynamic, struct MTH3D_tdstVector_* p_stX, struct MTH3D_tdstVector_* p_stY, struct MTH3D_tdstVector_* p_stZ)
{
    unsigned int ulFlags;
    if (!((p_stDynamic->m_tdstDynamicsBaseBlock.ulEndFlags & 0x80) ? 1 : 0))
    {
        p_stDynamic->m_tdstDynamicsBaseBlock.m_stImposeRotationMatrix.stCol_0.xX = p_stX->xX; p_stDynamic->m_tdstDynamicsBaseBlock.m_stImposeRotationMatrix.stCol_0.xY = p_stX->xY; p_stDynamic->m_tdstDynamicsBaseBlock.m_stImposeRotationMatrix.stCol_0.xZ = p_stX->xZ; p_stDynamic->m_tdstDynamicsBaseBlock.m_stImposeRotationMatrix.stCol_1.xX = p_stY->xX; p_stDynamic->m_tdstDynamicsBaseBlock.m_stImposeRotationMatrix.stCol_1.xY = p_stY->xY; p_stDynamic->m_tdstDynamicsBaseBlock.m_stImposeRotationMatrix.stCol_1.xZ = p_stY->xZ; p_stDynamic->m_tdstDynamicsBaseBlock.m_stImposeRotationMatrix.stCol_2.xX = p_stZ->xX; p_stDynamic->m_tdstDynamicsBaseBlock.m_stImposeRotationMatrix.stCol_2.xY = p_stZ->xY; p_stDynamic->m_tdstDynamicsBaseBlock.m_stImposeRotationMatrix.stCol_2.xZ = p_stZ->xZ;
        ulFlags = p_stDynamic->m_tdstDynamicsBaseBlock.ulFlags | 0x20000000; p_stDynamic->m_tdstDynamicsBaseBlock.ulFlags = ulFlags; p_stDynamic->m_tdstDynamicsBaseBlock.ulFlags = ulFlags;
    }
}

void MEC_vImposeRelativeRotation(struct DNM_stDynamics* p_stDynamic, struct MTH3D_tdstMatrix_* p_stRotationMatrix)
{
    struct MAT_tdstTransformation_ stTmp;
    struct MAT_tdstTransformation_* hCurrentMatrix;
    if (!((p_stDynamic->m_tdstDynamicsBaseBlock.ulEndFlags & 0x80) ? 1 : 0))
    {
        hCurrentMatrix = &p_stDynamic->m_tdstDynamicsBaseBlock.m_stCurrentMatrix;
        MAT_fn_vInitTransformationAndType(&stTmp, MAT_eTransform_Rotation, &p_stRotationMatrix->stCol_0, &p_stRotationMatrix->stCol_1, &p_stRotationMatrix->stCol_2, NULL);
        MAT_fn_vCompose(hCurrentMatrix, hCurrentMatrix, &stTmp);
        if ((p_stDynamic->m_tdstDynamicsBaseBlock.ulEndFlags & 4) ? 1 : 0) { MEC_fn_vCancelTilt(p_stDynamic); }
    }
}

void MEC_vImposeTranslation(struct DNM_stDynamics* p_stDynamic, struct MTH3D_tdstVector_* p_stVector)
{
    typedef union { struct MTH3D_tdstVector_ v; unsigned int auWords[3]; } UV3;
    UV3 stDelta;
    unsigned int ulFlags;
    if (!((p_stDynamic->m_tdstDynamicsBaseBlock.ulEndFlags & 0x80) ? 1 : 0))
    {
        ulFlags = p_stDynamic->m_tdstDynamicsBaseBlock.ulFlags | 0x80000000; p_stDynamic->m_tdstDynamicsBaseBlock.ulFlags = ulFlags; p_stDynamic->m_tdstDynamicsBaseBlock.ulFlags = ulFlags;
        MTH3D_M_vSubVector(&stDelta.v, p_stVector, &p_stDynamic->m_tdstDynamicsBaseBlock.m_stCurrentMatrix.stTransformMatrix.stCol_3);
        ((UV3*)&p_stDynamic->m_tdstDynamicsBaseBlock.m_stAddTranslation)->auWords[0] = stDelta.auWords[0]; ((UV3*)&p_stDynamic->m_tdstDynamicsBaseBlock.m_stAddTranslation)->auWords[1] = stDelta.auWords[1]; ((UV3*)&p_stDynamic->m_tdstDynamicsBaseBlock.m_stAddTranslation)->auWords[2] = stDelta.auWords[2];
        p_stDynamic->m_tdstDynamicsBaseBlock.m_stPreviousSpeed.xX = 0.0f; p_stDynamic->m_tdstDynamicsBaseBlock.m_stPreviousSpeed.xY = 0.0f; p_stDynamic->m_tdstDynamicsBaseBlock.m_stPreviousSpeed.xZ = 0.0f;
    }
}

void MEC_vInitTranslation(struct DNM_stDynamics* p_stDynamic, struct HIE_tdstSuperObject_* hSupObj, struct MTH3D_tdstVector_* p_stVector)
{
    struct MAT_tdstTransformation_* hCurrentMatrix;
    struct MAT_tdstTransformation_* hPreviousMatrix;
    struct MAT_tdstTransformation_* hAbsolutePreviousMatrix;
    struct MAT_tdstTransformation_* hPrevPreviousMatrix;

    if ((p_stDynamic->m_tdstDynamicsBaseBlock.ulEndFlags & 0x80) ? 1 : 0)
    {
        MEC_vSetTranslation(hSupObj->hGlobalMatrix, p_stVector);
    }
    else
    {
        hCurrentMatrix = &p_stDynamic->m_tdstDynamicsBaseBlock.m_stCurrentMatrix;
        hPreviousMatrix = &p_stDynamic->m_tdstDynamicsBaseBlock.m_stPreviousMatrix;
        hPrevPreviousMatrix = hSupObj->hGlobalMatrix;
        MEC_vSetTranslation(hCurrentMatrix, p_stVector);
        MEC_vSetTranslation(hPreviousMatrix, p_stVector);
        *hPrevPreviousMatrix = *hCurrentMatrix;
        if ((p_stDynamic->m_tdstDynamicsBaseBlock.ulEndFlags & 4) ? 1 : 0)
        {
            hAbsolutePreviousMatrix = &p_stDynamic->m_tdstDynamicsComplexBlock.m_stAbsolutePreviousMatrix;
            hPreviousMatrix = &p_stDynamic->m_tdstDynamicsComplexBlock.m_stPrevPreviousMatrix;
            MEC_vSetTranslation(hAbsolutePreviousMatrix, p_stVector);
            MEC_vSetTranslation(hPreviousMatrix, p_stVector);
        }
    }
    HIE_fn_vComputeNewRelativeMatrix(hSupObj);
    p_stDynamic->m_tdstDynamicsBaseBlock.m_stPreviousSpeed.xX = 0.0f;
    p_stDynamic->m_tdstDynamicsBaseBlock.m_stPreviousSpeed.xY = 0.0f;
    p_stDynamic->m_tdstDynamicsBaseBlock.m_stPreviousSpeed.xZ = 0.0f;
    p_stDynamic->m_tdstDynamicsBaseBlock.m_stAddTranslation.xX = 0.0f;
    p_stDynamic->m_tdstDynamicsBaseBlock.m_stAddTranslation.xY = 0.0f;
    p_stDynamic->m_tdstDynamicsBaseBlock.m_stAddTranslation.xZ = 0.0f;
    if ((p_stDynamic->m_tdstDynamicsBaseBlock.ulEndFlags & 2) ? 1 : 0)
    {
        p_stDynamic->m_tdstDynamicsAdvancedBlock.m_stInertiaTranslation.xX = 0.0f;
        p_stDynamic->m_tdstDynamicsAdvancedBlock.m_stInertiaTranslation.xY = 0.0f;
        p_stDynamic->m_tdstDynamicsAdvancedBlock.m_stInertiaTranslation.xZ = 0.0f;
    }
}

void __cdecl MEC_fn_vImposeActorMatrix(struct HIE_tdstSuperObject_ *hSupObj)
{
    struct MAT_tdstTransformation_ *hCurrentMatrix, *hPreviousMatrix;
    struct MAT_tdstTransformation_ *hAbsolutePreviousMatrix, *hPrevPreviousMatrix;
    struct MAT_tdstTransformation_* hGlobalMatrix;
    struct DNM_stDynamics *p_stDynamic;

    p_stDynamic = fn_p_stDynamGetDynamicsSO(hSupObj);
    if (!p_stDynamic) return;

    hCurrentMatrix  = DNM_M_p_stDynamicsGetCurrentMatrix(p_stDynamic);
    hPreviousMatrix = DNM_M_p_stDynamicsGetPreviousMatrix(p_stDynamic);
    hGlobalMatrix   = HIE_fn_hGetSuperObjectGlobalMatrix(hSupObj);

    POS_fn_vCopyMatrix(hCurrentMatrix, hGlobalMatrix);
    POS_fn_vCopyMatrix(hPreviousMatrix, hGlobalMatrix);
    MTH3D_M_vNullVector(DNM_M_pDynamicsGetPreviousSpeed(p_stDynamic));
    DNM_M_vDynamicsSetActorMove(p_stDynamic, 1  );

    if (DNM_M_bDynamicsIsComplexSize(p_stDynamic))
    {
        hAbsolutePreviousMatrix = DNM_M_p_stDynamicsGetAbsolutePreviousMatrix(p_stDynamic);
        hPrevPreviousMatrix     = DNM_M_p_stDynamicsGetPrevPreviousMatrix(p_stDynamic);

        POS_fn_vCopyMatrix(hAbsolutePreviousMatrix, hGlobalMatrix);
        POS_fn_vCopyMatrix(hPrevPreviousMatrix, hGlobalMatrix);
    }
}

void MEC_vTurnAroundZAxis
(
	struct DNM_stDynamics *p_stDynamic,
	MTH_tdxReal xAngle
)
{
	struct MAT_tdstTransformation_* hCurrentMatrix;
	struct MTH3D_tdstVector_ stVectorZ;
	struct MTH3D_tdstVector_ stMove;

	if (DNM_M_bDynamicsIsInit(p_stDynamic)) return;
	if (MTH_M_bIsNull(xAngle)) return;

	hCurrentMatrix = DNM_M_p_stDynamicsGetCurrentMatrix (p_stDynamic);

	if (DNM_M_bDynamicsIsTilt(p_stDynamic))
	{
		struct MTH3D_tdstVector_ stI, stJ, stK;
		MTH_tdxReal xCos, xSin;

		struct MAT_tdstTransformation_* hMatrix;
		struct MAT_tdstTransformation_ stMatrix;
		hMatrix = &stMatrix;

		xCos = MTH_M_xCos ( xAngle );
		xSin = MTH_M_xSin ( xAngle );

		POS_fn_vGetTranslationVector ( hCurrentMatrix, &stMove );

		POS_fn_vSetIdentityMatrix ( hMatrix );
		MTH3D_M_vSetVectorElements ( &stI, xCos, xSin, MTH_C_ZERO );
		MTH3D_M_vSetVectorElements ( &stJ, MTH_M_xNeg(xSin), xCos, MTH_C_ZERO );
		MTH3D_M_vSetBaseKVector ( &stK );

		POS_fn_vSetRotationMatrix ( hMatrix, &stI, &stJ, &stK );
		POS_fn_vMulMatrixMatrix ( hCurrentMatrix, hMatrix, hCurrentMatrix );

		POS_fn_vSetTranslationVector ( hCurrentMatrix, &stMove );
		return;
	}
	POS_fn_vGetTranslationVector ( hCurrentMatrix, &stMove );
	MTH3D_M_vSetVectorElements ( &stVectorZ, MTH_C_ZERO, MTH_C_ZERO, MTH_C_MinusONE );
	POS_fn_vRotatePositionAroundAxis (hCurrentMatrix, &stVectorZ, xAngle);
	POS_fn_vSetTranslationVector ( hCurrentMatrix, &stMove );
}

void MEC_vTurnAbsolute(struct DNM_stDynamics *p_stDynamic,
                               struct MTH3D_tdstVector_ *p_stVector)
{
    struct MAT_tdstTransformation_ *hCurrentMatrix;
    struct MTH3D_tdstMatrix_ stMatrix;

    if (DNM_M_bDynamicsIsInit(p_stDynamic)) return;
    if (MTH3D_M_bIsNullVector(p_stVector)) return;

    hCurrentMatrix = DNM_M_p_stDynamicsGetCurrentMatrix(p_stDynamic);

    MAT_fn_vGetRotationMatrix(hCurrentMatrix, &stMatrix);

    MTH3D_M_vNormalizeVector(&stMatrix.stCol_1, p_stVector);
    MTH3D_M_vNegVector(&stMatrix.stCol_1, &stMatrix.stCol_1);
    MTH3D_M_vCrossProductVector(&stMatrix.stCol_0, &stMatrix.stCol_1, &stMatrix.stCol_2);
    MTH3D_M_vCrossProductVector(&stMatrix.stCol_1, &stMatrix.stCol_2, &stMatrix.stCol_0);
    MAT_fn_vInitTransformationAndType(hCurrentMatrix, MAT_eTransform_Rotation, &stMatrix.stCol_0, &stMatrix.stCol_1, &stMatrix.stCol_2, POS_fn_p_stGetTranslationVector(hCurrentMatrix));
    MAT_fn_vSetScale(hCurrentMatrix, &p_stDynamic->m_tdstDynamicsBaseBlock.m_stScale);

    if (DNM_M_bDynamicsIsComplexSize(p_stDynamic))
        MEC_fn_vCancelTilt(p_stDynamic);
}

void __cdecl DNM_fn_vSetHangingLimit(struct DNM_stDynamics *p_stDynamic,
                                     MTH_tdxReal xValue)
{
    if (MEC_fn_bIsPlatform(p_stDynamic))
    {
        struct HIE_tdstSuperObject_ *hPlatformSO = DNM_M_hDynamicsGetPlatformSO(p_stDynamic);
        struct MAT_tdstTransformation_* hGlobal = HIE_fn_hGetSuperObjectGlobalMatrix(hPlatformSO);
        MTH_tdxReal xPlatformZ = MTH3D_M_xGetZofVector(
            POS_fn_p_stGetTranslationVector(hGlobal));
        DNM_M_vDynamicsSetHangingLimit(p_stDynamic, MTH_M_xSub(xValue, xPlatformZ));
    }
    else
    {
        DNM_M_vDynamicsSetHangingLimit(p_stDynamic, xValue);
    }
}

void MEC_fn_vUpdateSpeed(struct HIE_tdstSuperObject_ *hSupObj)
{
    struct tdstDynam_ *h_Dynam;
    struct DNM_stDynamics *p_stDynamic;
    struct MTH3D_tdstVector_ *p_stSpeed;
    struct MAT_tdstTransformation_ *hPreviousMatrix;
    struct MTH3D_tdstVector_ stCurrentY;
    struct MTH3D_tdstVector_ stPreviousY;
    struct MTH3D_tdstVector_ stAxis;
    struct MTH3D_tdstVector_  stCrossProduct;
    struct MTH_stMove* p_stMove;
    MTH_tdxReal xDotProd, xAngle;

    h_Dynam = M_GetMSHandle(hSupObj,Dynam);
    if (!h_Dynam) return;
    p_stDynamic = fn_p_stDynamGetDynamics(h_Dynam);
    if ( !DNM_M_bDynamicsIsComplexSize(p_stDynamic) || !DNM_M_bDynamicsIsCollisionReport(p_stDynamic) ) return;

    p_stSpeed = DNM_M_pDynamicsGetPreviousSpeed (p_stDynamic);
    hPreviousMatrix = DNM_M_p_stDynamicsGetPreviousMatrix (p_stDynamic);

    MAT_fn_vGetRotationVectorBaseJ ( hPreviousMatrix, &stCurrentY );

    p_stMove = DNM_M_p_stReportGetAbsoluteCurrSpeed ( DNM_M_p_stDynamicsGetReport (p_stDynamic) );
    MTH3D_M_vCopyVector (&stPreviousY,MTH_M_p_stRotationGetAxis(MTH_M_p_stMoveGetAngular(p_stMove)));

    xDotProd = MTH3D_M_xDotProductVector (&stPreviousY,&stCurrentY);
    MTH3D_M_vCrossProductVectorWithoutBuffer (&stCrossProduct, &stPreviousY, &stCurrentY);

    xDotProd = MTH_M_xMin ( MTH_M_xMax ( xDotProd, MTH_C_MinusONE ), MTH_C_ONE );

    if (MTH_M_bGreater(MTH3D_M_xGetZofVector(&stCrossProduct),MTH_C_ZERO))
    {
        xAngle = MTH_M_xACos (xDotProd);
    }
    else
    {
        xAngle = MTH_M_xNeg (MTH_M_xACos(xDotProd));
    }

    MTH3D_M_vSetBaseKVector (&stAxis);
    MTH_M_MoveSetAngularPosition ( p_stMove, xAngle, &stAxis );
}
