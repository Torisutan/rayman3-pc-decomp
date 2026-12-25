#include <math.h>
#include "AI.h"
#include "MTH.h"
#include "MAT.h"
#include "COL.h"
#include "GAM.h"
#include "TMR.h"
#include "GLD.h"
#include "GLI.h"
#include "GEO.h"
#include "GMT.h"
#include "MEC.h"
#include "MOR.h"
#include "PO.h"
#include "AI/AIBase/ActParam.h"
#include "AI/AIBase/Specif/ActTable.h"
#include "GLI/Specif/VisuS_st.h"
#include "SCT.h"
#include "SPO.h"
#include "AI/AIBase/ActConst.h"
#include "PLD.h"

void fnv_MoveAToB(struct HIE_tdstSuperObject_ *p_SuperObjPerso, struct MTH3D_tdstVector_ *_p_stSource, struct MTH3D_tdstVector_ *_p_stDest, struct MTH3D_tdstVector_ *_p_stCurrent, int _iTime, int _iAccel)
{
    MTH_tdxReal         xDist, xActDist, xSpeed, xTemp;
    long                lTime;
    struct MTH3D_tdstVector_    stTempVector;

    MTH3D_M_vSubVector(&stTempVector, _p_stDest, _p_stSource);
    xDist = MTH3D_M_xNormVector(&stTempVector);

    MTH3D_M_vSubVector(&stTempVector, _p_stCurrent, _p_stSource);
    xActDist = MTH3D_M_xNormVector(&stTempVector);

    xSpeed = MTH_M_xDiv(xDist, MTH_M_xLongToReal(_iTime));

    lTime = g_stEngineStructure.stEngineTimer.ulCurrentTimerCount - fn_lGetActionParamlValue(5, p_SuperObjPerso);

    if(lTime < _iAccel)
    {
        xSpeed = MTH_M_xMul(MTH_M_xDiv(xSpeed, MTH_M_xLongToReal(_iAccel)), lTime);
    }

    if(lTime > _iTime - _iAccel)
    {
        xTemp = MTH_M_xMul(MTH_M_xLongToReal(lTime), -MTH_M_xDiv(xSpeed, MTH_M_xLongToReal(_iAccel)));
        xSpeed = MTH_M_xAdd(xTemp, MTH_M_xDiv(MTH_M_xMul(MTH_M_xLongToReal(_iTime), xSpeed), MTH_M_xLongToReal(_iAccel)));
    }

    MTH3D_M_vSubVector(&stTempVector, _p_stDest, _p_stSource);
    MTH3D_M_vNormalizeVector(&stTempVector, &stTempVector);

    xSpeed = MTH_M_xMul(xSpeed, fn_ulDetermineUsefulDT());
    MTH3D_M_vMulScalarVector(&stTempVector, xSpeed, &stTempVector);
    MTH3D_M_vAddVector(_p_stDest, &stTempVector, _p_stCurrent);
}

