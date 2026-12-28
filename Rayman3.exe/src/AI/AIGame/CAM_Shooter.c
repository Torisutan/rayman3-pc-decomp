#include <stddef.h>
#include <math.h>
#include "AI.h"
#include "MTH.h"
#include "MAT.h"
#include "COL.h"
#include "GAM.h"
#include "GEO.h"
#include "GMT.h"
#include "MEC.h"
#include "MOR.h"
#include "PO.h"
#include "AI/AIBase/ActParam.h"
#include "AI/AIBase/Specif/ActTable.h"
#include "GLI/Specif/VisuS_st.h"
#include "GLI/Specif/mater_st.h"
#include "SCT.h"
#include "GLD.h"
#include "GLI.h"
#include "TMR.h"
#include "PLD.h"
#include "ago.h"
#include "SPO/HieSpObj.h"

#define CSH_M_hCineInfo(hPerso)	((hPerso)->hLinkedObject.p_stCharacter->h_Cineinfo)

struct CAM_Shooter_ {
    int* aiExternDsgVarInt[5];
    float* axExternDsgVarFloat[5];
    struct HIE_tdstSuperObject_** apExternDsgVarPerso[5];
    char* abExternDsgVarBoolean[5];
    struct MTH3D_tdstVector_* avExternDsgVarVector[5];
    struct HIE_tdstSuperObject_* pCamera;
    struct HIE_tdstSuperObject_* pTargetActor;
    struct HIE_tdstSuperObject_* pTargetSkin;
    struct HIE_tdstSuperObject_* pMultiControl;

    struct HIE_tdstSuperObject_* apMainActors[4];
    struct HIE_tdstSuperObject_* apSkins[4];
    short iNumberOfMainActors;
    struct GLD_tdstViewportAttributes_* p_stViewport;
    struct tdstCineinfo_* hCineInfo;
    struct HIE_tdstSuperObject_* pLockedActor;
    struct MTH3D_tdstVector_* pTargetActor_position;
    struct MTH3D_tdstVector_* pTargetActor_speed;
    struct MTH3D_tdstVector_ vStartProjectilePosition;
    struct MTH3D_tdstVector_ vViewFinderPosition;
    struct MTH3D_tdstVector_ v2DViewFinderPosition;
    struct MTH3D_tdstVector_ vRefAxis;
    struct MTH3D_tdstVector_ vDirection;
    struct MTH3D_tdstVector_ vNormalCollision;
    struct MTH3D_tdstVector_ vCollisionPoint;
    struct MTH3D_tdstVector_ vCheckCollisionShift;
    struct MTH3D_tdstVector_ vCheckCollisionShift1;
    struct MTH3D_tdstVector_ vCollisionPointWall;
    struct MTH3D_tdstVector_ vRayCastCeiling;
    struct MTH3D_tdstVector_ vNormalCollisionWall;
    struct MTH3D_tdstVector_ vTheoreticalPosition;
    struct MTH3D_tdstVector_ vOldPosition;
    struct MTH3D_tdstVector_ vProposedSpeed;
    struct MTH3D_tdstVector_ vActualSpeed;
    struct MTH3D_tdstVector_ vCollisionDirectionV;
    struct MTH3D_tdstVector_ vCollisionDirectionH;
    struct MTH3D_tdstVector_ vRayCastOrigin;
    struct MTH3D_tdstVector_ vRayCastDirection;
    struct MTH3D_tdstVector_ vCameraSighting;
    struct MTH3D_tdstVector_ vOldSighting;
    struct MTH3D_tdstVector_* vCameraPosition;
    int iIndexSector;
    float xTheta_Default;
    float xTheta_Min;
    float xTheta_Max;
    float xTheta_Current;
    float xTheta_User;
    float xDeltaTheta_User;
    float xTheta_Imposed;
    float xAlpha_User;
    float xDistMax_Default;
    float xDistMax;
    float xOldDistMax;
    float xTargetAngle;
    float xShift;
    float xAlphaLock;
    float xThetaLock;
    float xStartAlignAngle;
    struct tdstComport_* pMAComport_Climb;
    struct tdstComport_* pMAComport_Fall;
    struct tdstComport_* pMAComport_Reborn;
    struct tdstComport_* pMAComport_Heli;
    struct tdstComport_* pMAComport_Hang;
    struct tdstComport_* pMAComport_Wait;
    struct tdstComport_* pMAComport_Victory;
    struct tdstComport_* pMAComport_Run;
    int bWasClimbing;
    int bMouseDriven;
    int bIsDigitalInput;
    int bAlignCamera;
    int bStartAlignCamera;
    int bAutoAlign;
    int bCollision;
    int bCollisionAlign;
    int bSideCollision;
    int bVerticalCollision;
    int bObstacleCollision;
    int bIsJumpFalling;
    int bFastAlign;
    int bLowCeiling;
    int bIsBot;
    int bRaiseCamera;
    int bAutoAim;
    float xFastAlign_StartDistance;
    unsigned int ulDelayTime;
    unsigned int ulAlignDelayTime;
    unsigned int ulZeroPadStartTime;
    unsigned int iTime;
    unsigned int iTimeToRaiseCamera;
    unsigned int iViewFinderIconId;
    int iViewportIndex;
    unsigned char iMode;
    struct MTH3D_tdstVector_ vCeilingCollisionPoint;

    int iOldInputAxisZ;
    unsigned int m_ulOldButtons;
    int llUnknown2A0;
    unsigned int m_ulJustPressedButtons;
    struct GMT_tdstGameMaterial_* hWaterGMT;
    float xViewFinderWidth_2;
    float xViewFinderHeight_2;
};

struct CAM_Shooter_CV_ {
    float xTheta_Init;
    float xDistMax_Init;
    float xTheta_Init_mario;
    float xDistMax_Init_mario;
    float xTheta_Init_Climb;
    float xDistMax_Init_Climb;
    float xTheta_Init_Swim;
    float xDistMax_Init_Swim;
    float xMouseFactorX;
    float xMouseFactorY;
    struct GLI_tdstMaterial_* hVMTViewFinder_white;
    struct GLI_tdstMaterial_* hVMTViewFinder_red;
    struct MTH3D_tdstVector_ vViewFinderWhiteIconUV1;
    struct MTH3D_tdstVector_ vViewFinderWhiteIconUV2;
    struct MTH3D_tdstVector_ vViewFinderRedIconUV1;
    struct MTH3D_tdstVector_ vViewFinderRedIconUV2;
    float xAngleRotationCollisionShift[4];
    int iMouseSensitivity;
};

struct CAM_Shooter_CV_ stCamShooter_CV;

struct CAM_Shooter_ a_stCamShooter[4];

union CSH_tduWordVector
{
    struct MTH3D_tdstVector_ v;
    int i[3];
};

union CSH_tduFloatBits
{
    float f;
    unsigned int u;
};

void FUN_004eb4f0(struct tdstCineinfo_* hCineInfo, int lTypeOfChange, int lChangingMode, struct MTH3D_tdstVector_* p_stMin, struct MTH3D_tdstVector_* p_stMax);
void FUN_004eb560(struct CAM_Shooter_* pcs);
int FUN_004eb630(struct HIE_tdstSuperObject_* hPerso, struct tdstComport_* p_stComport);
void FUN_004eb660(struct tdstCineinfo_* hCineInfo, struct HIE_tdstSuperObject_* hSuperObject);
void FUN_004ebd30(struct MTH3D_tdstVector_* p_vPos, struct CAM_Shooter_* pcs);
void FUN_004ec0a0(struct CAM_Shooter_* pcs);
void FUN_004ec260(struct CAM_Shooter_* pcs);
void CSH_fn_vCheckFastAlign(struct CAM_Shooter_* pcs);
void CSH_fn_vFastAlign(struct CAM_Shooter_* pcs);
void FUN_004ec550(struct CAM_Shooter_* pcs);
void FUN_004ecc10(struct CAM_Shooter_* pcs);
void FUN_004ecca0(struct CAM_Shooter_* pcs);
void FUN_004ecfb0(struct CAM_Shooter_* pcs);
void FUN_004ed5e0(struct CAM_Shooter_* pcs);
void FUN_004ee6e0(struct CAM_Shooter_* pcs);
void FUN_004eea00(struct CAM_Shooter_* pcs);
void FUN_004eeb40(struct CAM_Shooter_* pcs);
void FUN_004eed30(struct CAM_Shooter_* pcs);
void FUN_004eef80(struct CAM_Shooter_* pcs);
void FUN_004efb90(struct CAM_Shooter_* pcs);
void FUN_004efd80(struct CAM_Shooter_* pcs);
void FUN_004eff40(struct CAM_Shooter_* pcs);
void FUN_004f0070(struct CAM_Shooter_* pcs);

float xMouseSensitivityFactor[4] = { 160000.0f, 90000.0f, 50000.0f, 30000.0f };
float xCameraDelayAlign = 2000.0f;
int bGCubeVersion = 0;
struct tdstCineinfo_* hCineInfo;
int lInputAxisV;
int lInputAxisZ;
int lInputAxisY;
int lInputAxisX;
int bMovedCameraY;
int bMovedCameraX;
int bMovedY;
int bMovedX;
struct GMT_tdstCollideMaterial_* g_hColMatHit;

__inline float CSH_MTH_xSign(float _xValue)
{
    union CSH_tduFloatBits uValue;
    union CSH_tduFloatBits uSign;

    uValue.f = _xValue;
    if ((uValue.u & 0x7FFFFFFF) == 0)
        return 0.0f;
    uSign.u = uValue.u;
    uSign.u &= 0x80000000;
    uSign.u |= 0x3F800000;
    return uSign.f;
}

__inline void CSH_fn_vCheckRestart(struct CAM_Shooter_* pcs)
{
    struct MTH3D_tdstVector_ vDist;

    if (*pcs->abExternDsgVarBoolean[3])
    {
        MTH3D_M_vSubVector(&vDist, pcs->pTargetActor_position, pcs->avExternDsgVarVector[1]);
        if (MTH3D_M_xNormVector(&vDist) < 1.0f)
        {
            CAM_fn_vInitCompleteCineinfo(hCineInfo);
            FUN_004eb660(hCineInfo, pcs->pTargetActor);
            switch (pcs->iMode)
            {
            case 1:
                fn_InitBackMode(pcs);
                break;
            case 2:
                fn_InitMarioMode(pcs);
                break;
            case 3:
                fn_InitStrafeLockMode(pcs);
                break;
            }
            fn_GetPersoNegativeSighting(&pcs->vRefAxis, pcs->pTargetActor);
            FUN_004eb4f0(hCineInfo, 0, 1, &pcs->vRefAxis, &vVectorZ);
            pcs->ulAlignDelayTime = 0;
            *pcs->abExternDsgVarBoolean[3] = 0;
        }
    }
}

__inline void CSH_fn_vReadInputs(struct CAM_Shooter_* pcs)
{
    lInputAxisX = *pcs->aiExternDsgVarInt[0];
    lInputAxisY = *pcs->aiExternDsgVarInt[1];
    lInputAxisV = pcs->bIsBot ? 0 : *pcs->aiExternDsgVarInt[2];
    lInputAxisZ = *pcs->aiExternDsgVarInt[3];
    bMovedX = lInputAxisX < -25 || lInputAxisX > 25;
    bMovedY = lInputAxisY < -25 || lInputAxisY > 25;
    if (pcs->bMouseDriven)
    {
        bMovedCameraX = lInputAxisV != 0;
        bMovedCameraY = lInputAxisZ != 0;
    }
    else
    {
        bMovedCameraX = lInputAxisV < -25 || lInputAxisV > 25;
        bMovedCameraY = lInputAxisZ < -25 || lInputAxisZ > 25;
    }
}

__inline void CSH_fn_vComputeTargetAngle(struct CAM_Shooter_* pcs)
{
    struct MTH3D_tdstVector_ vSighting;

    fn_GetPersoSighting(&vSighting, pcs->pTargetActor);
    pcs->xTargetAngle = fn_xAngleVectorXOY(&pcs->vCameraSighting, &vSighting);
}

__inline int CSH_fn_bIsHangingOrClimbing(struct CAM_Shooter_* pcs, struct HIE_tdstSuperObject_* pTargetActor)
{
    return FUN_004eb630(pTargetActor, pcs->pMAComport_Hang) || FUN_004eb630(pTargetActor, pcs->pMAComport_Climb);
}

