#include <stddef.h>
#include "MAT.h"
#include "MTH.h"
#include "GAM.h"
#include "AI.h"
#include "COL.h"
#include "FIL.h"
#include "GEO.h"
#include "TMR.h"
#include "GMT.h"
#include "IPT.h"
#include "MEC.h"
#include "MOR.h"
#include "PO.h"
#include "SCT.h"
#include "SPO.h"
#include "PLD.h"

#define MAKE_CHARACTER_REACT_DYNAMICS()  \
{ \
struct DNM_stParsingDatas* p_stParsingDatas; \
struct DNM_stDynamics* p_stDynamics; \
struct tdstState_* h_State; \
struct tdstDynam_* h_Dynam; \
int hIdCard; \
h_Dynam = p_stSuperObj->hLinkedObject.p_stCharacter->h_Dynam; \
if (h_Dynam != NULL) \
{ \
    if ((p_stDynamics = fn_p_stDynamGetDynamics(h_Dynam)) != NULL) \
    { \
        GAM_vClearCop0Register24Sync(); \
        h_State = p_stSuperObj->hLinkedObject.p_stCharacter->h_3dData->h_CurrentState; \
        if (h_State == NULL) \
            hIdCard = 0; \
        else \
            hIdCard = fn_hGetStateMechanicsIdCard(h_State); \
        if (p_stDynamics->m_tdstDynamicsBaseBlock.m_pCurrentIdCard != hIdCard) \
            DNM_fn_vChangeIdCard(p_stDynamics, hIdCard); \
        if (hIdCard != 0) \
        { \
            p_stParsingDatas = fn_p_stDynamGetParsingDatas(p_stSuperObj->hLinkedObject.p_stCharacter->h_Dynam); \
            g_a_pfnDynamicFunction[DNM_fn_eIdentityCardGetType((void*)hIdCard)](p_stDynamics, p_stSuperObj, p_stParsingDatas, (void*)hIdCard, (float)g_stEngineStructure.stEngineTimer.ulUsefulDeltaTime / 1000.0f); \
            if (fn_bHasEndFlag4000(p_stDynamics)) \
                p_stDynamics->m_tdstDynamicsBaseBlock.m_pstReport->m_ulPrevSurfaceState = p_stDynamics->m_tdstDynamicsBaseBlock.m_pstReport->m_ulCurrSurfaceState; \
            fn_vDynamSetUsedMechanics(h_Dynam, DNM_fn_eIdentityCardGetType((void*)hIdCard)); \
        } \
        GAM_vClearCop0Register24Sync(); \
    } \
} \
}

char gcGlobAleat = 0;

INLINE
tdObjectType fn_otStandardGameGetFamilyType (struct tdstStandardGame_* h_StdGame)
    { return(h_StdGame->otObjectFamilyType); }

static __inline unsigned char fn_bIsMiscFlag80(struct tdstStandardGame_* p_stStdGame)
{
    int bFlag = 0;
    if (p_stStdGame->ucMiscFlags & 0x80) bFlag = 1;
    return bFlag;
}

static __inline int fn_bHasEndFlag4000(struct DNM_stDynamics* p_stDyn)
{
    int bFlag = 0;
    if (p_stDyn->m_tdstDynamicsBaseBlock.ulEndFlags & 0x4000) bFlag = 1;
    return bFlag;
}

static __inline unsigned short fn_uwGetBrainMainCounter(struct tdstEngineObject_* p_stObject)
{
    unsigned short uwCounter = 0;
    if (p_stObject->h_3dData != NULL) uwCounter = p_stObject->h_3dData->uwBrainMainCounter;
    return uwCounter;
}