void fnv_TurnAWithB(struct HIE_tdstSuperObject_ *p_SuperObjPerso, struct MTH3D_tdstVector_ *_p_stSource, struct MTH3D_tdstVector_ *_p_stPointAxis, struct MTH3D_tdstVector_ *_p_stAxis, struct MTH3D_tdstVector_ *_p_stCurrent, MTH_tdxReal _xAngle, int _iTime, int _iAccel)
{
    MTH_tdxReal         xActAngle, xSpeed, xTemp;
    long                lTime;
    struct MTH3D_tdstVector_    stTempVector, stTempVector1;
    struct MTH_stRotation    stRotation;

    MTH3D_M_vSubVector(&stTempVector, _p_stCurrent, _p_stPointAxis);
    CAM_fn_vComputeProjection(&stTempVector, &stTempVector, _p_stAxis);
    MTH3D_M_vSubVector(&stTempVector1, _p_stSource, _p_stPointAxis);
    CAM_fn_vComputeProjection(&stTempVector1, &stTempVector1, _p_stAxis);

    xActAngle = CAM_fn_xComputeRotation(&stTempVector1, &stTempVector, NULL);

    xSpeed = MTH_M_xDiv(_xAngle, MTH_M_xLongToReal(_iTime));

    lTime = g_stEngineStructure.stEngineTimer.ulCurrentTimerCount - fn_lGetActionParamlValue(5, p_SuperObjPerso);

    if(lTime < _iAccel)
    {
        xSpeed = MTH_M_xMul(MTH_M_xDiv(xSpeed, MTH_M_xLongToReal(_iAccel)), lTime);
    }

    if(lTime > _iTime - _iAccel)
    {
        xTemp = MTH_M_xMul(MTH_M_xLongToReal(lTime), -MTH_M_xDiv(xSpeed, MTH_M_xLongToReal(_iAccel)));
        xSpeed = MTH_M_xAdd(xTemp, MTH_M_xDiv(MTH_M_xMul(MTH_M_xLongToReal(_iTime), xSpeed), MTH_M_xLongToReal(_iAccel)));
    }

    MTH3D_M_vCopyVector(&stRotation.m_stAxis, _p_stAxis);
    xSpeed = MTH_M_xMul(xSpeed, fn_ulDetermineUsefulDT());
    stRotation.m_xAngle = xSpeed;
    MTH3D_M_vSubVector(&stTempVector, _p_stCurrent, _p_stPointAxis);
    MTH_p_stRotationMulVector(&stRotation, &stTempVector, _p_stSource);
    MTH3D_M_vAddVector(_p_stSource, _p_stSource, _p_stPointAxis);
}

struct tdstNodeInterpret_ *fn_p_stCamCineInit(struct HIE_tdstSuperObject_ *p_SuperObjPerso,
struct tdstNodeInterpret_ *p_stTree)
{
    struct tdstCineinfo_ * hCineinfo;
    struct MTH3D_tdstVector_        stTempVector;
    enum tdeMetaActionId_   eMetaActionId = (enum tdeMetaActionId_) M_eMetaActionIdInterpret(p_stTree - 1);
    struct tdstGetSetParam_      stParam;

    hCineinfo = M_GetMSHandle(p_SuperObjPerso, Cineinfo);

    M_GetMSHandle(p_SuperObjPerso, StandardGame)->ulCustomBits |= GAM_C_CustBitNoMechanic;

