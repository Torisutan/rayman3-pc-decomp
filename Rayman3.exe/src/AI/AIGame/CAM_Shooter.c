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

#define CSH_M_hCineInfo(hPerso)	((hPerso)->hLinkedObject.p_stCharacter->h_Cineinfo)

#define MTH3D_M_xNormVector( VectA )                                            \
                        MTH_M_xSqrt( MTH3D_M_xSqrVector( VectA ) )
#define MTH3D_M_xSqrVector( VectA)                                              \
                MTH_M_xAdd(                                                     \
                 MTH_M_xAdd(                                                    \
                        MTH_M_xSqr((VectA)->xX),                                \
            MTH_M_xSqr((VectA)->xY)                                             \
                           ),                                                   \
                MTH_M_xSqr((VectA)->xZ) )

#define MTH_SQRT_IN_PLACE(_value) \
    _value = (float)sqrt((double)(_value));

struct CAM_Shooter_ {
    int aiExternDsgVarInt[5];
    int axExternDsgVarFloat[5];
    int apExternDsgVarPerso[5];
    int abExternDsgVarBoolean[5];
    int avExternDsgVarVector[5];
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
    unsigned int m_ulJustPressedButtons;
    int llUnknown2A0;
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

void fn_ChangeCameraVectorParameter(struct tdstCineinfo_* hCineInfo, enum tdeProcedureId_ eProcedureId, int lTypeOfChange, int lChangingMode, struct MTH3D_tdstVector_* p_stValue);
void fn_ChangeCameraRealParameter(struct tdstCineinfo_* hCineInfo, enum tdeProcedureId_ eProcedureId, int lTypeOfChange, int lChangingMode, float xValue);

__inline float CSH_MTH_xAbs(float _v)
{
    float _r;
    _r = (float)fabs((double)(_v));
    return _r;
}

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

__inline void CSH_M_vSubVector(struct MTH3D_tdstVector_* p_vDest, struct MTH3D_tdstVector_* p_vA, struct MTH3D_tdstVector_* p_vB)
{
    MTH3D_M_vSubVector(p_vDest, p_vA, p_vB);
}

__inline int CSH_fn_bIsInComport(struct AI_tdstMind_* p_stMind, struct tdstComport_* p_stComport)
{
    int bResult;

    if (p_stMind->p_stIntelligence)
        bResult = p_stMind->p_stIntelligence->p_stCurrentComport == p_stComport;
    else
        bResult = 0;
    return bResult;
}

__inline void CSH_fn_vUpdateViewFinder(struct CAM_Shooter_* pcs)
{
    struct MTH3D_tdstVector_ vDir;
    union CSH_tduWordVector vPos;
    union CSH_tduWordVector vLocked;
    struct MTH3D_tdstVector_ vIcon2;
    union CSH_tduWordVector vIcon1;
    struct MTH3D_tdstVector_ vSighting;
    struct MTH3D_tdstVector_ vHorizon;
    float xNorm;
    float xX, xY, xZ, xSquared;

    vPos.i[0] = ((int *)pcs->pTargetActor_position)[0]; vPos.i[1] = ((int *)pcs->pTargetActor_position)[1]; vPos.i[2] = ((int *)pcs->pTargetActor_position)[2];
    *(float *)&vPos.v.xZ += 1.0f;
    if (*(char *)pcs->abExternDsgVarBoolean[1])
    {
        pcs->pLockedActor = *(struct HIE_tdstSuperObject_ **)pcs->apExternDsgVarPerso[0];
        if (fn_bIsValidObject(pcs->pLockedActor))
        {
            AGO_vAddParticle(50, &stCamShooter_CV.vViewFinderRedIconUV1, &stCamShooter_CV.vViewFinderRedIconUV2, stCamShooter_CV.hVMTViewFinder_white, 0.0f);
            vLocked.i[0] = ((int *)&pcs->pLockedActor->hGlobalMatrix->stTransformMatrix.stCol_3)[0]; vLocked.i[1] = ((int *)&pcs->pLockedActor->hGlobalMatrix->stTransformMatrix.stCol_3)[1]; vLocked.i[2] = ((int *)&pcs->pLockedActor->hGlobalMatrix->stTransformMatrix.stCol_3)[2];
            *(float *)&vLocked.v.xZ += 1.0f;
            MTH3D_M_vSubVector(&vDir, &vLocked.v, &vPos.v);
            xX = vDir.xX; xY = vDir.xY; xZ = 0.0f; MTH_SQR3_TO(xSquared, xX, xY, xZ); MTH_SQRT_TO(xNorm, xSquared);
            fn_GetPersoSighting(&vSighting, pcs->pTargetActor);
            vDir.xX = xNorm * vSighting.xX; vDir.xY = xNorm * vSighting.xY; vDir.xZ = xNorm * vSighting.xZ;
            vDir.xZ = vLocked.v.xZ - vPos.v.xZ;
            if (pcs->xAlphaLock != 0.0f)
                fn_RotateVectorByAngle(&vDir, pcs->xAlphaLock, &vVectorZ);
            if (pcs->xThetaLock != 0.0f)
            {
                fn_GetPersoHorizon(&vHorizon, pcs->pCamera);
                fn_RotateVectorByAngle(&vDir, pcs->xThetaLock, &vHorizon);
            }
            MTH3D_M_vAddVector(&pcs->vViewFinderPosition, &vPos.v, &vDir);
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
        vDir.xX = 5.0f * vDir.xX; vDir.xY = 5.0f * vDir.xY; vDir.xZ = 5.0f * vDir.xZ;
        MTH3D_M_vAddVector(&pcs->vViewFinderPosition, &vPos.v, &vDir);
    }

    fn_vGetViewportCoordinates(&pcs->v2DViewFinderPosition, &pcs->vViewFinderPosition, pcs->p_stViewport);
    if (GAM_MultiVP_fn_ucGetNumberOfPlayers() == 2)
        pcs->v2DViewFinderPosition.xY = pcs->v2DViewFinderPosition.xY * 2.0f;
    if (pcs->v2DViewFinderPosition.xX < -5.0f || pcs->v2DViewFinderPosition.xX > 105.0f || pcs->v2DViewFinderPosition.xY < 0.0f)
    {
        pcs->v2DViewFinderPosition.xX = pcs->v2DViewFinderPosition.xY = -300.0f;
        pcs->v2DViewFinderPosition.xZ = 0.0f;
        fn_GetPersoSighting((struct MTH3D_tdstVector_ *)pcs->avExternDsgVarVector[0], pcs->pTargetActor);
    }
    else
    {
        MTH3D_M_vSubVector(&vDir, &pcs->vViewFinderPosition, &vPos.v);
        xX = vDir.xX; xY = vDir.xY; xZ = vDir.xZ; MTH_SQR3_TO(xSquared, xX, xY, xZ); MTH_SQRT_TO(xNorm, xSquared); if (xNorm != 0.0f) { xNorm = 1.0f / xNorm; ((struct MTH3D_tdstVector_ *)pcs->avExternDsgVarVector[0])->xX = xNorm * vDir.xX; ((struct MTH3D_tdstVector_ *)pcs->avExternDsgVarVector[0])->xY = xNorm * vDir.xY; ((struct MTH3D_tdstVector_ *)pcs->avExternDsgVarVector[0])->xZ = xNorm * vDir.xZ; } else *(struct MTH3D_tdstVector_ *)pcs->avExternDsgVarVector[0] = vDir;
    }

    vIcon1.i[0] = ((int *)&pcs->v2DViewFinderPosition)[0]; vIcon1.i[1] = ((int *)&pcs->v2DViewFinderPosition)[1]; vIcon1.i[2] = ((int *)&pcs->v2DViewFinderPosition)[2];
    vIcon2.xX = pcs->v2DViewFinderPosition.xX - pcs->xViewFinderWidth_2;
    vIcon2.xY = pcs->v2DViewFinderPosition.xY - pcs->xViewFinderHeight_2;
    vIcon1.v.xX += pcs->xViewFinderWidth_2;
    vIcon1.v.xY += pcs->xViewFinderHeight_2;
    AGO_vSetIcon(pcs->iViewportIndex, pcs->iViewFinderIconId, &vIcon2.xX, &vIcon1.v.xX, 255.0f, stCamShooter_CV.hVMTViewFinder_red);
}

__inline void CSH_fn_vCheckRestart(struct CAM_Shooter_* pcs)
{
    if (*(char *)pcs->abExternDsgVarBoolean[3])
    {
        float xDistanceX;
        float xDistanceY;
        float xDistanceZ;
        float xDistanceSquared;
        float xDistance;

        xDistanceX = pcs->pTargetActor_position->xX - ((struct MTH3D_tdstVector_ *)pcs->avExternDsgVarVector[1])->xX;
        xDistanceY = pcs->pTargetActor_position->xY - ((struct MTH3D_tdstVector_ *)pcs->avExternDsgVarVector[1])->xY;
        xDistanceZ = pcs->pTargetActor_position->xZ - ((struct MTH3D_tdstVector_ *)pcs->avExternDsgVarVector[1])->xZ;
        MTH_SQR3_TO(xDistanceSquared, xDistanceX, xDistanceY, xDistanceZ);
        MTH_SQRT_TO(xDistance, xDistanceSquared);
        if (xDistance < 1.0f)
        {
            struct tdstCineinfo_* hLocalCineInfo;
            struct HIE_tdstSuperObject_* pLocalTargetActor;

            CAM_fn_vInitCompleteCineinfo(hCineInfo);
            hLocalCineInfo = hCineInfo;
            pLocalTargetActor = pcs->pTargetActor;
            hLocalCineInfo->hCurrent->hSuperObjectTargeted = pLocalTargetActor;
            hLocalCineInfo->hVisibility->hSuperObjectTargeted = pLocalTargetActor;
            hLocalCineInfo->hWork->hSuperObjectTargeted = pLocalTargetActor;
            CAM_fn_vUpdateTargetPosition(hLocalCineInfo);
            switch (pcs->iMode)
            {
            case 2:
                fn_InitMarioMode(pcs);
                break;
            case 1:
                fn_InitBackMode(pcs);
                break;
            case 3:
                fn_InitStrafeLockMode(pcs);
                break;
            }
            fn_GetPersoNegativeSighting(&pcs->vRefAxis, pcs->pTargetActor);
            hLocalCineInfo = hCineInfo;
            *(int *)&hLocalCineInfo->stForceRefAxisY.xX = *(int *)&pcs->vRefAxis.xX; *(int *)&hLocalCineInfo->stForceRefAxisY.xY = *(int *)&pcs->vRefAxis.xY; *(int *)&hLocalCineInfo->stForceRefAxisY.xZ = *(int *)&pcs->vRefAxis.xZ;
            MTH3D_M_vCopyVector(&hLocalCineInfo->stForceRefAxisZ, &vVectorZ);
            CAM_fn_vSetResetInternalFlag(hLocalCineInfo, &hLocalCineInfo->hCurrent->uwIAFlags, &hLocalCineInfo->hVisibility->uwIAFlags, &hLocalCineInfo->hWork->uwIAFlags, 0, 1, 0x4000);
            pcs->ulAlignDelayTime = 0;
            *(char *)pcs->abExternDsgVarBoolean[3] = 0;
        }
    }
}

__inline void CSH_fn_vReadInputs(struct CAM_Shooter_* pcs)
{
    lInputAxisX = *(int *)pcs->aiExternDsgVarInt[0];
    lInputAxisY = *(int *)pcs->aiExternDsgVarInt[1];
    lInputAxisV = pcs->bIsBot ? 0 : *(int *)pcs->aiExternDsgVarInt[2];
    lInputAxisZ = *(int *)pcs->aiExternDsgVarInt[3];
    bMovedX = lInputAxisX < -25 || lInputAxisX >= 26;
    bMovedY = lInputAxisY < -25 || lInputAxisY >= 26;
    if (pcs->bMouseDriven)
    {
        bMovedCameraX = lInputAxisV != 0;
        bMovedCameraY = lInputAxisZ != 0;
    }
    else
    {
        bMovedCameraX = lInputAxisV < -25 || lInputAxisV >= 26;
        bMovedCameraY = lInputAxisZ < -25 || lInputAxisZ >= 26;
    }
}

__inline void CSH_fn_vComputeTargetAngle(struct CAM_Shooter_* pcs)
{
    struct MTH3D_tdstVector_ vSighting;

    fn_GetPersoSighting(&vSighting, pcs->pTargetActor);
    pcs->xTargetAngle = fn_xAngleVectorXOY(&pcs->vCameraSighting, &vSighting);
}

__inline void CSH_fn_vCheckCameraCollision(struct CAM_Shooter_* pcs)
{
    union CSH_tduWordVector vCollisionPoint;
    struct MTH3D_tdstVector_ vOrigin;
    struct MTH3D_tdstVector_ vHorizon;
    struct MTH3D_tdstVector_ vDir;
    float xCameraDistanceZ, xCameraDistanceY, xCameraDistanceX;
    float xNorm;
    float xX, xY, xZ, xSquared, xDist;

    xNorm = pcs->xDistMax;
    xCameraDistanceX = xNorm * pcs->vCameraSighting.xX; xCameraDistanceY = xNorm * pcs->vCameraSighting.xY; xCameraDistanceZ = xNorm * pcs->vCameraSighting.xZ;
    vOrigin.xX = pcs->pTargetActor_position->xX; vOrigin.xY = pcs->pTargetActor_position->xY; vOrigin.xZ = pcs->pTargetActor_position->xZ + 1.5f;
    vCollisionPoint.v.xX = 0.0f; vCollisionPoint.v.xY = 0.0f; vCollisionPoint.v.xZ = 0.0f;
    fn_GetPersoHorizon(&vHorizon, pcs->pCamera);
    vHorizon.xX = 0.7f * vHorizon.xX; vHorizon.xY = 0.7f * vHorizon.xY; vHorizon.xZ = 0.7f * vHorizon.xZ;
    {
        vDir.xX = vHorizon.xX - xCameraDistanceX; vDir.xY = vHorizon.xY - xCameraDistanceY; vDir.xZ = vHorizon.xZ - xCameraDistanceZ;
        fn_CollisionRayCast(pcs->pCamera, &vOrigin, &vDir, 0);
        if (g_stCollideResultPoint.xX != 0.0f || g_stCollideResultPoint.xY != 0.0f || g_stCollideResultPoint.xZ != 0.0f)
        {
            if (pcs->hWaterGMT)
            {
                if (g_hColMatHit != (int)pcs->hWaterGMT->hCollideMaterial)
                {
                    xX = g_stCollideResultPoint.xX - vHorizon.xX - vOrigin.xX; xY = g_stCollideResultPoint.xY - vHorizon.xY - vOrigin.xY; xZ = g_stCollideResultPoint.xZ - vHorizon.xZ - vOrigin.xZ; MTH_SQR3_TO(xSquared, xX, xY, xZ); MTH_SQRT_TO(xDist, xSquared);
                    if (xDist < xNorm)
                    {
                        xNorm = xDist;
                        MTH3D_M_vCopyVector(&vCollisionPoint, &g_stCollideResultPoint);
                    }
                }
            }
            else
            {
                xX = g_stCollideResultPoint.xX - vHorizon.xX - vOrigin.xX; xY = g_stCollideResultPoint.xY - vHorizon.xY - vOrigin.xY; xZ = g_stCollideResultPoint.xZ - vHorizon.xZ - vOrigin.xZ; MTH_SQR3_TO(xSquared, xX, xY, xZ); MTH_SQRT_TO(xDist, xSquared);
                if (xDist < xNorm)
                {
                    xNorm = xDist;
                    MTH3D_M_vCopyVector(&vCollisionPoint, &g_stCollideResultPoint);
                }
            }
        }
    }
    vHorizon.xX = -vHorizon.xX; vHorizon.xY = -vHorizon.xY; vHorizon.xZ = -vHorizon.xZ;
    {
        vDir.xX = vHorizon.xX - xCameraDistanceX; vDir.xY = vHorizon.xY - xCameraDistanceY; vDir.xZ = vHorizon.xZ - xCameraDistanceZ;
        fn_CollisionRayCast(pcs->pCamera, &vOrigin, &vDir, 0);
        if (g_stCollideResultPoint.xX != 0.0f || g_stCollideResultPoint.xY != 0.0f || g_stCollideResultPoint.xZ != 0.0f)
        {
            if (pcs->hWaterGMT)
            {
                if (g_hColMatHit != (int)pcs->hWaterGMT->hCollideMaterial)
                {
                    xX = g_stCollideResultPoint.xX - vHorizon.xX - vOrigin.xX; xY = g_stCollideResultPoint.xY - vHorizon.xY - vOrigin.xY; xZ = g_stCollideResultPoint.xZ - vHorizon.xZ - vOrigin.xZ; MTH_SQR3_TO(xSquared, xX, xY, xZ); MTH_SQRT_TO(xDist, xSquared);
                    if (xDist < xNorm)
                    {
                        xNorm = xDist;
                        MTH3D_M_vCopyVector(&vCollisionPoint, &g_stCollideResultPoint);
                    }
                }
            }
            else
            {
                xX = g_stCollideResultPoint.xX - vHorizon.xX - vOrigin.xX; xY = g_stCollideResultPoint.xY - vHorizon.xY - vOrigin.xY; xZ = g_stCollideResultPoint.xZ - vHorizon.xZ - vOrigin.xZ; MTH_SQR3_TO(xSquared, xX, xY, xZ); MTH_SQRT_TO(xDist, xSquared);
                if (xDist < xNorm)
                {
                    xNorm = xDist;
                    MTH3D_M_vCopyVector(&vCollisionPoint, &g_stCollideResultPoint);
                }
            }
        }
    }
    if (vCollisionPoint.v.xX != 0.0f || vCollisionPoint.v.xY != 0.0f || vCollisionPoint.v.xZ != 0.0f)
    {
        xNorm -= 0.6f;
        if (xNorm < 1.3f)
            xNorm = 1.3f;
        vCollisionPoint.v.xX = vCollisionPoint.v.xX - vHorizon.xX; vCollisionPoint.v.xY = vCollisionPoint.v.xY - vHorizon.xY; *(float *)&vCollisionPoint.v.xZ = vCollisionPoint.v.xZ - vHorizon.xZ;
        pcs->xDistMax = xNorm;
        if (xNorm < 2.0f)
        {
            CAM_fn_vSetResetInternalFlag(hCineInfo, &hCineInfo->hCurrent->uwDNMFlags, &hCineInfo->hVisibility->uwDNMFlags, &hCineInfo->hWork->uwDNMFlags, 1, 1, 4);
            CAM_fn_vSetResetInternalFlag(hCineInfo, &hCineInfo->hCurrent->uwDNMFlags, &hCineInfo->hVisibility->uwDNMFlags, &hCineInfo->hWork->uwDNMFlags, 1, 1, 0x20);
        }
    }
}

__inline void CSH_fn_vCheckFastAlign(struct CAM_Shooter_* pcs)
{
    CSH_fn_vComputeTargetAngle(pcs);
    if (CSH_MTH_xAbs(pcs->xTargetAngle) > 0.2f &&
        !CSH_fn_bIsInComport(pcs->pTargetActor->hLinkedObject.p_stCharacter->h_Brain->p_stMind, pcs->pMAComport_Hang) &&
        !CSH_fn_bIsInComport(pcs->pTargetActor->hLinkedObject.p_stCharacter->h_Brain->p_stMind, pcs->pMAComport_Climb))
    {
        pcs->bFastAlign = 1;
        pcs->xFastAlign_StartDistance = pcs->xDistMax;
    }
}

__inline void CSH_fn_vFastAlign(struct CAM_Shooter_* pcs)
{
    float xAngle;
    float xDist;

    fn_GetPersoNegativeSighting(&pcs->vRefAxis, pcs->pTargetActor);
    xAngle = CSH_MTH_xAbs(pcs->xTargetAngle);
    fn_ChangeCameraRealParameter(hCineInfo, (enum tdeProcedureId_)0x247, 1, 1, 180.0f);
    fn_ChangeCameraRealParameter(hCineInfo, (enum tdeProcedureId_)0x244, 1, 1, 180.0f);
    fn_ChangeCameraRealParameter(hCineInfo, (enum tdeProcedureId_)0x24A, 1, 1, 180.0f);
    CAM_fn_vSetResetInternalFlag(hCineInfo, &hCineInfo->hCurrent->uwIAFlags, &hCineInfo->hVisibility->uwIAFlags, &hCineInfo->hWork->uwIAFlags, 1, 1, 0x80);
    CAM_fn_vSetResetInternalFlag(hCineInfo, &hCineInfo->hCurrent->uwDNMFlags, &hCineInfo->hVisibility->uwDNMFlags, &hCineInfo->hWork->uwDNMFlags, 0, 1, 8);
    if (xAngle > 1.5707964f)
    {
        xDist = 6.0f + ((xAngle - 1.5707964f) / 1.5707964f) * (pcs->xFastAlign_StartDistance - 6.0f);
        if (pcs->xDistMax > xDist)
            pcs->xDistMax = xDist;
    }
    else if (xAngle > 0.2f)
    {
        xDist = 6.0f + ((xAngle - 1.5707964f) / 1.5707964f) * (pcs->xDistMax_Default - 6.0f);
        if (pcs->xDistMax > xDist)
            pcs->xDistMax = xDist;
    }
    else
        pcs->bFastAlign = 0;
}

__inline void fn_InitMarioMode(struct CAM_Shooter_* pcs)
{
    struct MTH3D_tdstVector_ vShiftPos;

    pcs->bIsBot = pcs->bRaiseCamera = pcs->bSideCollision = pcs->bStartAlignCamera = pcs->bVerticalCollision = pcs->bWasClimbing = pcs->bFastAlign = pcs->bIsJumpFalling = pcs->bLowCeiling = pcs->bObstacleCollision = pcs->bAlignCamera = pcs->bAutoAlign = pcs->bCollision = pcs->bCollisionAlign = 0;
    CAM_fn_vSetResetInternalFlag(hCineInfo, &hCineInfo->hCurrent->uwIAFlags, &hCineInfo->hVisibility->uwIAFlags, &hCineInfo->hWork->uwIAFlags, 0, 0, 0x80);
    CAM_fn_vSetResetInternalFlag(hCineInfo, &hCineInfo->hCurrent->uwDNMFlags, &hCineInfo->hVisibility->uwDNMFlags, &hCineInfo->hWork->uwDNMFlags, 0, 0, 4);
    CAM_fn_vSetResetInternalFlag(hCineInfo, &hCineInfo->hCurrent->uwDNMFlags, &hCineInfo->hVisibility->uwDNMFlags, &hCineInfo->hWork->uwDNMFlags, 0, 0, 1);
    CAM_fn_vSetResetInternalFlag(hCineInfo, &hCineInfo->hCurrent->uwDNMFlags, &hCineInfo->hVisibility->uwDNMFlags, &hCineInfo->hWork->uwDNMFlags, 0, 0, 0x10);
    CAM_fn_vSetResetInternalFlag(hCineInfo, &hCineInfo->hCurrent->uwDNMFlags, &hCineInfo->hVisibility->uwDNMFlags, &hCineInfo->hWork->uwDNMFlags, 0, 0, 8);
    CAM_fn_vSetResetInternalFlag(hCineInfo, &hCineInfo->hCurrent->uwDNMFlags, &hCineInfo->hVisibility->uwDNMFlags, &hCineInfo->hWork->uwDNMFlags, 0, 0, 2);
    CAM_fn_vSetResetInternalFlag(hCineInfo, &hCineInfo->hCurrent->uwDNMFlags, &hCineInfo->hVisibility->uwDNMFlags, &hCineInfo->hWork->uwDNMFlags, 0, 0, 0x20);
    fn_ChangeCameraRealParameter(hCineInfo, (enum tdeProcedureId_)0x248, 0, 1, 0.5f);
    fn_ChangeCameraRealParameter(hCineInfo, (enum tdeProcedureId_)0x249, 0, 1, 0.5f);
    fn_ChangeCameraRealParameter(hCineInfo, (enum tdeProcedureId_)0x245, 0, 1, 5.0f);
    fn_ChangeCameraRealParameter(hCineInfo, (enum tdeProcedureId_)0x246, 0, 1, 0.0f);
    fn_ChangeCameraRealParameter(hCineInfo, (enum tdeProcedureId_)0x244, 0, 1, 24.0f);
    fn_ChangeCameraRealParameter(hCineInfo, (enum tdeProcedureId_)0x24A, 0, 1, 24.0f);
    CAM_fn_vSetResetInternalFlag(hCineInfo, &hCineInfo->hCurrent->uwDNMFlags, &hCineInfo->hVisibility->uwDNMFlags, &hCineInfo->hWork->uwDNMFlags, 0, 1, 0x40);
    CAM_fn_vSetResetInternalFlag(hCineInfo, &hCineInfo->hCurrent->uwIAFlags, &hCineInfo->hVisibility->uwIAFlags, &hCineInfo->hWork->uwIAFlags, 0, 1, 8);
    fn_ChangeCameraRealParameter(hCineInfo, (enum tdeProcedureId_)0x240, 0, 1, 0.0f);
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
    fn_ChangeCameraVectorParameter(hCineInfo, (enum tdeProcedureId_)0x23B, 0, 1, &vShiftPos);

    pcs->xTheta_Default = stCamShooter_CV.xTheta_Init_mario;
    pcs->xTheta_Min = -0.6f;
    pcs->xTheta_Max = 1.3f;
    pcs->xDistMax = pcs->xDistMax_Default = stCamShooter_CV.xDistMax_Init_mario;
    pcs->xTheta_User = pcs->xTheta_Current = pcs->xTheta_Default;
    fn_ChangeCameraRealParameter(hCineInfo, (enum tdeProcedureId_)0x242, 0, 1, pcs->xTheta_Current);
    pcs->bIsBot = *(char *)pcs->abExternDsgVarBoolean[4];
}

__inline void fn_InitBackMode(struct CAM_Shooter_* pcs)
{
    struct MTH3D_tdstVector_ vShiftPos;

    pcs->bIsBot = pcs->bRaiseCamera = pcs->bSideCollision = pcs->bStartAlignCamera = pcs->bVerticalCollision = pcs->bWasClimbing = pcs->bFastAlign = pcs->bIsJumpFalling = pcs->bLowCeiling = pcs->bObstacleCollision = pcs->bAlignCamera = pcs->bAutoAlign = pcs->bCollision = pcs->bCollisionAlign = 0;
    vShiftPos.xX = 0.0f;
    vShiftPos.xY = 0.0f;
    vShiftPos.xZ = 2.5f;
    CAM_fn_vSetResetInternalFlag(hCineInfo, &hCineInfo->hCurrent->uwIAFlags, &hCineInfo->hVisibility->uwIAFlags, &hCineInfo->hWork->uwIAFlags, 0, 1, 0x80);
    CAM_fn_vSetResetInternalFlag(hCineInfo, &hCineInfo->hCurrent->uwDNMFlags, &hCineInfo->hVisibility->uwDNMFlags, &hCineInfo->hWork->uwDNMFlags, 0, 0, 4);
    fn_ChangeCameraRealParameter(hCineInfo, (enum tdeProcedureId_)0x247, 0, 1, 35.7f);
    CAM_fn_vSetResetInternalFlag(hCineInfo, &hCineInfo->hCurrent->uwDNMFlags, &hCineInfo->hVisibility->uwDNMFlags, &hCineInfo->hWork->uwDNMFlags, 0, 0, 1);
    CAM_fn_vSetResetInternalFlag(hCineInfo, &hCineInfo->hCurrent->uwDNMFlags, &hCineInfo->hVisibility->uwDNMFlags, &hCineInfo->hWork->uwDNMFlags, 0, 1, 0x10);
    CAM_fn_vSetResetInternalFlag(hCineInfo, &hCineInfo->hCurrent->uwDNMFlags, &hCineInfo->hVisibility->uwDNMFlags, &hCineInfo->hWork->uwDNMFlags, 0, 0, 8);
    CAM_fn_vSetResetInternalFlag(hCineInfo, &hCineInfo->hCurrent->uwDNMFlags, &hCineInfo->hVisibility->uwDNMFlags, &hCineInfo->hWork->uwDNMFlags, 0, 1, 2);
    CAM_fn_vSetResetInternalFlag(hCineInfo, &hCineInfo->hCurrent->uwDNMFlags, &hCineInfo->hVisibility->uwDNMFlags, &hCineInfo->hWork->uwDNMFlags, 0, 1, 0x20);
    CAM_fn_vSetResetInternalFlag(hCineInfo, &hCineInfo->hCurrent->uwDNMFlags, &hCineInfo->hVisibility->uwDNMFlags, &hCineInfo->hWork->uwDNMFlags, 0, 1, 0x40);
    CAM_fn_vSetResetInternalFlag(hCineInfo, &hCineInfo->hCurrent->uwIAFlags, &hCineInfo->hVisibility->uwIAFlags, &hCineInfo->hWork->uwIAFlags, 0, 1, 8);
    fn_ChangeCameraVectorParameter(hCineInfo, (enum tdeProcedureId_)0x23B, 0, 1, &vShiftPos);
    fn_ChangeCameraRealParameter(hCineInfo, (enum tdeProcedureId_)0x240, 0, 1, 0.0f);
    fn_ChangeCameraRealParameter(hCineInfo, (enum tdeProcedureId_)0x244, 0, 1, 56.0f);

    pcs->xTheta_Default = stCamShooter_CV.xTheta_Init;
    pcs->xTheta_Min = -0.8f;
    pcs->xTheta_Max = 1.2f;
    pcs->xDistMax = pcs->xDistMax_Default = stCamShooter_CV.xDistMax_Init;
    pcs->xTheta_User = pcs->xTheta_Current = pcs->xTheta_Default;
    pcs->xDeltaTheta_User = 0.0f;
    fn_ChangeCameraRealParameter(hCineInfo, (enum tdeProcedureId_)0x242, 0, 1, pcs->xTheta_Current);
    pcs->hWaterGMT = (struct GMT_tdstGameMaterial_*)stCamShooter_CV.hVMTViewFinder_white;
}

__inline void fn_InitStrafeLockMode(struct CAM_Shooter_* pcs)
{
    float xNorm;
    float xX;
    struct MTH3D_tdstVector_ vShiftPos;
    struct MTH3D_tdstVector_ vTemp1;

    vShiftPos.xX = 0.0f;
    vShiftPos.xY = 0.0f;
    vShiftPos.xZ = 2.5f;
    CAM_fn_vSetResetInternalFlag(hCineInfo, &hCineInfo->hCurrent->uwIAFlags, &hCineInfo->hVisibility->uwIAFlags, &hCineInfo->hWork->uwIAFlags, 0, 1, 0x80);
    CAM_fn_vSetResetInternalFlag(hCineInfo, &hCineInfo->hCurrent->uwDNMFlags, &hCineInfo->hVisibility->uwDNMFlags, &hCineInfo->hWork->uwDNMFlags, 0, 0, 4);
    fn_ChangeCameraRealParameter(hCineInfo, (enum tdeProcedureId_)0x247, 0, 1, bGCubeVersion ? 60.0f : 5.7f);
    CAM_fn_vSetResetInternalFlag(hCineInfo, &hCineInfo->hCurrent->uwDNMFlags, &hCineInfo->hVisibility->uwDNMFlags, &hCineInfo->hWork->uwDNMFlags, 0, 0, 1);
    CAM_fn_vSetResetInternalFlag(hCineInfo, &hCineInfo->hCurrent->uwDNMFlags, &hCineInfo->hVisibility->uwDNMFlags, &hCineInfo->hWork->uwDNMFlags, 0, 1, 0x10);
    CAM_fn_vSetResetInternalFlag(hCineInfo, &hCineInfo->hCurrent->uwDNMFlags, &hCineInfo->hVisibility->uwDNMFlags, &hCineInfo->hWork->uwDNMFlags, 0, 0, 8);
    CAM_fn_vSetResetInternalFlag(hCineInfo, &hCineInfo->hCurrent->uwDNMFlags, &hCineInfo->hVisibility->uwDNMFlags, &hCineInfo->hWork->uwDNMFlags, 0, 1, 2);
    CAM_fn_vSetResetInternalFlag(hCineInfo, &hCineInfo->hCurrent->uwDNMFlags, &hCineInfo->hVisibility->uwDNMFlags, &hCineInfo->hWork->uwDNMFlags, 0, 1, 0x20);
    CAM_fn_vSetResetInternalFlag(hCineInfo, &hCineInfo->hCurrent->uwDNMFlags, &hCineInfo->hVisibility->uwDNMFlags, &hCineInfo->hWork->uwDNMFlags, 0, 1, 0x40);
    CAM_fn_vSetResetInternalFlag(hCineInfo, &hCineInfo->hCurrent->uwIAFlags, &hCineInfo->hVisibility->uwIAFlags, &hCineInfo->hWork->uwIAFlags, 0, 1, 8);
    fn_ChangeCameraVectorParameter(hCineInfo, (enum tdeProcedureId_)0x23B, 0, 1, &vShiftPos);
    fn_ChangeCameraRealParameter(hCineInfo, (enum tdeProcedureId_)0x240, 0, 1, 0.0f);
    if (GAM_MultiVP_fn_ucGetNumberOfPlayers() == 2)
    {
        vShiftPos.xX = 0.0f;
        vShiftPos.xY = 0.0f;
        vShiftPos.xZ = 2.5f;
        fn_ChangeCameraRealParameter(hCineInfo, (enum tdeProcedureId_)0x244, 0, 1, bGCubeVersion ? 60.0f : 26.0f);
    }
    else
        fn_ChangeCameraRealParameter(hCineInfo, (enum tdeProcedureId_)0x244, 0, 1, bGCubeVersion ? 60.0f : 36.0f);

    pcs->xTheta_Default = stCamShooter_CV.xTheta_Init;
    pcs->xTheta_Min = -0.8f;
    pcs->xTheta_Max = 1.2f;
    pcs->xDistMax = pcs->xDistMax_Default = stCamShooter_CV.xDistMax_Init;
    pcs->xTheta_User = pcs->xTheta_Current = pcs->xTheta_Default;

    if (*(char *)pcs->abExternDsgVarBoolean[1])
    {
        pcs->pLockedActor = *(struct HIE_tdstSuperObject_ **)pcs->apExternDsgVarPerso[0];
        if (fn_bIsValidObject(pcs->pLockedActor))
        {
            MTH3D_M_vSubVector(&vTemp1, pcs->pTargetActor_position, &pcs->pLockedActor->hGlobalMatrix->stTransformMatrix.stCol_3);
            vTemp1.xZ = 0.0f;
            xX = vTemp1.xX;
            if (xX != 0.0f || vTemp1.xY != 0.0f || vTemp1.xZ != 0.0f)
            {
                {
                    float xY = vTemp1.xY;
                    float xZ = vTemp1.xZ;
                    float xSq;
                    MTH_SQR3_TO(xSq, xX, xY, xZ);
                    MTH_SQRT_TO(xNorm, xSq);
                }
                if (xNorm != 0.0f)
                {
                    xNorm = 1.0f / xNorm;
                    pcs->vRefAxis.xX = xNorm * xX;
                    pcs->vRefAxis.xY = xNorm * vTemp1.xY;
                    pcs->vRefAxis.xZ = xNorm * vTemp1.xZ;
                }
                else
                    pcs->vRefAxis = vTemp1;
            }
            else
                fn_GetPersoNegativeSighting(&pcs->vRefAxis, pcs->pTargetActor);
        }
        else
            fn_GetPersoNegativeSighting(&pcs->vRefAxis, pcs->pTargetActor);
    }
    else
        fn_GetPersoNegativeSighting(&pcs->vRefAxis, pcs->pTargetActor);

    pcs->xFastAlign_StartDistance = pcs->xDistMax;
    pcs->bFastAlign = 1;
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

struct tdstNodeInterpret_* fn_p_MarioMode(struct HIE_tdstSuperObject_* hCamera, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    struct CAM_Shooter_* pcs;

    hCineInfo = hCamera->hLinkedObject.p_stCharacter->h_Cineinfo;
    pcs = &a_stCamShooter[hCineInfo->hCurrent->eTypeOfViewport];
    p_stValue->uDummy.uParam.lValue = fn_MarioMode(pcs);
    p_stValue->eType = 6;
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
            pCamShooter->aiExternDsgVarInt[iCSVarId] = (long)M_GetDsgVarAddr(p_stMind, ucVarId);
        break;
    case eProc_CSHRegisterVectorVar:
        if (iCSVarId >= 0 && iCSVarId < 5)
            pCamShooter->avExternDsgVarVector[iCSVarId] = (long)M_GetDsgVarAddr(p_stMind, ucVarId);
        break;
    case eProc_CSHRegisterPersoVar:
        if (iCSVarId >= 0 && iCSVarId < 5)
            pCamShooter->apExternDsgVarPerso[iCSVarId] = (long)M_GetDsgVarAddr(p_stMind, ucVarId);
        break;
    case eProc_CSHRegisterBooleanVar:
        if (iCSVarId >= 0 && iCSVarId < 5)
            pCamShooter->abExternDsgVarBoolean[iCSVarId] = (long)M_GetDsgVarAddr(p_stMind, ucVarId);
        break;
    case eProc_CSHRegisterFloatVar:
        if (iCSVarId >= 0 && iCSVarId < 5)
            pCamShooter->axExternDsgVarFloat[iCSVarId] = (long)M_GetDsgVarAddr(p_stMind, ucVarId);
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