void fn_vGetScrollSpeedMatCollided(struct HIE_tdstSuperObject_ *p_stSuperObj, struct MTH3D_tdstVector_ *p_stVector,
                                           unsigned int ulObstacleType, int ulMTIndex)
{
    struct DNM_stReport      *p_stDynamReport;
    struct tdstDynam_ * h_Dynam;
    struct DNM_stDynamics    *p_stDynamics;
    struct DNM_stObstacle    *p_stObstacle;
    struct GMT_tdstGameMaterial_ *hGmt;

    MTH3D_M_vNullVector(p_stVector);

    if ((h_Dynam = M_GetMSHandle(p_stSuperObj, Dynam)) == NULL)
        return;

    if ((p_stDynamics = fn_p_stDynamGetDynamics(h_Dynam)) == NULL)
        return;

    p_stDynamReport = DNM_M_p_stDynamicsGetReport(p_stDynamics);
    if (!p_stDynamReport)
        return;

    switch (ulObstacleType)
    {
    default:
        p_stObstacle = DNM_M_p_stReportGetObstacle(p_stDynamReport);
        break;

    case 1:
        p_stObstacle = DNM_M_p_stReportGetGround(p_stDynamReport);
        break;

    case 2:
        p_stObstacle = DNM_M_p_stReportGetWall(p_stDynamReport);
        break;

    case 3:
        p_stObstacle = DNM_M_p_stReportGetCharacter(p_stDynamReport);
        break;

    case 4:
        p_stObstacle = DNM_M_p_stReportGetWater(p_stDynamReport);
        break;

    case 5:
        p_stObstacle = DNM_M_p_stReportGetCeil(p_stDynamReport);
        break;
    }

    hGmt = DNM_M_hObstacleGetCollidedMaterial(p_stObstacle);
    if (!GMT_fn_b_ulIsValid(hGmt))
        return;

    {

        struct HIE_tdstSuperObject_ *p_stObjectCollided = DNM_M_p_stObstacleGetObject(p_stObstacle);
        ACP_tdxHandleOfObject hObject;

        hObject = HIE_fn_p_stGetGeometricObjectFromSuperObject(p_stObjectCollided);

        {
            struct MTH3D_tdstVector_ vXYZSpeed, vGlobalSpeed;
            struct MAT_tdstTransformation_ mGlobalToPerso;
            struct GLI_tdstDataOfElement_ stElement;
            ACP_tdxIndex xNbFaceCollided;
            struct MTH3D_tdstVector_ vContact, vNorm, vPt1, vPt2, vV12;
            struct MAT_tdstTransformation_ mGlobalToObst;

            MAT_fn_vInvert(&mGlobalToObst, HIE_fn_hGetSuperObjectGlobalMatrix(p_stObjectCollided));

            MAT_fn_vApplyOnVertex(&vContact, &mGlobalToObst, DNM_M_p_stObstacleGetContact(p_stObstacle));
            MAT_fn_vApplyOnVector(&vNorm, &mGlobalToObst, DNM_M_p_stObstacleGetNorm(p_stObstacle));

            MTH3D_M_vCopyVector(&vPt1, &vContact);
            MTH3D_M_vCopyVector(&vPt2, &vContact);

            MTH3D_M_vAddVector(&vPt1, &vPt1, &vNorm);
            MTH3D_M_vSubVector(&vPt2, &vPt2, &vNorm);
            MTH3D_M_vSubVector(&vV12, &vPt2, &vPt1);

            INT_fn_bIntersectSegmentWithFaceOfGeometricObject(
                &vPt1, &vPt2, &vV12, hObject, 1, &xNbFaceCollided, &stElement);

            if (!xNbFaceCollided)
                return;

            if (!GEO_vGetFaceSurfaceSpeed(hObject, stElement.xElements, stElement.xIndexOfFace, &vXYZSpeed, ulMTIndex))
                return;

            MAT_fn_vApplyOnVector(&vGlobalSpeed, HIE_fn_hGetSuperObjectGlobalMatrix(p_stObjectCollided), &vXYZSpeed);

            MAT_fn_vInvert(&mGlobalToPerso, HIE_fn_hGetSuperObjectGlobalMatrix(p_stSuperObj));

            MAT_fn_vApplyOnVector(p_stVector, &mGlobalToPerso, &vGlobalSpeed);
        }
    }
}