    MTH3D_M_vSetVectorElements(&stTempVector, MTH_C_ZERO, MTH_C_ZERO, MTH_C_ONE);
    switch(eMetaActionId)
    {
    case eMetaAction_CamCineMoveAToBTgtC:
    case eMetaAction_CamCineMoveAToBTgtAC:
    case eMetaAction_CamCinePosAMoveTgtBToC:

        M_EvalNextParameter(&stParam);
        fn_vSetActionParamp_stVertex(0, p_SuperObjPerso, &M_GetSetParam_stVertexValue(&stParam));
        M_EvalNextParameter(&stParam);
        fn_vSetActionParamp_stVertex(1, p_SuperObjPerso, &M_GetSetParam_stVertexValue(&stParam));
        M_EvalNextParameter(&stParam);
        fn_vSetActionParamp_stVertex(2, p_SuperObjPerso, &M_GetSetParam_stVertexValue(&stParam));
        M_EvalNextParameter(&stParam);
        fn_vSetActionParamlValue(3, p_SuperObjPerso, M_ReturnParam_lValue(&stParam));
        M_EvalNextParameter(&stParam);
        fn_vSetActionParamlValue(4, p_SuperObjPerso, M_ReturnParam_lValue(&stParam));

        fn_vSetActionParamlValue(5, p_SuperObjPerso, g_stEngineStructure.stEngineTimer.ulCurrentTimerCount);
        CAM_fn_vForceCameraPos(p_SuperObjPerso, fn_p_stGetActionParamp_stVertex(0, p_SuperObjPerso));
        if(eMetaActionId == eMetaAction_CamCinePosAMoveTgtBToC)
        {
            CAM_fn_vForceCameraTgt(p_SuperObjPerso, fn_p_stGetActionParamp_stVertex(1, p_SuperObjPerso), &stTempVector);

            fn_vSetActionParamp_stVertex(0, p_SuperObjPerso, fn_p_stGetActionParamp_stVertex(1, p_SuperObjPerso));
        }
        else
            CAM_fn_vForceCameraTgt(p_SuperObjPerso, fn_p_stGetActionParamp_stVertex(2, p_SuperObjPerso), &stTempVector);
        break;

    case eMetaAction_CamCinePosATgtB:
        M_EvalNextParameter(&stParam);
        fn_vSetActionParamp_stVertex(0, p_SuperObjPerso, &M_GetSetParam_stVertexValue(&stParam));
        M_EvalNextParameter(&stParam);
        fn_vSetActionParamp_stVertex(1, p_SuperObjPerso, &M_GetSetParam_stVertexValue(&stParam));
        M_EvalNextParameter(&stParam);
        fn_vSetActionParamlValue(2, p_SuperObjPerso, M_ReturnParam_lValue(&stParam));

        fn_vSetActionParamlValue(3, p_SuperObjPerso, g_stEngineStructure.stEngineTimer.ulCurrentTimerCount);
        CAM_fn_vForceCameraPos(p_SuperObjPerso, fn_p_stGetActionParamp_stVertex(0, p_SuperObjPerso));
        CAM_fn_vForceCameraTgt(p_SuperObjPerso, fn_p_stGetActionParamp_stVertex(1, p_SuperObjPerso), &stTempVector);
        break;

    case eMetaAction_CamCinePosATgtBTurnPosH:
    case eMetaAction_CamCinePosATgtBTurnTgtH:
    case eMetaAction_CamCinePosATgtBTurnPosV:
    case eMetaAction_CamCinePosATgtBTurnTgtV:

        M_EvalNextParameter(&stParam);
        fn_vSetActionParamp_stVertex(0, p_SuperObjPerso, &M_GetSetParam_stVertexValue(&stParam));
        M_EvalNextParameter(&stParam);
        fn_vSetActionParamp_stVertex(1, p_SuperObjPerso, &M_GetSetParam_stVertexValue(&stParam));
        M_EvalNextParameter(&stParam);
        fn_vSetActionParamxValue(2, p_SuperObjPerso, M_GetSetParam_xValue(&stParam));
        M_EvalNextParameter(&stParam);
        fn_vSetActionParamlValue(3, p_SuperObjPerso, M_ReturnParam_lValue(&stParam));
        M_EvalNextParameter(&stParam);
        fn_vSetActionParamlValue(4, p_SuperObjPerso, M_ReturnParam_lValue(&stParam));

        fn_vSetActionParamlValue(5, p_SuperObjPerso, g_stEngineStructure.stEngineTimer.ulCurrentTimerCount);
        CAM_fn_vForceCameraPos(p_SuperObjPerso, fn_p_stGetActionParamp_stVertex(0, p_SuperObjPerso));
        CAM_fn_vForceCameraTgt(p_SuperObjPerso, fn_p_stGetActionParamp_stVertex(1, p_SuperObjPerso), &stTempVector);
        if((eMetaActionId == eMetaAction_CamCinePosATgtBTurnTgtH) || (eMetaActionId == eMetaAction_CamCinePosATgtBTurnTgtV))
        {

            fn_vSetActionParamp_stVertex(0, p_SuperObjPerso, fn_p_stGetActionParamp_stVertex(1, p_SuperObjPerso));
        }
        break;

    default:
        break;
    }

    return p_stTree;
}