struct tdstNodeInterpret_* fn_p_InitCamShooter(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct DNM_stDynamics* p_stDynamic;
    struct HIE_tdstSuperObject_* hCamera;
    struct GLD_tdstViewportAttributes_* _p_stViewport;
    struct tdstDynam_* h_Dynam;
    struct tdstGetSetParam_ stValue;
    struct CAM_Shooter_* pcs;
    enum tdeProcedureId_ eProcedureId = (p_stTree - 1)->uDummy.uId.eProcedureId;

    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId), p_SuperObjPerso, &hCamera);
    hCineInfo = hCamera->hLinkedObject.p_stCharacter->h_Cineinfo;
    pcs = &a_stCamShooter[hCineInfo->hCurrent->eTypeOfViewport];
    pcs->pCamera = hCamera;
    pcs->hCineInfo = hCineInfo;
    pcs->vCameraPosition = (struct MTH3D_tdstVector_*)&pcs->pCamera->hGlobalMatrix->stTransformMatrix.stCol_3;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
    pcs->pTargetActor = fn_h_StandardGameGetSuperObject(stValue.uDummy.uParam.p_stEngObjValue->h_StandardGame);
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
    pcs->pTargetSkin = fn_h_StandardGameGetSuperObject(stValue.uDummy.uParam.p_stEngObjValue->h_StandardGame);
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
    pcs->iViewFinderIconId = stValue.uDummy.uParam.ulValue;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
    pcs->bMouseDriven = stValue.uDummy.uParam.lValue;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
    pcs->bAutoAim = stValue.uDummy.uParam.lValue;
    pcs->pTargetActor_position = (struct MTH3D_tdstVector_*)&pcs->pTargetActor->hGlobalMatrix->stTransformMatrix.stCol_3;
    h_Dynam = pcs->pTargetActor->hLinkedObject.p_stCharacter->h_Dynam;
    if (h_Dynam != NULL)
    {
        p_stDynamic = fn_p_stDynamGetDynamics(h_Dynam);
        if (p_stDynamic != NULL)
            pcs->pTargetActor_speed = &p_stDynamic->m_tdstDynamicsBaseBlock.m_stPreviousSpeed;
        else
        {
            pcs->pTargetActor_speed->xX = 0.0f;
            pcs->pTargetActor_speed->xY = 0.0f;
            pcs->pTargetActor_speed->xZ = 0.0f;
        }
    }
    else
    {
        pcs->pTargetActor_speed->xX = 0.0f;
        pcs->pTargetActor_speed->xY = 0.0f;
        pcs->pTargetActor_speed->xZ = 0.0f;
    }
    pcs->vStartProjectilePosition.xX = -0.5f;
    pcs->vStartProjectilePosition.xY = 0.0f;
    pcs->vStartProjectilePosition.xZ = 1.4f;
    pcs->iOldInputAxisZ = 0;
    pcs->llUnknown2A0 = 0;
    pcs->xAlpha_User = 0.0f;
    pcs->iNumberOfMainActors = 0;
    pcs->vCollisionDirectionV.xY = 0.0f;
    pcs->vCollisionDirectionV.xX = 0.0f;
    pcs->vCollisionDirectionH.xZ = 0.0f;
    _p_stViewport = &g_stEngineStructure.a_stViewportAttr[hCineInfo->hCurrent->eTypeOfViewport];
    pcs->p_stViewport = _p_stViewport;
    if (GAM_MultiVP_fn_ucGetNumberOfPlayers() == 1)
    {
        pcs->xViewFinderWidth_2 = 4.0f;
        pcs->xViewFinderHeight_2 = 1.3333334f * pcs->xViewFinderWidth_2;
        pcs->iViewportIndex = 0;
    }
    else
    {
        pcs->xViewFinderWidth_2 = 6.0f;
        pcs->xViewFinderHeight_2 = 1.3333334f * pcs->xViewFinderWidth_2;
        pcs->iViewportIndex = hCineInfo->hCurrent->eTypeOfViewport + 1;
    }
    fn_InitCSH_Common();
    FUN_004eb560(pcs);
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_InitBackMode(struct HIE_tdstSuperObject_* hCamera, struct tdstNodeInterpret_* p_stTree)
{
    struct CAM_Shooter_* pcs;

    hCineInfo = hCamera->hLinkedObject.p_stCharacter->h_Cineinfo;
    pcs = &a_stCamShooter[hCineInfo->hCurrent->eTypeOfViewport];
    fn_InitBackMode(pcs);
    pcs->iMode = 1;
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_BackMode(struct HIE_tdstSuperObject_* hCamera, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    struct CAM_Shooter_* pcs;

    hCineInfo = hCamera->hLinkedObject.p_stCharacter->h_Cineinfo;
    pcs = &a_stCamShooter[hCineInfo->hCurrent->eTypeOfViewport];
    p_stValue->uDummy.uParam.lValue = (long)fn_BackMode(pcs);
    p_stValue->eType = 6;
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_InitMarioMode(struct HIE_tdstSuperObject_* hCamera, struct tdstNodeInterpret_* p_stTree)
{
    struct CAM_Shooter_* pcs;

    hCineInfo = hCamera->hLinkedObject.p_stCharacter->h_Cineinfo;
    pcs = &a_stCamShooter[hCineInfo->hCurrent->eTypeOfViewport];
    fn_InitMarioMode(pcs);
    pcs->iMode = 2;
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_MarioMode(struct HIE_tdstSuperObject_* hCamera, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    struct CAM_Shooter_* pcs;

    hCineInfo = hCamera->hLinkedObject.p_stCharacter->h_Cineinfo;
    pcs = &a_stCamShooter[hCineInfo->hCurrent->eTypeOfViewport];
    p_stValue->uDummy.uParam.lValue = fn_MarioMode(pcs);
    p_stValue->eType = 6;
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_InitStrafeLockMode(struct HIE_tdstSuperObject_* hCamera, struct tdstNodeInterpret_* p_stTree)
{
    struct CAM_Shooter_* pcs;

    hCineInfo = hCamera->hLinkedObject.p_stCharacter->h_Cineinfo;
    pcs = &a_stCamShooter[hCineInfo->hCurrent->eTypeOfViewport];
    fn_InitStrafeLockMode(pcs);
    pcs->iMode = 3;
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_StrafeLockMode(struct HIE_tdstSuperObject_* hCamera, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    struct CAM_Shooter_* pcs;

    hCineInfo = hCamera->hLinkedObject.p_stCharacter->h_Cineinfo;
    pcs = &a_stCamShooter[hCineInfo->hCurrent->eTypeOfViewport];
    p_stValue->uDummy.uParam.lValue = fn_StrafeLockMode(pcs);
    p_stValue->eType = 6;
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_GetMainActorComports(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct HIE_tdstSuperObject_* hCamera;
    struct tdstGetSetParam_ stValue;
    struct CAM_Shooter_* pcs;
    enum tdeProcedureId_ eProcedureId = (p_stTree - 1)->uDummy.uId.eProcedureId;

    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId), p_SuperObjPerso, &hCamera);
    hCineInfo = hCamera->hLinkedObject.p_stCharacter->h_Cineinfo;
    pcs = &a_stCamShooter[hCineInfo->hCurrent->eTypeOfViewport];
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
    pcs->pMAComport_Wait = stValue.uDummy.uParam.pComport;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
    pcs->pMAComport_Run = stValue.uDummy.uParam.pComport;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
    pcs->pMAComport_Hang = stValue.uDummy.uParam.pComport;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
    pcs->pMAComport_Climb = stValue.uDummy.uParam.pComport;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
    pcs->pMAComport_Reborn = stValue.uDummy.uParam.pComport;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
    pcs->pMAComport_Fall = stValue.uDummy.uParam.pComport;
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_GetViewFinderDistance(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    enum tdeProcedureId_ eProcedureId;
    struct HIE_tdstSuperObject_* hCamera;
    struct CAM_Shooter_* pcs;
    struct MTH3D_tdstVector_ vTemp;

    eProcedureId = M_GetSetParam_ulValue(p_stTree - 1);
    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId), p_SuperObjPerso, &hCamera);
    hCineInfo = CSH_M_hCineInfo(hCamera);
    pcs = &a_stCamShooter[hCineInfo->hCurrent->eTypeOfViewport];
    MTH3D_M_vSubVectorASM(&vTemp, &pcs->vViewFinderPosition, pcs->pTargetActor_position);
    M_GetSetParam_xValue(p_stValue) = MTH3D_M_xNormVector(&vTemp);
    M_GetSetParam_Type(p_stValue) = E_vt_Float;
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_GetViewFinderVMT(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct tdstGetSetParam_ stValue;

    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
    stCamShooter_CV.hVMTViewFinder_white = (struct GLI_tdstMaterial_*)stValue.uDummy.uParam.ulValue;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
    stCamShooter_CV.hVMTViewFinder_red = (struct GLI_tdstMaterial_*)stValue.uDummy.uParam.ulValue;

    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_RegisterDesignVar(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct tdstGetSetParam_ stValue;
    unsigned char iCSVarId;
    struct CAM_Shooter_* pCamShooter;
    unsigned char ucVarId;
    struct AI_tdstMind_* p_stMind;
    enum tdeProcedureId_ eProcedureId;
    struct HIE_tdstSuperObject_* hCamera;
    struct HIE_tdstSuperObject_* p_stResultOwnerPerso;

    eProcedureId = M_GetSetParam_ulValue(p_stTree - 1);
    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId), p_SuperObjPerso, &hCamera);
    hCineInfo = CSH_M_hCineInfo(hCamera);
    pCamShooter = &a_stCamShooter[hCineInfo->hCurrent->eTypeOfViewport];
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
    iCSVarId = stValue.uDummy.uParam.ucValue;
    if (M_GetTypeInterpret(p_stTree) == E_ti_Operator)
    {
        p_stTree++;
        p_stTree = fn_p_stOperatorGetPerso(p_SuperObjPerso, p_stTree, &p_stResultOwnerPerso);
    }
    else
        p_stResultOwnerPerso = p_SuperObjPerso;
    p_stMind = p_stResultOwnerPerso->hLinkedObject.p_stCharacter->h_Brain->p_stMind;
    ucVarId = p_stTree->uDummy.uParam.ucValue;
    p_stTree++;

    switch (eProcedureId)
    {
    case eProc_CSHRegisterIntegerVar:
        if (iCSVarId >= 0 && iCSVarId < 5)
            pCamShooter->aiExternDsgVarInt[iCSVarId] = (int*)M_GetDsgVarAddr(p_stMind, ucVarId);
        break;
    case eProc_CSHRegisterVectorVar:
        if (iCSVarId >= 0 && iCSVarId < 5)
            pCamShooter->avExternDsgVarVector[iCSVarId] = (struct MTH3D_tdstVector_*)M_GetDsgVarAddr(p_stMind, ucVarId);
        break;
    case eProc_CSHRegisterPersoVar:
        if (iCSVarId >= 0 && iCSVarId < 5)
            pCamShooter->apExternDsgVarPerso[iCSVarId] = (struct HIE_tdstSuperObject_**)M_GetDsgVarAddr(p_stMind, ucVarId);
        break;
    case eProc_CSHRegisterBooleanVar:
        if (iCSVarId >= 0 && iCSVarId < 5)
            pCamShooter->abExternDsgVarBoolean[iCSVarId] = (char*)M_GetDsgVarAddr(p_stMind, ucVarId);
        break;
    case eProc_CSHRegisterFloatVar:
        if (iCSVarId >= 0 && iCSVarId < 5)
            pCamShooter->axExternDsgVarFloat[iCSVarId] = (float*)M_GetDsgVarAddr(p_stMind, ucVarId);
        break;
    }
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_AddMainActor(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct CAM_Shooter_* pcs;
    struct HIE_tdstSuperObject_* pMainActor;
    struct tdstGetSetParam_ stValue;

    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
    pMainActor = fn_h_StandardGameGetSuperObject(stValue.uDummy.uParam.p_stEngObjValue->h_StandardGame);
    hCineInfo = p_SuperObjPerso->hLinkedObject.p_stCharacter->h_Cineinfo;
    pcs = &a_stCamShooter[hCineInfo->hCurrent->eTypeOfViewport];
    if (fn_bIsValidObject(pMainActor) && pcs->iNumberOfMainActors < 4)
    {
        pcs->apMainActors[pcs->iNumberOfMainActors++] = pMainActor;
    }
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_RemoveMainActor(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct HIE_tdstSuperObject_* pMainActor;
    int bFound;
    int k;
    struct CAM_Shooter_* pcs;
    struct tdstGetSetParam_ stValue;
    struct tdstEngineObject_* p_stEngObj;

    bFound = 0;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
    p_stEngObj = stValue.uDummy.uParam.p_stEngObjValue;
    pMainActor = fn_h_StandardGameGetSuperObject(p_stEngObj->h_StandardGame);
    hCineInfo = p_SuperObjPerso->hLinkedObject.p_stCharacter->h_Cineinfo;
    pcs = &a_stCamShooter[hCineInfo->hCurrent->eTypeOfViewport];
    for (k = 0; k < pcs->iNumberOfMainActors; k++)
    {
        if (pcs->apMainActors[k] == pMainActor)
            bFound = 1;
        if (bFound && k < 3)
            pcs->apMainActors[k] = pcs->apMainActors[k + 1];
        pcs->apSkins[k] = pcs->apSkins[k + 1];
    }
    if (bFound)
        pcs->iNumberOfMainActors--;

    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_SetSkin(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct HIE_tdstSuperObject_* pSkin;
    int iSkinIndex;
    struct CAM_Shooter_* pcs;
    struct tdstGetSetParam_ stValue;

    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
    pSkin = fn_h_StandardGameGetSuperObject(stValue.uDummy.uParam.p_stEngObjValue->h_StandardGame);
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
    iSkinIndex = stValue.uDummy.uParam.ulValue;
    hCineInfo = p_SuperObjPerso->hLinkedObject.p_stCharacter->h_Cineinfo;
    pcs = &a_stCamShooter[hCineInfo->hCurrent->eTypeOfViewport];
    if (fn_bIsValidObject(pSkin) && iSkinIndex < pcs->iNumberOfMainActors && iSkinIndex >= 0)
    {
        pcs->apSkins[iSkinIndex] = pSkin;
    }
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_SetGCubeVersion(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct tdstGetSetParam_ stValue;

    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
    bGCubeVersion = stValue.uDummy.uParam.ulValue;

    if (bGCubeVersion)
        xCameraDelayAlign = 500.0f;
    else
        xCameraDelayAlign = 2000.0f;

    return p_stTree;
}

void fn_InitCSH_Common(void)
{
    if (GAM_MultiVP_fn_ucGetNumberOfPlayers() == 2)
    {
        stCamShooter_CV.xTheta_Init = 0.4f;
        stCamShooter_CV.xTheta_Init_mario = 0.4f;
        stCamShooter_CV.xTheta_Init_Climb = 0.6f;
        stCamShooter_CV.xDistMax_Init = 6.0f;
        stCamShooter_CV.xDistMax_Init_mario = 7.0f;
        stCamShooter_CV.xDistMax_Init_Climb = 8.0f;
        stCamShooter_CV.xDistMax_Init_Swim = 6.0f;
    }
    else
    {
        stCamShooter_CV.xTheta_Init = 0.2f;
        stCamShooter_CV.xTheta_Init_mario = 0.27f;
        stCamShooter_CV.xTheta_Init_Climb = 0.6f;
        stCamShooter_CV.xDistMax_Init = 8.3f;
        stCamShooter_CV.xDistMax_Init_mario = 9.0f;
        stCamShooter_CV.xDistMax_Init_Climb = 12.0f;
        stCamShooter_CV.xDistMax_Init_Swim = 8.3f;
    }
    stCamShooter_CV.xMouseFactorY = xMouseSensitivityFactor[1];
    stCamShooter_CV.xMouseFactorX = xMouseSensitivityFactor[1];
    stCamShooter_CV.vViewFinderRedIconUV1.xX = 0.627f; stCamShooter_CV.vViewFinderRedIconUV1.xY = 0.0f; stCamShooter_CV.vViewFinderRedIconUV1.xZ = 0.0f;
    stCamShooter_CV.vViewFinderRedIconUV2.xX = 0.75f; stCamShooter_CV.vViewFinderRedIconUV2.xY = 0.125f; stCamShooter_CV.vViewFinderRedIconUV2.xZ = 0.0f;
    stCamShooter_CV.vViewFinderWhiteIconUV1.xX = 0.502f; stCamShooter_CV.vViewFinderWhiteIconUV1.xY = 0.0f; stCamShooter_CV.vViewFinderWhiteIconUV1.xZ = 0.0f;
    stCamShooter_CV.vViewFinderWhiteIconUV2.xX = 0.625f; stCamShooter_CV.vViewFinderWhiteIconUV2.xY = 0.125f; stCamShooter_CV.vViewFinderWhiteIconUV2.xZ = 0.0f;
}

void fn_ChangeCameraVectorParameter(struct tdstCineinfo_* hCineInfo, enum tdeProcedureId_ eProcedureId, int lTypeOfChange, int lChangingMode, struct MTH3D_tdstVector_* p_stValue)
{
    struct MTH3D_tdstVector_* p_vWorkVectorValue;
    struct MTH3D_tdstVector_* p_vVisibilityVectorValue;
    struct MTH3D_tdstVector_* p_vCurrentVectorValue;
    struct MTH3D_tdstVector_* p_vInitialVectorValue;

    p_vInitialVectorValue = NULL;
    p_vCurrentVectorValue = NULL;
    p_vVisibilityVectorValue = NULL;
    p_vWorkVectorValue = NULL;

    switch (eProcedureId)
    {
    case 0x23A:
        p_vInitialVectorValue = &hCineInfo->hInit->stShiftTarget;
        p_vCurrentVectorValue = &hCineInfo->hCurrent->stShiftTarget;
        p_vVisibilityVectorValue = &hCineInfo->hVisibility->stShiftTarget;
        p_vWorkVectorValue = &hCineInfo->hWork->stShiftTarget;
        break;
    case 0x23B:
        p_vInitialVectorValue = &hCineInfo->hInit->stShiftPos;
        p_vCurrentVectorValue = &hCineInfo->hCurrent->stShiftPos;
        p_vVisibilityVectorValue = &hCineInfo->hVisibility->stShiftPos;
        p_vWorkVectorValue = &hCineInfo->hWork->stShiftPos;
        break;
    }

    CAM_fn_vChangeAVectorParameter(hCineInfo, p_vInitialVectorValue, p_vCurrentVectorValue, p_vVisibilityVectorValue, p_vWorkVectorValue, lTypeOfChange, lChangingMode, p_stValue);
}

void fn_ChangeCameraRealParameter(struct tdstCineinfo_* hCineInfo, enum tdeProcedureId_ eProcedureId, int lTypeOfChange, int lChangingMode, float xValue)
{
    float* p_xWorkValue;
    float* p_xVisibilityValue;
    float* p_xCurrentValue;
    float* p_xInitialValue;

    p_xInitialValue = NULL;
    p_xCurrentValue = NULL;
    p_xVisibilityValue = NULL;
    p_xWorkValue = NULL;

    switch (eProcedureId)
    {
    case 0x23C:
        p_xInitialValue = &hCineInfo->hInit->xDistMin;
        p_xCurrentValue = &hCineInfo->hCurrent->xDistMin;
        p_xVisibilityValue = &hCineInfo->hVisibility->xDistMin;
        p_xWorkValue = &hCineInfo->hWork->xDistMin;
        break;
    case 0x23D:
        p_xInitialValue = &hCineInfo->hInit->xDistMax;
        p_xCurrentValue = &hCineInfo->hCurrent->xDistMax;
        p_xVisibilityValue = &hCineInfo->hVisibility->xDistMax;
        p_xWorkValue = &hCineInfo->hWork->xDistMax;
        break;
    case 0x23E:
        p_xInitialValue = &hCineInfo->hInit->xBoundDistMin;
        p_xCurrentValue = &hCineInfo->hCurrent->xBoundDistMin;
        p_xVisibilityValue = &hCineInfo->hVisibility->xBoundDistMin;
        p_xWorkValue = &hCineInfo->hWork->xBoundDistMin;
        break;
    case 0x23F:
        p_xInitialValue = &hCineInfo->hInit->xBoundDistMax;
        p_xCurrentValue = &hCineInfo->hCurrent->xBoundDistMax;
        p_xVisibilityValue = &hCineInfo->hVisibility->xBoundDistMax;
        p_xWorkValue = &hCineInfo->hWork->xBoundDistMax;
        break;
    case 0x240:
        p_xInitialValue = &hCineInfo->hInit->xAngleAlpha;
        p_xCurrentValue = &hCineInfo->hCurrent->xAngleAlpha;
        p_xVisibilityValue = &hCineInfo->hVisibility->xAngleAlpha;
        p_xWorkValue = &hCineInfo->hWork->xAngleAlpha;
        break;
    case 0x241:
        p_xInitialValue = &hCineInfo->hInit->xAngleShiftAlpha;
        p_xCurrentValue = &hCineInfo->hCurrent->xAngleShiftAlpha;
        p_xVisibilityValue = &hCineInfo->hVisibility->xAngleShiftAlpha;
        p_xWorkValue = &hCineInfo->hWork->xAngleShiftAlpha;
        break;
    case 0x242:
        p_xInitialValue = &hCineInfo->hInit->xAngleTheta;
        p_xCurrentValue = &hCineInfo->hCurrent->xAngleTheta;
        p_xVisibilityValue = &hCineInfo->hVisibility->xAngleTheta;
        p_xWorkValue = &hCineInfo->hWork->xAngleTheta;
        break;
    case 0x243:
        p_xInitialValue = &hCineInfo->hInit->xAngleShiftTheta;
        p_xCurrentValue = &hCineInfo->hCurrent->xAngleShiftTheta;
        p_xVisibilityValue = &hCineInfo->hVisibility->xAngleShiftTheta;
        p_xWorkValue = &hCineInfo->hWork->xAngleShiftTheta;
        break;
    case 0x244:
        p_xInitialValue = &hCineInfo->hInit->xLinearSpeed;
        p_xCurrentValue = &hCineInfo->hCurrent->xLinearSpeed;
        p_xVisibilityValue = &hCineInfo->hVisibility->xLinearSpeed;
        p_xWorkValue = &hCineInfo->hWork->xLinearSpeed;
        break;
    case 0x245:
        p_xInitialValue = &hCineInfo->hInit->xLinearIncreaseSpeed;
        p_xCurrentValue = &hCineInfo->hCurrent->xLinearIncreaseSpeed;
        p_xVisibilityValue = &hCineInfo->hVisibility->xLinearIncreaseSpeed;
        p_xWorkValue = &hCineInfo->hWork->xLinearIncreaseSpeed;
        break;
    case 0x246:
        p_xInitialValue = &hCineInfo->hInit->xLinearDecreaseSpeed;
        p_xCurrentValue = &hCineInfo->hCurrent->xLinearDecreaseSpeed;
        p_xVisibilityValue = &hCineInfo->hVisibility->xLinearDecreaseSpeed;
        p_xWorkValue = &hCineInfo->hWork->xLinearDecreaseSpeed;
        break;
    case 0x247:
        p_xInitialValue = &hCineInfo->hInit->xAngularSpeed;
        p_xCurrentValue = &hCineInfo->hCurrent->xAngularSpeed;
        p_xVisibilityValue = &hCineInfo->hVisibility->xAngularSpeed;
        p_xWorkValue = &hCineInfo->hWork->xAngularSpeed;
        break;
    case 0x248:
        p_xInitialValue = &hCineInfo->hInit->xAngularIncreaseSpeed;
        p_xCurrentValue = &hCineInfo->hCurrent->xAngularIncreaseSpeed;
        p_xVisibilityValue = &hCineInfo->hVisibility->xAngularIncreaseSpeed;
        p_xWorkValue = &hCineInfo->hWork->xAngularIncreaseSpeed;
        break;
    case 0x249:
        p_xInitialValue = &hCineInfo->hInit->xAngularDecreaseSpeed;
        p_xCurrentValue = &hCineInfo->hCurrent->xAngularDecreaseSpeed;
        p_xVisibilityValue = &hCineInfo->hVisibility->xAngularDecreaseSpeed;
        p_xWorkValue = &hCineInfo->hWork->xAngularDecreaseSpeed;
        break;
    case 0x24A:
        p_xInitialValue = &hCineInfo->hInit->xTargetSpeed;
        p_xCurrentValue = &hCineInfo->hCurrent->xTargetSpeed;
        p_xVisibilityValue = &hCineInfo->hVisibility->xTargetSpeed;
        p_xWorkValue = &hCineInfo->hWork->xTargetSpeed;
        break;
    case 0x24B:
        p_xInitialValue = &hCineInfo->hInit->xTargetIncreaseSpeed;
        p_xCurrentValue = &hCineInfo->hCurrent->xTargetIncreaseSpeed;
        p_xVisibilityValue = &hCineInfo->hVisibility->xTargetIncreaseSpeed;
        p_xWorkValue = &hCineInfo->hWork->xTargetIncreaseSpeed;
        break;
    case 0x24C:
        p_xInitialValue = &hCineInfo->hInit->xTargetDecreaseSpeed;
        p_xCurrentValue = &hCineInfo->hCurrent->xTargetDecreaseSpeed;
        p_xVisibilityValue = &hCineInfo->hVisibility->xTargetDecreaseSpeed;
        p_xWorkValue = &hCineInfo->hWork->xTargetDecreaseSpeed;
        break;
    case 0x24D:
        p_xInitialValue = &hCineInfo->hInit->xFocal;
        p_xCurrentValue = &hCineInfo->hCurrent->xFocal;
        p_xVisibilityValue = &hCineInfo->hVisibility->xFocal;
        p_xWorkValue = &hCineInfo->hWork->xFocal;
        break;
    }

    CAM_fn_vChangeARealParameter(hCineInfo, p_xInitialValue, p_xCurrentValue, p_xVisibilityValue, p_xWorkValue, lTypeOfChange, lChangingMode, xValue);
}

void FUN_004eb4f0(struct tdstCineinfo_* hCineInfo, int lTypeOfChange, int lChangingMode, struct MTH3D_tdstVector_* p_stMin, struct MTH3D_tdstVector_* p_stMax)
{
    if (lChangingMode == 1)
    {
        MTH3D_M_vCopyVector(&hCineInfo->stForceRefAxisY, p_stMin);
        MTH3D_M_vCopyVector(&hCineInfo->stForceRefAxisZ, p_stMax);
    }
    CAM_fn_vSetResetInternalFlag(hCineInfo, &hCineInfo->hCurrent->uwIAFlags, &hCineInfo->hVisibility->uwIAFlags, &hCineInfo->hWork->uwIAFlags, lTypeOfChange, lChangingMode, 0x4000);
}

void FUN_004eb560(struct CAM_Shooter_* pcs)
{
    pcs->bIsBot = pcs->bRaiseCamera = pcs->bSideCollision = pcs->bStartAlignCamera = pcs->bVerticalCollision = pcs->bWasClimbing = pcs->bFastAlign = pcs->bIsJumpFalling = pcs->bLowCeiling = pcs->bObstacleCollision = pcs->bAlignCamera = pcs->bAutoAlign = pcs->bCollision = pcs->bCollisionAlign = 0;
}

void FUN_004eb5c0(struct CAM_Shooter_* pcs, int lTypeOfChange, int lChangingMode, struct MTH3D_tdstVector_* p_stVector)
{
    if (lChangingMode == 1)
    {
        MTH3D_M_vCopyVector(&pcs->hCineInfo->stForcePosition, p_stVector);
    }
    CAM_fn_vSetResetInternalFlag(pcs->hCineInfo, &pcs->hCineInfo->hCurrent->uwIAFlags, &pcs->hCineInfo->hVisibility->uwIAFlags, &pcs->hCineInfo->hWork->uwIAFlags, lTypeOfChange, lChangingMode, 0x2000);
}

int FUN_004eb630(struct HIE_tdstSuperObject_* hPerso, struct tdstComport_* p_stComport)
{
    struct AI_tdstMind_* p_stMind = hPerso->hLinkedObject.p_stCharacter->h_Brain->p_stMind;

    if (p_stMind->p_stIntelligence)
        return p_stMind->p_stIntelligence->p_stCurrentComport == p_stComport;
    return 0;
}

void FUN_004eb660(struct tdstCineinfo_* hCineInfo, struct HIE_tdstSuperObject_* hSuperObject)
{
    hCineInfo->hCurrent->hSuperObjectTargeted = hSuperObject;
    hCineInfo->hVisibility->hSuperObjectTargeted = hSuperObject;
    hCineInfo->hWork->hSuperObjectTargeted = hSuperObject;
    CAM_fn_vUpdateTargetPosition(hCineInfo);
}

struct HIE_tdstSuperObject_* FUN_004eb690(struct CAM_Shooter_* pcs, struct HIE_tdstSuperObject_* pSkin)
{
    int i;

    for (i = 0; i < pcs->iNumberOfMainActors; i++)
    {
        if (pSkin == pcs->apSkins[i])
            return pcs->apMainActors[i];
    }
    return NULL;
}

unsigned char fn_BackMode(struct CAM_Shooter_* pcs)
{
    struct MTH3D_tdstVector_ vPos;
    float xDelta;

    CSH_fn_vCheckRestart(pcs);
    fn_GetPersoSighting(&pcs->vCameraSighting, pcs->pCamera);
    CSH_fn_vReadInputs(pcs);

    pcs->xTheta_Default = stCamShooter_CV.xTheta_Init;
    pcs->xTheta_Min = -0.8f;
    pcs->xTheta_Max = 1.2f;
    pcs->xDistMax = pcs->xDistMax_Default = stCamShooter_CV.xDistMax_Init;
    if (FUN_004eb630(pcs->pTargetActor, pcs->pMAComport_Climb))
    {
        pcs->xTheta_Default = stCamShooter_CV.xTheta_Init_Climb;
        pcs->xDistMax = pcs->xDistMax_Default = stCamShooter_CV.xDistMax_Init_Climb;
        if (!pcs->bWasClimbing)
        {
            pcs->bWasClimbing = 1;
            pcs->ulDelayTime = g_stEngineStructure.stEngineTimer.ulCurrentTimerCount;
            pcs->bStartAlignCamera = 1;
        }
        else if (g_stEngineStructure.stEngineTimer.ulCurrentTimerCount - pcs->ulDelayTime < 1000)
        {
            if (MTH3D_M_xNormVector(pcs->pTargetActor_speed) < 0.1f)
            {
                fn_ChangeCameraRealParameter(hCineInfo, eProc_Cam_ChangeLinearSpeed, 1, 1, 8.0f);
                fn_ChangeCameraRealParameter(hCineInfo, eProc_Cam_ChangeAngularSpeed, 1, 1, 1.0f);
            }
            else
            {
                fn_ChangeCameraRealParameter(hCineInfo, eProc_Cam_ChangeLinearSpeed, 1, 1, 16.0f);
                fn_ChangeCameraRealParameter(hCineInfo, eProc_Cam_ChangeAngularSpeed, 1, 1, 2.0f);
            }
        }
    }
    else if (pcs->bWasClimbing)
    {
        pcs->bWasClimbing = 0;
        pcs->ulDelayTime = g_stEngineStructure.stEngineTimer.ulCurrentTimerCount;
        pcs->xTheta_Default = stCamShooter_CV.xTheta_Init_Climb;
        pcs->xDistMax_Default = pcs->xDistMax = stCamShooter_CV.xDistMax_Init_Climb;
    }
    else if (g_stEngineStructure.stEngineTimer.ulCurrentTimerCount - pcs->ulDelayTime < 1000 && fn_bCollideWithGround(pcs->pTargetSkin))
    {
        pcs->xTheta_Default = stCamShooter_CV.xTheta_Init_Climb;
        pcs->xDistMax_Default = pcs->xDistMax = stCamShooter_CV.xDistMax_Init_Climb;
    }
    else if (g_stEngineStructure.stEngineTimer.ulCurrentTimerCount - pcs->ulDelayTime < 2000 && FUN_004eb630(pcs->pTargetActor, pcs->pMAComport_Wait))
    {
        fn_ChangeCameraRealParameter(hCineInfo, eProc_Cam_ChangeLinearSpeed, 1, 1, 16.0f);
        fn_ChangeCameraRealParameter(hCineInfo, eProc_Cam_ChangeAngularSpeed, 1, 1, 1.0f);
    }

    fn_GetPersoNegativeSighting(&pcs->vRefAxis, pcs->pTargetActor);
    FUN_004eb4f0(hCineInfo, 0, 1, &pcs->vRefAxis, &vVectorZ);
    fn_CollisionRayCast(pcs->pCamera, pcs->vCameraPosition, &vVectorZ, 0);
    MTH3D_M_vCopyVector(&pcs->vCeilingCollisionPoint, &g_stCollideResultPoint);
    FUN_004ec0a0(pcs);

    if (!CSH_fn_bIsHangingOrClimbing(pcs, pcs->pTargetActor))
        pcs->xAlpha_User = 0.0f;
    else if (pcs->bMouseDriven)
    {
        if (bMovedCameraX)
        {
            if (lInputAxisV < 0)
                xDelta = (float)lInputAxisV / stCamShooter_CV.xMouseFactorX * g_stEngineStructure.stEngineTimer.ulUsefulDeltaTime;
            else
                xDelta = (float)lInputAxisV / stCamShooter_CV.xMouseFactorX * g_stEngineStructure.stEngineTimer.ulUsefulDeltaTime;
            pcs->xAlpha_User -= xDelta;
            if (pcs->xAlpha_User > 1.0f)
                pcs->xAlpha_User = 1.0f;
            else if (pcs->xAlpha_User < -1.0f)
                pcs->xAlpha_User = -1.0f;
        }
    }
    else
        FUN_004ec260(pcs);

    if (pcs->bMouseDriven)
        FUN_004ecfb0(pcs);
    else
        FUN_004ecca0(pcs);
    pcs->xTheta_Current = pcs->xTheta_User;
    if (!pcs->bMouseDriven)
    {
        CSH_fn_vCheckFastAlign(pcs);
        CSH_fn_vFastAlign(pcs);
    }
    FUN_004ec550(pcs);
    FUN_004ecc10(pcs);
    FUN_004ed5e0(pcs);
    fn_ChangeCameraRealParameter(hCineInfo, eProc_Cam_ChangeDistMin, 0, 1, pcs->xDistMax);
    fn_ChangeCameraRealParameter(hCineInfo, eProc_Cam_ChangeDistMax, 0, 1, pcs->xDistMax);
    fn_ChangeCameraRealParameter(hCineInfo, eProc_Cam_ChangeAngleTheta, 0, 1, pcs->xTheta_Current);
    fn_ChangeCameraRealParameter(hCineInfo, eProc_Cam_ChangeAngleAlpha, 0, 1, pcs->xAlpha_User);
    if (pcs->bMouseDriven && MTH_M_xAbs((float)lInputAxisV) > 400.0f)
    {
        fn_ChangeCameraRealParameter(hCineInfo, eProc_Cam_ChangeAngularSpeed, 1, 1, 290.0f);
        fn_ChangeCameraRealParameter(hCineInfo, eProc_Cam_ChangeLinearSpeed, 1, 1, 290.0f);
        FUN_004ebd30(&vPos, pcs);
        FUN_004eb5c0(pcs, 1, 1, &vPos);
    }
    return 0;
}

void FUN_004ebd30(struct MTH3D_tdstVector_* p_vPos, struct CAM_Shooter_* pcs)
{
    struct MTH3D_tdstVector_ vDir;
    struct MTH3D_tdstVector_ vHorizon;

    MTH3D_M_vAddVectorASM(p_vPos, pcs->pTargetActor_position, &hCineInfo->hWork->stShiftPos);
    fn_GetPersoNegativeSighting(&vDir, pcs->pTargetActor);
    fn_GetPersoHorizon(&vHorizon, pcs->pTargetActor);
    MTH3D_M_vMulScalarVector(&vDir, pcs->xDistMax, &vDir);
    fn_RotateVectorByAngle(&vDir, pcs->xTheta_Current, &vHorizon);
    fn_RotateVectorByAngle(&vDir, pcs->xAlpha_User, &vVectorZ);
    MTH3D_M_vAddVectorASM(p_vPos, p_vPos, &vDir);
}

__inline void fn_InitBackMode(struct CAM_Shooter_* pcs)
{
    struct MTH3D_tdstVector_ vShiftPos;

    FUN_004eb560(pcs);
    vShiftPos.xX = 0.0f;
    vShiftPos.xY = 0.0f;
    vShiftPos.xZ = 2.5f;
    CAM_fn_vSetResetInternalFlag(hCineInfo, &hCineInfo->hCurrent->uwIAFlags, &hCineInfo->hVisibility->uwIAFlags, &hCineInfo->hWork->uwIAFlags, 0, 1, 0x80);
    CAM_fn_vSetResetInternalFlag(hCineInfo, &hCineInfo->hCurrent->uwDNMFlags, &hCineInfo->hVisibility->uwDNMFlags, &hCineInfo->hWork->uwDNMFlags, 0, 0, 4);
    fn_ChangeCameraRealParameter(hCineInfo, eProc_Cam_ChangeAngularSpeed, 0, 1, 35.7f);
    CAM_fn_vSetResetInternalFlag(hCineInfo, &hCineInfo->hCurrent->uwDNMFlags, &hCineInfo->hVisibility->uwDNMFlags, &hCineInfo->hWork->uwDNMFlags, 0, 0, 1);
    CAM_fn_vSetResetInternalFlag(hCineInfo, &hCineInfo->hCurrent->uwDNMFlags, &hCineInfo->hVisibility->uwDNMFlags, &hCineInfo->hWork->uwDNMFlags, 0, 1, 0x10);
    CAM_fn_vSetResetInternalFlag(hCineInfo, &hCineInfo->hCurrent->uwDNMFlags, &hCineInfo->hVisibility->uwDNMFlags, &hCineInfo->hWork->uwDNMFlags, 0, 0, 8);
    CAM_fn_vSetResetInternalFlag(hCineInfo, &hCineInfo->hCurrent->uwDNMFlags, &hCineInfo->hVisibility->uwDNMFlags, &hCineInfo->hWork->uwDNMFlags, 0, 1, 2);
    CAM_fn_vSetResetInternalFlag(hCineInfo, &hCineInfo->hCurrent->uwDNMFlags, &hCineInfo->hVisibility->uwDNMFlags, &hCineInfo->hWork->uwDNMFlags, 0, 1, 0x20);
    CAM_fn_vSetResetInternalFlag(hCineInfo, &hCineInfo->hCurrent->uwDNMFlags, &hCineInfo->hVisibility->uwDNMFlags, &hCineInfo->hWork->uwDNMFlags, 0, 1, 0x40);
    CAM_fn_vSetResetInternalFlag(hCineInfo, &hCineInfo->hCurrent->uwIAFlags, &hCineInfo->hVisibility->uwIAFlags, &hCineInfo->hWork->uwIAFlags, 0, 1, 8);
    fn_ChangeCameraVectorParameter(hCineInfo, eProc_Cam_ChangeShiftPos, 0, 1, &vShiftPos);
    fn_ChangeCameraRealParameter(hCineInfo, eProc_Cam_ChangeAngleAlpha, 0, 1, 0.0f);
    fn_ChangeCameraRealParameter(hCineInfo, eProc_Cam_ChangeLinearSpeed, 0, 1, 56.0f);

    pcs->xTheta_Default = stCamShooter_CV.xTheta_Init;
    pcs->xTheta_Min = -0.8f;
    pcs->xTheta_Max = 1.2f;
    pcs->xDistMax = pcs->xDistMax_Default = stCamShooter_CV.xDistMax_Init;
    pcs->xTheta_User = pcs->xTheta_Current = pcs->xTheta_Default;
    pcs->xDeltaTheta_User = 0.0f;
    fn_ChangeCameraRealParameter(hCineInfo, eProc_Cam_ChangeAngleTheta, 0, 1, pcs->xTheta_Current);
    pcs->hWaterGMT = (struct GMT_tdstGameMaterial_*)stCamShooter_CV.hVMTViewFinder_white;
}

void FUN_004ec0a0(struct CAM_Shooter_* pcs)
{
    float xDelta;
    int bReset = *pcs->abExternDsgVarBoolean[2];

    if (bMovedCameraY && (lInputAxisZ <= 0 || MTH3D_M_bIsNullVector(&pcs->vCeilingCollisionPoint)) && !bReset)
    {
        if (pcs->bMouseDriven)
            xDelta = -((float)lInputAxisZ / stCamShooter_CV.xMouseFactorY * g_stEngineStructure.stEngineTimer.ulUsefulDeltaTime);
        else if (lInputAxisZ < 0)
        {
            xDelta = (float)(lInputAxisZ + 12) * g_stEngineStructure.stEngineTimer.ulUsefulDeltaTime / 11000.0;
            xDelta = -(xDelta * xDelta);
        }
        else
        {
            xDelta = (float)(lInputAxisZ - 12) * g_stEngineStructure.stEngineTimer.ulUsefulDeltaTime / 11000.0;
            xDelta = xDelta * xDelta;
        }
        pcs->xDeltaTheta_User -= xDelta;
        pcs->xTheta_User = pcs->xDeltaTheta_User + pcs->xTheta_Default;
        if (pcs->xTheta_User > pcs->xTheta_Max)
        {
            pcs->xTheta_User = pcs->xTheta_Max;
            pcs->xDeltaTheta_User = pcs->xTheta_Max - pcs->xTheta_Default;
        }
        else if (pcs->xTheta_User < pcs->xTheta_Min)
        {
            pcs->xTheta_User = pcs->xTheta_Min;
            pcs->xDeltaTheta_User = pcs->xTheta_Min - pcs->xTheta_Default;
        }
    }
    else if (bReset)
    {
        pcs->xTheta_User = pcs->xTheta_Current = pcs->xTheta_Default;
        pcs->xDeltaTheta_User = 0.0f;
    }
    pcs->iOldInputAxisZ = lInputAxisZ;
}

void FUN_004ec260(struct CAM_Shooter_* pcs)
{
    float xDelta;

    if (!bMovedCameraX)
        pcs->xAlpha_User = 0.0f;
    else
    {
        if (lInputAxisV < 0)
        {
            xDelta = (float)(lInputAxisV + 12) * g_stEngineStructure.stEngineTimer.ulUsefulDeltaTime / 13000.0;
            xDelta = -(xDelta * xDelta);
        }
        else
        {
            xDelta = (float)(lInputAxisV - 12) * g_stEngineStructure.stEngineTimer.ulUsefulDeltaTime / 13000.0;
            xDelta = xDelta * xDelta;
        }
        pcs->xAlpha_User -= xDelta;
        if (pcs->xAlpha_User > 1.0f)
            pcs->xAlpha_User = 1.0f;
        else if (pcs->xAlpha_User < -1.0f)
            pcs->xAlpha_User = -1.0f;
    }
}

void CSH_fn_vCheckFastAlign(struct CAM_Shooter_* pcs)
{
    struct MTH3D_tdstVector_ vSighting;
    struct HIE_tdstSuperObject_* pTargetActor;

    fn_GetPersoSighting(&vSighting, pcs->pTargetActor);
    pcs->xTargetAngle = fn_xAngleVectorXOY(&pcs->vCameraSighting, &vSighting);
    if (MTH_M_xAbs(pcs->xTargetAngle) > 0.2)
    {
        pTargetActor = pcs->pTargetActor;
        if (!FUN_004eb630(pTargetActor, pcs->pMAComport_Hang) && !FUN_004eb630(pTargetActor, pcs->pMAComport_Climb))
        {
            pcs->bFastAlign = 1;
            pcs->xFastAlign_StartDistance = pcs->xDistMax;
        }
    }
}

void CSH_fn_vFastAlign(struct CAM_Shooter_* pcs)
{
    float xAngle;
    float xDist;

    if (!pcs->bFastAlign)
        return;

    fn_GetPersoNegativeSighting(&pcs->vRefAxis, pcs->pTargetActor);
    xAngle = MTH_M_xAbs(pcs->xTargetAngle);
    fn_ChangeCameraRealParameter(hCineInfo, eProc_Cam_ChangeAngularSpeed, 1, 1, 180.0f);
    fn_ChangeCameraRealParameter(hCineInfo, eProc_Cam_ChangeLinearSpeed, 1, 1, 180.0f);
    fn_ChangeCameraRealParameter(hCineInfo, eProc_Cam_ChangeTargetSpeed, 1, 1, 180.0f);
    CAM_fn_vSetResetInternalFlag(hCineInfo, &hCineInfo->hCurrent->uwIAFlags, &hCineInfo->hVisibility->uwIAFlags, &hCineInfo->hWork->uwIAFlags, 1, 1, 0x80);
    CAM_fn_vSetResetInternalFlag(hCineInfo, &hCineInfo->hCurrent->uwDNMFlags, &hCineInfo->hVisibility->uwDNMFlags, &hCineInfo->hWork->uwDNMFlags, 0, 1, 8);
    if (xAngle > 1.5707964f)
    {
        xDist = ((xAngle - 1.5707964f) / 1.5707964f) * (pcs->xFastAlign_StartDistance - 6.0f) + 6.0f;
        if (pcs->xDistMax > xDist)
            pcs->xDistMax = xDist;
    }
    else if (xAngle > 0.2)
    {
        xDist = ((xAngle - 1.5707964f) / 1.5707964f) * (pcs->xDistMax_Default - 6.0f) + 6.0f;
        if (pcs->xDistMax > xDist)
            pcs->xDistMax = xDist;
    }
    else
        pcs->bFastAlign = 0;
}

void FUN_004ec550(struct CAM_Shooter_* pcs)
{
    struct MTH3D_tdstVector_ vDir;
    struct MTH3D_tdstVector_ vCameraDistance;
    struct MTH3D_tdstVector_ vOrigin;
    struct MTH3D_tdstVector_ vHorizon;
    struct MTH3D_tdstVector_ vCollidePoint;
    struct MTH3D_tdstVector_ vTemp;
    float xNorm;
    float xDist;

    xNorm = pcs->xDistMax;
    MTH3D_M_vMulScalarVector(&vCameraDistance, xNorm, &pcs->vCameraSighting);
    vOrigin.xX = pcs->pTargetActor_position->xX;
    vOrigin.xY = pcs->pTargetActor_position->xY;
    vOrigin.xZ = pcs->pTargetActor_position->xZ + 1.5;
    vCollidePoint.xX = 0.0f;
    vCollidePoint.xY = 0.0f;
    vCollidePoint.xZ = 0.0f;
    fn_GetPersoHorizon(&vHorizon, pcs->pCamera);
    MTH3D_M_vMulScalarVector(&vHorizon, 0.7f, &vHorizon);
    MTH3D_M_vSubVectorASM(&vDir, &vHorizon, &vCameraDistance);
    fn_CollisionRayCast(pcs->pCamera, &vOrigin, &vDir, 0);
    if (!MTH3D_M_bIsNullVector(&g_stCollideResultPoint))
    {
        if (pcs->hWaterGMT)
        {
            if (g_hColMatHit != pcs->hWaterGMT->hCollideMaterial)
            {
                MTH3D_M_vSubVectorASM(&vTemp, &g_stCollideResultPoint, &vHorizon);
                MTH3D_M_vSubVectorASM(&vTemp, &vTemp, &vOrigin);
                xDist = MTH3D_M_xNormVector(&vTemp);
                if (xDist < xNorm)
                {
                    xNorm = xDist;
                    MTH3D_M_vCopyVector(&vCollidePoint, &g_stCollideResultPoint);
                }
            }
        }
        else
        {
            MTH3D_M_vSubVectorASM(&vTemp, &g_stCollideResultPoint, &vHorizon);
            MTH3D_M_vSubVectorASM(&vTemp, &vTemp, &vOrigin);
            xDist = MTH3D_M_xNormVector(&vTemp);
            if (xDist < xNorm)
            {
                xNorm = xDist;
                MTH3D_M_vCopyVector(&vCollidePoint, &g_stCollideResultPoint);
            }
        }
    }
    MTH3D_M_vNegVector(&vHorizon, &vHorizon);
    MTH3D_M_vSubVectorASM(&vDir, &vHorizon, &vCameraDistance);
    fn_CollisionRayCast(pcs->pCamera, &vOrigin, &vDir, 0);
    if (!MTH3D_M_bIsNullVector(&g_stCollideResultPoint))
    {
        if (pcs->hWaterGMT)
        {
            if (g_hColMatHit != pcs->hWaterGMT->hCollideMaterial)
            {
                MTH3D_M_vSubVectorASM(&vTemp, &g_stCollideResultPoint, &vHorizon);
                MTH3D_M_vSubVectorASM(&vTemp, &vTemp, &vOrigin);
                xDist = MTH3D_M_xNormVector(&vTemp);
                if (xDist < xNorm)
                {
                    xNorm = xDist;
                    MTH3D_M_vCopyVector(&vCollidePoint, &g_stCollideResultPoint);
                }
            }
        }
        else
        {
            MTH3D_M_vSubVectorASM(&vTemp, &g_stCollideResultPoint, &vHorizon);
            MTH3D_M_vSubVectorASM(&vTemp, &vTemp, &vOrigin);
            xDist = MTH3D_M_xNormVector(&vTemp);
            if (xDist < xNorm)
            {
                xNorm = xDist;
                MTH3D_M_vCopyVector(&vCollidePoint, &g_stCollideResultPoint);
            }
        }
    }
    if (!MTH3D_M_bIsNullVector(&vCollidePoint))
    {
        xNorm -= 0.6f;
        if (xNorm < 1.3f)
            xNorm = 1.3f;
        MTH3D_M_vSubVectorASM(&vCollidePoint, &vCollidePoint, &vHorizon);
        pcs->xDistMax = xNorm;
        if (xNorm < 2.0f)
        {
            CAM_fn_vSetResetInternalFlag(hCineInfo, &hCineInfo->hCurrent->uwDNMFlags, &hCineInfo->hVisibility->uwDNMFlags, &hCineInfo->hWork->uwDNMFlags, 1, 1, 4);
            CAM_fn_vSetResetInternalFlag(hCineInfo, &hCineInfo->hCurrent->uwDNMFlags, &hCineInfo->hVisibility->uwDNMFlags, &hCineInfo->hWork->uwDNMFlags, 1, 1, 0x20);
        }
    }
}

void FUN_004ecc10(struct CAM_Shooter_* pcs)
{
    struct HIE_tdstSuperObject_* pTargetActor = pcs->pTargetActor;
    float xDist;

    if (!FUN_004eb630(pTargetActor, pcs->pMAComport_Climb) && !FUN_004eb630(pTargetActor, pcs->pMAComport_Hang))
    {
        if (pcs->xTheta_Current < pcs->xTheta_Default)
        {
            xDist = (pcs->xTheta_Current - pcs->xTheta_Min) / (pcs->xTheta_Default - pcs->xTheta_Min) * (pcs->xDistMax_Default - 3.0f) + 3.0f;
            if (xDist < pcs->xDistMax)
                pcs->xDistMax = xDist;
        }
    }
}

void FUN_004ecca0(struct CAM_Shooter_* pcs)
{
    struct MTH3D_tdstVector_ vDir;
    struct MTH3D_tdstVector_ vIcon1;
    struct MTH3D_tdstVector_ vIcon2;
    struct MTH3D_tdstVector_ vOrigin;
    float xNorm;
    int bFound = 0;

    fn_GetPersoSighting(&vDir, pcs->pTargetActor);
    vDir.xZ = pcs->xTheta_Default - pcs->xTheta_User;
    MTH3D_M_vAddVector(&vOrigin, pcs->pTargetActor_position, &vVectorZ);
    xNorm = 200.0f / MTH3D_M_xNormVector(&vDir);
    MTH3D_M_vMulScalarVector(&vDir, xNorm, &vDir);
    fn_CollisionRayCast(pcs->pCamera, &vOrigin, &vDir, 2);
    if (g_hSuperObjectHit)
    {
        if (g_hSuperObjectHit->ulTypeOfLinkedObject == HIE_C_ulActor && g_hSuperObjectHit != pcs->pTargetSkin)
        {
            MTH3D_M_vCopyVector(&pcs->vViewFinderPosition, &g_hSuperObjectHit->hGlobalMatrix->stTransformMatrix.stCol_3);
            pcs->vViewFinderPosition.xZ += 1.0f;
            *pcs->apExternDsgVarPerso[1] = FUN_004eb690(pcs, g_hSuperObjectHit);
            bFound = 1;
        }
        else
        {
            MTH3D_M_vCopyVector(&pcs->vViewFinderPosition, &g_stCollideResultPoint);
            *pcs->apExternDsgVarPerso[1] = NULL;
        }
    }
    else
    {
        MTH3D_M_vAddVector(&pcs->vViewFinderPosition, &vOrigin, &vDir);
        fn_GetPersoSighting(pcs->avExternDsgVarVector[0], pcs->pTargetActor);
        *pcs->apExternDsgVarPerso[1] = NULL;
    }
    fn_vGetViewportCoordinates(&vIcon1, &pcs->vViewFinderPosition, pcs->p_stViewport);
    MTH3D_M_vCopyVector(&vIcon2, &vIcon1);
    vIcon1.xX -= pcs->xViewFinderWidth_2;
    vIcon1.xY -= pcs->xViewFinderHeight_2;
    vIcon2.xX += pcs->xViewFinderWidth_2;
    vIcon2.xY += pcs->xViewFinderHeight_2;
    MTH3D_M_vSubVector(&vDir, &pcs->vViewFinderPosition, &vOrigin);
    MTH3D_M_vNormalizeVector(pcs->avExternDsgVarVector[0], &vDir);
    if (bFound)
    {
        AGO_vAddParticle(50, &stCamShooter_CV.vViewFinderRedIconUV1, &stCamShooter_CV.vViewFinderRedIconUV2, stCamShooter_CV.hVMTViewFinder_white, 0.0f);
        AGO_vSetIcon(pcs->iViewportIndex, pcs->iViewFinderIconId, &vIcon1.xX, &vIcon2.xX, 255.0f, stCamShooter_CV.hVMTViewFinder_red);
    }
    else
    {
        AGO_vAddParticle(50, &stCamShooter_CV.vViewFinderWhiteIconUV1, &stCamShooter_CV.vViewFinderWhiteIconUV2, stCamShooter_CV.hVMTViewFinder_white, 0.0f);
        AGO_vSetIcon(pcs->iViewportIndex, pcs->iViewFinderIconId, &vIcon1.xX, &vIcon2.xX, 255.0f, stCamShooter_CV.hVMTViewFinder_white);
    }
}

void FUN_004ecfb0(struct CAM_Shooter_* pcs)
{
    struct MTH3D_tdstVector_ vDiff;
    struct MTH3D_tdstVector_ vDir;
    struct MTH3D_tdstVector_ vIcon1;
    struct MTH3D_tdstVector_ vIcon2;
    struct MTH3D_tdstVector_ vOrigin;
    struct MTH3D_tdstVector_ vIntersect;
    struct MTH3D_tdstVector_ vCenter;
    struct MTH3D_tdstVector_ vNormal;
    float xNorm;
    float xDist;
    float xT;
    unsigned char bBack;
    int i;
    int bFound = 0;

    vDir.xX = pcs->vCameraSighting.xX;
    vDir.xY = pcs->vCameraSighting.xY;
    vDir.xZ = 0.0f;
    vDir.xZ = fn_xAngleVectorVertical(&pcs->vCameraSighting, &vDir) + pcs->xTheta_Default;
    MTH3D_M_vAddVector(&vOrigin, pcs->pTargetActor_position, &vVectorZ);
    xNorm = 200.0f / MTH3D_M_xNormVector(&vDir);
    MTH3D_M_vMulScalarVector(&vDir, xNorm, &vDir);
    *pcs->apExternDsgVarPerso[1] = NULL;
    fn_CollisionRayCast(pcs->pCamera, &vOrigin, &vDir, pcs->bAutoAim ? 2 : 0);
    if (g_hSuperObjectHit)
    {
        if (g_hSuperObjectHit->ulTypeOfLinkedObject == HIE_C_ulActor && g_hSuperObjectHit != pcs->pTargetSkin)
        {
            MTH3D_M_vCopyVector(&pcs->vViewFinderPosition, &g_hSuperObjectHit->hGlobalMatrix->stTransformMatrix.stCol_3);
            pcs->vViewFinderPosition.xZ += 1.0f;
            *pcs->apExternDsgVarPerso[1] = FUN_004eb690(pcs, g_hSuperObjectHit);
            bFound = 1;
        }
        else
        {
            MTH3D_M_vCopyVector(&pcs->vViewFinderPosition, &g_stCollideResultPoint);
            if (!pcs->bAutoAim)
            {
                MTH3D_M_vSubVector(&vDiff, &vOrigin, &g_stCollideResultPoint);
                xDist = MTH3D_M_xNormVector(&vDiff);
                for (i = 0; i < pcs->iNumberOfMainActors; i++)
                {
                    MTH3D_M_vAddVector(&vCenter, &pcs->apMainActors[i]->hGlobalMatrix->stTransformMatrix.stCol_3, &vVectorZ);
                    if (INT_fn_bIntersectSemiAxeWithSphere(&vOrigin, &vDir, &vCenter, 2.0f, &bBack, &xT, &vIntersect, &vNormal))
                    {
                        MTH3D_M_vSubVector(&vDiff, &vOrigin, &vIntersect);
                        xNorm = MTH3D_M_xNormVector(&vDiff);
                        if (xNorm < xDist)
                        {
                            MTH3D_M_vCopyVector(&pcs->vViewFinderPosition, &vIntersect);
                            xDist = xNorm;
                            bFound = 1;
                            *pcs->apExternDsgVarPerso[1] = pcs->apMainActors[i];
                        }
                    }
                }
            }
        }
    }
    else
    {
        MTH3D_M_vAddVector(&pcs->vViewFinderPosition, &vOrigin, &vDir);
        fn_GetPersoSighting(pcs->avExternDsgVarVector[0], pcs->pTargetActor);
    }
    fn_vGetViewportCoordinates(&vIcon1, &pcs->vViewFinderPosition, pcs->p_stViewport);
    MTH3D_M_vSubVector(&vDiff, &vIcon1, &pcs->v2DViewFinderPosition);
    if (MTH3D_M_xNormVector(&vDiff) > 3.0f)
    {
        MTH3D_M_vCopyVector(&pcs->v2DViewFinderPosition, &vIcon1);
    }
    else
    {
        MTH3D_M_vMulScalarVector(&vDiff, 0.5f, &vDiff);
        if (MTH3D_M_xNormVector(&vDiff) < 0.5)
        {
            MTH3D_M_vCopyVector(&pcs->v2DViewFinderPosition, &vIcon1);
        }
        else
        {
            MTH3D_M_vAddVector(&pcs->v2DViewFinderPosition, &pcs->v2DViewFinderPosition, &vDiff);
        }
    }
    MTH3D_M_vCopyVector(&vIcon2, &pcs->v2DViewFinderPosition);
    vIcon1.xX -= pcs->xViewFinderWidth_2;
    vIcon1.xY -= pcs->xViewFinderHeight_2;
    vIcon2.xX += pcs->xViewFinderWidth_2;
    vIcon2.xY += pcs->xViewFinderHeight_2;
    MTH3D_M_vSubVector(&vDir, &pcs->vViewFinderPosition, &vOrigin);
    MTH3D_M_vNormalizeVector(pcs->avExternDsgVarVector[0], &vDir);
    if (bFound)
    {
        AGO_vAddParticle(50, &stCamShooter_CV.vViewFinderRedIconUV1, &stCamShooter_CV.vViewFinderRedIconUV2, stCamShooter_CV.hVMTViewFinder_white, 0.0f);
        AGO_vSetIcon(pcs->iViewportIndex, pcs->iViewFinderIconId, &vIcon1.xX, &vIcon2.xX, 255.0f, stCamShooter_CV.hVMTViewFinder_red);
    }
    else
    {
        AGO_vAddParticle(50, &stCamShooter_CV.vViewFinderWhiteIconUV1, &stCamShooter_CV.vViewFinderWhiteIconUV2, stCamShooter_CV.hVMTViewFinder_white, 0.0f);
        AGO_vSetIcon(pcs->iViewportIndex, pcs->iViewFinderIconId, &vIcon1.xX, &vIcon2.xX, 255.0f, stCamShooter_CV.hVMTViewFinder_white);
    }
}

void FUN_004ed5e0(struct CAM_Shooter_* pcs)
{
    struct MTH3D_tdstVector_ vShiftPos;

    if (pcs->xDistMax < 4.0f && pcs->vNormalCollision.xZ > 0.0f)
    {
        vShiftPos.xX = hCineInfo->hCurrent->stShiftPos.xX;
        vShiftPos.xY = hCineInfo->hCurrent->stShiftPos.xY;
        vShiftPos.xZ = hCineInfo->hCurrent->stShiftPos.xZ + (4.0f - pcs->xDistMax) / 3.0f;
        fn_ChangeCameraVectorParameter(hCineInfo, eProc_Cam_ChangeShiftPos, 1, 1, &vShiftPos);
    }
}

__inline void fn_InitMarioMode(struct CAM_Shooter_* pcs)
{
    struct MTH3D_tdstVector_ vShiftPos;

    FUN_004eb560(pcs);
    CAM_fn_vSetResetInternalFlag(hCineInfo, &hCineInfo->hCurrent->uwIAFlags, &hCineInfo->hVisibility->uwIAFlags, &hCineInfo->hWork->uwIAFlags, 0, 0, 0x80);
    CAM_fn_vSetResetInternalFlag(hCineInfo, &hCineInfo->hCurrent->uwDNMFlags, &hCineInfo->hVisibility->uwDNMFlags, &hCineInfo->hWork->uwDNMFlags, 0, 0, 4);
    CAM_fn_vSetResetInternalFlag(hCineInfo, &hCineInfo->hCurrent->uwDNMFlags, &hCineInfo->hVisibility->uwDNMFlags, &hCineInfo->hWork->uwDNMFlags, 0, 0, 1);
    CAM_fn_vSetResetInternalFlag(hCineInfo, &hCineInfo->hCurrent->uwDNMFlags, &hCineInfo->hVisibility->uwDNMFlags, &hCineInfo->hWork->uwDNMFlags, 0, 0, 0x10);
    CAM_fn_vSetResetInternalFlag(hCineInfo, &hCineInfo->hCurrent->uwDNMFlags, &hCineInfo->hVisibility->uwDNMFlags, &hCineInfo->hWork->uwDNMFlags, 0, 0, 8);
    CAM_fn_vSetResetInternalFlag(hCineInfo, &hCineInfo->hCurrent->uwDNMFlags, &hCineInfo->hVisibility->uwDNMFlags, &hCineInfo->hWork->uwDNMFlags, 0, 0, 2);
    CAM_fn_vSetResetInternalFlag(hCineInfo, &hCineInfo->hCurrent->uwDNMFlags, &hCineInfo->hVisibility->uwDNMFlags, &hCineInfo->hWork->uwDNMFlags, 0, 0, 0x20);
    fn_ChangeCameraRealParameter(hCineInfo, eProc_Cam_ChangeAngularIncreaseSpeed, 0, 1, 0.5f);
    fn_ChangeCameraRealParameter(hCineInfo, eProc_Cam_ChangeAngularDecreaseSpeed, 0, 1, 0.5f);
    fn_ChangeCameraRealParameter(hCineInfo, eProc_Cam_ChangeLinearIncreaseSpeed, 0, 1, 5.0f);
    fn_ChangeCameraRealParameter(hCineInfo, eProc_Cam_ChangeLinearDecreaseSpeed, 0, 1, 0.0f);
    fn_ChangeCameraRealParameter(hCineInfo, eProc_Cam_ChangeLinearSpeed, 0, 1, 24.0f);
    fn_ChangeCameraRealParameter(hCineInfo, eProc_Cam_ChangeTargetSpeed, 0, 1, 24.0f);
    CAM_fn_vSetResetInternalFlag(hCineInfo, &hCineInfo->hCurrent->uwDNMFlags, &hCineInfo->hVisibility->uwDNMFlags, &hCineInfo->hWork->uwDNMFlags, 0, 1, 0x40);
    CAM_fn_vSetResetInternalFlag(hCineInfo, &hCineInfo->hCurrent->uwIAFlags, &hCineInfo->hVisibility->uwIAFlags, &hCineInfo->hWork->uwIAFlags, 0, 1, 8);
    fn_ChangeCameraRealParameter(hCineInfo, eProc_Cam_ChangeAngleAlpha, 0, 1, 0.0f);
    if (GAM_MultiVP_fn_ucGetNumberOfPlayers() == 2)
    {
        vShiftPos.xX = 0.0f;
        vShiftPos.xY = 0.0f;
        vShiftPos.xZ = 4.5f;
    }
    else
    {
        vShiftPos.xX = 0.0f;
        vShiftPos.xY = 0.0f;
        vShiftPos.xZ = 3.0f;
    }
    fn_ChangeCameraVectorParameter(hCineInfo, eProc_Cam_ChangeShiftPos, 0, 1, &vShiftPos);

    pcs->xTheta_Default = stCamShooter_CV.xTheta_Init_mario;
    pcs->xTheta_Min = -0.6f;
    pcs->xTheta_Max = 1.3f;
    pcs->xDistMax = pcs->xDistMax_Default = stCamShooter_CV.xDistMax_Init_mario;
    pcs->xTheta_User = pcs->xTheta_Current = pcs->xTheta_Default;
    fn_ChangeCameraRealParameter(hCineInfo, eProc_Cam_ChangeAngleTheta, 0, 1, pcs->xTheta_Current);
    pcs->bIsBot = *pcs->abExternDsgVarBoolean[4];
}

void fn_GetTheoreticalPosition_UsingRealPosition(struct MTH3D_tdstVector_* vTPosition, struct CAM_Shooter_* pcs, unsigned int iMode)
{
    struct MTH3D_tdstVector_ vHorizon;
    struct MTH3D_tdstVector_ vDiff;
    struct MTH3D_tdstVector_ vCenter;
    struct MTH3D_tdstVector_* p_vShift;
    float xNorm;

    if (iMode == 0)
        p_vShift = &hCineInfo->hCurrent->stShiftPos;
    else
        p_vShift = &hCineInfo->hWork->stShiftPos;
    MTH3D_M_vAddVector(&vCenter, pcs->pTargetActor_position, p_vShift);
    MTH3D_M_vSubVector(&vDiff, pcs->vCameraPosition, &vCenter);
    vDiff.xZ = 0.0f;
    xNorm = MTH3D_M_xNormVector(&vDiff);
    if (xNorm == 0.0f)
    {
        MTH3D_M_vCopyVector(vTPosition, pcs->vCameraPosition);
        return;
    }
    xNorm = pcs->xDistMax / xNorm;
    MTH3D_M_vMulScalarVector(&vDiff, xNorm, &vDiff);
    fn_GetPersoNegativeSighting(&vHorizon, pcs->pCamera);
    vHorizon.xZ = 0.0f;
    fn_RotateVectorByAngle(&vHorizon, -1.5707964f, &vVectorZ);
    MTH3D_M_vQuickNormalizeVector(&vHorizon, &vHorizon);
    fn_RotateVectorByAngle(&vDiff, pcs->bObstacleCollision ? pcs->xTheta_Imposed : pcs->xTheta_User, &vHorizon);
    MTH3D_M_vAddVector(vTPosition, &vCenter, &vDiff);
}

void FUN_004edb90(struct MTH3D_tdstVector_* vTPosition, struct CAM_Shooter_* pcs, unsigned int iMode)
{
    struct MTH3D_tdstVector_* p_vShift;
    struct MTH3D_tdstVector_ vCenter;
    struct MTH3D_tdstVector_ vDiff;
    struct MTH3D_tdstVector_ vHorizon;

    if (iMode == 0)
        p_vShift = &hCineInfo->hCurrent->stShiftPos;
    else
        p_vShift = &hCineInfo->hWork->stShiftPos;
    MTH3D_M_vAddVectorASM(&vCenter, pcs->pTargetActor_position, p_vShift);
    MTH3D_M_vMulScalarVector(&vDiff, pcs->xDistMax, &pcs->vRefAxis);
    MTH3D_M_vCopyVector(&vHorizon, &pcs->vRefAxis);
    fn_RotateVectorByAngle(&vHorizon, -1.5707964f, &vVectorZ);
    fn_RotateVectorByAngle(&vDiff, pcs->xTheta_User, &vHorizon);
    MTH3D_M_vAddVectorASM(vTPosition, &vCenter, &vDiff);
}

float FUN_004edcb0(struct CAM_Shooter_* pcs)
{
    float xDist;

    if (pcs->xTheta_User < pcs->xTheta_Default)
        xDist = (pcs->xTheta_User - pcs->xTheta_Min) * (pcs->xDistMax_Default - 4.5) / (pcs->xTheta_Default - pcs->xTheta_Min) + 4.5;
    else
        xDist = (pcs->xTheta_User - pcs->xTheta_Max) * (pcs->xDistMax_Default - 2.0f) / (pcs->xTheta_Default - pcs->xTheta_Max) + 2.0f;
    if (xDist > pcs->xDistMax_Default)
        xDist = pcs->xDistMax_Default;
    return xDist;
}

void fn_PutCameraAgainstWall(struct CAM_Shooter_* pcs, struct MTH3D_tdstVector_* p_vOrigin, float xDistanceToTarget)
{
    struct MTH3D_tdstVector_ vRayCast;
    struct MTH3D_tdstVector_ vTemp;
    struct MTH3D_tdstVector_ vHorizon;
    float xFactor;
    float xAngle;
    float xTheoreticalDistance;
    float xNewTheta;
    static float xMultiplier = 1.0f;

    xAngle = MTH_M_xAbs(fn_xAngleVectorVertical(&pcs->vNormalCollision, &vVectorZ));
    if (xAngle < 0.7853982f || xAngle > 2.3561945f)
    {
        pcs->xDistMax = xDistanceToTarget;
        pcs->xTheta_Imposed = pcs->xTheta_User;
    }
    else
    {
        xTheoreticalDistance = pcs->xDistMax_Default + 0.6f;
        xFactor = (xTheoreticalDistance - xDistanceToTarget) / xTheoreticalDistance;
        if (xFactor < 0.0f)
            xFactor = 0.0f;
        else
            xFactor *= xMultiplier;
        xNewTheta = (1.0f - pcs->xTheta_Default) * xFactor + pcs->xTheta_Default;
        if (xNewTheta > 1.0f)
            xNewTheta = 1.0f;
        pcs->xTheta_Imposed = xNewTheta;
        MTH3D_M_vCopyVector(&vRayCast, &pcs->vRayCastDirection);
        vRayCast.xZ = 0.0f;
        if (MTH3D_M_bIsNullVector(&vRayCast))
            fn_GetPersoNegativeSighting(&vRayCast, pcs->pTargetActor);
        MTH3D_M_vMulScalarVector(&vRayCast, xTheoreticalDistance / MTH3D_M_xNormVector(&vRayCast), &vRayCast);
        MTH3D_M_vCopyVector(&vHorizon, &pcs->vRefAxis);
        fn_RotateVectorByAngle(&vHorizon, -1.5707964f, &vVectorZ);
        fn_RotateVectorByAngle(&vRayCast, xNewTheta, &vHorizon);
        fn_CollisionRayCast(pcs->pCamera, &pcs->vRayCastOrigin, &vRayCast, 0);
        if (MTH3D_M_bIsNullVector(&g_stCollideResultPoint))
            pcs->xDistMax = pcs->xDistMax_Default;
        else
        {
            MTH3D_M_vSubVectorASM(&vTemp, &g_stCollideResultPoint, &pcs->vRayCastOrigin);
            pcs->xDistMax = MTH3D_M_xNormVector(&vTemp) - 0.6f;
            if (pcs->xDistMax < pcs->xDistMax_Default)
            {
                pcs->bObstacleCollision = 1;
                if (pcs->xDistMax < 1.0f)
                    pcs->xDistMax = 1.0f;
            }
            else
                pcs->xDistMax = pcs->xDistMax_Default;
        }
    }
}

void fn_CreateRaycastDirection(struct CAM_Shooter_* pcs, struct MTH3D_tdstVector_* vRayCastDirection, struct MTH3D_tdstVector_* vCentralSegment, struct MTH3D_tdstVector_* p_vShift)
{
    struct MTH3D_tdstVector_ vTemp;
    float xNorm;

    MTH3D_M_vCopyVector(vRayCastDirection, vCentralSegment);
    if ((xNorm = MTH3D_M_xNormVector(vRayCastDirection)) != 0.0f)
    {
        MTH3D_M_vMulScalarVector(vRayCastDirection, pcs->xDistMax_Default / xNorm + 0.6f, vRayCastDirection);
    }
    else
    {
        fn_GetPersoNegativeSighting(&vTemp, pcs->pCamera);
        MTH3D_M_vMulScalarVector(vRayCastDirection, pcs->xDistMax_Default + 0.6f, &vTemp);
    }
}

unsigned char fn_MarioMode(struct CAM_Shooter_* pcs)
{
    float xSpeed;

    CSH_fn_vCheckRestart(pcs);
    if (*pcs->abExternDsgVarBoolean[0] && !pcs->bIsBot)
        return 3;
    CSH_fn_vReadInputs(pcs);

    pcs->xTheta_Default = stCamShooter_CV.xTheta_Init_mario;
    pcs->xTheta_Min = -0.6f;
    pcs->xTheta_Max = 1.3f;
    pcs->xDistMax_Default = stCamShooter_CV.xDistMax_Init_mario;
    pcs->xDistMax = stCamShooter_CV.xDistMax_Init_mario;
    fn_GetPersoSighting(&pcs->vCameraSighting, pcs->pCamera);
    FUN_004ee6e0(pcs);

    if (FUN_004eb630(pcs->pTargetActor, pcs->pMAComport_Climb))
    {
        pcs->xDistMax_Default = stCamShooter_CV.xDistMax_Init_Climb;
        pcs->xDistMax = stCamShooter_CV.xDistMax_Init_Climb;
        if (!pcs->bWasClimbing)
        {
            pcs->bWasClimbing = 1;
            pcs->bStartAlignCamera = 1;
        }
    }
    else
    {
        pcs->bWasClimbing = 0;
        if (pcs->bLowCeiling)
        {
            CAM_fn_vSetResetInternalFlag(hCineInfo, &hCineInfo->hCurrent->uwIAFlags, &hCineInfo->hVisibility->uwIAFlags, &hCineInfo->hWork->uwIAFlags, 1, 1, 0x80);
            pcs->xTheta_Default = 0.1f;
            bMovedCameraY = 0;
        }
        else if (!fn_bCollideWithGround(pcs->pTargetSkin) && pcs->pTargetActor_speed->xZ < -0.2 && !FUN_004eb630(pcs->pTargetActor, pcs->pMAComport_Climb))
        {
            CAM_fn_vSetResetInternalFlag(hCineInfo, &hCineInfo->hCurrent->uwIAFlags, &hCineInfo->hVisibility->uwIAFlags, &hCineInfo->hWork->uwIAFlags, 1, 1, 0x80);
            CAM_fn_vSetResetInternalFlag(hCineInfo, &hCineInfo->hCurrent->uwDNMFlags, &hCineInfo->hVisibility->uwDNMFlags, &hCineInfo->hWork->uwDNMFlags, 1, 1, 0x20);
            CAM_fn_vSetResetInternalFlag(hCineInfo, &hCineInfo->hCurrent->uwDNMFlags, &hCineInfo->hVisibility->uwDNMFlags, &hCineInfo->hWork->uwDNMFlags, 1, 1, 2);
            xSpeed = MTH3D_M_xNormVector(pcs->pTargetActor_speed) * 1.1;
            fn_ChangeCameraRealParameter(hCineInfo, eProc_Cam_ChangeLinearSpeed, 1, 1, xSpeed);
            fn_ChangeCameraRealParameter(hCineInfo, eProc_Cam_ChangeTargetSpeed, 1, 1, xSpeed);
        }
        else
            pcs->bRaiseCamera = 0;
    }

    CSH_fn_vComputeTargetAngle(pcs);
    FUN_004eed30(pcs);
    if (!bGCubeVersion)
        FUN_004eea00(pcs);
    if (!pcs->bAlignCamera)
        FUN_004eeb40(pcs);
    if (fn_bCollideWithGround(pcs->pTargetSkin) && MTH_M_xAbs(pcs->xTargetAngle) > 1.9634954f)
        CAM_fn_vSetResetInternalFlag(hCineInfo, &hCineInfo->hCurrent->uwIAFlags, &hCineInfo->hVisibility->uwIAFlags, &hCineInfo->hWork->uwIAFlags, 1, 1, 0x80);
    FUN_004edb90(&pcs->vTheoreticalPosition, pcs, 0);
    FUN_004eef80(pcs);
    FUN_004efb90(pcs);
    FUN_004efd80(pcs);
    xSpeed = FUN_004edcb0(pcs);
    if (xSpeed < pcs->xDistMax)
        pcs->xDistMax = xSpeed;
    FUN_004eff40(pcs);
    if (!pcs->bFastAlign)
    {
        xSpeed = MTH_M_xSqrt(pcs->xDistMax / 10.0f) * 3.5;
        if (xSpeed > 3.5 || bMovedCameraX || bMovedCameraY)
            xSpeed = 3.5f;
        else if (xSpeed < 1.0f)
            xSpeed = 1.0f;
        fn_ChangeCameraRealParameter(hCineInfo, eProc_Cam_ChangeAngularSpeed, 0, 1, xSpeed);
    }
    FUN_004f0070(pcs);
    MTH3D_M_vCopyVector(&pcs->vOldPosition, pcs->vCameraPosition);
    MTH3D_M_vCopyVector(&pcs->vOldSighting, &pcs->vCameraSighting);
    return 0;
}

__inline float CSH_fn_xGetAngleTheta(struct tdstCineinfo_* hCineInfo)
{
    return hCineInfo->hCurrent->xAngleTheta;
}

__inline void CSH_fn_vUpdateViewFinder(struct CAM_Shooter_* pcs)
{
    struct MTH3D_tdstVector_ vDir;
    struct MTH3D_tdstVector_ vPos;
    struct MTH3D_tdstVector_ vLocked;
    struct MTH3D_tdstVector_ vIcon2;
    struct MTH3D_tdstVector_ vIcon1;
    struct MTH3D_tdstVector_ vSighting;
    struct MTH3D_tdstVector_ vHorizon;
    struct MTH3D_tdstVector_ vTemp;
    float xNorm;

    MTH3D_M_vCopyVector(&vPos, pcs->pTargetActor_position);
    vPos.xZ += 1.0f;
    if (*pcs->abExternDsgVarBoolean[1])
    {
        pcs->pLockedActor = *pcs->apExternDsgVarPerso[0];
        if (fn_bIsValidObject(pcs->pLockedActor))
        {
            AGO_vAddParticle(50, &stCamShooter_CV.vViewFinderRedIconUV1, &stCamShooter_CV.vViewFinderRedIconUV2, stCamShooter_CV.hVMTViewFinder_white, 0.0f);
            MTH3D_M_vCopyVector(&vLocked, &pcs->pLockedActor->hGlobalMatrix->stTransformMatrix.stCol_3);
            vLocked.xZ += 1.0f;
            MTH3D_M_vSubVector(&vDir, &vLocked, &vPos);
            vTemp.xX = vDir.xX;
            vTemp.xY = vDir.xY;
            vTemp.xZ = 0.0f;
            fn_GetPersoSighting(&vSighting, pcs->pTargetActor);
            xNorm = MTH3D_M_xNormVector(&vTemp);
            MTH3D_M_vMulScalarVector(&vDir, xNorm, &vSighting);
            vDir.xZ = vLocked.xZ - vPos.xZ;
            if (pcs->xAlphaLock != 0.0f)
                fn_RotateVectorByAngle(&vDir, pcs->xAlphaLock, &vVectorZ);
            if (pcs->xThetaLock != 0.0f)
            {
                fn_GetPersoHorizon(&vHorizon, pcs->pCamera);
                fn_RotateVectorByAngle(&vDir, pcs->xThetaLock, &vHorizon);
            }
            MTH3D_M_vAddVector(&pcs->vViewFinderPosition, &vPos, &vDir);
        }
        else
            AGO_vAddParticle(50, &stCamShooter_CV.vViewFinderWhiteIconUV1, &stCamShooter_CV.vViewFinderWhiteIconUV2, stCamShooter_CV.hVMTViewFinder_white, 0.0f);
    }
    else
    {
        AGO_vAddParticle(50, &stCamShooter_CV.vViewFinderWhiteIconUV1, &stCamShooter_CV.vViewFinderWhiteIconUV2, stCamShooter_CV.hVMTViewFinder_white, 0.0f);
        fn_GetPersoSighting(&vDir, pcs->pTargetActor);
        if (pcs->xAlphaLock != 0.0f)
            fn_RotateVectorByAngle(&vDir, pcs->xAlphaLock, &vVectorZ);
        if (pcs->xThetaLock != 0.0f)
        {
            fn_GetPersoHorizon(&vHorizon, pcs->pCamera);
            fn_RotateVectorByAngle(&vDir, pcs->xThetaLock, &vHorizon);
        }
        MTH3D_M_vMulScalarVector(&vDir, 5.0f, &vDir);
        MTH3D_M_vAddVector(&pcs->vViewFinderPosition, &vPos, &vDir);
    }
    fn_vGetViewportCoordinates(&pcs->v2DViewFinderPosition, &pcs->vViewFinderPosition, pcs->p_stViewport);
    if (pcs->v2DViewFinderPosition.xX < -5.0f || pcs->v2DViewFinderPosition.xX > 105.0f || pcs->v2DViewFinderPosition.xY < 0.0f)
    {
        pcs->v2DViewFinderPosition.xX = -300.0f;
        pcs->v2DViewFinderPosition.xY = -300.0f;
        pcs->v2DViewFinderPosition.xZ = 0.0f;
        fn_GetPersoSighting(pcs->avExternDsgVarVector[0], pcs->pTargetActor);
    }
    else
    {
        MTH3D_M_vSubVector(&vDir, &pcs->vViewFinderPosition, &vPos);
        MTH3D_M_vNormalizeVector(pcs->avExternDsgVarVector[0], &vDir);
    }
    MTH3D_M_vCopyVector(&vIcon1, &pcs->v2DViewFinderPosition);
    vIcon2.xX = pcs->v2DViewFinderPosition.xX - pcs->xViewFinderWidth_2;
    vIcon2.xY = pcs->v2DViewFinderPosition.xY - pcs->xViewFinderHeight_2;
    vIcon1.xX += pcs->xViewFinderWidth_2;
    vIcon1.xY += pcs->xViewFinderHeight_2;
    AGO_vSetIcon(pcs->iViewportIndex, pcs->iViewFinderIconId, &vIcon2.xX, &vIcon1.xX, 255.0f, stCamShooter_CV.hVMTViewFinder_red);
}

void FUN_004ee6e0(struct CAM_Shooter_* pcs)
{
    struct MTH3D_tdstVector_ vTemp1;
    struct MTH3D_tdstVector_ vTemp2;
    float xSpeedX;
    float xSpeedY;

    if (bMovedCameraX)
    {
        if (lInputAxisV < 0)
            xSpeedX = (float)(lInputAxisV + 25);
        else
            xSpeedX = (float)(lInputAxisV - 25);
    }
    else
        xSpeedX = 0.0f;
    if (bMovedCameraY)
    {
        if (lInputAxisZ < 0)
            xSpeedY = (float)(25 - lInputAxisZ);
        else
            xSpeedY = (float)(-25 - lInputAxisZ);
    }
    else
        xSpeedY = 0.0f;
    fn_GetPersoHorizon(&vTemp1, pcs->pCamera);
    MTH3D_M_vMulScalarVector(&vTemp1, xSpeedX, &vTemp1);
    fn_GetPersoBanking(&vTemp2, pcs->pCamera);
    MTH3D_M_vMulScalarVector(&vTemp2, xSpeedY, &vTemp2);
    MTH3D_M_vAddVector(&pcs->vProposedSpeed, &vTemp1, &vTemp2);
    if (!MTH3D_M_bIsNullVector(&pcs->vProposedSpeed))
        MTH3D_M_vNormalizeVector(&pcs->vProposedSpeed, &pcs->vProposedSpeed);
    if (pcs->bAlignCamera)
    {
        fn_GetPersoHorizon(&pcs->vActualSpeed, pcs->pCamera);
        if (pcs->xTargetAngle > 0.0f)
        {
            MTH3D_M_vNegVector(&pcs->vActualSpeed, &pcs->vActualSpeed);
        }
    }
    else
    {
        MTH3D_M_vSubVector(&pcs->vActualSpeed, &pcs->vOldSighting, &pcs->vCameraSighting);
        if (MTH3D_M_xNormVector(&pcs->vActualSpeed) > 0.01)
        {
            MTH3D_M_vNormalizeVector(&pcs->vActualSpeed, &pcs->vActualSpeed);
        }
        else
        {
            MTH3D_M_vNullVector(&pcs->vActualSpeed);
        }
    }
}

void FUN_004eea00(struct CAM_Shooter_* pcs)
{
    float xDelta;
    float xDefault;

    if (!pcs->bIsDigitalInput)
    {
        xDefault = pcs->xTheta_Default;
        if (!bMovedCameraY)
        {
            pcs->xDeltaTheta_User *= 0.5f;
            xDelta = pcs->xDeltaTheta_User;
            if (MTH_M_xAbs(xDelta) < 0.05)
            {
                pcs->xDeltaTheta_User = 0.0f;
                pcs->xTheta_User = xDefault;
            }
            else
                pcs->xTheta_User = xDelta + xDefault;
        }
        else
        {
            xDelta = (float)lInputAxisZ;
            if (xDelta < 0.0f)
                xDelta += 12.0f;
            else
                xDelta -= 12.0f;
            xDelta = xDelta * g_stEngineStructure.stEngineTimer.ulUsefulDeltaTime / 13000.0;
            pcs->xDeltaTheta_User -= xDelta * MTH_M_xAbs(xDelta);
            pcs->xTheta_User = pcs->xDeltaTheta_User + xDefault;
        }
    }
    if (pcs->xTheta_User > pcs->xTheta_Max)
    {
        pcs->xTheta_User = pcs->xTheta_Max;
        pcs->xDeltaTheta_User = pcs->xTheta_Max - pcs->xTheta_Default;
    }
    else if (pcs->xTheta_User < pcs->xTheta_Min)
    {
        pcs->xTheta_User = pcs->xTheta_Min;
        pcs->xDeltaTheta_User = pcs->xTheta_Min - pcs->xTheta_Default;
    }
}

void FUN_004eeb40(struct CAM_Shooter_* pcs)
{
    if (bMovedCameraX)
    {
        CAM_fn_vSetResetInternalFlag(hCineInfo, &hCineInfo->hCurrent->uwIAFlags, &hCineInfo->hVisibility->uwIAFlags, &hCineInfo->hWork->uwIAFlags, 1, 1, 0x80);
        CAM_fn_vSetResetInternalFlag(hCineInfo, &hCineInfo->hCurrent->uwDNMFlags, &hCineInfo->hVisibility->uwDNMFlags, &hCineInfo->hWork->uwDNMFlags, 1, 0, 4);
        fn_ChangeCameraRealParameter(hCineInfo, eProc_Cam_ChangeAngularSpeed, 1, 1, 6.0f);
        fn_ChangeCameraRealParameter(hCineInfo, eProc_Cam_ChangeLinearSpeed, 1, 1, 67.0f);
        pcs->ulAlignDelayTime = 0;
        fn_RotateVectorByAngle(&pcs->vRefAxis, (lInputAxisV > 0 ? lInputAxisV - 12 : lInputAxisV + 12) * -0.000025 * g_stEngineStructure.stEngineTimer.ulUsefulDeltaTime, &vVectorZ);
    }
    else if (!pcs->bSideCollision)
    {
        fn_GetPersoNegativeSighting(&pcs->vRefAxis, pcs->pCamera);
        pcs->vRefAxis.xZ = 0.0f;
        if (MTH3D_M_bIsNullVector(&pcs->vRefAxis))
            fn_GetPersoNegativeSighting(&pcs->vRefAxis, pcs->pTargetActor);
        else
            MTH3D_M_vNormalizeVector(&pcs->vRefAxis, &pcs->vRefAxis);
    }
}

void FUN_004eed30(struct CAM_Shooter_* pcs)
{
    struct MTH3D_tdstVector_ vShift;
    struct MTH3D_tdstVector_ vDir;
    struct MTH3D_tdstVector_ vSighting;
    float xAngle;
    float xNorm;

    xAngle = MTH_M_xAbs(pcs->xTargetAngle);
    if (bGCubeVersion)
    {
        MTH3D_M_vSubVector(&vDir, pcs->vCameraPosition, pcs->pTargetActor_position);
        fn_GetPersoSighting(&vSighting, pcs->pTargetActor);
        xAngle = MTH_M_xAbs(fn_xAngleVectorXOY(&vSighting, &vDir));
        if (xAngle >= 0.17453292f && xAngle <= 2.9670596f)
        {
            xNorm = MTH3D_M_xNormVector(pcs->pTargetActor_speed);
            vShift.xX = 0.0f;
            vShift.xZ = -0.5f;
            vShift.xY = (xAngle < 1.5707964f ? xAngle - 0.7853982f : 2.6179938f - xAngle) * xNorm / -1.5707964f;
            fn_ChangeCameraVectorParameter(hCineInfo, eProc_Cam_ChangeShiftTarget, 1, 1, &vShift);
        }
        else if (xAngle < 0.7853982f)
        {
            vShift.xY = 0.0f;
            vShift.xX = 0.0f;
            vShift.xZ = -2.0f;
            fn_ChangeCameraVectorParameter(hCineInfo, eProc_Cam_ChangeShiftTarget, 1, 1, &vShift);
        }
    }
    else if (xAngle > 0.7853982f && xAngle < 2.3561945f)
    {
        xAngle = 0.7853982f - MTH_M_xAbs(xAngle - 1.5707964f);
        vShift.xZ = 0.0f;
        vShift.xX = 0.0f;
        xNorm = MTH3D_M_xNormVector(pcs->pTargetActor_speed);
        vShift.xY = -(xNorm * xAngle) / 1.7;
        fn_ChangeCameraVectorParameter(hCineInfo, eProc_Cam_ChangeShiftTarget, 1, 1, &vShift);
    }
}

void FUN_004eef80(struct CAM_Shooter_* pcs)
{
    struct MTH3D_tdstVector_ vCentralSegment;
    struct MTH3D_tdstVector_ vRayCastDirection1;
    struct MTH3D_tdstVector_ vRayCastDirection2;
    struct MTH3D_tdstVector_ vOrigin;
    struct MTH3D_tdstVector_ vTemp;
    struct MTH3D_tdstVector_ vDir;
    struct MTH3D_tdstVector_ vHorizon;
    struct MTH3D_tdstVector_ vOrigin1;
    struct MTH3D_tdstVector_ vOrigin2;
    struct MTH3D_tdstVector_ vShift;
    float xAngle;
    float xAngleXOY;
    float xDist1;
    float xDist2;
    float xDistance;
    int bOk;
    unsigned char bOtherWall;
    int bWall;
    int bHit1;
    int bHit2;

    MTH3D_M_vCopyVector(&vOrigin, pcs->pTargetActor_position);
    MTH3D_M_vMulScalarVector(&vShift, -hCineInfo->hWork->stShiftTarget.xY, &pcs->vCameraSighting);
    MTH3D_M_vAddVector(&vOrigin, &vShift, &vOrigin);
    vOrigin.xZ += (FUN_004eb630(pcs->pTargetActor, pcs->pMAComport_Hang) || FUN_004eb630(pcs->pTargetActor, pcs->pMAComport_Climb)) ? 3.5 : 1.5;
    if (pcs->bAlignCamera && !pcs->bObstacleCollision)
    {
        fn_GetTheoreticalPosition_UsingRealPosition(&vTemp, pcs, 0);
        MTH3D_M_vSubVector(&vCentralSegment, &vTemp, &vOrigin);
    }
    else
    {
        MTH3D_M_vSubVector(&vCentralSegment, &pcs->vTheoreticalPosition, &vOrigin);
    }

    if (!MTH3D_M_bIsNullVector(&pcs->vProposedSpeed))
    {
        MTH3D_M_vNormalizeVector(&vDir, &pcs->vProposedSpeed);
        bOk = 1;
    }
    else if (!MTH3D_M_bIsNullVector(&pcs->vActualSpeed))
    {
        MTH3D_M_vNormalizeVector(&vDir, &pcs->vActualSpeed);
        bOk = 1;
    }
    else
    {
        MTH3D_M_vNullVector(&vDir);
        bOk = 0;
    }
    if (bOk)
        bOk = MTH_M_xAbs(MTH3D_M_xDotProductVector(&pcs->vCameraSighting, &vDir)) < 0.95;
    fn_GetPersoHorizon(&vHorizon, pcs->pCamera);
    if (!pcs->bObstacleCollision && bOk)
    {
        pcs->iIndexSector = (long)(fn_xAngleVectorVertical(&vDir, &vHorizon) * 0.63661975f);
        xAngle = pcs->iIndexSector * 1.5707964f;
        MTH3D_M_vCopyVector(&pcs->vCheckCollisionShift, &vHorizon);
        MTH3D_M_vCopyVector(&pcs->vCheckCollisionShift1, &vHorizon);
        if (xAngle >= 0.0f)
        {
            fn_RotateVectorByAngle(&pcs->vCheckCollisionShift, xAngle + 0.643501f, &pcs->vCameraSighting);
            fn_RotateVectorByAngle(&pcs->vCheckCollisionShift1, xAngle - 0.643501f, &pcs->vCameraSighting);
        }
        else
        {
            fn_RotateVectorByAngle(&pcs->vCheckCollisionShift, xAngle - 0.643501f, &pcs->vCameraSighting);
            fn_RotateVectorByAngle(&pcs->vCheckCollisionShift1, xAngle + 0.643501f, &pcs->vCameraSighting);
        }
        if (GAM_MultiVP_fn_ucGetNumberOfPlayers() == 2)
        {
            pcs->vCheckCollisionShift1.xZ *= 2.0f;
            pcs->vCheckCollisionShift.xZ *= 2.0f;
        }
    }
    fn_CreateRaycastDirection(pcs, &vRayCastDirection1, &vCentralSegment, &pcs->vCheckCollisionShift);
    fn_CreateRaycastDirection(pcs, &vRayCastDirection2, &vCentralSegment, &pcs->vCheckCollisionShift1);

    MTH3D_M_vCopyVector(&vOrigin1, &vOrigin);
    fn_CollisionRayCast(pcs->pCamera, &vOrigin1, &vRayCastDirection1, 0);
    bHit1 = !MTH3D_M_bIsNullVector(&g_stCollideResultPoint);
    MTH3D_M_vSubVector(&vTemp, &vOrigin1, &g_stCollideResultPoint);
    xDist1 = MTH3D_M_xNormVector(&vTemp);
    MTH3D_M_vCopyVector(&pcs->vNormalCollision, &g_stCollideResultVector);
    MTH3D_M_vCopyVector(&pcs->vCollisionPoint, &g_stCollideResultPoint);

    MTH3D_M_vCopyVector(&vOrigin2, &vOrigin);
    fn_CollisionRayCast(pcs->pCamera, &vOrigin2, &vRayCastDirection2, 0);
    MTH3D_M_vSubVector(&vTemp, &vOrigin2, &g_stCollideResultPoint);
    xDist2 = MTH3D_M_xNormVector(&vTemp);
    bHit2 = !MTH3D_M_bIsNullVector(&g_stCollideResultPoint);
    pcs->bCollision = bHit1 || bHit2;
    if ((xDist1 > xDist2 || !bHit1) && bHit2)
    {
        MTH3D_M_vCopyVector(&pcs->vNormalCollision, &g_stCollideResultVector);
        MTH3D_M_vCopyVector(&pcs->vCollisionPoint, &g_stCollideResultPoint);
        MTH3D_M_vCopyVector(&pcs->vRayCastDirection, &vRayCastDirection2);
        MTH3D_M_vCopyVector(&pcs->vRayCastOrigin, &vOrigin2);
    }
    else
    {
        MTH3D_M_vCopyVector(&pcs->vRayCastOrigin, &vOrigin1);
        MTH3D_M_vCopyVector(&pcs->vRayCastDirection, &vRayCastDirection1);
    }

    if (pcs->bCollision)
    {
        MTH3D_M_vSubVector(&vTemp, &vOrigin, &pcs->vCollisionPoint);
        xAngle = MTH_M_xAbs(3.1415927f - fn_xAngleVectorVertical(&pcs->vRayCastDirection, &pcs->vCameraSighting));
        xDistance = MTH3D_M_xNormVector(&vTemp) * MTH_M_xCos(xAngle);
        MTH3D_M_vAddVector(&vTemp, &pcs->vRayCastOrigin, &pcs->vRayCastDirection);
        MTH3D_M_vNegVector(&vRayCastDirection1, &pcs->vRayCastDirection);
        fn_CollisionRayCast(pcs->pCamera, &vTemp, &vRayCastDirection1, 0);
        bOtherWall = !MTH3D_M_bIsNullVector(&g_stCollideResultVector) && !MTH3D_M_bEqualVector(&pcs->vNormalCollision, &g_stCollideResultVector);
        if (bOtherWall)
        {
            if (!bMovedCameraX)
            {
                xAngle = MTH_M_xAbs(fn_xAngleVectorVertical(&pcs->vNormalCollision, &g_stCollideResultVector));
                xAngleXOY = MTH_M_xAbs(fn_xAngleVectorXOY(&pcs->vNormalCollision, &g_stCollideResultVector));
                bWall = (xAngle < 0.7853982f || xAngle > 2.3561945f) && xAngleXOY < 2.3561945f;
                if (bWall)
                {
                    if (MTH3D_M_xNormVector(pcs->pTargetActor_speed) > 0.1)
                    {
                        if (!pcs->bAlignCamera)
                            pcs->bStartAlignCamera = 1;
                        pcs->bObstacleCollision = 0;
                    }
                    else
                        fn_PutCameraAgainstWall(pcs, &vOrigin, xDistance);
                }
                else
                {
                    fn_xAngleVectorVertical(&g_stCollideResultVector, &vVectorZ);
                    MTH3D_M_vSubVector(&vTemp, &g_stCollideResultPoint, pcs->vCameraPosition);
                    if (lInputAxisZ > 25 || pcs->bObstacleCollision)
                        fn_PutCameraAgainstWall(pcs, &vOrigin, xDistance);
                    else
                    {
                        fn_GetPersoNegativeSighting(&vRayCastDirection1, pcs->pTargetActor);
                        MTH3D_M_vMulScalarVector(&vRayCastDirection1, pcs->xDistMax_Default, &vRayCastDirection1);
                        fn_CollisionRayCast(pcs->pCamera, &vOrigin, &vRayCastDirection1, 0);
                        if (MTH3D_M_bIsNullVector(&g_stCollideResultPoint))
                        {
                            if (!pcs->bAlignCamera)
                                pcs->bStartAlignCamera = 1;
                            pcs->bObstacleCollision = 0;
                        }
                        else
                            fn_PutCameraAgainstWall(pcs, &vOrigin, xDistance);
                    }
                }
            }
            else
                fn_PutCameraAgainstWall(pcs, &vOrigin, xDistance);
        }
        else
            fn_PutCameraAgainstWall(pcs, &vOrigin, xDistance);
    }
    else
        pcs->bObstacleCollision = 0;
}

void FUN_004efb90(struct CAM_Shooter_* pcs)
{
    struct MTH3D_tdstVector_ vDir;

    if (!bMovedX && !bMovedY && !bMovedCameraX && !bMovedCameraY)
    {
        if ((float)(g_stEngineStructure.stEngineTimer.ulCurrentTimerCount - pcs->ulAlignDelayTime) > xCameraDelayAlign || *pcs->abExternDsgVarBoolean[2])
        {
            pcs->ulAlignDelayTime = g_stEngineStructure.stEngineTimer.ulCurrentTimerCount;
            pcs->bAutoAlign = 1;
            pcs->bStartAlignCamera = 1;
        }
        else if (FUN_004eb630(pcs->pTargetActor, pcs->pMAComport_Climb))
            fn_GetPersoNegativeSighting(&pcs->vRefAxis, pcs->pTargetActor);
    }
    else
        pcs->ulAlignDelayTime = g_stEngineStructure.stEngineTimer.ulCurrentTimerCount;

    if (pcs->bStartAlignCamera)
    {
        if (!pcs->bAlignCamera)
        {
            pcs->bAlignCamera = 1;
            fn_GetPersoNegativeSighting(&pcs->vRefAxis, pcs->pTargetActor);
        }
        fn_GetPersoNegativeSighting(&vDir, pcs->pCamera);
        if (MTH_M_xAbs(fn_xAngleVectorXOY(&vDir, &pcs->vRefAxis)) > 0.1 && !pcs->bSideCollision)
        {
            CAM_fn_vSetResetInternalFlag(hCineInfo, &hCineInfo->hCurrent->uwIAFlags, &hCineInfo->hVisibility->uwIAFlags, &hCineInfo->hWork->uwIAFlags, 1, 1, 0x80);
            CAM_fn_vSetResetInternalFlag(hCineInfo, &hCineInfo->hCurrent->uwDNMFlags, &hCineInfo->hVisibility->uwDNMFlags, &hCineInfo->hWork->uwDNMFlags, 1, 1, 8);
        }
        else
        {
            pcs->bAutoAlign = 0;
            pcs->bAlignCamera = 0;
            pcs->bStartAlignCamera = 0;
        }
    }
    else if (!bMovedCameraX && !pcs->bAlignCamera && !pcs->bFastAlign)
        fn_ChangeCameraRealParameter(hCineInfo, eProc_Cam_ChangeAngleShiftAlpha, 1, 1, 3.2f);
}

void FUN_004efd80(struct CAM_Shooter_* pcs)
{
    struct MTH3D_tdstVector_ vDiff;
    struct MTH3D_tdstVector_ vFlat;

    if (!pcs->bVerticalCollision && !pcs->bObstacleCollision)
        pcs->xTheta_Current = pcs->xTheta_User;
    else
    {
        if (pcs->xTheta_User < pcs->xTheta_Default)
        {
            MTH3D_M_vAddVectorASM(&vDiff, pcs->pTargetActor_position, &hCineInfo->hCurrent->stShiftPos);
            MTH3D_M_vSubVectorASM(&vDiff, &pcs->vTheoreticalPosition, &vDiff);
            if (MTH3D_M_xNormVector(&vDiff) < 0.5)
            {
                MTH3D_M_vCopyVector(&vFlat, &vDiff);
                vFlat.xZ = 0.0f;
                pcs->xTheta_Current = fn_xAngleVectorVertical(&vDiff, &vFlat);
            }
            else
                pcs->xTheta_Current = pcs->xTheta_Imposed + pcs->xTheta_User - pcs->xTheta_Default;
            if (pcs->xTheta_Current < 0.2f)
                pcs->xTheta_Current = 0.2f;
        }
        else if (pcs->xTheta_User > pcs->xTheta_Imposed)
            pcs->xTheta_Current = pcs->xTheta_User;
        else
            pcs->xTheta_Current = pcs->xTheta_Imposed;
        pcs->xTheta_Imposed = pcs->xTheta_Current;
    }
}

void FUN_004eff40(struct CAM_Shooter_* pcs)
{
    fn_ChangeCameraRealParameter(hCineInfo, eProc_Cam_ChangeAngleTheta, 0, 1, pcs->xTheta_Current);
    FUN_004eb4f0(hCineInfo, 0, 1, &pcs->vRefAxis, &vVectorZ);
    fn_ChangeCameraRealParameter(hCineInfo, eProc_Cam_ChangeDistMin, 0, 1, pcs->xDistMax);
    fn_ChangeCameraRealParameter(hCineInfo, eProc_Cam_ChangeDistMax, 0, 1, pcs->xDistMax);
    if (MTH_M_xAbs(pcs->xDistMax - pcs->xOldDistMax) > 0.2 || pcs->bObstacleCollision)
    {
        CAM_fn_vSetResetInternalFlag(hCineInfo, &hCineInfo->hCurrent->uwIAFlags, &hCineInfo->hVisibility->uwIAFlags, &hCineInfo->hWork->uwIAFlags, 1, 1, 0x80);
        fn_ChangeCameraRealParameter(hCineInfo, eProc_Cam_ChangeLinearSpeed, 1, 1, 180.0f);
        fn_ChangeCameraRealParameter(hCineInfo, eProc_Cam_ChangeTargetSpeed, 1, 1, 180.0f);
    }
    pcs->xOldDistMax = pcs->xDistMax;
}

void FUN_004f0070(struct CAM_Shooter_* pcs)
{
    struct MTH3D_tdstVector_ vDir;
    struct MTH3D_tdstVector_ vIcon1;
    struct MTH3D_tdstVector_ vIcon2;
    struct MTH3D_tdstVector_ vOrigin;
    int bFound = 0;

    if (pcs->xTargetAngle < -1.5707964f || pcs->xTargetAngle > 1.5707964f)
    {
        AGO_vSetIcon(pcs->iViewportIndex, pcs->iViewFinderIconId, &vVectorZ.xX, &vVectorZ.xX, 0.0f, stCamShooter_CV.hVMTViewFinder_red);
        fn_GetPersoSighting(pcs->avExternDsgVarVector[0], pcs->pTargetActor);
    }
    else
    {
        fn_GetPersoSighting(&vDir, pcs->pTargetActor);
        vDir.xZ = pcs->xTheta_Default - pcs->xTheta_User;
        MTH3D_M_vCopyVector(&vOrigin, pcs->pTargetActor_position);
        vOrigin.xZ += 1.0f;
        MTH3D_M_vMulScalarVector(&vDir, 200.0f, &vDir);
        fn_CollisionRayCast(pcs->pCamera, &vOrigin, &vDir, bGCubeVersion ? 1 : 2);
        if (g_hSuperObjectHit)
        {
            if (g_hSuperObjectHit->ulTypeOfLinkedObject == HIE_C_ulActor && g_hSuperObjectHit != pcs->pTargetSkin)
            {
                MTH3D_M_vCopyVector(&pcs->vViewFinderPosition, &g_hSuperObjectHit->hGlobalMatrix->stTransformMatrix.stCol_3);
                pcs->vViewFinderPosition.xZ += 1.0f;
                *pcs->apExternDsgVarPerso[1] = FUN_004eb690(pcs, g_hSuperObjectHit);
                bFound = 1;
            }
            else
            {
                MTH3D_M_vCopyVector(&pcs->vViewFinderPosition, &g_stCollideResultPoint);
                *pcs->apExternDsgVarPerso[1] = NULL;
            }
        }
        else
        {
            MTH3D_M_vAddVector(&pcs->vViewFinderPosition, &vOrigin, &vDir);
            *pcs->apExternDsgVarPerso[1] = NULL;
        }
        fn_vGetViewportCoordinates(&vIcon1, &pcs->vViewFinderPosition, pcs->p_stViewport);
        if (vIcon1.xX < -5.0f || vIcon1.xX > 105.0f || vIcon1.xY < 0.0f)
        {
            vIcon1.xX = -300.0f;
            vIcon1.xY = -300.0f;
            vIcon1.xZ = 0.0f;
            fn_GetPersoSighting(pcs->avExternDsgVarVector[0], pcs->pTargetActor);
        }
        else
        {
            MTH3D_M_vSubVector(&vDir, &pcs->vViewFinderPosition, &vOrigin);
            MTH3D_M_vNormalizeVector(pcs->avExternDsgVarVector[0], &vDir);
        }
        MTH3D_M_vCopyVector(&vIcon2, &vIcon1);
        vIcon1.xX -= pcs->xViewFinderWidth_2;
        vIcon1.xY -= pcs->xViewFinderHeight_2;
        vIcon2.xX += pcs->xViewFinderWidth_2;
        vIcon2.xY += pcs->xViewFinderHeight_2;
        if (bFound)
        {
            AGO_vAddParticle(50, &stCamShooter_CV.vViewFinderRedIconUV1, &stCamShooter_CV.vViewFinderRedIconUV2, stCamShooter_CV.hVMTViewFinder_white, 0.0f);
            AGO_vSetIcon(pcs->iViewportIndex, pcs->iViewFinderIconId, &vIcon1.xX, &vIcon2.xX, 255.0f, stCamShooter_CV.hVMTViewFinder_red);
        }
        else
        {
            AGO_vAddParticle(50, &stCamShooter_CV.vViewFinderWhiteIconUV1, &stCamShooter_CV.vViewFinderWhiteIconUV2, stCamShooter_CV.hVMTViewFinder_white, 0.0f);
            AGO_vSetIcon(pcs->iViewportIndex, pcs->iViewFinderIconId, &vIcon1.xX, &vIcon2.xX, 140.0f, stCamShooter_CV.hVMTViewFinder_white);
        }
    }
}

__inline void fn_InitStrafeLockMode(struct CAM_Shooter_* pcs)
{
    struct MTH3D_tdstVector_ vShiftPos;
    struct MTH3D_tdstVector_ vTemp1;

    vShiftPos.xX = 0.0f;
    vShiftPos.xY = 0.0f;
    vShiftPos.xZ = 2.5f;
    CAM_fn_vSetResetInternalFlag(hCineInfo, &hCineInfo->hCurrent->uwIAFlags, &hCineInfo->hVisibility->uwIAFlags, &hCineInfo->hWork->uwIAFlags, 0, 1, 0x80);
    CAM_fn_vSetResetInternalFlag(hCineInfo, &hCineInfo->hCurrent->uwDNMFlags, &hCineInfo->hVisibility->uwDNMFlags, &hCineInfo->hWork->uwDNMFlags, 0, 0, 4);
    fn_ChangeCameraRealParameter(hCineInfo, eProc_Cam_ChangeAngularSpeed, 0, 1, bGCubeVersion ? 60.0 : 5.7);
    CAM_fn_vSetResetInternalFlag(hCineInfo, &hCineInfo->hCurrent->uwDNMFlags, &hCineInfo->hVisibility->uwDNMFlags, &hCineInfo->hWork->uwDNMFlags, 0, 0, 1);
    CAM_fn_vSetResetInternalFlag(hCineInfo, &hCineInfo->hCurrent->uwDNMFlags, &hCineInfo->hVisibility->uwDNMFlags, &hCineInfo->hWork->uwDNMFlags, 0, 1, 0x10);
    CAM_fn_vSetResetInternalFlag(hCineInfo, &hCineInfo->hCurrent->uwDNMFlags, &hCineInfo->hVisibility->uwDNMFlags, &hCineInfo->hWork->uwDNMFlags, 0, 0, 8);
    CAM_fn_vSetResetInternalFlag(hCineInfo, &hCineInfo->hCurrent->uwDNMFlags, &hCineInfo->hVisibility->uwDNMFlags, &hCineInfo->hWork->uwDNMFlags, 0, 1, 2);
    CAM_fn_vSetResetInternalFlag(hCineInfo, &hCineInfo->hCurrent->uwDNMFlags, &hCineInfo->hVisibility->uwDNMFlags, &hCineInfo->hWork->uwDNMFlags, 0, 1, 0x20);
    CAM_fn_vSetResetInternalFlag(hCineInfo, &hCineInfo->hCurrent->uwDNMFlags, &hCineInfo->hVisibility->uwDNMFlags, &hCineInfo->hWork->uwDNMFlags, 0, 1, 0x40);
    CAM_fn_vSetResetInternalFlag(hCineInfo, &hCineInfo->hCurrent->uwIAFlags, &hCineInfo->hVisibility->uwIAFlags, &hCineInfo->hWork->uwIAFlags, 0, 1, 8);
    fn_ChangeCameraVectorParameter(hCineInfo, eProc_Cam_ChangeShiftPos, 0, 1, &vShiftPos);
    fn_ChangeCameraRealParameter(hCineInfo, eProc_Cam_ChangeAngleAlpha, 0, 1, 0.0f);
    if (GAM_MultiVP_fn_ucGetNumberOfPlayers() == 2)
    {
        vShiftPos.xX = 0.0f;
        vShiftPos.xY = 0.0f;
        vShiftPos.xZ = 2.5f;
        fn_ChangeCameraRealParameter(hCineInfo, eProc_Cam_ChangeLinearSpeed, 0, 1, bGCubeVersion ? 60.0 : 26.0);
    }
    else
        fn_ChangeCameraRealParameter(hCineInfo, eProc_Cam_ChangeLinearSpeed, 0, 1, bGCubeVersion ? 60.0 : 36.0);

    pcs->xTheta_Default = stCamShooter_CV.xTheta_Init;
    pcs->xTheta_Min = -0.8f;
    pcs->xTheta_Max = 1.2f;
    pcs->xDistMax = pcs->xDistMax_Default = stCamShooter_CV.xDistMax_Init;
    pcs->xTheta_User = pcs->xTheta_Current = pcs->xTheta_Default;

    if (*pcs->abExternDsgVarBoolean[1])
    {
        pcs->pLockedActor = *pcs->apExternDsgVarPerso[0];
        if (fn_bIsValidObject(pcs->pLockedActor))
        {
            MTH3D_M_vSubVector(&vTemp1, pcs->pTargetActor_position, &pcs->pLockedActor->hGlobalMatrix->stTransformMatrix.stCol_3);
            vTemp1.xZ = 0.0f;
            if (MTH3D_M_bIsNullVector(&vTemp1))
                fn_GetPersoNegativeSighting(&pcs->vRefAxis, pcs->pTargetActor);
            else
                MTH3D_M_vNormalizeVector(&pcs->vRefAxis, &vTemp1);
        }
        else
            fn_GetPersoNegativeSighting(&pcs->vRefAxis, pcs->pTargetActor);
    }
    else
        fn_GetPersoNegativeSighting(&pcs->vRefAxis, pcs->pTargetActor);

    pcs->xFastAlign_StartDistance = pcs->xDistMax;
    pcs->bFastAlign = 1;
}

unsigned char fn_StrafeLockMode(struct CAM_Shooter_* pcs)
{
    float xNorm;
    float xD2r;
    float xTheta;
    float xAlpha;
    struct MTH3D_tdstVector_ vTemp2;
    struct MTH3D_tdstVector_ vTemp1;

    fn_GetPersoSighting(&pcs->vCameraSighting, pcs->pCamera);
    if (*pcs->abExternDsgVarBoolean[0])
    {
    CSH_fn_vCheckRestart(pcs);
    pcs->xTheta_Default = stCamShooter_CV.xTheta_Init;
    pcs->xTheta_Min = -0.8f;
    pcs->xTheta_Max = 1.2f;
    pcs->xDistMax = pcs->xDistMax_Default = stCamShooter_CV.xDistMax_Init;
    CSH_fn_vReadInputs(pcs);

    if (*pcs->abExternDsgVarBoolean[1])
    {
        pcs->pLockedActor = *pcs->apExternDsgVarPerso[0];
        if (fn_bIsValidObject(pcs->pLockedActor))
        {
            MTH3D_M_vSubVector(&vTemp1, pcs->pTargetActor_position, &pcs->pLockedActor->hGlobalMatrix->stTransformMatrix.stCol_3);
            vTemp2.xX = vTemp1.xX;
            vTemp2.xY = vTemp1.xY;
            vTemp2.xZ = 0.0f;
            xD2r = fn_xAngleVectorVertical(&vTemp1, &vTemp2);
            fn_ChangeCameraRealParameter(hCineInfo, eProc_Cam_ChangeAngleTheta, 0, 1, CSH_MTH_xSign(vTemp1.xZ) * MTH_M_xAbs(xD2r) + 0.15f);
            fn_GetPersoNegativeSighting(&vTemp2, pcs->pTargetActor);
            vTemp2.xZ = 0.0f;
            if (MTH3D_M_bIsNullVector(&vTemp2))
                fn_GetPersoNegativeSighting(&vTemp2, pcs->pTargetActor);
            else
                MTH3D_M_vNormalizeVector(&pcs->vRefAxis, &vTemp2);
        }
        else
        {
            fn_GetPersoNegativeSighting(&vTemp2, pcs->pTargetActor);
            vTemp2.xZ = 0.0f;
            if (MTH3D_M_bIsNullVector(&vTemp2))
                fn_GetPersoNegativeSighting(&vTemp2, pcs->pTargetActor);
            else
                MTH3D_M_vNormalizeVector(&pcs->vRefAxis, &vTemp2);
            fn_ChangeCameraRealParameter(hCineInfo, eProc_Cam_ChangeAngleTheta, 0, 1, 0.15f);
        }
    }
    else
    {
        pcs->pLockedActor = NULL;
        fn_GetPersoNegativeSighting(&vTemp2, pcs->pTargetActor);
        vTemp2.xZ = 0.0f;
        if (MTH3D_M_bIsNullVector(&vTemp2))
            fn_GetPersoNegativeSighting(&vTemp2, pcs->pTargetActor);
        else
            MTH3D_M_vNormalizeVector(&pcs->vRefAxis, &vTemp2);
        fn_ChangeCameraRealParameter(hCineInfo, eProc_Cam_ChangeAngleTheta, 0, 1, 0.15f);
    }
    FUN_004eb4f0(hCineInfo, 0, 1, &pcs->vRefAxis, &vVectorZ);

    if (!bGCubeVersion)
    {
        float xStep;

        if (pcs->axExternDsgVarFloat[0])
        {
            xD2r = *pcs->axExternDsgVarFloat[0] * (float)g_stEngineStructure.stEngineTimer.ulUsefulDeltaTime;
            if (xD2r == 0.0f)
                xD2r = 0.001 * (float)g_stEngineStructure.stEngineTimer.ulUsefulDeltaTime;
        }
        else
            xD2r = 0.001 * (float)g_stEngineStructure.stEngineTimer.ulUsefulDeltaTime;
        if (lInputAxisZ < -25)
        {
            xStep = (float)(lInputAxisZ + 25) / 75.0f;
            xTheta = xStep * xStep * 0.45;
        }
        else if (lInputAxisZ > 25)
        {
            xStep = (float)(lInputAxisZ - 25) / 75.0f;
            xTheta = -(xStep * xStep) * 0.45;
        }
        else
            xTheta = 0.0f;
        if (lInputAxisV < -25)
        {
            xStep = (float)(lInputAxisV + 25) / 75.0f;
            xAlpha = xStep * xStep * 0.45;
        }
        else if (lInputAxisV > 25)
        {
            xStep = (float)(lInputAxisV - 25) / 75.0f;
            xAlpha = -(xStep * xStep) * 0.45;
        }
        else
            xAlpha = 0.0f;
        xStep = (float)g_stEngineStructure.stEngineTimer.ulUsefulDeltaTime / 8.0f;
        if (MTH_M_bEqualZero(xStep))
            xStep = 1.0f;
        if (MTH_M_xAbs(pcs->xAlphaLock - xAlpha) >= xD2r)
            pcs->xAlphaLock += pcs->xAlphaLock < xAlpha ? xD2r : -xD2r;
        else
            pcs->xAlphaLock = xAlpha;
        if (MTH_M_xAbs(pcs->xThetaLock - xTheta) >= xD2r)
            pcs->xThetaLock += pcs->xThetaLock < xTheta ? xD2r : -xD2r;
        else
            pcs->xThetaLock = xTheta;
    }

    CSH_fn_vUpdateViewFinder(pcs);

    pcs->xTheta_Current = CSH_fn_xGetAngleTheta(hCineInfo);
    FUN_004ecc10(pcs);
    CSH_fn_vComputeTargetAngle(pcs);
    FUN_004ec550(pcs);
    CSH_fn_vCheckFastAlign(pcs);
    CSH_fn_vFastAlign(pcs);
    fn_ChangeCameraRealParameter(hCineInfo, eProc_Cam_ChangeDistMin, 0, 1, pcs->xDistMax);
    fn_ChangeCameraRealParameter(hCineInfo, eProc_Cam_ChangeDistMax, 0, 1, pcs->xDistMax);
    return 0;
    }
    return 2;
}