void InitArrayOfDynamicFunction(struct DNM_stDynamics* (**p_fnDynamicFunction)(struct DNM_stDynamics*, struct HIE_tdstSuperObject_*, struct DNM_stParsingDatas*, void*, float))
{
    p_fnDynamicFunction[0] = DNM_p_stDynamicsCameraMechanics;
    p_fnDynamicFunction[1] = MEC_p_stDynamicsBaseMechanics;
}

int fn_h_GetCurrentDNMIdCard(struct HIE_tdstSuperObject_* p_SuperObjPerso)
{
    struct tdstState_* h_State;

    h_State = p_SuperObjPerso->hLinkedObject.p_stCharacter->h_3dData->h_CurrentState;

    if (h_State == NULL) return 0;

    return fn_hGetStateMechanicsIdCard(h_State);
}

void fn_vTransferSpeedInformationPLA_DNM(struct HIE_tdstSuperObject_* p_SuperObjPerso, float xLastFrame)
{
    struct tdstDynam_* h_Dynam;
    struct DNM_stDynamics* p_stDynamics;
    struct MTH3D_tdstVector_* p_MthVector;
    struct MTH3D_tdstMatrix_* p_MthRotationMatrix;

    if ((h_Dynam = p_SuperObjPerso->hLinkedObject.p_stCharacter->h_Dynam) != NULL)
    {
        if ((p_stDynamics = fn_p_stDynamGetDynamics(h_Dynam)) != NULL)
        {
            p_MthVector = PLA_fn_stGetLinearSpeedVector(p_SuperObjPerso, xLastFrame);
            p_MthRotationMatrix = PLA_fn_stGetAngularSpeedMatrix(p_SuperObjPerso, xLastFrame);
            if (p_MthVector != NULL)
            {
                MTH3D_M_vCopyVector(&p_stDynamics->m_tdstDynamicsBaseBlock.m_stSpeedAnim, p_MthVector);
            }
            if (p_MthRotationMatrix != NULL)
            {
                MEC_vImposeRelativeRotation(p_stDynamics, p_MthRotationMatrix);
            }
        }
    }
}

void fn_vMakeCharacterThink(struct HIE_tdstSuperObject_* p_stSuperObj)
{
    struct AI_tdstAIModel_* p_stAIModel;
    struct tdstBrain_* h_Brain;
    struct AI_tdstMind_* p_stMind;

    fn_v3dDataUpdateBrainCounter(p_stSuperObj);
    if (fn_b3dDataCanComputeBrain(p_stSuperObj))
    {
        if ((h_Brain = p_stSuperObj->hLinkedObject.p_stCharacter->h_Brain) != NULL)
        {
            if ((p_stMind = h_Brain->p_stMind) != NULL)
            {
                if (h_Brain->bActiveDuringTransition || !fn_bIsTransitionInProgress())
                {
                    if (p_stSuperObj->hLinkedObject.p_stCharacter->h_3dData != NULL) p_stSuperObj->hLinkedObject.p_stCharacter->h_3dData->uwBrainMainCounter++;
                    gcGlobAleat = (p_stSuperObj->hLinkedObject.p_stCharacter->h_3dData != NULL ? p_stSuperObj->hLinkedObject.p_stCharacter->h_3dData->uwBrainMainCounter : 0) & 0xffff;
                    fn_vInitDistanceWaypoint();
                    fn_vInitDistanceAct();
                    fn_vInitRecherchePerso();
                    if (!fn_bDoReflexPerso(p_stSuperObj))
                    {
                        if ((h_Brain = p_stSuperObj->hLinkedObject.p_stCharacter->h_Brain) != NULL)
                        {
                            if ((p_stMind = h_Brain->p_stMind) != NULL)
                            {
                                fn_bDoIntelligencePerso(p_stSuperObj);
                            }
                        }
                    }
                }
            }
        }
    }
}