unsigned char fn_ucCamCineMoveAToBTgtC(struct HIE_tdstSuperObject_* p_SuperObjPerso)
{
    struct tdstCineinfo_*  hCineinfo;
    struct MTH3D_tdstVector_        stTempVector, stCurrentCameraPos;
    unsigned long           ulEndTimer;

    hCineinfo = M_GetMSHandle(p_SuperObjPerso, Cineinfo);

    ulEndTimer = (unsigned long) fn_lGetActionParamlValue(5, p_SuperObjPerso);
    ulEndTimer += (unsigned long) fn_lGetActionParamlValue(3, p_SuperObjPerso);
    if (g_stEngineStructure.stEngineTimer.ulCurrentTimerCount >= ulEndTimer)
    {
        CAM_fn_vForceCameraPos(p_SuperObjPerso, fn_p_stGetActionParamp_stVertex(1, p_SuperObjPerso));
        MTH3D_M_vSetVectorElements(&stTempVector, MTH_C_ZERO, MTH_C_ZERO, MTH_C_ONE);
        CAM_fn_vForceCameraTgt(p_SuperObjPerso, fn_p_stGetActionParamp_stVertex(2, p_SuperObjPerso), &stTempVector);

        M_GetMSHandle(p_SuperObjPerso, StandardGame)->ulCustomBits &= ~GAM_C_CustBitNoMechanic;
        return C_DefaultMetaActionFinished;
    }

    {
        struct MTH3D_tdstVector_ *p_stTrans = (struct MTH3D_tdstVector_ *)&HIE_fn_hGetSuperObjectGlobalMatrix(p_SuperObjPerso)->stTransformMatrix.stCol_3;
        MTH3D_M_vCopyVector(&stCurrentCameraPos, p_stTrans);
    }

    MTH3D_M_vCopyVector(&stTempVector, fn_p_stGetActionParamp_stVertex(1, p_SuperObjPerso));
    fnv_MoveAToB
    (
    p_SuperObjPerso,
    fn_p_stGetActionParamp_stVertex(0, p_SuperObjPerso),
    &stTempVector,
    &stCurrentCameraPos,
    fn_lGetActionParamlValue(3, p_SuperObjPerso),
    fn_lGetActionParamlValue(4, p_SuperObjPerso)
    );
    CAM_fn_vForceCameraPos(p_SuperObjPerso, &stTempVector);
    MTH3D_M_vSetVectorElements(&stTempVector, MTH_C_ZERO, MTH_C_ZERO, MTH_C_ONE);
    CAM_fn_vForceCameraTgt(p_SuperObjPerso, fn_p_stGetActionParamp_stVertex(2, p_SuperObjPerso), &stTempVector);

    return C_DefaultMetaActionNotFinished;
}

unsigned char fn_ucCamCineMoveAToBTgtAC(struct HIE_tdstSuperObject_* p_SuperObjPerso)
{
    struct tdstCineinfo_  *hCineinfo;
    struct MTH3D_tdstVector_        stTempVector, stTempVector1, stCurrentCameraPos;
    unsigned long           ulEndTimer;

    hCineinfo = M_GetMSHandle(p_SuperObjPerso, Cineinfo);

    ulEndTimer = (unsigned long) fn_lGetActionParamlValue(5, p_SuperObjPerso);
    ulEndTimer += (unsigned long) fn_lGetActionParamlValue(3, p_SuperObjPerso);
    if
    (
    g_stEngineStructure.stEngineTimer.ulCurrentTimerCount >= ulEndTimer
    )
    {
        CAM_fn_vForceCameraPos(p_SuperObjPerso, fn_p_stGetActionParamp_stVertex(1, p_SuperObjPerso));
        MTH3D_M_vSubVector(&stTempVector1, fn_p_stGetActionParamp_stVertex(2, p_SuperObjPerso), fn_p_stGetActionParamp_stVertex(0, p_SuperObjPerso));
        MTH3D_M_vAddVector(&stTempVector1, &stTempVector1, fn_p_stGetActionParamp_stVertex(1, p_SuperObjPerso));
        MTH3D_M_vSetVectorElements(&stTempVector, MTH_C_ZERO, MTH_C_ZERO, MTH_C_ONE);
        CAM_fn_vForceCameraTgt(p_SuperObjPerso, &stTempVector1, &stTempVector);

        M_GetMSHandle(p_SuperObjPerso, StandardGame)->ulCustomBits &= ~0x8000;
        return C_DefaultMetaActionFinished;
    }

    {
        struct MTH3D_tdstVector_ *p_stTrans = (struct MTH3D_tdstVector_ *)&HIE_fn_hGetSuperObjectGlobalMatrix(p_SuperObjPerso)->stTransformMatrix.stCol_3;
        MTH3D_M_vCopyVector(&stCurrentCameraPos, p_stTrans);
    }

    MTH3D_M_vCopyVector(&stTempVector, fn_p_stGetActionParamp_stVertex(1, p_SuperObjPerso));
    fnv_MoveAToB
    (
    p_SuperObjPerso,
    fn_p_stGetActionParamp_stVertex(0, p_SuperObjPerso),
    &stTempVector,
    &stCurrentCameraPos,
    fn_lGetActionParamlValue(3, p_SuperObjPerso),
    fn_lGetActionParamlValue(4, p_SuperObjPerso)
    );
    CAM_fn_vForceCameraPos(p_SuperObjPerso, &stTempVector);

    MTH3D_M_vSubVector(&stTempVector1, fn_p_stGetActionParamp_stVertex(2, p_SuperObjPerso), fn_p_stGetActionParamp_stVertex(0, p_SuperObjPerso));
    MTH3D_M_vAddVector(&stTempVector1, &stTempVector1, &stTempVector);
    MTH3D_M_vSetVectorElements(&stTempVector, MTH_C_ZERO, MTH_C_ZERO, MTH_C_ONE);
    CAM_fn_vForceCameraTgt(p_SuperObjPerso, &stTempVector1, &stTempVector);

    return C_DefaultMetaActionNotFinished;
}

unsigned char fn_ucCamCinePosATgtB(struct HIE_tdstSuperObject_* p_SuperObjPerso)
{

    MS_tdxHandleToCineinfo	hCineinfo;

	hCineinfo = M_GetMSHandle(p_SuperObjPerso, Cineinfo);
#if defined(__DEBUG_AI__)
	if (hCineinfo == NULL)
		M_AIFatalError(E_uwAIFatalNotMSCamera);
#endif

	if
	(
		g_stEngineStructure.stEngineTimer.ulCurrentTimerCount >=
		((unsigned long) fn_lGetActionParamlValue(3, p_SuperObjPerso)+(unsigned long) fn_lGetActionParamlValue(2, p_SuperObjPerso))
	)
	{

		M_GetMSHandle(p_SuperObjPerso, StandardGame)->ulCustomBits &= ~GAM_C_CustBitNoMechanic;
		return C_DefaultMetaActionFinished;
	}

	return C_DefaultMetaActionNotFinished;
}