void __cdecl fn_vMakeCharacterMechanicallyReact(struct HIE_tdstSuperObject_ *p_stSuperObj)
{
    struct tdstDynam_* h_Dynam;
    struct DNM_stDynamics *p_stDynamics;
    void *h_IdentityCard;

    if ((h_Dynam = M_GetMSHandle(p_stSuperObj, Dynam)) == NULL)
        return;
    if ((p_stDynamics = fn_p_stDynamGetDynamics(h_Dynam)) == NULL)
        return;

    h_IdentityCard = fn_h_GetCurrentDNMIdCard(p_stSuperObj);

    if (DNM_M_pDynamicsGetCurrentIdCard(p_stDynamics) != h_IdentityCard)
        DNM_fn_vChangeIdCard(p_stDynamics, h_IdentityCard);

    if (h_IdentityCard != NULL)
    {
        g_a_pfnDynamicFunction[DNM_fn_eIdentityCardGetType(h_IdentityCard)]
        (
            p_stDynamics,
            p_stSuperObj,
            fn_p_stDynamGetParsingDatas(M_GetMSHandle(p_stSuperObj, Dynam)),
            h_IdentityCard,
            M_xGetUsefulDeltaTimeInSeconds(g_stEngineStructure.stEngineTimer)
        );

        if (DNM_M_bDynamicsIsCollisionReport(p_stDynamics)) DNM_M_ReportStateTranslate(DNM_M_p_stDynamicsGetReport(p_stDynamics));
        fn_vDynamSetUsedMechanics(h_Dynam, DNM_fn_eIdentityCardGetType(h_IdentityCard));
    }
}

void fn_vMakeCharacterReact(struct HIE_tdstSuperObject_* p_stSuperObj)
{
    unsigned long ulCurrentBits;
    struct tdstStandardGame_* hStdGame = M_GetMSHandle(p_stSuperObj, StandardGame);

    if (!g_InGameMenu2DActivated && fn_otStandardGameGetFamilyType(hStdGame) != C_InvalidObjectType)
    {
        ulCurrentBits = fn_ulStandardGameGetCustomBits(hStdGame);
        if ((ulCurrentBits & 0x20000) && PLA_fn_bTestIfEndOfAction(p_stSuperObj))
        {
            fn_vKillEngineObjectOrAlwaysByPointer(HIE_fn_hGetSuperObjectObject(p_stSuperObj));
            return;
        }

        if ((ulCurrentBits & (GAM_C_CustBitUnseenFrozen | GAM_C_CustBitOutOfVisibility))
            != (GAM_C_CustBitUnseenFrozen | GAM_C_CustBitOutOfVisibility))
        {

            if (!((ulCurrentBits & GAM_C_CustBitNoAI)
                || ((ulCurrentBits & GAM_C_CustBitNoAIWhenTooFar)
                    && fn_bStandardGameIsTooFar(hStdGame))))
            {
                fn_vMakeCharacterThink(p_stSuperObj);

                if ((hStdGame = M_GetMSHandle(p_stSuperObj, StandardGame)) != NULL)
                    ulCurrentBits = fn_ulStandardGameGetCustomBits(hStdGame);
            }

            if (hStdGame
                && !((ulCurrentBits & GAM_C_CustBitNoMechanic)
                    || ((ulCurrentBits & GAM_C_CustBitNoMecaWhenTooFar)
                        && fn_bStandardGameIsTooFar(hStdGame)))
                && !fn_bIsTransitionInProgress())
            {
                if (M_GetMSHandle(p_stSuperObj, Cineinfo) == NULL || !CAM_fn_bGetLightComputation(M_GetMSHandle(p_stSuperObj, Cineinfo)))
                    fn_vMakeCharacterMechanicallyReact(p_stSuperObj);
            }
        }
    }
}

unsigned char fn_ucGetHitPoints(struct tdstEngineObject_* _p_stObject)
{
    return _p_stObject->h_StandardGame->ucHitPoints;
}