unsigned char fn_ucCamCinePosAMoveTgtBToC(struct HIE_tdstSuperObject_* p_SuperObjPerso)
{

    MS_tdxHandleToCineinfo	hCineinfo;
	struct MTH3D_tdstVector_		stTempVector, stTempVector1, stCurrentTarget;

	hCineinfo = M_GetMSHandle(p_SuperObjPerso, Cineinfo);
#if defined(__DEBUG_AI__)
	if (hCineinfo == NULL)
		M_AIFatalError(E_uwAIFatalNotMSCamera);
#endif

	if
	(
		g_stEngineStructure.stEngineTimer.ulCurrentTimerCount >=
		((unsigned long) fn_lGetActionParamlValue(5, p_SuperObjPerso)+(unsigned long) fn_lGetActionParamlValue(3, p_SuperObjPerso))
	)
	{
		MTH3D_M_vSetVectorElements(&stTempVector1, MTH_C_ZERO, MTH_C_ZERO, MTH_C_ONE);
		CAM_fn_vForceCameraTgt(p_SuperObjPerso, fn_p_stGetActionParamp_stVertex(2,p_SuperObjPerso), &stTempVector1);

		M_GetMSHandle(p_SuperObjPerso, StandardGame)->ulCustomBits &= ~GAM_C_CustBitNoMechanic;
		return C_DefaultMetaActionFinished;
	}

	MTH3D_M_vCopyVector(&stCurrentTarget, fn_p_stGetActionParamp_stVertex(0,p_SuperObjPerso));

	MTH3D_M_vCopyVector(&stTempVector, fn_p_stGetActionParamp_stVertex(2,p_SuperObjPerso));
	fnv_MoveAToB
	(
		p_SuperObjPerso,
		fn_p_stGetActionParamp_stVertex(1,p_SuperObjPerso),
		&stTempVector,
		&stCurrentTarget,
		fn_lGetActionParamlValue(3, p_SuperObjPerso),
		fn_lGetActionParamlValue(4, p_SuperObjPerso)
	);
	MTH3D_M_vSetVectorElements(&stTempVector1, MTH_C_ZERO, MTH_C_ZERO, MTH_C_ONE);
	CAM_fn_vForceCameraTgt(p_SuperObjPerso, &stTempVector, &stTempVector1);

    fn_vSetActionParamp_stVertex(0, p_SuperObjPerso, &stTempVector);

	return C_DefaultMetaActionNotFinished;
}

unsigned char fn_ucCamCinePosATgtBTurnPosH(struct HIE_tdstSuperObject_* p_SuperObjPerso)
{
    struct tdstCineinfo_*      hCineinfo;
    struct MTH3D_tdstVector_            stTempVector, stCurrentCameraPos, stAxis;
    struct MAT_tdstTransformation_   *p_stPersoGlobalMatrix;
    unsigned long               ulEndTimer;

    hCineinfo = M_GetMSHandle(p_SuperObjPerso, Cineinfo);

    ulEndTimer = (unsigned long) fn_lGetActionParamlValue(5, p_SuperObjPerso);
    ulEndTimer += (unsigned long) fn_lGetActionParamlValue(3, p_SuperObjPerso);
    if (g_stEngineStructure.stEngineTimer.ulCurrentTimerCount >= ulEndTimer)
    {

        M_GetMSHandle(p_SuperObjPerso, StandardGame)->ulCustomBits &= ~GAM_C_CustBitNoMechanic;
        return C_DefaultMetaActionFinished;
    }

    MTH3D_M_vCopyVector(&stCurrentCameraPos, (struct MTH3D_tdstVector_ *)&HIE_fn_hGetSuperObjectGlobalMatrix(p_SuperObjPerso)->stTransformMatrix.stCol_3);

    p_stPersoGlobalMatrix = HIE_fn_hGetSuperObjectGlobalMatrix(p_SuperObjPerso);
    POS_fn_vGetRotationMatrix(p_stPersoGlobalMatrix, &stTempVector, &stTempVector, &stAxis);

    MTH3D_M_vCopyVector(&stTempVector, fn_p_stGetActionParamp_stVertex(0, p_SuperObjPerso));
    fnv_TurnAWithB
    (
    p_SuperObjPerso,
    &stTempVector,
    fn_p_stGetActionParamp_stVertex(1, p_SuperObjPerso),
    &stAxis,
    &stCurrentCameraPos,
    fn_xGetActionParamxValue(2, p_SuperObjPerso),
    fn_lGetActionParamlValue(3, p_SuperObjPerso),
    fn_lGetActionParamlValue(4, p_SuperObjPerso)
    );
    CAM_fn_vForceCameraPos(p_SuperObjPerso, &stTempVector);
    MTH3D_M_vSetVectorElements(&stTempVector, MTH_C_ZERO, MTH_C_ZERO, MTH_C_ONE);
    CAM_fn_vForceCameraTgt(p_SuperObjPerso, fn_p_stGetActionParamp_stVertex(1, p_SuperObjPerso), &stTempVector);

    return C_DefaultMetaActionNotFinished;
}

unsigned char fn_ucCamCinePosATgtBTurnPosV(struct HIE_tdstSuperObject_* p_SuperObjPerso)
{
    struct tdstCineinfo_*      hCineinfo;
    struct MTH3D_tdstVector_            stTempVector, stCurrentCameraPos, stAxis;
    struct MAT_tdstTransformation_   *p_stPersoGlobalMatrix;
    unsigned long               ulEndTimer;

    hCineinfo = M_GetMSHandle(p_SuperObjPerso, Cineinfo);

    ulEndTimer = (unsigned long) fn_lGetActionParamlValue(5, p_SuperObjPerso);
    ulEndTimer += (unsigned long) fn_lGetActionParamlValue(3, p_SuperObjPerso);
    if (g_stEngineStructure.stEngineTimer.ulCurrentTimerCount >= ulEndTimer)
    {

        M_GetMSHandle(p_SuperObjPerso, StandardGame)->ulCustomBits &= ~GAM_C_CustBitNoMechanic;
        return C_DefaultMetaActionFinished;
    }

    MTH3D_M_vCopyVector(&stCurrentCameraPos, (struct MTH3D_tdstVector_ *)&HIE_fn_hGetSuperObjectGlobalMatrix(p_SuperObjPerso)->stTransformMatrix.stCol_3);

    p_stPersoGlobalMatrix = HIE_fn_hGetSuperObjectGlobalMatrix(p_SuperObjPerso);
    POS_fn_vGetRotationMatrix(p_stPersoGlobalMatrix, &stAxis, &stTempVector, &stTempVector);

    MTH3D_M_vCopyVector(&stTempVector, fn_p_stGetActionParamp_stVertex(0, p_SuperObjPerso));
    fnv_TurnAWithB
    (
    p_SuperObjPerso,
    &stTempVector,
    fn_p_stGetActionParamp_stVertex(1, p_SuperObjPerso),
    &stAxis,
    &stCurrentCameraPos,
    fn_xGetActionParamxValue(2, p_SuperObjPerso),
    fn_lGetActionParamlValue(3, p_SuperObjPerso),
    fn_lGetActionParamlValue(4, p_SuperObjPerso)
    );
    CAM_fn_vForceCameraPos(p_SuperObjPerso, &stTempVector);
    MTH3D_M_vSetVectorElements(&stTempVector, MTH_C_ZERO, MTH_C_ZERO, MTH_C_ONE);
    CAM_fn_vForceCameraTgt(p_SuperObjPerso, fn_p_stGetActionParamp_stVertex(1, p_SuperObjPerso), &stTempVector);

    return C_DefaultMetaActionNotFinished;
}

unsigned char fn_ucCamCinePosATgtBTurnTgtH(struct HIE_tdstSuperObject_* p_SuperObjPerso)
{
    struct tdstCineinfo_*      hCineinfo;
    struct MTH3D_tdstVector_            stCurrentCameraPos, stTempVector, stTempVector1, stAxis;
    struct MAT_tdstTransformation_   *p_stPersoGlobalMatrix;
    unsigned long               ulEndTimer;

    hCineinfo = M_GetMSHandle(p_SuperObjPerso, Cineinfo);

    ulEndTimer = (unsigned long) fn_lGetActionParamlValue(5, p_SuperObjPerso);
    ulEndTimer += (unsigned long) fn_lGetActionParamlValue(3, p_SuperObjPerso);
    if (g_stEngineStructure.stEngineTimer.ulCurrentTimerCount >= ulEndTimer)
    {

        M_GetMSHandle(p_SuperObjPerso, StandardGame)->ulCustomBits &= ~GAM_C_CustBitNoMechanic;
        return C_DefaultMetaActionFinished;
    }

    MTH3D_M_vCopyVector(&stCurrentCameraPos, (struct MTH3D_tdstVector_ *)&HIE_fn_hGetSuperObjectGlobalMatrix(p_SuperObjPerso)->stTransformMatrix.stCol_3);

    p_stPersoGlobalMatrix = HIE_fn_hGetSuperObjectGlobalMatrix(p_SuperObjPerso);
    POS_fn_vGetRotationMatrix(p_stPersoGlobalMatrix, &stTempVector, &stTempVector, &stAxis);

    MTH3D_M_vCopyVector(&stTempVector, fn_p_stGetActionParamp_stVertex(1, p_SuperObjPerso));
    fnv_TurnAWithB
    (
    p_SuperObjPerso,
    &stTempVector,
    &stCurrentCameraPos,
    &stAxis,
    fn_p_stGetActionParamp_stVertex(0, p_SuperObjPerso),
    fn_xGetActionParamxValue(2, p_SuperObjPerso),
    fn_lGetActionParamlValue(3, p_SuperObjPerso),
    fn_lGetActionParamlValue(4, p_SuperObjPerso)
    );
    MTH3D_M_vSetVectorElements(&stTempVector1, MTH_C_ZERO, MTH_C_ZERO, MTH_C_ONE);
    CAM_fn_vForceCameraTgt(p_SuperObjPerso, &stTempVector, &stTempVector1);

    fn_vSetActionParamp_stVertex(0, p_SuperObjPerso, &stTempVector);

    return C_DefaultMetaActionNotFinished;
}

unsigned char fn_ucCamCinePosATgtBTurnTgtV(struct HIE_tdstSuperObject_* p_SuperObjPerso)
{
    struct tdstCineinfo_*      hCineinfo;
    struct MTH3D_tdstVector_            stCurrentCameraPos, stTempVector, stTempVector1, stAxis;
    struct MAT_tdstTransformation_   *p_stPersoGlobalMatrix;
    unsigned long               ulEndTimer;

    hCineinfo = M_GetMSHandle(p_SuperObjPerso, Cineinfo);

    ulEndTimer = (unsigned long) fn_lGetActionParamlValue(5, p_SuperObjPerso);
    ulEndTimer += (unsigned long) fn_lGetActionParamlValue(3, p_SuperObjPerso);
    if (g_stEngineStructure.stEngineTimer.ulCurrentTimerCount >= ulEndTimer)
    {

        M_GetMSHandle(p_SuperObjPerso, StandardGame)->ulCustomBits &= ~GAM_C_CustBitNoMechanic;
        return C_DefaultMetaActionFinished;
    }

    MTH3D_M_vCopyVector(&stCurrentCameraPos, (struct MTH3D_tdstVector_ *)&HIE_fn_hGetSuperObjectGlobalMatrix(p_SuperObjPerso)->stTransformMatrix.stCol_3);

    p_stPersoGlobalMatrix = HIE_fn_hGetSuperObjectGlobalMatrix(p_SuperObjPerso);
    POS_fn_vGetRotationMatrix(p_stPersoGlobalMatrix, &stAxis, &stTempVector, &stTempVector);

    MTH3D_M_vCopyVector(&stTempVector, fn_p_stGetActionParamp_stVertex(1, p_SuperObjPerso));
    fnv_TurnAWithB
    (
    p_SuperObjPerso,
    &stTempVector,
    &stCurrentCameraPos,
    &stAxis,
    fn_p_stGetActionParamp_stVertex(0, p_SuperObjPerso),
    fn_xGetActionParamxValue(2, p_SuperObjPerso),
    fn_lGetActionParamlValue(3, p_SuperObjPerso),
    fn_lGetActionParamlValue(4, p_SuperObjPerso)
    );
    MTH3D_M_vSetVectorElements(&stTempVector1, MTH_C_ZERO, MTH_C_ZERO, MTH_C_ONE);
    CAM_fn_vForceCameraTgt(p_SuperObjPerso, &stTempVector, &stTempVector1);

    fn_vSetActionParamp_stVertex(0, p_SuperObjPerso, &stTempVector);

    return C_DefaultMetaActionNotFinished;
}
