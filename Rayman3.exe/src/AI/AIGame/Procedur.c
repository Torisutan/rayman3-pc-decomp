#include <stddef.h>
#include <string.h>
#include <stdio.h>
#include "AI.h"
#include "MTH.h"
#include "GAM.h"
#include "COL.h"
#include "DPT.h"
#include "FIL.h"
#include "FMN.h"
#include "GMT.h"
#include "IPO.h"
#include "IPT.h"
#include "MEC.h"
#include "MOR.h"
#include "SPO.h"
#include "AI/AIBase/Specif/ActTable.h"
#include "INO.h"
#include "SVG.h"
#include "TXT.h"
#include "VID.h"
#include "ago.h"
#include "AI/AIGame/Specif/AITools.h"
#include "GAM/TTrouble/Specif/DspFix.h"
#include "LDR/Specif/u_memory.h"
#include "LDR/Specif/u_string.h"
#include "ERM.h"
#include "GLI.h"
#include "POS.h"
#include "ago/Tobies.h"
#include "GLI/Specif/Init_Gli.h"
#include "GLI/Specif/PC_WaterEffect.h"

#define CHEAT_CODE_DELTA_TIME	1
#define CHEAT_CODE_INVERT_PAD	2
#define CHEAT_CODE_RANDOM_PAD	3
#define PRF_C_lMaxNbCheatCodeVariable 3
extern int a_lCheatCodeVariable[PRF_C_lMaxNbCheatCodeVariable];

#define MMG_PC_C_lTamperDsgMemShift        0x78
#define MMG_PC_C_lTamperIntelligenceShift  0x60

struct _stMenuPause {
    int pauseEnabled;
    int lIAmInTheInventory;
    int NumeroVp;
    float xXXXTransparency;
    unsigned int ulTimer;
    int iVmsStringNumber;
    struct MTH3D_tdstVector_ stVmsPosition;
    float xVmsParameterInit;
    float xVmsParameter;
    char* pszVmsString;
    char szVmsStringToDraw[256];
    long lVmsPad;
    int iPadStringNumber;
    struct MTH3D_tdstVector_ stPadPosition;
    float xPadParameterInit;
    float xPadParameter;
    char pszPadString[256];
    char szPadStringToDraw[256];
    int iDemoStringNumber;
    struct MTH3D_tdstVector_ stDemoPosition;
    float xDemoParameterInit;
    float xDemoParameter;
    char* pszDemoString;
    char szDemoStringToDraw[256];
};

struct _stMenuPause myMenuPause;

void fn_vResetCheapCharacterList(unsigned int ulInd);

#define AI_C_VALID_GET  1

struct tdstNodeInterpret_ *fn_p_stSetHitPoints(struct HIE_tdstSuperObject_ *p_SuperObjPerso, struct tdstNodeInterpret_ *p_stTree, struct tdstEngineObject_ *p_stObject);
struct tdstNodeInterpret_ *__cdecl fn_p_stAddHitPoints( struct HIE_tdstSuperObject_ *p_SuperObjPerso, struct tdstNodeInterpret_ *p_stTree, struct tdstEngineObject_ *p_stObject);
struct tdstNodeInterpret_ *__cdecl fn_p_stSubHitPoints( struct HIE_tdstSuperObject_ *p_SuperObjPerso, struct tdstNodeInterpret_ *p_stTree, struct tdstEngineObject_ *p_stObject);
struct tdstNodeInterpret_ *__cdecl fn_p_stSetHitPointsMax( struct HIE_tdstSuperObject_ *p_SuperObjPerso, struct tdstNodeInterpret_ *p_stTree, struct tdstEngineObject_ *p_stObject);
struct tdstNodeInterpret_ *__cdecl fn_p_stAddHitPointsMax( struct HIE_tdstSuperObject_ *p_SuperObjPerso, struct tdstNodeInterpret_ *p_stTree, struct tdstEngineObject_ *p_stObject);
struct tdstNodeInterpret_ *__cdecl fn_p_stSubHitPointsMax( struct HIE_tdstSuperObject_ *p_SuperObjPerso, struct tdstNodeInterpret_ *p_stTree, struct tdstEngineObject_ *p_stObject);

unsigned char g_DoAutoSaveWhenChangeMap = 1;
char TEXT_gc_ViewportFixed = 1;
unsigned int g_ulMode = 0xFFFFFFFF;
unsigned int g_ulOverRideRayTraceSpoMask = HIE_C_Flag_ulNotHitByRayTrace;
int GLI_g_50_or_60_HzMode = 50;
unsigned char AI_g_ucLastMarioPadUsed = 0;
unsigned int g_bNoInterpolationForThisSPOMove = 0;
unsigned int g_lNbListOfCheapCharacterList = 0;
unsigned char g_bNoSpeedForIntermAnim = 0;
int iNumLoop = 0;
int AGO_g_SuperObjectForAGOs = NULL;
unsigned char g_bInGameMenu = FALSE;
char SAV2_g_LevelNameToSave[20];
unsigned char g_a4_ucSectorDisplayPriority[4];
struct GEO_tdstColor_ GLI_stFogColor;
float GLI_xFogBlendFar;
float GLI_xFogBlendNear;
float GLI_xFogInfinite;
float GLI_xFogFar;
float GLI_xFogNear;
unsigned char GLI_g_bSaveFog;
struct tdstFogParams_ GLI_g_stSaveFog;
int GlobalLoopInit[50];
int GlobalLoopTree[50];
int GlobalLoopCpt[50];
float TEXT_gaf_FloatParameters[10];
int TEXT_gai_IntParameters[10];
struct _tdstCheapCharacterList g_aListOfCheapCharacterList[10];

void __cdecl MMG_PC_fn_vTamperRandomEntry(void)
{
    struct HIE_tdstSuperObject_ *p_stNode;
    struct HIE_tdstSuperObject_ *p_stRoot;
    struct tdstEngineObject_ *p_stObj;
    struct tdstStandardGame_* hStdGame;
    struct tdstBrain_* hBrain;
    struct AI_tdstMind_ *p_stMind;
    int iLeft;

    iLeft = rand();
    p_stRoot = gp_stDynamicWorld;
    for (;;)
    {
        for (p_stNode = p_stRoot->hFirstElementDyn; p_stNode != NULL; p_stNode = p_stNode->hNextBrotherDyn)
        {
            p_stObj = (struct tdstEngineObject_ *)HIE_fn_hGetSuperObjectObject(p_stNode);
            hStdGame = p_stObj->h_StandardGame;
            if (hStdGame != NULL && (fn_ulStandardGameGetCustomBits(hStdGame) & GAM_C_CustBitNoAI) == 0)
            {
                hBrain = p_stObj->h_Brain;
                if (hBrain != NULL)
                {
                    p_stMind = hBrain->p_stMind;
                    if (p_stMind != NULL)
                    {
                        if (iLeft == 0)
                        {
                            p_stMind->p_stIntelligence = (struct tdstIntelligence_ *)
                                ((char *)p_stMind->p_stIntelligence + MMG_PC_C_lTamperIntelligenceShift);
                            p_stMind->p_stDsgMem = (struct tdstDsgMem_ *)
                                ((char *)p_stMind->p_stDsgMem + MMG_PC_C_lTamperDsgMemShift);
                            return;
                        }
                        iLeft--;
                    }
                }
            }
        }
    }
}

void __cdecl FUN_004ba310(unsigned long *_p_ulTable)
{
    _p_ulTable[6] = (unsigned long)strchr;
    _p_ulTable[13] = 0;
    _p_ulTable[2] = 0;
    _p_ulTable[7] = 0;
    _p_ulTable[0] = 0;
    _p_ulTable[4] = 0;
    _p_ulTable[10] = 0;
    _p_ulTable[3] = 0;
    _p_ulTable[14] = 0;
    _p_ulTable[5] = 0;
    _p_ulTable[15] = 0;
    _p_ulTable[9] = 0;
    _p_ulTable[8] = 0;
    _p_ulTable[11] = 0;
    _p_ulTable[12] = 0;
    _p_ulTable[1] = (unsigned long)MMG_PC_fn_vTamperRandomEntry;
}

struct tdstNodeInterpret_* fn_p_stR3SetValue(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    enum tdeProcedureId_ eProcedureId;
    struct tdstGetSetParam_ stParam;
    unsigned int ulIndEnv;
    unsigned int ulValue;

    eProcedureId = (p_stTree - 1)->uDummy.uId.eProcedureId;
    ulIndEnv = 0;
    switch (eProcedureId)
    {
    case eProc_R3SetScore:
    case eProc_R3SetNbCage:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        ulIndEnv = stParam.uDummy.uParam.lValue;
        break;
    }
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    ulValue = stParam.uDummy.uParam.lValue;

    switch (eProcedureId)
    {
    case eProc_R3SetScore:
        fn_vR3SetEnvScoreWithRevisit(ulIndEnv, ulValue);
        break;
    case eProc_R3SetNbCage:
        fn_vR3SetEnvNbCage(ulIndEnv, ulValue);
        break;
    case eProc_R3SetCurrentEnvNumber:
        fn_vR3SetCurrentEnvNumber(ulValue);
        break;
    case eProc_R3SetNbCineOpen:
        fn_vR3SetNbCineOpen(ulValue);
        break;
    case eProc_R3SetNbBonusOpen:
        fn_vR3SetNbBonusOpen(ulValue);
        break;
    case eProc_R3SetAutoSave:
        g_DoAutoSaveWhenChangeMap = ulValue;
        break;
    case eProc_R3SetEndOfGame:
        fn_vR3SetEndOfGame(ulValue);
        break;
    }

    return p_stTree;
}

struct tdstNodeInterpret_ *__cdecl fn_p_stMiscUltraProcedure(
    struct HIE_tdstSuperObject_ *p_SuperObjPerso, struct tdstNodeInterpret_ *p_stTree)
{

    enum tdeProcedureId_  eProcedureId=M_eProcedureIdInterpret(p_stTree-1);
    struct tdstGetSetParam_    stParam;

    struct HIE_tdstSuperObject_  *hNewSuperObjPerso;
    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId),p_SuperObjPerso,&hNewSuperObjPerso);

    switch(eProcedureId)
    {
    case eProc_SetCharacterPriority :
        {
            M_EvalNextParameter(&stParam);
            CS_fn_vSetCharacterPriority(M_GetMSHandle(hNewSuperObjPerso, CollSet), (unsigned char) M_ReturnParam_lValue(&stParam));
        }
        return(p_stTree);
        break;

    case eProc_EraseLastGoThroughMaterial:
        M_vSetLastCollidedGoThroughMaterialOfBrain(M_GetMSHandle(hNewSuperObjPerso,Brain), GMT_C_ulInvalidHandle);
        return p_stTree;
        break;

    case eProc_FactorAnimationFrameRate:
        M_EvalNextParameter(&stParam);
        fn_v3dDataFactorFrameRate(((struct tdstEngineObject_ *)(HIE_fn_hGetSuperObjectObject(hNewSuperObjPerso)))->h_3dData,M_ReturnParam_lValue(&stParam));
        return(p_stTree);
        break;

    case eProc_SetGoThroughMechanicsHandling:
        {
            ACP_tdxBool bFlag;
            M_EvalNextParameter(&stParam);
            bFlag = M_GetSetParam_lValue(&stParam);
            M_vSetWarnMechanicsFlagOfBrain(M_GetMSHandle(hNewSuperObjPerso,Brain), bFlag);
        }
        return(p_stTree);
        break;

    case eProc_SetDynamicAlwaysActive:
        M_EvalNextParameter(&stParam);
        fn_vChangeDynamicAlwaysActiveState(hNewSuperObjPerso, (unsigned char)M_GetSetParam_lValue(&stParam));
        return(p_stTree);

    default:
        break;
    }
    return(p_stTree);
}

struct tdstNodeInterpret_* fn_p_stMiscNoProcedure(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    void* hMecIdCard;
    struct DNM_stDynamics* p_stDynamics;
    struct tdstDynam_* h_Dynam;
    struct tdstComport_* p_stComport;
    struct tdstIntelligence_* p_stIntelligence;
    enum tdeProcedureId_ eProcedureId;

    eProcedureId = (p_stTree - 1)->uDummy.uId.eProcedureId;

    switch (eProcedureId)
    {
    case eProc_IgnoreTraceFlagForNextPicking:
        g_ulOverRideRayTraceSpoMask = 0;
        return p_stTree;
    case eProc_BreakAI:
    {
        struct AI_tdstMind_* p_stMind;

        p_stMind = p_SuperObjPerso->hLinkedObject.p_stCharacter->h_Brain->p_stMind;
        if (p_stMind->bDoingIntel)
            p_stIntelligence = p_stMind->p_stIntelligence;
        else
            p_stIntelligence = p_stMind->p_stReflex;
        p_stComport = p_stIntelligence->p_stCurrentComport;
        fn_vInitActionTable(p_stIntelligence);
        if (p_stComport->p_stSchedule == NULL)
            p_stIntelligence->p_stCurrentSchedule = NULL;
        else
            p_stIntelligence->p_stCurrentSchedule = p_stComport->p_stSchedule->p_stNodeInterpret;
        iNumLoop = 0;
        fn_vSetProcedureActionReturn(11);
        return p_stTree;
    }
    case eProc_ResetDynamicsWithCard:
        h_Dynam = p_SuperObjPerso->hLinkedObject.p_stCharacter->h_Dynam;
        if (h_Dynam)
        {
            p_stDynamics = fn_p_stDynamGetDynamics(h_Dynam);
            if (p_stDynamics)
            {
                hMecIdCard = (void*)fn_h_GetCurrentDNMIdCard(p_SuperObjPerso);
                if (hMecIdCard)
                    DNM_fn_vChangeIdCard(p_stDynamics, hMecIdCard);
            }
        }
        return p_stTree;
    case eProc_PlayerIsDead:
        fn_vSnifThePlayerIsDead();
        return p_stTree;
    }

    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stDeletePersoFromGameProcedure(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stKillPersoAndClearVariableProcedure(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    enum tdeProcedureId_ eProcedureId = M_eProcedureIdInterpret(p_stTree-1);
    struct tdstEngineObject_ *hKilledObject;
    struct tdstGetSetParam_  stParam;
    struct AI_tdstMind_        *p_stMind;
    unsigned char       ucVarId;
    unsigned int        i;

    switch (eProcedureId)
    {
    case eProc_KillPersoAndClearVariable:
        M_vEvalNextVarId(p_stMind, ucVarId);
        if (fn_ucGetDsgVar(ucVarId, (unsigned char)0, p_stMind, &stParam) == AI_C_VALID_GET)
        {

            hKilledObject = M_GetSetParam_p_stEngineObjValue(&stParam);
            for (i = 0; i < g_lNbListOfCheapCharacterList; i++)
            {
                if (g_aListOfCheapCharacterList[i].NumberOfCheapCharacter > 0 && (M_GetEngineObject(g_aListOfCheapCharacterList[i].pReferenceObject) == hKilledObject))
                    fn_vResetCheapCharacterList(i);
            }

            fn_vKillEngineObjectOrAlwaysByPointer(hKilledObject);

            if (hKilledObject == M_GetEngineObject(p_SuperObjPerso))
            {
                fn_vSetProcedureActionReturn(C_ACTION_ENGINE_STOP | C_ACTION_ENGINE_STOP_RULE);
            }

            M_GetSetParam_p_stEngineObjValue(&stParam) = NULL;
            ucVarId = fn_ucSetDsgVar(ucVarId, 0, p_stMind, &stParam);
        }
        return p_stTree;

    case eProc_KillPerso:
        {
            M_EvalNextParameter(&stParam);

            hKilledObject = M_GetSetParam_p_stEngineObjValue(&stParam);
            for (i = 0; i < g_lNbListOfCheapCharacterList; i++)
            {
                if (g_aListOfCheapCharacterList[i].NumberOfCheapCharacter > 0 && (M_GetEngineObject(g_aListOfCheapCharacterList[i].pReferenceObject) == hKilledObject))
                    fn_vResetCheapCharacterList(i);
            }

            fn_vKillEngineObjectOrAlwaysByPointer(hKilledObject);

            if (hKilledObject == M_GetEngineObject(p_SuperObjPerso))
            {
                fn_vSetProcedureActionReturn(C_ACTION_ENGINE_STOP | C_ACTION_ENGINE_STOP_RULE);
            }
        }
        return p_stTree;

    default:
        break;
    }
    return p_stTree;
}

struct tdstNodeInterpret_ *fn_p_stMiscProcedure(struct HIE_tdstSuperObject_ *p_SuperObjPerso, struct tdstNodeInterpret_ *p_stTree)
{
    enum tdeProcedureId_ eProcedureId = M_eProcedureIdInterpret(p_stTree-1);
    struct tdstGetSetParam_ stValue;
    struct tdstEngineObject_ *p_stObj;
    ACP_tdxBool bFreeze;
    struct tdstStandardGame_ *hStdGame;
    ACP_tdxBool bPlatform;
    struct HIE_tdstSuperObject_ *hChild;
    struct DNM_stDynamics *p_stDynamic;
    struct tdstDynam_ *hDynam;
    long lIndex;
    char *pMapName;
    M_EvalNextParameter(&stValue);
    switch (eProcedureId)
    {
    case eProc_ForcePersoHandling:
        p_stObj = M_GetSetParam_p_stEngineObjValue(&stValue);
        if (p_stObj->h_StandardGame->ulLastTrame == g_stEngineStructure.stEngineTimer.ulTrameNumber)
        {
            p_stObj->h_StandardGame->ulLastTrame = g_stEngineStructure.stEngineTimer.ulTrameNumber - 1;
            HIE_fn_vInvalidateHierarchy(fn_h_StandardGameGetSuperObject(p_stObj->h_StandardGame));
        }
        return p_stTree;
    case eProc_HierFreezeEngine:
        bFreeze = M_GetSetParam_ucValue(&stValue);
        if (bFreeze)
            fn_vSaveEngineClock();
        else if (g_stEngineStructure.bEngineFrozen)
            fn_vLoadEngineClock();
        g_stEngineStructure.bEngineFrozen = bFreeze;
        return p_stTree;
    case eProc_HierSetPlatformType:
        hStdGame = M_GetMSHandle(p_SuperObjPerso, StandardGame);
        bPlatform = M_GetSetParam_ucValue(&stValue);
        if (hStdGame->ucPlatFormType != bPlatform)
        {
            if (hStdGame->ucPlatFormType)
            {
                LST2_M_DynamicForEachElementOf(p_SuperObjPerso, hChild, lIndex)
                {
                    if (hChild->ulTypeOfLinkedObject == HIE_C_ulActor)
                    {
                        hDynam = M_GetMSHandle(hChild, Dynam);
                        if (hDynam)
                        {
                            p_stDynamic = fn_p_stDynamGetDynamics(hDynam);
                            if (p_stDynamic)
                            {
                                if (MEC_fn_bIsBaseMechanic(p_stDynamic))
                                    MEC_fn_vFreePlatformLink(p_stDynamic, hChild);
                            }
                        }
                        fn_vReputCharacterSuperObjectAtTheWorld(hChild);
                    }
                }
            }
            hStdGame->ucPlatFormType = bPlatform;
            HIE_fn_vChangeFather(p_SuperObjPerso, HIE_M_hGetSuperObjectFather(p_SuperObjPerso), bPlatform);
        }
        return p_stTree;
    case eProc_SetMainActor:
        MC_fn_vSetNewMainCharacter(MC_fn_hGetFirstMainCharNode(), fn_h_StandardGameGetSuperObject(M_GetSetParam_p_stEngineObjValue(&stValue)->h_StandardGame));
        return p_stTree;
    case eProc_ActivateObject:
        fn_vForceActiveAnObject(M_GetSetParam_p_stEngineObjValue(&stValue));
        return p_stTree;
    case eProc_DesactivateObject:
        fn_vDesactiveAnObject(M_GetSetParam_p_stEngineObjValue(&stValue));
        return p_stTree;
    case eProc_ChangeMap:
    case eProc_ChangeMapWithTransition:
    case eProc_ChangeMapNoAutosave:
        pMapName = fn_szGetStringFromTextOrStringParam(&stValue);
        if (!_stricmp(pMapName, "menumap"))
        {
            GAM_fn_vAskToChangeLevel(SAV2_g_LevelNameToSave, FALSE);
            fn_vR3ReInitScore();
        }
        else
        {
            GAM_fn_vAskToChangeLevel(pMapName, eProcedureId == eProc_ChangeMap);
            if (!_stricmp(pMapName, "staff"))
                strcpy(SAV2_g_LevelNameToSave, "endgame");
            else
                strcpy(SAV2_g_LevelNameToSave, pMapName);
            if (g_DoAutoSaveWhenChangeMap == 1)
            {
                fn_vR3StoreInitScore();
                FUN_0044b440(g_CurrentSaveName);
            }
        }
        return p_stTree;
    case eProc_SetActionReturn:
        g_ucUseDefaultActionReturn = 1;
        g_ucNewActionReturn = M_GetSetParam_cValue(&stValue);
        return p_stTree;
    case eProc_SetGlobalAccelerationFactorForAnims:
        fn_v3dDataSetGlobalAccelerationFactor(M_GetSetParam_xValue(&stValue));
        return p_stTree;
    }
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stMiscMoreProcedure(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    enum tdeProcedureId_ eProcedureId;
    struct tdstGetSetParam_ stParam1;
    struct tdstGetSetParam_ stParam2;

    eProcedureId = (p_stTree - 1)->uDummy.uId.eProcedureId;

    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam1);
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam2);

    switch (eProcedureId)
    {
    case eProc_PlayerIsDeadWithPlacement:
        fn_vSnifThePlayerIsDeadWithResurrectionAt(
            stParam1.uDummy.uParam.p_stEngObjValue ? fn_h_StandardGameGetSuperObject(stParam1.uDummy.uParam.p_stEngObjValue->h_StandardGame) : NULL,
            stParam2.uDummy.uParam.p_stEngObjValue ? fn_h_StandardGameGetSuperObject(stParam2.uDummy.uParam.p_stEngObjValue->h_StandardGame) : NULL);
        return p_stTree;
    }

    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stDynamProcedure(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    unsigned int ulIndex;
    struct tdstCineinfo_* hCineinfo;
    struct HIE_tdstSuperObject_* hNewSuperObjPerso;
    enum tdeProcedureId_ eProcedureId;

    eProcedureId = (p_stTree - 1)->uDummy.uId.eProcedureId;

    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId), p_SuperObjPerso, &hNewSuperObjPerso);

    switch (eProcedureId)
    {
    case 0xAD:
        if (g_stEngineStructure.h_StdCamCaracter)
        {
            hCineinfo = g_stEngineStructure.h_StdCamCaracter->hLinkedObject.p_stCharacter->h_Cineinfo;
            if (CAM_fn_hCineInfoGetSuperObjectTargeted(hCineinfo->hCurrent) == hNewSuperObjPerso)
            {
                struct MTH3D_tdstVector_* p_stPos = (struct MTH3D_tdstVector_*)&hNewSuperObjPerso->hGlobalMatrix->stTransformMatrix.stCol_3;
                for (ulIndex = 0; ulIndex < 8; ulIndex++)
                {
                    hCineinfo->AveragePosition.a_CheckedTime[ulIndex] = 0.03f;
                    hCineinfo->AveragePosition.a_CheckedSpeed[ulIndex].xX = 0.0f; hCineinfo->AveragePosition.a_CheckedSpeed[ulIndex].xY = 0.0f; hCineinfo->AveragePosition.a_CheckedSpeed[ulIndex].xZ = 0.0f;
                    MTH3D_M_vCopyVector(&hCineinfo->AveragePosition.a_CheckedPos[ulIndex], p_stPos);
                }
            }
        }
        return p_stTree;
    }
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stLogWindowProcedure(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    int stParam[4];
    return fn_p_stEvalTree(p_SuperObjPerso, p_stTree, (struct tdstGetSetParam_*)stParam);
}

struct tdstNodeInterpret_ *fn_p_stHitPointsProcedure(struct HIE_tdstSuperObject_ *p_SuperObjPerso, struct tdstNodeInterpret_ *p_stTree)
{
	struct tdstGetSetParam_ stParam;
	struct tdstEngineObject_ *hPerso;
	enum tdeProcedureId_ eProcedureId = M_eProcedureIdInterpret(p_stTree-1);

	p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
	switch (eProcedureId)
	{
	case eProc_SetHitPoints:
		return fn_p_stSetHitPoints(p_SuperObjPerso, p_stTree, M_GetSetParam_p_stEngineObjValue(&stParam));
	case eProc_SetHitPointsInit:
		hPerso = M_GetSetParam_p_stEngineObjValue(&stParam);
		p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
		fn_vSetHitPointsInit(hPerso, M_GetSetParam_ucValue(&stParam));
		return p_stTree;
	case eProc_SetHitPointsToInitValue:
		fn_vSetHitPointsToInitValue(M_GetSetParam_p_stEngineObjValue(&stParam));
		return p_stTree;
	case eProc_SetHitPointsToMaxValue:
		fn_vSetHitPointsToMaxValue(M_GetSetParam_p_stEngineObjValue(&stParam));
		return p_stTree;
	case eProc_AddHitPoints:
		return fn_p_stAddHitPoints(p_SuperObjPerso, p_stTree, M_GetSetParam_p_stEngineObjValue(&stParam));
	case eProc_SubHitPoints:
		return fn_p_stSubHitPoints(p_SuperObjPerso, p_stTree, M_GetSetParam_p_stEngineObjValue(&stParam));
	}
	return p_stTree;
}

struct tdstNodeInterpret_ *fn_p_stSetHitPoints(struct HIE_tdstSuperObject_ *p_SuperObjPerso, struct tdstNodeInterpret_ *p_stTree, struct tdstEngineObject_ *p_stObject)
{
    struct tdstGetSetParam_ stParam;
    unsigned char ucValue;

    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    ucValue = (unsigned char)((stParam.eType == E_vt_Float) ? MTH_M_xRealToLong(stParam.uDummy.uParam.xValue) : stParam.uDummy.uParam.lValue);
    fn_vSetHitPoints(p_stObject, ucValue);
    return p_stTree;
}

struct tdstNodeInterpret_ *__cdecl fn_p_stAddHitPoints(
    struct HIE_tdstSuperObject_ *p_SuperObjPerso, struct tdstNodeInterpret_ *p_stTree, struct tdstEngineObject_ *p_stObject)
{
	struct tdstGetSetParam_ stParam;
	unsigned char ucValue;

	p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
	ucValue = (unsigned char)((stParam.eType == E_vt_Float) ? MTH_M_xRealToLong(stParam.uDummy.uParam.xValue) : stParam.uDummy.uParam.lValue);
	fn_vAddHitPoints(p_stObject,ucValue);

	return p_stTree;
}

struct tdstNodeInterpret_ *__cdecl fn_p_stSubHitPoints(
    struct HIE_tdstSuperObject_ *p_SuperObjPerso, struct tdstNodeInterpret_ *p_stTree, struct tdstEngineObject_ *p_stObject)
{
	struct tdstGetSetParam_ stParam;
	unsigned char ucValue;

	p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
	ucValue = (unsigned char)((stParam.eType == E_vt_Float) ? MTH_M_xRealToLong(stParam.uDummy.uParam.xValue) : stParam.uDummy.uParam.lValue);
	(void) fn_ucSubHitPoints(p_stObject,ucValue);

	return p_stTree;
}

struct tdstNodeInterpret_ *__cdecl fn_p_stHitPointsMaxProcedure(struct HIE_tdstSuperObject_ *p_SuperObjPerso, struct tdstNodeInterpret_ *p_stTree)
{
	struct tdstGetSetParam_ stParam;
    enum tdeProcedureId_ eProcedureId=M_eProcedureIdInterpret(p_stTree-1);

	p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
#if defined(__DEBUG_AI__)
	M_VerifyTypeOfParamAction(&stParam, E_vt_Perso);
#endif

	switch(eProcedureId)
	{
	case eProc_SetHitPointsMax :
		return(fn_p_stSetHitPointsMax(p_SuperObjPerso, p_stTree, M_GetSetParam_p_stEngineObjValue(&stParam)));
		break;

#if !defined(_AI_EXCLUDE_NEVER_USED_)
	case eProc_SetHitPointsMaxToInitValue :
		fn_vSetHitPointsMaxToInitValue(M_GetSetParam_p_stEngineObjValue(&stParam));
		return p_stTree;
		break;

	case eProc_SetHitPointsMaxToMaxValue :
		fn_vSetHitPointsMaxToMaxValue(M_GetSetParam_p_stEngineObjValue(&stParam));
		return p_stTree;
		break;
#endif

	case eProc_AddHitPointsMax :
		return(fn_p_stAddHitPointsMax(p_SuperObjPerso, p_stTree, M_GetSetParam_p_stEngineObjValue(&stParam)));
		break;

#if !defined(_AI_EXCLUDE_NEVER_USED_)
	case eProc_SubHitPointsMax :
		return(fn_p_stSubHitPointsMax(p_SuperObjPerso, p_stTree, M_GetSetParam_p_stEngineObjValue(&stParam)));
		break;
#endif

	default:
		break;
	}

	return(p_stTree);
}

struct tdstNodeInterpret_ *__cdecl fn_p_stSetHitPointsMax(
    struct HIE_tdstSuperObject_ *p_SuperObjPerso, struct tdstNodeInterpret_ *p_stTree, struct tdstEngineObject_ *p_stObject)
{
	struct tdstGetSetParam_ stParam;
	unsigned char ucValue;

	p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
	ucValue = (unsigned char)((stParam.eType == E_vt_Float) ? MTH_M_xRealToLong(stParam.uDummy.uParam.xValue) : stParam.uDummy.uParam.lValue);
	fn_vSetHitPointsMax(p_stObject,ucValue);
	return p_stTree;
}

struct tdstNodeInterpret_ *__cdecl fn_p_stAddHitPointsMax(
    struct HIE_tdstSuperObject_ *p_SuperObjPerso, struct tdstNodeInterpret_ *p_stTree, struct tdstEngineObject_ *p_stObject)
{
	struct tdstGetSetParam_ stParam;
	unsigned char ucValue;

	p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
	ucValue = (unsigned char)((stParam.eType == E_vt_Float) ? MTH_M_xRealToLong(stParam.uDummy.uParam.xValue) : stParam.uDummy.uParam.lValue);

	fn_vAddHitPointsMax(p_stObject,ucValue);

	return p_stTree;
}

struct tdstNodeInterpret_ *__cdecl fn_p_stSubHitPointsMax(
    struct HIE_tdstSuperObject_ *p_SuperObjPerso, struct tdstNodeInterpret_ *p_stTree, struct tdstEngineObject_ *p_stObject)
{
	struct tdstGetSetParam_ stParam;
	unsigned char ucValue;

	p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
	ucValue = (unsigned char)((stParam.eType == E_vt_Float) ? MTH_M_xRealToLong(stParam.uDummy.uParam.xValue) : stParam.uDummy.uParam.lValue);

	(void) fn_ucSubHitPointsMax(p_stObject,ucValue);

	return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stListZDDZDEProcedure(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    enum tdeProcedureId_ eProcedureId;
    unsigned short xMask;
    unsigned short xPersoMask;
    struct tdstList_* p_stList;
    short xIndex;
    struct tdstGetSetParam_ stValue;

    eProcedureId = (p_stTree - 1)->uDummy.uId.eProcedureId;

    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
    p_stList = (struct tdstList_*)stValue.uDummy.uParam.lValue;

    if (eProcedureId == eProc_ListAffectTypeZDEWithTypeZDE)
    {
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
        xPersoMask = stValue.uDummy.uParam.uwValue;
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
        fn_vAffectTypeZdeWithTypeZdeInList(p_stList, p_SuperObjPerso, xPersoMask, stValue.uDummy.uParam.uwValue);
    }
    else
    {
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
        xIndex = stValue.uDummy.uParam.wValue;
        if (eProcedureId == eProc_ListAffectPersoZDD)
        {
            fn_vAffectZddInList(p_stList, p_SuperObjPerso, 0, xIndex);
        }
        else if (eProcedureId == eProc_ListAffectModuleZDD)
        {
            fn_vAffectZddInList(p_stList, p_SuperObjPerso, 1, xIndex);
        }
        else
        {
            if (eProcedureId == eProc_ListAffectPersoZDE || eProcedureId == eProc_ListAffectModuleZDE)
            {
                GMT_fn_vResetEntireMask(&xMask);
            }
            else
            {
                p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
                xMask = stValue.uDummy.uParam.uwValue;
            }
            if (eProcedureId == eProc_ListAffectPersoZDE || eProcedureId == eProc_ListAffectPersoTypeZDE)
            {
                fn_vAffectZdeInList(p_stList, p_SuperObjPerso, 0, xIndex, xMask);
            }
            else if (eProcedureId == eProc_ListAffectModuleZDE || eProcedureId == eProc_ListAffectModuleTypeZDE)
            {
                fn_vAffectZdeInList(p_stList, p_SuperObjPerso, 1, xIndex, xMask);
            }
        }

    }

    return p_stTree;
}

void fn_vFillListWithAllPersoOfAFamilly(struct tdstList_* _p_stList, struct HIE_tdstSuperObject_* _hFather, struct tdstFamilyList_* _hFamily)
{
    struct HIE_tdstSuperObject_* hChild;

    if (_p_stList->ucNbElt >= _p_stList->ucMaxSize)
        return;
    if (_hFather->ulTypeOfLinkedObject == 2 && _hFather->hLinkedObject.p_stCharacter->h_3dData->h_Family == _hFamily)
        fn_vPutInList(_p_stList, _hFather);
    for (hChild = _hFather->hFirstElementDyn; hChild; hChild = hChild->hNextBrotherDyn)
        fn_vFillListWithAllPersoOfAFamilly(_p_stList, hChild, _hFamily);
}

void fn_vFillListWithAllPersoOfAModel(struct tdstList_* _p_stList, struct HIE_tdstSuperObject_* _hFather, struct AI_tdstAIModel_* _p_stModel)
{
    struct tdstBrain_* hBrain;
    struct HIE_tdstSuperObject_* hChild;

    if (_p_stList->ucNbElt >= _p_stList->ucMaxSize)
        return;
    if (_hFather->ulTypeOfLinkedObject == 2)
    {
        hBrain = _hFather->hLinkedObject.p_stCharacter->h_Brain;
        if (hBrain && hBrain->p_stMind->p_stAIModel == _p_stModel)
            fn_vPutInList(_p_stList, _hFather);
    }
    for (hChild = _hFather->hFirstElementDyn; hChild; hChild = hChild->hNextBrotherDyn)
        fn_vFillListWithAllPersoOfAModel(_p_stList, hChild, _p_stModel);
}

struct tdstNodeInterpret_* fn_p_stListProcedure(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct tdstGetSetParam_ stParam1;
    struct tdstGetSetParam_ stParam2;
    enum tdeProcedureId_ eProcedureId;
    struct tdstList_* p_stList;
    struct tdstFamilyList_* hFamily;
    struct HIE_tdstSuperObject_* hPerso;
    struct AI_tdstAIModel_* p_stModel;
    unsigned char ucPos;
    struct tdstBrain_* hBrain;

    eProcedureId = (p_stTree - 1)->uDummy.uId.eProcedureId;

    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam1);
    p_stList = *(struct tdstList_**)&stParam1;

    switch (eProcedureId)
    {
    case eProc_AddPersoInList:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam1);
        fn_vPutInList(p_stList, fn_h_StandardGameGetSuperObject(stParam1.uDummy.uParam.p_stEngObjValue->h_StandardGame));
        return p_stTree;

    case eProc_AddPersoInListAt:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam1);
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam2);
        fn_vInsertPersoAtPositionInList(p_stList, fn_h_StandardGameGetSuperObject(stParam1.uDummy.uParam.p_stEngObjValue->h_StandardGame), stParam2.uDummy.uParam.ucValue);
        return p_stTree;

    case eProc_DeletePersoAtInList:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam1);
        fn_vDeletePersoAtPositionInList(p_stList, stParam1.uDummy.uParam.ucValue);
        return p_stTree;

    case eProc_FindPersoAndDeleteInList:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam1);
        fn_bFindPersoAndDeleteInList(p_stList, fn_h_StandardGameGetSuperObject(stParam1.uDummy.uParam.p_stEngObjValue->h_StandardGame));
        return p_stTree;

    case eProc_ListSelect:
        return fn_p_stListSelect(p_stList, 0, p_stTree);

    case eProc_ListUnSelect:
        p_stTree = fn_p_stListSelect(p_stList, 1, p_stTree);
        return p_stTree;

    case eProc_ListSort:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam1);
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam2);
        p_stTree = fn_p_stListSort(p_stList, stParam1.uDummy.uParam.ucValue, stParam2.uDummy.uParam.cValue, p_stTree);
        return p_stTree;

    case eProc_ListSortByFamily:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam1);
        fn_vSortListByFamily(p_stList, stParam1.uDummy.uParam.hFamily);
        return p_stTree;

    case eProc_ListSortByModel:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam1);
        fn_vSortListByModel(p_stList, stParam1.uDummy.uParam.p_stModel);
        return p_stTree;

    case eProc_FillListWithAllPersoOfAFamily:
        p_stList->ucNbElt = 0;
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam2);
        hFamily = stParam2.uDummy.uParam.hFamily;
        fn_vFillListWithAllPersoOfAFamilly(p_stList, gp_stDynamicWorld, hFamily);
        return p_stTree;

    case eProc_FillListWithAllPersoOfAModel:
        p_stList->ucNbElt = 0;
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam2);
        p_stModel = stParam2.uDummy.uParam.p_stModel;
        fn_vFillListWithAllPersoOfAModel(p_stList, gp_stDynamicWorld, p_stModel);
        return p_stTree;

    case eProc_DeleteFamilyInList:
        ucPos = 0;
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam2);
        hFamily = stParam2.uDummy.uParam.hFamily;
        while ((hPerso = fn_p_stGetPersoInList(p_stList, ucPos)) != NULL)
        {
            if (hPerso->hLinkedObject.p_stCharacter->h_3dData->h_Family == hFamily)
                fn_vDeletePersoAtPositionInList(p_stList, ucPos);
            else
                ucPos++;
        }
        return p_stTree;

    case eProc_DeleteModelInList:
        ucPos = 0;
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam2);
        p_stModel = stParam2.uDummy.uParam.p_stModel;
        while ((hPerso = fn_p_stGetPersoInList(p_stList, ucPos)) != NULL)
        {
            hBrain = hPerso->hLinkedObject.p_stCharacter->h_Brain;
            if (hBrain && hBrain->p_stMind->p_stAIModel == p_stModel)
                fn_vDeletePersoAtPositionInList(p_stList, ucPos);
            else
                ucPos++;
        }
        return p_stTree;
    }

    return p_stTree;
}

struct tdstNodeInterpret_ *__cdecl fn_p_stListEnsembleProcedure(
    struct HIE_tdstSuperObject_ *p_SuperObjPerso, struct tdstNodeInterpret_ *p_stTree)
{
    struct tdstGetSetParam_ stValue;
    enum tdeProcedureId_ eProcedureId=M_eProcedureIdInterpret(p_stTree-1);
    struct tdstList_ *p_stListA,*p_stListB,*p_stListC;

    M_EvalNextParameter(&stValue);
    p_stListA=(struct tdstList_ *) M_GetSetParam_Dsg_List(&stValue);

    M_EvalNextParameter(&stValue);
    p_stListB=(struct tdstList_ *) M_GetSetParam_Dsg_List(&stValue);

    if (eProcedureId==eProc_ListAdd)
    {
        fn_vAddList(p_stListA,p_stListB);
    }
    else
    {
        M_EvalNextParameter(&stValue);
        p_stListC=(struct tdstList_ *) M_GetSetParam_Dsg_List(&stValue);

        switch(eProcedureId)
        {
        case eProc_ListUnion :
            fn_vUnionList(p_stListA,p_stListB,p_stListC);
            return(p_stTree);
            break;

        case eProc_ListInter :
            fn_vInterList(p_stListA,p_stListB,p_stListC);
            return(p_stTree);
            break;

        case eProc_ListDiff :
            fn_vDiffList(p_stListA,p_stListB,p_stListC);
            return(p_stTree);
            break;

        default:
            break;
        }
    }
    return(p_stTree);
}

struct tdstNodeInterpret_* fn_p_stLinkTableProcedure(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct tdstObjectsTablesList_* hTable;
    unsigned char ucObj1;
    enum tdeProcedureId_ eProcedureId;
    struct tdstGetSetParam_ stParam;

    eProcedureId = (p_stTree - 1)->uDummy.uId.eProcedureId;

    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);

    switch (eProcedureId)
    {
    case eProc_SwapLinkTableObjects:
        ucObj1 = stParam.uDummy.uParam.ucValue;
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        fn_vExchangeTwoObjectsInCurrentObjectsTable(p_SuperObjPerso, ucObj1, stParam.uDummy.uParam.ucValue);
        return p_stTree;

    case eProc_ReinitTableObjects:
        hTable = stParam.uDummy.uParam.hObjectTable;
        if (fn_d_hGetInitObjectsTable(hTable) != NULL)
        {
            fn_vReInitObjectTable(hTable);
            PLA_fn_vStopCurrentMorphAnim(p_SuperObjPerso);
            MOR_fn_vRemoveMorph2(p_SuperObjPerso);
        }
        return p_stTree;

    case eProc_ChangeCurrentObjectTable:
        p_SuperObjPerso->hLinkedObject.p_stCharacter->h_3dData->h_CurrentObjectsTable = stParam.uDummy.uParam.hObjectTable;
        return p_stTree;
    }

    return p_stTree;
}

struct tdstNodeInterpret_ *__cdecl fn_p_stBuildObjectTableFromTableAndStringProcedure(
    struct HIE_tdstSuperObject_ *p_SuperObjPerso, struct tdstNodeInterpret_ *p_stTree)
{
    struct tdstGetSetParam_    stParam;
    enum tdeProcedureId_  eProcedureId = M_eProcedureIdInterpret(p_stTree-1);
    char                 *pszChar;

    M_EvalNextParameter(&stParam);
    switch (eProcedureId)
    {
    case eProc_BuildObjectTableFromFormattedString:
    {
        float         xScreenWidth;
        long          lStart, lEnd;
        struct stTfmtStatus_ stStatus;

        pszChar = fn_szGetStringFromTextOrStringParam(&stParam);
        M_EvalNextParameter(&stParam);
        xScreenWidth = M_ReturnParam_xValue(&stParam);
        M_EvalNextParameter(&stParam);
        lStart = M_ReturnParam_lValue(&stParam);
        M_EvalNextParameter(&stParam);
        lEnd = M_ReturnParam_lValue(&stParam);

        if (lStart < 0)
            lStart = 0;

        TFMT_wPositionModulesAccordingToText(&stStatus, p_SuperObjPerso, pszChar,
                                             lStart, lEnd, xScreenWidth, NULL, -1);
    }
        return p_stTree;

    case eProc_BuildObjectTableFromTableAndString:
    {
			short wNbObjectsInTargetTable = 0, wNbObjectsInSourceTable = 0;
			short wTargetObject = 0;

			struct tdstObjectsTablesList_* hSourceObjectTable = M_GetSetParam_hObjectTable(&stParam);

			struct tdstObjectsTablesList_* hTargetObjectTable = fn_h3dDataGetCurrentObjectsTable(M_GetMSHandle(p_SuperObjPerso,3dData));
			wNbObjectsInTargetTable = fn_uwGetObjectTableNumberOfelements(hTargetObjectTable);
			wNbObjectsInSourceTable = fn_uwGetObjectTableNumberOfelements(hSourceObjectTable);

			M_EvalNextParameter(&stParam);
			pszChar = fn_szGetStringFromTextOrStringParam(&stParam);

			while ( (*pszChar) && (wTargetObject < wNbObjectsInTargetTable) )
			{

				short wSourceObject = toupper(*pszChar) - ' ';
				if ( wSourceObject < 0 || wSourceObject >= wNbObjectsInSourceTable )
					wSourceObject = 0;

				fn_vCopyObjectFromObjectTabletoAnother(hTargetObjectTable, hSourceObjectTable, wTargetObject, wSourceObject);

				pszChar ++;
				wTargetObject ++;
			}

			while ( wTargetObject < wNbObjectsInTargetTable )
			{

				fn_vCopyObjectFromObjectTabletoAnother(hTargetObjectTable, hSourceObjectTable, wTargetObject, 0);

				wTargetObject ++;
			}
    }
        return p_stTree;

    default:
        break;
    }
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stModuleControlProcedure(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    int lModuleId;
    enum tdeProcedureId_ eProcedureId;
    struct tdstGetSetParam_ stParam1 = {0};

    eProcedureId = (p_stTree - 1)->uDummy.uId.eProcedureId;

    if (eProcedureId != eProc_ReleaseAllModulesControl)
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam1);

    switch (eProcedureId)
    {
    case eProc_TakeManyModulesControl:
        lModuleId = stParam1.uDummy.uParam.lValue;
        lModuleId--;
        while (lModuleId >= 0)
        {
            fn_vTakeControlOfChannel(p_SuperObjPerso->hLinkedObject.p_stCharacter, lModuleId, 1);
            lModuleId--;
        }
        return p_stTree;
    case eProc_TakeModuleControl:
        fn_vTakeControlOfChannel(p_SuperObjPerso->hLinkedObject.p_stCharacter, stParam1.uDummy.uParam.uwValue, 1);
        return p_stTree;
    case eProc_ReleaseModuleControl:
        fn_vTakeControlOfChannel(p_SuperObjPerso->hLinkedObject.p_stCharacter, stParam1.uDummy.uParam.uwValue, 0);
        return p_stTree;
    case eProc_ReleaseAllModulesControl:
        fn_vTakeControlOfChannel(p_SuperObjPerso->hLinkedObject.p_stCharacter, 0xffff, 0);
        return p_stTree;
    }

    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stSaveGameProcedure(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    enum tdeProcedureId_ eProcedureId;
    eProcedureId = (p_stTree - 1)->uDummy.uId.eProcedureId;
    switch (eProcedureId) {
    case eProc_QuitGame:
        fn_vChangeEngineMode(2);
        fn_vSetProcedureActionReturn(3);
        break;
    }
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stChangeActivationChannelProcedure(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct HIE_tdstSuperObject_* hNewSuperObjPerso;
    enum tdeProcedureId_ eProcedureId;
    unsigned short uwChannelNumber;
    struct tdstGetSetParam_ stParam;

    eProcedureId = (p_stTree - 1)->uDummy.uId.eProcedureId;

    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId), p_SuperObjPerso, &hNewSuperObjPerso);

    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    uwChannelNumber = stParam.uDummy.uParam.uwValue;

    switch (eProcedureId)
    {
    case eProc_ActivateChannel:
        fn_vActivateChannel(hNewSuperObjPerso, uwChannelNumber, 1);
        return p_stTree;

    case eProc_DeactivateChannel:
        fn_vActivateChannel(hNewSuperObjPerso, uwChannelNumber, 0);
        return p_stTree;
    }

    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stFogProcedure(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    enum tdeProcedureId_  eProcedureId=M_eProcedureIdInterpret(p_stTree-1);
    struct tdstGetSetParam_    stParam;

    static char           cGlobalFogIsOn;
    switch(eProcedureId)
    {
    case eProc_FogActivate:
        {
            unsigned char ucValue;
            M_EvalNextParameter(&stParam);
            ucValue = (unsigned char) M_ReturnParam_lValue(&stParam);
            if (ucValue)
                GLI_cGlobalFogIsOn=1;
            else
                GLI_cGlobalFogIsOn=0;
        }
        return(p_stTree);
        break;

    case eProc_SetFogColor:
        {
            struct GEO_tdstColor_ stColor;
            M_EvalNextParameter(&stParam);
            fn_vConvertParamToColor(&stParam,&stColor);

            memcpy(&GLI_stFogColor, &stColor, sizeof(struct GEO_tdstColor_));

        }
        return(p_stTree);
        break;

    case eProc_SetFogNearFarInf:
        {
            MTH_tdxReal xDist;

            M_EvalNextParameter(&stParam);
            xDist=M_ReturnParam_xValue(&stParam);

            GLI_xFogNear = xDist;

            M_EvalNextParameter(&stParam);
            xDist=M_ReturnParam_xValue(&stParam);

            GLI_xFogFar = xDist;

            M_EvalNextParameter(&stParam);
            xDist=M_ReturnParam_xValue(&stParam);

            GLI_xFogInfinite = xDist;
        }
        return(p_stTree);
        break;

    case eProc_SetFogBlend:
        {
            MTH_tdxReal xDist;

            M_EvalNextParameter(&stParam);
            xDist=M_ReturnParam_xValue(&stParam);

            GLI_xFogBlendNear = xDist;

            M_EvalNextParameter(&stParam);
            xDist=M_ReturnParam_xValue(&stParam);

            GLI_xFogBlendFar = xDist;
        }
        return(p_stTree);
        break;

    case eProc_RestoreFog:
        {
            if (GLI_g_bSaveFog)
            {
                GLI_stFogColor.xR = GLI_g_stSaveFog.stColor.xR;
                GLI_stFogColor.xG = GLI_g_stSaveFog.stColor.xG;
                GLI_stFogColor.xB = GLI_g_stSaveFog.stColor.xB;
                GLI_stFogColor.xA = GLI_g_stSaveFog.stColor.xA;
                GLI_xFogNear      = GLI_g_stSaveFog.xDepthStart;
                GLI_xFogFar       = GLI_g_stSaveFog.xDepthEnd;
                GLI_xFogInfinite  = GLI_g_stSaveFog.xInfinite;
                GLI_xFogBlendNear = GLI_g_stSaveFog.xBlendStart;
                GLI_xFogBlendFar  = GLI_g_stSaveFog.xBlendEnd;
                GLI_g_bSaveFog = FALSE;
                GLI_cGlobalFogIsOn = cGlobalFogIsOn;
            }
        }
        return(p_stTree);
        break;

    case eProc_SaveFog:
        {
            if (!GLI_g_bSaveFog)
            {
                GLI_g_stSaveFog.stColor.xR  = GLI_stFogColor.xR;
                GLI_g_stSaveFog.stColor.xG  = GLI_stFogColor.xG;
                GLI_g_stSaveFog.stColor.xB  = GLI_stFogColor.xB;
                GLI_g_stSaveFog.stColor.xA  = GLI_stFogColor.xA;
                GLI_g_stSaveFog.xDepthStart = GLI_xFogNear;
                GLI_g_stSaveFog.xDepthEnd   = GLI_xFogFar;
                GLI_g_stSaveFog.xInfinite   = GLI_xFogInfinite;
                GLI_g_stSaveFog.xBlendStart = GLI_xFogBlendNear;
                GLI_g_stSaveFog.xBlendEnd   = GLI_xFogBlendFar;
                GLI_g_bSaveFog = TRUE;
                cGlobalFogIsOn = GLI_cGlobalFogIsOn;
            }
        }
        return(p_stTree);
        break;

    default:
        break;
    }
    return(p_stTree);
}

struct tdstNodeInterpret_ *fn_p_stPersoLightProcedure(
struct HIE_tdstSuperObject_ *p_SuperObjPerso, struct tdstNodeInterpret_ *p_stTree)
{
    enum tdeProcedureId_  eProcedureId = M_eProcedureIdInterpret(p_stTree-1);
    MS_tdxHandleToMSLight h_MSLight = NULL;

    struct HIE_tdstSuperObject_  *hNewSuperObjPerso;
    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId), p_SuperObjPerso, &hNewSuperObjPerso);

    h_MSLight = M_GetEngineObject(hNewSuperObjPerso)->h_MSLight;

    if (h_MSLight == NULL)
    {
        return(fn_p_stSwapNextParameter2(p_stTree));
    }
    else
    {
        struct tdstGetSetParam_ stParam;

        switch(eProcedureId)
        {
        case eProc_PersoLightOn:
            fn_vMSLightSetOnOff(h_MSLight,1);
            return(p_stTree);
            break;

        case eProc_PersoLightOff:
            fn_vMSLightSetOnOff(h_MSLight,0);
            return(p_stTree);
            break;

        case eProc_SetPersoLightNearFar:
            {
                MTH_tdxReal xNear,xFar;

                M_EvalNextParameter(&stParam);
                xNear=M_ReturnParam_xValue(&stParam);

                M_EvalNextParameter(&stParam);
                xFar=M_ReturnParam_xValue(&stParam);

                fn_vMSLightSetNearFar(h_MSLight,xNear,xFar);
            }
            return(p_stTree);
            break;

        case eProc_SetPersoLightColor:
            {
                struct GEO_tdstColor_ stColor;
                M_EvalNextParameter(&stParam);
                fn_vConvertParamToColor(&stParam,&stColor);
                fn_vMSLightSetColorRGBA(h_MSLight,stColor.xR,stColor.xG,stColor.xB,stColor.xA);
            }
            return(p_stTree);
            break;

            #if !defined(_AI_EXCLUDE_NEVER_USED_)
            case eProc_SetPersoLightLittleBigAlpha:
                {
                    MTH_tdxReal xAlpha;

                    M_EvalNextParameter(&stParam);
                    xAlpha=M_ReturnParam_xValue(&stParam);
                    fn_vMSLightSetLittleAlpha(h_MSLight,xAlpha);

                    M_EvalNextParameter(&stParam);
                    xAlpha=M_ReturnParam_xValue(&stParam);
                    fn_vMSLightSetBigAlpha(h_MSLight,xAlpha);
                }
                return(p_stTree);
                break;

            case eProc_SetPersoLightGyrophare:
                {
                    MTH_tdxReal xStep;
                    ACP_tdxBool bOnOff;

                    M_EvalNextParameter(&stParam);
                    bOnOff=M_GetSetParam_lValue(&stParam)?TRUE:FALSE;

                    M_EvalNextParameter(&stParam);
                    xStep=M_ReturnParam_xValue(&stParam);

                    fn_vMSLightSetGiroPhare(h_MSLight,(unsigned char) bOnOff,xStep);
                }
                return(p_stTree);
                break;

            case eProc_SetPersoLightPulse:
                {
                    MTH_tdxReal xStep,xMaxRange;
                    ACP_tdxBool bOnOff;

                    M_EvalNextParameter(&stParam);
                    bOnOff=M_GetSetParam_lValue(&stParam)?TRUE:FALSE;

                    M_EvalNextParameter(&stParam);
                    xStep=M_ReturnParam_xValue(&stParam);

                    M_EvalNextParameter(&stParam);
                    xMaxRange=M_ReturnParam_xValue(&stParam);

                    fn_vMSLightSetPulse(h_MSLight,(unsigned char) bOnOff,xStep,xMaxRange);
                }
                return(p_stTree);
                break;

            case eProc_SetPersoLightParalleleType:
                fn_vMSLightSetTypeOfLight(h_MSLight,1);
                return(p_stTree);
                break;
                #endif

        case eProc_SetPersoLightSphericalType:
            fn_vMSLightSetTypeOfLight(h_MSLight,2);
            return(p_stTree);
            break;

            #if !defined(_AI_EXCLUDE_NEVER_USED_)
            case eProc_SetPersoLightHotSpotType:
                fn_vMSLightSetTypeOfLight(h_MSLight,3);
                return(p_stTree);
                break;

            case eProc_SetPersoLightAmbientType:
                fn_vMSLightSetTypeOfLight(h_MSLight,4);
                return(p_stTree);
                break;
                #endif

        default:
            break;
        }
        return(p_stTree);
    }
}

struct tdstNodeInterpret_* fn_p_stKeyboardProcedure(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    enum tdeProcedureId_ eProcedureId;
    struct IPT_tdstEntryElement_* IPT_xHandle;
    struct tdstGetSetParam_ stValue;

    eProcedureId = (p_stTree - 1)->uDummy.uId.eProcedureId;

    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
    IPT_xHandle = (struct IPT_tdstEntryElement_*)stValue.uDummy.uParam.lValue;

    switch (eProcedureId)
    {
    case eProc_DeactivateBut:
        IPT_fn_vDesactivateEntryElement(IPT_xHandle);
        break;
    case eProc_ActivateBut:
        IPT_fn_vActivateEntryElement(IPT_xHandle);
        break;
    }

    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stNoneProcedure(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stTraceProcedure(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct tdstGetSetParam_ stValue;
    static int s_iActivated;

    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);

    if (s_iActivated)
        printf("trace %d\n", (stValue.eType == E_vt_Float) ? MTH_M_xRealToLong(stValue.uDummy.uParam.xValue) : stValue.uDummy.uParam.lValue);

    return p_stTree;
}

void fn_vInternalChangeComportProcedure(struct tdstIntelligence_* p_stAimedPersoIntelligenceOrReflex, struct tdstComport_* p_stComport, ACP_tdxBool _bContinueExecution)
{
    if (p_stAimedPersoIntelligenceOrReflex->p_stCurrentComport != p_stComport)
    {
        if (fn_ucChangeComportIntell(p_stAimedPersoIntelligenceOrReflex, p_stComport))
        {
            if (!_bContinueExecution)
            {
                iNumLoop = 0;
                fn_vSetProcedureActionReturn(8);
            }
        }
    }
}

struct tdstNodeInterpret_* fn_p_stChangeComportIntelligenceProcedure(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct AI_tdstMind_* p_stMind;
    unsigned char bTest;
    struct HIE_tdstSuperObject_* p_stAimedObject;
    struct tdstGetSetParam_ stParam;

    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    if (stParam.uDummy.uParam.p_stEngObjValue == NULL)
    {
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        return p_stTree;
    }
    p_stAimedObject = fn_h_StandardGameGetSuperObject(stParam.uDummy.uParam.p_stEngObjValue->h_StandardGame);
    p_stMind = p_stAimedObject->hLinkedObject.p_stCharacter->h_Brain->p_stMind;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);

    bTest = (p_stAimedObject != p_SuperObjPerso) || !p_stMind->bDoingIntel;
    fn_vInternalChangeComportProcedure(p_stMind->p_stIntelligence, stParam.uDummy.uParam.pComport, bTest);

    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stChangeComportReflexProcedure(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    unsigned char bTest;
    struct AI_tdstMind_* p_stMind;
    struct HIE_tdstSuperObject_* p_stAimedObject;
    struct tdstGetSetParam_ stParam;

    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    p_stAimedObject = fn_h_StandardGameGetSuperObject(stParam.uDummy.uParam.p_stEngObjValue->h_StandardGame);
    p_stMind = p_stAimedObject->hLinkedObject.p_stCharacter->h_Brain->p_stMind;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);

    bTest = (p_stAimedObject != p_SuperObjPerso) || p_stMind->bDoingIntel;
    fn_vInternalChangeComportProcedure(p_stMind->p_stReflex, stParam.uDummy.uParam.pComport, bTest);

    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stChangeMyComportIntelligenceProcedure(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct AI_tdstMind_* p_stMind;
    struct tdstGetSetParam_ stParam;

    p_stMind = p_SuperObjPerso->hLinkedObject.p_stCharacter->h_Brain->p_stMind;

    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);

    fn_vInternalChangeComportProcedure(p_stMind->p_stIntelligence, stParam.uDummy.uParam.pComport, !p_stMind->bDoingIntel);

    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stChangeMyComportReflexProcedure(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct AI_tdstMind_* p_stMind;
    struct tdstGetSetParam_ stParam;

    p_stMind = p_SuperObjPerso->hLinkedObject.p_stCharacter->h_Brain->p_stMind;

    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);

    fn_vInternalChangeComportProcedure(p_stMind->p_stReflex, stParam.uDummy.uParam.pComport, p_stMind->bDoingIntel);

    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stChangeMyComportIntelligenceAndReflexProcedure(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct AI_tdstMind_* p_stMind;
    struct tdstComport_* p_stIntell;
    struct tdstComport_* p_stReflex;
    struct tdstGetSetParam_ stParam;

    p_stMind = p_SuperObjPerso->hLinkedObject.p_stCharacter->h_Brain->p_stMind;

    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    p_stIntell = stParam.uDummy.uParam.pComport;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    p_stReflex = stParam.uDummy.uParam.pComport;

    fn_vInternalChangeComportProcedure(p_stMind->p_stIntelligence, p_stIntell, 0);
    fn_vInternalChangeComportProcedure(p_stMind->p_stReflex, p_stReflex, 0);

    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stTurnProcedure(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct tdstGetSetParam_ stParam;
    float xAngle;
    float xAngleRad;
    enum tdeProcedureId_ eProcedureId;
    struct DNM_stDynamics* p_stDynamics;
    struct tdstDynam_* hDynam;
    struct HIE_tdstSuperObject_* hNewSuperObjPerso;

    eProcedureId = (p_stTree - 1)->uDummy.uId.eProcedureId;
    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId), p_SuperObjPerso, &hNewSuperObjPerso);

    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    xAngle = (stParam.eType == E_vt_Float) ? stParam.uDummy.uParam.xValue : (float)stParam.uDummy.uParam.lValue;

    hDynam = hNewSuperObjPerso->hLinkedObject.p_stCharacter->h_Dynam;
    if (hDynam)
    {
        p_stDynamics = fn_p_stDynamGetDynamics(hDynam);
        if (p_stDynamics != NULL)
        {
            switch (eProcedureId)
            {
            case eProc_Turn:
                xAngleRad = 0.017453292f * xAngle;
                xAngleRad = xAngleRad * (0.001f * g_stEngineStructure.stEngineTimer.ulUsefulDeltaTime);
                MEC_vTurnAroundZAxis(p_stDynamics, xAngleRad);
                break;
            case eProc_Turn2:
                MEC_vTurnAroundZAxis(p_stDynamics, 0.017453292f * xAngle);
                break;
            }
        }
    }

    return p_stTree;
}

void __cdecl fn_vUpdateSuperObjectAfter3DChanges(
    struct HIE_tdstSuperObject_ *_p_SuperObj, struct MAT_tdstTransformation_ *_hGLobalMovedMatrix,
    struct MTH3D_tdstVector_ *_p_stNewPosition, ACP_tdxBool _bIsAnActor)
{

    HIE_fn_vComputeNewRelativeMatrix(_p_SuperObj);

    if (_bIsAnActor)
    {

        if ( _hGLobalMovedMatrix && M_GetMSHandle(_p_SuperObj, Dynam)
             && fn_p_stDynamGetDynamics(M_GetMSHandle(_p_SuperObj, Dynam)) )
        {
            MEC_vImposeRotationMatrix(
                fn_p_stDynamGetDynamics(M_GetMSHandle(_p_SuperObj, Dynam)),
                _hGLobalMovedMatrix
            );
        }
    }
}

struct tdstNodeInterpret_ *__cdecl fn_p_stMiscProtectProcedure(
    struct HIE_tdstSuperObject_ *p_SuperObjPerso, struct tdstNodeInterpret_ *p_stTree)
{
    enum tdeProcedureId_  eProcedureId = M_eProcedureIdInterpret(p_stTree-1);
    unsigned long         ulModule;
    struct AI_tdstMind_          *p_stMind;
    unsigned char         ucVarId;
    struct tdstGetSetParam_    stParam;
    struct MTH3D_tdstVector_ stVector;
    unsigned __int64 ulValue;

    ulModule = (unsigned long)GetModuleHandleA(NULL);

    if (eProcedureId != eProc_UpdateChecksum)
    {
        M_AIFatalError(E_uwAIFatalNotValidProcedure);
        return p_stTree;
    }

    M_vEvalNextVarId(p_stMind, ucVarId);

    if (fn_ucGetDsgVar(ucVarId, 0, p_stMind, &stParam) != 1)
        return p_stTree;

    {
        stVector = M_GetSetParam_stVectorValue(&stParam);

        M_EvalNextParameter(&stParam);
        ulValue = *(unsigned long *)(ulModule + M_GetSetParam_lValue(&stParam));
        *(unsigned __int64 *)&stVector += ulValue * ulValue;
        M_GetSetParam_stVectorValue(&stParam) = stVector;
        M_GetSetParam_Type(&stParam) = E_vt_Vector;
        fn_ucSetDsgVar(ucVarId, 0, p_stMind, &stParam);
    }
    return p_stTree;
}

struct tdstNodeInterpret_ *__cdecl fn_p_stShellExecuteProcedure(
    struct HIE_tdstSuperObject_ *p_SuperObjPerso, struct tdstNodeInterpret_ *p_stTree)
{
    struct tdstGetSetParam_    stParam;
    char                 *szFile;

    if (M_eProcedureIdInterpret(p_stTree-1) != eProc_ShellExecute)
    {
        M_AIFatalError(E_uwAIFatalNotValidProcedure);
        return(p_stTree);
    }
    M_EvalNextParameter(&stParam);
    szFile = fn_szGetStringFromTextOrStringParam(&stParam);
    ShellExecuteA(NULL, NULL, szFile, NULL, NULL, 0);
    return(p_stTree);
}

struct tdstNodeInterpret_ *__cdecl fn_p_stTextSuperImposed(
    struct HIE_tdstSuperObject_ *p_SuperObjPerso, struct tdstNodeInterpret_ *p_stTree)
{
  struct tdstGetSetParam_ stParam;
  M_EvalNextParameter(&stParam);
  TEXT_gc_ViewportFixed = (char) M_GetSetParam_lValue(&stParam);
  return p_stTree;
}

struct tdstNodeInterpret_ *__cdecl fn_p_stTurnPersoProcedure(
    struct HIE_tdstSuperObject_ *p_SuperObjPerso, struct tdstNodeInterpret_ *p_stTree)
{
    struct tdstGetSetParam_    stParam;
    void                 *h_Dynam;
    void                 *p_stDynamic;
    struct HIE_tdstSuperObject_  *p_stAimedObject;
    struct MTH3D_tdstVector_      stVertexDirection, stVertex1;
    enum tdeProcedureId_  eProcedureId = M_eProcedureIdInterpret(p_stTree-1);
    struct HIE_tdstSuperObject_  *hNewSuperObjPerso;

    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId), p_SuperObjPerso, &hNewSuperObjPerso);

    M_EvalNextParameter(&stParam);

    p_stAimedObject = M_GetSetParam_p_stSupObjValue(&stParam);

    h_Dynam = M_GetMSHandle(hNewSuperObjPerso,Dynam);
    if (h_Dynam)
    {
        p_stDynamic = fn_p_stDynamGetDynamics(h_Dynam);
        if (p_stDynamic)
        {

            POS_fn_vGetTranslationVector(HIE_fn_hGetSuperObjectGlobalMatrix(hNewSuperObjPerso), &stVertex1);

            switch (eProcedureId)
            {

            case eProc_DeltaTurnPerso:
            {
                MTH_tdxReal xDX, xDY, xDZ;

                M_EvalNextParameter(&stParam);
                xDX = M_ReturnParam_xValue(&stParam);

                M_EvalNextParameter(&stParam);
                xDY = M_ReturnParam_xValue(&stParam);

                M_EvalNextParameter(&stParam);
                xDZ = M_ReturnParam_xValue(&stParam);

                MTH3D_M_vSetVectorElements(&stVertexDirection, xDX, xDY, xDZ);
                MAT_fn_vApplyOnVertex(&stVertexDirection,
                    HIE_fn_hGetSuperObjectGlobalMatrix(p_stAimedObject), &stVertexDirection);
            }
            break;

            case eProc_TurnPerso:
                POS_fn_vGetTranslationVector(HIE_fn_hGetSuperObjectGlobalMatrix(p_stAimedObject), &stVertexDirection);
                break;

            default:
                return p_stTree;
            }

            MTH3D_M_vSubVector(&stVertexDirection, &stVertexDirection, &stVertex1);
            MEC_vTurnAbsolute(p_stDynamic, &stVertexDirection);
        }
    }

    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stChangeActionProcedure(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct tdstGetSetParam_ stParam;
    struct tdstState_ *h_WantedState;
    ACP_tdxBool bHandleSkippedEventsIfRelevant ;
    unsigned long ulNbFramesForMerging = 0;
    MTH_tdxReal xNLParameter = 0.0f;
    unsigned char bProportional = 0;

        enum tdeProcedureId_ eProcedureId = M_eProcedureIdInterpret(p_stTree-1);

        struct HIE_tdstSuperObject_ *hNewSuperObjPerso;
        fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId),p_SuperObjPerso,&hNewSuperObjPerso);

    M_EvalNextParameter(&stParam);
    h_WantedState=M_GetSetParam_ActionValue(&stParam);

    switch (eProcedureId)
    {
    case eProc_ChangeActionSmoothNoSpeed:
        g_bNoSpeedForIntermAnim = TRUE;
    case eProc_ChangeActionSmooth:
    case eProc_ChangeActionForceSmooth:
    case eProc_ChangeActionRandomSmooth:
    case eProc_ChangeActionWithEventsSmooth:
        M_EvalNextParameter ( & stParam ) ;
        ulNbFramesForMerging = M_GetSetParam_lValue ( & stParam ) ;
        break;
    case eProc_ChangeActionSmoothNL:
    case eProc_ChangeActionForceSmoothNL:
    case eProc_ChangeActionRandomSmoothNL:
    case eProc_ChangeActionWithEventsSmoothNL:
        M_EvalNextParameter ( & stParam ) ;
        ulNbFramesForMerging = M_GetSetParam_lValue ( & stParam ) ;
        M_EvalNextParameter ( & stParam ) ;
        xNLParameter = M_GetSetParam_xValue ( & stParam ) ;
        break;
    case eProc_ChangeActionSmoothProportional:
        M_EvalNextParameter ( & stParam ) ;
        ulNbFramesForMerging = M_GetSetParam_lValue ( & stParam ) ;
        bProportional = 1;
        break;
    case eProc_ChangeActionSmoothSymetric:
        M_EvalNextParameter ( & stParam ) ;
        ulNbFramesForMerging = M_GetSetParam_lValue ( & stParam ) ;
        bProportional = 2;
        break;
    }
    if ( eProcedureId == eProc_ChangeActionWithEvents )
    {
        M_EvalNextParameter ( & stParam ) ;
        bHandleSkippedEventsIfRelevant = M_GetSetParam_lValue ( & stParam ) ;
    }
    else
        bHandleSkippedEventsIfRelevant = FALSE ;

    if ( PLA_fn_bSetNewState ( hNewSuperObjPerso , h_WantedState , ( ACP_tdxBool ) ( eProcedureId == eProc_ChangeActionForce ) , bHandleSkippedEventsIfRelevant , FALSE , ulNbFramesForMerging , xNLParameter , bProportional ) )
    {
        struct tdstDynam_* h_Dynam = M_GetMSHandle(hNewSuperObjPerso,Dynam);

    if ( h_Dynam )
    {
        struct DNM_stDynamics *p_stDynamics = fn_p_stDynamGetDynamics(h_Dynam);
        if ( p_stDynamics )
        {
            DNM_tdxHandleToMecIdentityCard hIdCard = fn_hGetStateMechanicsIdCard (h_WantedState);
            if ( DNM_M_pDynamicsGetCurrentIdCard(p_stDynamics) != hIdCard )
            {
                DNM_fn_vChangeIdCard(p_stDynamics, hIdCard);
            }
        }
    }
}
else
{
    fn_vSetProcedureActionReturn(C_ACTION_ENGINE_STOP_RULE);
}

    g_bNoSpeedForIntermAnim = FALSE;
    return(p_stTree);
}

struct tdstNodeInterpret_* fn_p_stChangeActionRandomProcedure(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    void* hIdCard;
    struct tdstDynam_* h_Dynam;
    struct tdstState_* h_WantedState;
    struct DNM_stDynamics* p_stDynamics;
    struct tdstGetSetParam_ stParam;

    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    h_WantedState = stParam.uDummy.uParam.tdxstHandleToState;

    if (PLA_fn_bSetNewStateWithRandom(p_SuperObjPerso, h_WantedState))
    {
        h_Dynam = p_SuperObjPerso->hLinkedObject.p_stCharacter->h_Dynam;
        if (h_Dynam)
        {
            p_stDynamics = fn_p_stDynamGetDynamics(h_Dynam);
            if (p_stDynamics)
            {
                hIdCard = (void*)fn_hGetStateMechanicsIdCard(h_WantedState);
                if ((void*)p_stDynamics->m_tdstDynamicsBaseBlock.m_pCurrentIdCard != hIdCard)
                    DNM_fn_vChangeIdCard(p_stDynamics, hIdCard);
            }
        }
    }
    else
    {
        fn_vSetProcedureActionReturn(2);
    }

    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stDisplayProcedure(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct HIE_tdstSuperObject_* hNewSuperObjPerso;
    enum tdeProcedureId_ eProcedureId;

    eProcedureId = (p_stTree - 1)->uDummy.uId.eProcedureId;

    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId), p_SuperObjPerso, &hNewSuperObjPerso);

    switch (eProcedureId)
    {
    case eProc_DefaultDisplay:
        {
            int lMask = hNewSuperObjPerso->lDrawModeMask | 8;
            hNewSuperObjPerso->hLinkedObject.p_stCharacter->h_3dData->lDrawMask = lMask;
            hNewSuperObjPerso->lDrawModeMask = lMask;
        }
        break;
    }

    return p_stTree;
}

void fn_vUpdateCharacterSkinList(struct tdst3dData_* h_3dData, struct GLI_tdstMaterial_* hMaterial, short _xSkinIndex)
{
    unsigned int i;

    for (i = 0; i < h_3dData->NbSkinMaterials; i++)
    {
        if (h_3dData->hSkinMaterial[i] == (int)hMaterial)
        {
            h_3dData->xSkinIndex[i] = _xSkinIndex;
            return;
        }
    }
    if (i != 4)
    {
        h_3dData->hSkinMaterial[i] = (int)hMaterial;
        h_3dData->xSkinIndex[i] = _xSkinIndex;
        h_3dData->NbSkinMaterials++;
    }
}

struct tdstNodeInterpret_* fn_p_stSkinMaterialProcedure(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct HIE_tdstSuperObject_* hNewSuperObjPerso;
    short xIndex;
    struct tdstGetSetParam_ stParam;
    enum tdeProcedureId_ eProcedureId;
    static struct GLI_tdstMaterial_* hMaterial;

    eProcedureId = (p_stTree - 1)->uDummy.uId.eProcedureId;
    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId), p_SuperObjPerso, &hNewSuperObjPerso);

    switch (eProcedureId)
    {
    case eProc_SkinMaterial:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        hMaterial = stParam.uDummy.uParam.hVisualMaterial;
        if (hMaterial)
            fn_vUpdateCharacterSkinList(hNewSuperObjPerso->hLinkedObject.p_stCharacter->h_3dData, hMaterial, 0);
        break;
    case eProc_SkinIndex:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        xIndex = stParam.uDummy.uParam.wValue;
        fn_vUpdateCharacterSkinList(hNewSuperObjPerso->hLinkedObject.p_stCharacter->h_3dData, hMaterial, xIndex);
        break;
    }

    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stTransparenceProcedure(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    enum tdeProcedureId_ eProcedureId = (p_stTree - 1)->uDummy.uId.eProcedureId;
    struct tdstGetSetParam_ stParam;
    float xValue;
    int lValue;
    unsigned char bModule = 0;
    struct HIE_tdstSuperObject_* hNewSuperObjPerso;
    struct HIE_tdstSuperObject_* hModule = NULL;
    unsigned short uwChannelNumber;

    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId), p_SuperObjPerso, &hNewSuperObjPerso);

    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);

    switch (eProcedureId)
    {
    case eProc_SetModuleTransparency:
    case eProc_SetModuleTransparency2:
        uwChannelNumber = (eProcedureId == eProc_SetModuleTransparency) ? (unsigned short)stParam.uDummy.uParam.lValue : stParam.uDummy.uParam.uwValue;
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        if (hNewSuperObjPerso->hLinkedObject.p_stCharacter->h_3dData->hArrayOfChannels == NULL)
            break;
        hNewSuperObjPerso = hNewSuperObjPerso->hLinkedObject.p_stCharacter->h_3dData->hArrayOfChannels ? hNewSuperObjPerso->hLinkedObject.p_stCharacter->h_3dData->hArrayOfChannels[uwChannelNumber].hSupObject : NULL;
        if (hNewSuperObjPerso == NULL)
            break;
        hNewSuperObjPerso->ulFlags |= 0x10000;
    case eProc_SetTransparency:
        xValue = (stParam.eType == E_vt_Float) ? stParam.uDummy.uParam.xValue : (float)stParam.uDummy.uParam.lValue;
        if (MTH_M_bLessZero(xValue))
            xValue = 0.0f;
        else if (xValue > 255.0f)
            xValue = 255.0f;
        hNewSuperObjPerso->fTransparenceLevel = xValue;
        if (eProcedureId == eProc_SetTransparency)
            PLA_fn_vUpdateTransparencyForModules(hNewSuperObjPerso);
        break;

    case eProc_ModuleTransparentDisplay:
    case eProc_ModuleTransparentDisplay2:
        uwChannelNumber = (eProcedureId == eProc_ModuleTransparentDisplay) ? (unsigned short)stParam.uDummy.uParam.lValue : stParam.uDummy.uParam.uwValue;
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        if (hNewSuperObjPerso->hLinkedObject.p_stCharacter->h_3dData->hArrayOfChannels == NULL)
            break;
        hModule = hNewSuperObjPerso->hLinkedObject.p_stCharacter->h_3dData->hArrayOfChannels ? hNewSuperObjPerso->hLinkedObject.p_stCharacter->h_3dData->hArrayOfChannels[uwChannelNumber].hSupObject : NULL;
        if (hModule == NULL)
            break;
        bModule = 1;
    case eProc_TransparentDisplay:
        lValue = hNewSuperObjPerso->lDrawModeMask;
        if (stParam.uDummy.uParam.lValue)
            lValue &= ~8;
        else
        {
            lValue |= 8;
            if (bModule)
                hModule->ulFlags &= ~0x10000;
        }
        if (!bModule)
        {
            hNewSuperObjPerso->hLinkedObject.p_stCharacter->h_3dData->lDrawMask = lValue;
            hNewSuperObjPerso->lDrawModeMask = lValue;
        }
        else
            hModule->lDrawModeMask = lValue;
        break;
    }

    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stVisualMaterialProcedure(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    enum tdeProcedureId_ eProcedureId = (p_stTree - 1)->uDummy.uId.eProcedureId;
    struct tdstGetSetParam_ stParam;
    struct GLI_tdstMaterial_* hVisualMaterial;
    struct tdstNodeInterpret_* p_stTreeOrg = p_stTree;
    struct GEO_tdstColor_ stColor;
    int lValue = 0;

    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    hVisualMaterial = stParam.uDummy.uParam.hVisualMaterial;
    if (hVisualMaterial == NULL)
        return fn_p_stSwapNextParameter2(p_stTreeOrg);

    switch (eProcedureId)
    {
    case eProc_SetVMTColor:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        fn_vConvertParamToColor(&stParam, &stColor);
        GLI_xSetMaterialColor(hVisualMaterial, &stColor);
        return p_stTree;

    case eProc_SetVMTSpecularExponent:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        GLI_xGetMaterialSpecularCoef(hVisualMaterial, &lValue, &stColor);
        GLI_xSetMaterialSpecularCoef(hVisualMaterial, lValue = (stParam.eType == E_vt_Float) ? MTH_M_xRealToLong(stParam.uDummy.uParam.xValue) : stParam.uDummy.uParam.lValue, &stColor);
        return p_stTree;

    case eProc_SetVMTSpecularCoef:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        GLI_xGetMaterialSpecularCoef(hVisualMaterial, &lValue, &stColor);
        fn_vConvertParamToColor(&stParam, &stColor);
        GLI_xSetMaterialSpecularCoef(hVisualMaterial, lValue, &stColor);
        return p_stTree;

    case eProc_SetVMTDiffuseCoef:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        fn_vConvertParamToColor(&stParam, &stColor);
        GLI_xSetMaterialDiffuseCoef(hVisualMaterial, &stColor);
        return p_stTree;

    case eProc_SetVMTAmbientCoef:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        fn_vConvertParamToColor(&stParam, &stColor);
        GLI_xSetMaterialAmbientCoef(hVisualMaterial, &stColor);
        return p_stTree;

    case eProc_SetVMTAsChromed:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        GLI_vSetMaterialAsChromed(hVisualMaterial, stParam.uDummy.uParam.lValue);
        return p_stTree;

    case eProc_SetVMTTextureScrollingCoef:
    {
        float xU, xV;

        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        xU = (stParam.eType == E_vt_Float) ? stParam.uDummy.uParam.xValue : (float)stParam.uDummy.uParam.lValue;
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        xV = (stParam.eType == E_vt_Float) ? stParam.uDummy.uParam.xValue : (float)stParam.uDummy.uParam.lValue;
        GLI_xSetMaterialTextureScrollingCoef(hVisualMaterial, 0, 1, xU, xV);
        return p_stTree;
    }

    case eProc_LockVMT:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        GLI_vLockAnimatedTexture(hVisualMaterial);
        return p_stTree;

    case eProc_UnlockVMT:
        GLI_vUnLockAnimatedTexture(hVisualMaterial);
        return p_stTree;

    case eProc_SetVMTFrame:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        GLI_vSetCurrentAnimatedTextureNumber(hVisualMaterial, (stParam.eType == E_vt_Float) ? (int)MTH_M_xRealToLong(stParam.uDummy.uParam.xValue) : stParam.uDummy.uParam.lValue);
        return p_stTree;

    case eProc_DoNotLoadMaterialTextures:
        fn_RemoveTextureFromMaterial(hVisualMaterial);
        return p_stTree;
    }

    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stMenuAndVignetteProcedure(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    char* p_szString;
    struct tdstGetSetParam_ stParam;
    enum tdeProcedureId_ eProcedureId;

    eProcedureId = (p_stTree - 1)->uDummy.uId.eProcedureId;

    switch (eProcedureId)
    {
    case eProc_DisplayVignette:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        p_szString = fn_szGetStringFromTextOrStringParam(&stParam);
        fn_vAskToDisplayVignette(p_szString);
        return p_stTree;

    case eProc_DeleteVignette:
        fn_vAskToDisplayVignette(NULL);
        return p_stTree;
    }

    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_st_SinusEffect_SetFreq(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    enum tdeProcedureId_ eProcedureId;
    int lXFreq;
    int lYFreq;
    int lZFreq;
    struct tdstGetSetParam_ stParam;

    eProcedureId = (p_stTree - 1)->uDummy.uId.eProcedureId;

    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    lXFreq = stParam.uDummy.uParam.wValue;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    lYFreq = stParam.uDummy.uParam.wValue;
    lZFreq = 0;
    if (eProcedureId != eProc_SinEffect_SetFreq)
    {
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        lZFreq = stParam.uDummy.uParam.wValue;
    }

    if (eProcedureId == eProc_SinEffect_SetFreq || eProcedureId == eProc_SinEffect_SetFreq3D)
    {
        GLI_fn_SinusEffect_vSetFreqMesh(lXFreq, lYFreq, lZFreq);
        GLI_fn_SinusEffect_vSetFreqRLI(lXFreq, lYFreq, lZFreq);
    }
    else if (eProcedureId == eProc_SinEffect_SetFreq3DMesh)
    {
        GLI_fn_SinusEffect_vSetFreqMesh(lXFreq, lYFreq, lZFreq);
    }
    else if (eProcedureId == eProc_SinEffect_SetFreq3DRLI)
    {
        GLI_fn_SinusEffect_vSetFreqRLI(lXFreq, lYFreq, lZFreq);
    }

    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_st_SinusEffect_SetPreMultiplier(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct tdstGetSetParam_ stParam;
    MTH_tdxReal X, Y, Z;

    M_EvalNextParameter(&stParam);
    X = M_GetSetParam_xValue(&stParam);
    M_EvalNextParameter(&stParam);
    Y = M_GetSetParam_xValue(&stParam);
    M_EvalNextParameter(&stParam);
    Z = M_GetSetParam_xValue(&stParam);
    GLI_fn_vSetSinusPreMultiplier(X, Y, Z);
    return(p_stTree);
}

struct tdstNodeInterpret_* fn_p_st_SinusEffect_SetAmplitude(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct MTH3D_tdstVector_ stAmp;
    struct tdstGetSetParam_ stParam;

    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    *(&stAmp) = *(&stParam.uDummy.uParam.stVectorValue);
    (&stAmp)->xX = 0.1f * (&stAmp)->xX;
    (&stAmp)->xY = 0.1f * (&stAmp)->xY;
    (&stAmp)->xZ = 0.1f * (&stAmp)->xZ;

    GLI_fn_SinusEffect_vSetAmplitude(&stAmp);

    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_st_SinusEffect_SetRLIParams(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    float xRed;
    float xGreen;
    float xBlue;
    struct tdstGetSetParam_ stParam;
    enum tdeProcedureId_ eProcedureId;

    eProcedureId = (p_stTree - 1)->uDummy.uId.eProcedureId;

    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    xRed = stParam.uDummy.uParam.xValue;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    xGreen = stParam.uDummy.uParam.xValue;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    xBlue = stParam.uDummy.uParam.xValue;

    if (eProcedureId == eProc_SinEffect_SetRLIBase)
    {
        GLI_vSetSinusEffectOnRLIBase(xRed, xGreen, xBlue);
    }
    else if (eProcedureId == eProc_SinEffect_SetRLIAmplitude)
    {
        GLI_vSetSinusEffectOnRLIAmp(xRed, xGreen, xBlue);
    }

    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_st_SinusEffect_SetState(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{

	struct tdstGetSetParam_ stParam;
	char			cState;
	char			cFlag;

	M_EvalNextParameter(&stParam);
	cState = (ACP_tdxIndex) M_GetSetParam_lValue(&stParam);

	if (cState < 64)
		GLI_fn_SinusEffect_vSetState( cState );
	else
	{
		cFlag = GLI_fn_SinusEffect_vGetFlag();
		switch (cState)
		{
			case 64: cFlag &=  ~C_SinusEffect_cAffectSecondViewPort;	break;
			case 65: cFlag |=  C_SinusEffect_cAffectSecondViewPort;		break;
			case 66: cFlag &=  ~C_SinusEffect_cUseZFactor;				break;
			case 67: cFlag |=  C_SinusEffect_cUseZFactor;				break;
		}
		GLI_fn_SinusEffect_vSetFlag( cFlag );
	}

	return(p_stTree);
}

struct tdstNodeInterpret_* fn_p_st_SPO_SetDrawFlag(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    int lMask;
    int lType;
    int lDrawMask;
    int lBit;
    struct HIE_tdstSuperObject_* hSpo;
    struct tdstGetSetParam_ stParam;

    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    hSpo = stParam.uDummy.uParam.hSuperObject;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    lBit = stParam.uDummy.uParam.lValue;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    lType = stParam.uDummy.uParam.lValue;

    if ((hSpo != NULL) && (lBit >= 0) && (lBit <= 31))
    {
        lMask = 1 << lBit;
        lDrawMask = hSpo->lDrawModeMask;
        if (lType == 2)
            lType = (lDrawMask & lMask) ? 0 : 1;

        switch (lType)
        {
        case 0:
            lDrawMask &= ~lMask;
            break;
        case 1:
            lDrawMask |= lMask;
            break;
        }
        hSpo->lDrawModeMask = lDrawMask;
    }

    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_st_SPO_SetEngineDisplayModeFlag(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    int lMask;
    int lType;
    int lBit;
    struct tdstGetSetParam_ stParam;

    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    lBit = stParam.uDummy.uParam.lValue;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    lType = stParam.uDummy.uParam.lValue;

    if ((lBit >= 0) && (lBit <= 31))
    {
        lMask = 1 << lBit;
        if (lType == 2)
            lType = (g_stEngineStructure.ulDisplayMode & lMask) ? 0 : 1;

        switch (lType)
        {
        case 0:
            g_stEngineStructure.ulDisplayMode &= ~lMask;
            break;
        case 1:
            g_stEngineStructure.ulDisplayMode |= lMask;
            break;
        }
    }

    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_st_ACT_SetDrawFlag(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct tdst3dData_* h3dData;
    int lMask;
    int lType;
    int lDrawMask;
    int lBit;
    struct HIE_tdstSuperObject_* hCharact;
    struct tdstGetSetParam_ stParam;

    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    hCharact = fn_h_StandardGameGetSuperObject(stParam.uDummy.uParam.p_stEngObjValue->h_StandardGame);
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    lBit = stParam.uDummy.uParam.lValue;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    lType = stParam.uDummy.uParam.lValue;

    if ((hCharact != NULL) && (lBit >= 0) && (lBit <= 31))
    {
        h3dData = hCharact->hLinkedObject.p_stCharacter->h_3dData;
        lMask = 1 << lBit;
        lDrawMask = h3dData->lDrawMask;
        if (lType == 2)
            lType = (lDrawMask & lMask) ? 0 : 1;

        switch (lType)
        {
        case 0:
            lDrawMask &= ~lMask;
            break;
        case 1:
            lDrawMask |= lMask;
            break;
        }
        hCharact->lDrawModeMask = lDrawMask;
        h3dData->lDrawMask = lDrawMask;
    }

    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stSkipLoop(struct tdstNodeInterpret_* p_stTreeInit)
{
    struct tdstNodeInterpret_* p_stTree;
    int iLevel;
    iLevel = 0;
    p_stTree = p_stTreeInit;
    if (p_stTreeInit->uwNodeToSkip) {
        p_stTree = p_stTreeInit + p_stTreeInit->uwNodeToSkip;
    } else {
        while (p_stTree->eType != 8) {
            if (p_stTree->eType == 4) {
                if (p_stTree->uDummy.uId.eKeyWordId == eKeyWord_Boucle)
                    iLevel++;
                else if (p_stTree->uDummy.uId.eKeyWordId == eKeyWord_FinBoucle) {
                    iLevel--;
                    if (iLevel <= 0) {
                        p_stTree++;
                        break;
                    }
                }
            }
            p_stTree++;
        }
        p_stTreeInit->uwNodeToSkip = p_stTree - p_stTreeInit;
    }
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stLoopKeyWord(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct tdstGetSetParam_ stValue;
    struct tdstNodeInterpret_* p_stTreeInit;

    p_stTreeInit = p_stTree - 1;

    GlobalLoopInit[iNumLoop] = (int)p_stTreeInit;

    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
    GlobalLoopCpt[iNumLoop] = stValue.uDummy.uParam.lValue;
    if (GlobalLoopCpt[iNumLoop] == 0)
        return fn_p_stSkipLoop(p_stTreeInit);

    GlobalLoopTree[iNumLoop] = (int)p_stTree;
    iNumLoop++;

    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stEndLoopKeyWord(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    if (!iNumLoop)
        return p_stTree;
    GlobalLoopCpt[iNumLoop - 1]--;
    if (GlobalLoopCpt[iNumLoop - 1] > 0)
        return (struct tdstNodeInterpret_*)GlobalLoopTree[iNumLoop - 1];
    iNumLoop--;
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stBreakKeyword(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    int lValue;
    struct tdstGetSetParam_ stValue;

    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);

    lValue = stValue.uDummy.uParam.lValue;
    if (iNumLoop < 1)
    {
        return p_stTree;
    }

    if (lValue > iNumLoop - 1)
        lValue = iNumLoop - 1;

    p_stTree = fn_p_stSkipLoop((struct tdstNodeInterpret_*)GlobalLoopInit[iNumLoop - lValue - 1]);
    iNumLoop -= lValue + 1;

    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stAGOProcedure(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
	enum tdeProcedureId_ eProcedureId = M_eProcedureIdInterpret(p_stTree-1);
	struct tdstGetSetParam_ stParam;
	struct MTH3D_tdstVector_ stPosition;
	struct MTH3D_tdstVector_ stDirection;

	switch (eProcedureId)
	{
	case eProc_MultiPlayer_LanceIcone:
	{
		long NumeroVp;
		long NumeroIcone;
		struct MTH3D_tdstVector_ stV1, stV2;
		float xTransparency;

		M_EvalNextParameter(&stParam);
		NumeroVp = M_GetSetParam_lValue(&stParam);
		M_EvalNextParameter(&stParam);
		NumeroIcone = M_GetSetParam_lValue(&stParam);
		M_EvalNextParameter(&stParam);
		stV1 = stParam.uDummy.uParam.stVectorValue;
		M_EvalNextParameter(&stParam);
		stV2 = stParam.uDummy.uParam.stVectorValue;
		M_EvalNextParameter(&stParam);
		xTransparency = (stParam.eType == E_vt_Float) ? M_GetSetParam_xValue(&stParam) : (float)M_GetSetParam_lValue(&stParam);
		M_EvalNextParameter(&stParam);
		AGO_vSetIcon(NumeroVp, NumeroIcone, (float*)&stV1, (float*)&stV2, xTransparency, stParam.uDummy.uParam.hVisualMaterial);
		return p_stTree;
	}

	case eProc_MultiPlayer_LanceGauge:
	{
		long NumeroVp;
		long NumeroGauge;
		struct GLI_tdstMaterial_ *hVisualMaterial1;
		struct MTH3D_tdstVector_ stV1, stV2;
		float xNiveau, xTransparency;

		M_EvalNextParameter(&stParam);
		NumeroVp = M_GetSetParam_lValue(&stParam);
		M_EvalNextParameter(&stParam);
		NumeroGauge = M_GetSetParam_lValue(&stParam);
		M_EvalNextParameter(&stParam);
		stV1 = stParam.uDummy.uParam.stVectorValue;
		M_EvalNextParameter(&stParam);
		stV2 = stParam.uDummy.uParam.stVectorValue;
		M_EvalNextParameter(&stParam);
		xNiveau = (stParam.eType == E_vt_Float) ? M_GetSetParam_xValue(&stParam) : (float)M_GetSetParam_lValue(&stParam);
		M_EvalNextParameter(&stParam);
		xTransparency = (stParam.eType == E_vt_Float) ? M_GetSetParam_xValue(&stParam) : (float)M_GetSetParam_lValue(&stParam);
		M_EvalNextParameter(&stParam);
		hVisualMaterial1 = stParam.uDummy.uParam.hVisualMaterial;
		M_EvalNextParameter(&stParam);
		AGO_vSetGauge(NumeroVp, NumeroGauge, (float*)&stV1, (float*)&stV2, xNiveau, xTransparency, hVisualMaterial1, stParam.uDummy.uParam.hVisualMaterial);
		return p_stTree;
	}

	case eProc_MultiPlayer_LanceBitmapFile:
	case eProc_MultiPlayer_LanceBitmapMemory:
	{
		long NumeroVp;
		long NumeroBitmap;
		char *p_ucFilenameOrMemoryAddress;
		struct MTH3D_tdstVector_ stVect1, stVect2;

		p_ucFilenameOrMemoryAddress = NULL;
		M_EvalNextParameter(&stParam);
		NumeroVp = M_GetSetParam_lValue(&stParam);
		M_EvalNextParameter(&stParam);
		NumeroBitmap = M_GetSetParam_lValue(&stParam);
		M_EvalNextParameter(&stParam);
		stVect1 = stParam.uDummy.uParam.stVectorValue;
		M_EvalNextParameter(&stParam);
		stVect2 = stParam.uDummy.uParam.stVectorValue;
		M_EvalNextParameter(&stParam);
		if (eProcedureId == eProc_MultiPlayer_LanceBitmapFile)
			p_ucFilenameOrMemoryAddress = fn_szGetStringFromTextOrStringParam(&stParam);
		else if (eProcedureId == eProc_MultiPlayer_LanceBitmapMemory)
			p_ucFilenameOrMemoryAddress = (char*)M_GetSetParam_lValue(&stParam);

		if (p_ucFilenameOrMemoryAddress == NULL || *p_ucFilenameOrMemoryAddress == 0)
			GAM_fn_bLoadBitmapForAGO(NumeroBitmap, NULL, 2, NumeroVp, &stVect1, &stVect2);
		else if (eProcedureId == eProc_MultiPlayer_LanceBitmapFile)
			GAM_fn_bLoadBitmapForAGO(NumeroBitmap, p_ucFilenameOrMemoryAddress, 0, NumeroVp, &stVect1, &stVect2);
		else if (eProcedureId == eProc_MultiPlayer_LanceBitmapMemory)
			GAM_fn_bLoadBitmapForAGO(NumeroBitmap, p_ucFilenameOrMemoryAddress, 1, NumeroVp, &stVect1, &stVect2);
		return p_stTree;
	}

	case eProc_LaunchAGO:
	{
		struct GLI_tdstMaterial_ *hVisualMaterial;
		unsigned long PartType;
		float fRate;

		M_EvalNextParameter(&stParam);
		PartType = M_GetSetParam_ulValue(&stParam);
		M_EvalNextParameter(&stParam);
		stPosition = stParam.uDummy.uParam.stVectorValue;
		M_EvalNextParameter(&stParam);
		stDirection = stParam.uDummy.uParam.stVectorValue;
		M_EvalNextParameter(&stParam);
		hVisualMaterial = stParam.uDummy.uParam.hVisualMaterial;
		M_EvalNextParameter(&stParam);
		fRate = (stParam.eType == E_vt_Float) ? M_GetSetParam_xValue(&stParam) : (float)M_GetSetParam_lValue(&stParam);
		AGO_g_SuperObjectForAGOs = p_SuperObjPerso;
		AGO_vAddParticle(PartType, &stPosition, &stDirection, hVisualMaterial, fRate);
		return p_stTree;
	}

	case eProc_SetAGOClipping:
	{
		long NumeroVp, lTop, lLeft, lBottom, lRight;
		float fRate;

		M_EvalNextParameter(&stParam);
		NumeroVp = M_GetSetParam_lValue(&stParam);
		M_EvalNextParameter(&stParam);
		lTop = M_GetSetParam_lValue(&stParam);
		M_EvalNextParameter(&stParam);
		lLeft = M_GetSetParam_lValue(&stParam);
		M_EvalNextParameter(&stParam);
		lBottom = M_GetSetParam_lValue(&stParam);
		M_EvalNextParameter(&stParam);
		fRate = lTop * 0.001f;
		lTop = (long)(g_stEngineStructure.a_stFixViewportAttr[0].dwTopInPix + g_stEngineStructure.a_stFixViewportAttr[0].dwHeight  *fRate);
		fRate = lBottom * 0.001f;
		lBottom = (long)(g_stEngineStructure.a_stFixViewportAttr[0].dwTopInPix + g_stEngineStructure.a_stFixViewportAttr[0].dwHeight  *fRate);
		fRate = lLeft * 0.001f;
		lLeft = (long)(g_stEngineStructure.a_stFixViewportAttr[0].dwLeftInPix + g_stEngineStructure.a_stFixViewportAttr[0].dwWidth  *fRate);
		fRate = M_GetSetParam_lValue(&stParam) * 0.001f;
		lRight = (long)(g_stEngineStructure.a_stFixViewportAttr[0].dwLeftInPix + g_stEngineStructure.a_stFixViewportAttr[0].dwWidth * fRate);
		AGO_g_iIndexOfClippedSprite = NumeroVp;
		GAM_fn_vSetFixClippingCoordinates(lTop, lLeft, lBottom, lRight);
		return p_stTree;
	}
	case eProc_MultiPlayer_LanceMask:
		M_EvalNextParameter(&stParam);
		M_EvalNextParameter(&stParam);
		M_EvalNextParameter(&stParam);
		return p_stTree;
	case eProc_MultiPlayer_LanceBlur:
		M_EvalNextParameter(&stParam);
		M_EvalNextParameter(&stParam);
		M_EvalNextParameter(&stParam);
		return p_stTree;
	case eProc_MultiPlayer_Prepare2DSprite:
		M_EvalNextParameter(&stParam);
		M_EvalNextParameter(&stParam);
		M_EvalNextParameter(&stParam);
		return p_stTree;
	case eProc_AGO_Kill:
	{
		struct tdstGetSetParam_ stParam;
		M_EvalNextParameter(&stParam);
		AGO3_vKill((stParam.eType == E_vt_Float) ? MTH_M_xRealToLong(M_GetSetParam_xValue(&stParam)) : M_GetSetParam_lValue(&stParam));
		return p_stTree;
	}
	case eProc_AGO_ReInit:
	{
		unsigned int dwHandle;
		unsigned int dwPartNumber;
		struct MTH3D_tdstVector_ stPosition;
		struct MTH3D_tdstVector_ stDirection;
		struct GLI_tdstMaterial_ *hVisualMaterial;
		M_EvalNextParameter(&stParam);
		dwHandle = (stParam.eType == E_vt_Float) ? MTH_M_xRealToLong(M_GetSetParam_xValue(&stParam)) : M_GetSetParam_lValue(&stParam);
		M_EvalNextParameter(&stParam);
		dwPartNumber = (stParam.eType == E_vt_Float) ? MTH_M_xRealToLong(M_GetSetParam_xValue(&stParam)) : M_GetSetParam_lValue(&stParam);
		M_EvalNextParameter(&stParam);
		stPosition = stParam.uDummy.uParam.stVectorValue;
		M_EvalNextParameter(&stParam);
		stDirection = stParam.uDummy.uParam.stVectorValue;
		M_EvalNextParameter(&stParam);
		hVisualMaterial = stParam.uDummy.uParam.hVisualMaterial;
		M_EvalNextParameter(&stParam);
		AGO3_ReInit(dwHandle, dwPartNumber, &stPosition, &stDirection, hVisualMaterial, (stParam.eType == E_vt_Float) ? M_GetSetParam_xValue(&stParam) : (float)M_GetSetParam_lValue(&stParam));
		return p_stTree;
	}
	}
	return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stDummy(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stTakePictureProcedure(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    enum tdeProcedureId_ eProcedureId;
    eProcedureId = (p_stTree - 1)->uDummy.uId.eProcedureId;
    switch (eProcedureId) {
    case eProc_TakePicture:
        GLI_vAskToTakePicture();
        return p_stTree;
    case eProc_ReleasePicture:
        FUN_00470ad0();
        return p_stTree;
    }
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stInGameMenuProcedure(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct tdstGetSetParam_ stParam;
    enum tdeProcedureId_ eProcedureId;
    static unsigned char s_ucPreviousNumberOfColumns;
    static unsigned char s_ucPreviousNumberOfPlayers;

    eProcedureId = (p_stTree - 1)->uDummy.uId.eProcedureId;

    switch (eProcedureId)
    {
    case eProc_SetInGameMenu:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        if (stParam.uDummy.uParam.lValue)
        {
            g_bInGameMenu = 1;
            s_ucPreviousNumberOfPlayers = GAM_MultiVP_fn_ucGetNumberOfPlayers();
            s_ucPreviousNumberOfColumns = GAM_MultiVP_fn_ucGetNumberOfColumns();
            GAM_MultiVP_fn_vSetNumberOfPlayers(1, 1);
        }
        else
        {
            g_bInGameMenu = 0;
            GAM_MultiVP_fn_vSetNumberOfPlayers(s_ucPreviousNumberOfPlayers, s_ucPreviousNumberOfColumns);
        }
        return p_stTree;
    }

    return p_stTree;
}

struct tdstNodeInterpret_ * fn_p_stCheatCodeProcedure(struct HIE_tdstSuperObject_ *p_SuperObjPerso, struct tdstNodeInterpret_ *p_stTree)
{
    struct tdstGetSetParam_ stParam;

    switch (M_eProcedureIdInterpret(p_stTree-1))
    {
    case eProc_CheatDoubleSpeed:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        a_lCheatCodeVariable[CHEAT_CODE_DELTA_TIME] = (M_GetSetParam_lValue(&stParam) != 0);
        break;

    case eProc_CheatInvertPad:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        a_lCheatCodeVariable[CHEAT_CODE_INVERT_PAD] = (M_GetSetParam_lValue(&stParam) != 0);
        break;

    case eProc_CheatRandomPad:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        a_lCheatCodeVariable[CHEAT_CODE_RANDOM_PAD] = (M_GetSetParam_lValue(&stParam) != 0);
        break;

    case eProc_CheatRandomVignette:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        break;
    }

    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stJFFTXTProcedure(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
	enum tdeProcedureId_ eProcedureId = M_eProcedureIdInterpret(p_stTree-1);
	struct tdstGetSetParam_ stParam;
	long StringNumber;
	struct MTH3D_tdstVector_ stPosition;
	float xParameter;
	long ID;
	char *pszString;
	long Position;

	switch (eProcedureId)
	{
	case eProc_MultiPlayer_JFFTXT_Affiche:
	{
		long NumeroVp;
		M_EvalNextParameter(&stParam);
		NumeroVp = M_GetSetParam_lValue(&stParam);
		M_EvalNextParameter(&stParam);
		StringNumber = M_GetSetParam_lValue(&stParam);
		M_EvalNextParameter(&stParam);
		stPosition.xX = stParam.uDummy.uParam.stVectorValue.xX;
		stPosition.xY = stParam.uDummy.uParam.stVectorValue.xY;
		stPosition.xZ = stParam.uDummy.uParam.stVectorValue.xZ;
		M_EvalNextParameter(&stParam);
		pszString = fn_szGetStringFromTextOrStringParam(&stParam);
		M_EvalNextParameter(&stParam);
		xParameter = (stParam.eType == E_vt_Float) ? M_GetSetParam_xValue(&stParam) : (float)M_GetSetParam_lValue(&stParam);
		MJ_JFFTXT_vAddText(NumeroVp, StringNumber, &stPosition, pszString, xParameter);
		return p_stTree;

	}

	case eProc_MultiPlayer_JFFTXT_AfficheOver3D:
	{
		long NumeroVp;
		struct MTH3D_tdstVector_ stOffset;
		float xSize;
		M_EvalNextParameter(&stParam);
		NumeroVp = M_GetSetParam_lValue(&stParam);
		M_EvalNextParameter(&stParam);
		StringNumber = M_GetSetParam_lValue(&stParam);
		if (StringNumber < 0 || StringNumber > 60)
			StringNumber = 0;
		M_EvalNextParameter(&stParam);
		stPosition.xX = stParam.uDummy.uParam.stVectorValue.xX;
		stPosition.xY = stParam.uDummy.uParam.stVectorValue.xY;
		stPosition.xZ = stParam.uDummy.uParam.stVectorValue.xZ;
		M_EvalNextParameter(&stParam);
		xSize = (stParam.eType == E_vt_Float) ? M_GetSetParam_xValue(&stParam) : (float)M_GetSetParam_lValue(&stParam);
		M_EvalNextParameter(&stParam);
		pszString = fn_szGetStringFromTextOrStringParam(&stParam);
		M_EvalNextParameter(&stParam);
		xParameter = (stParam.eType == E_vt_Float) ? M_GetSetParam_xValue(&stParam) : (float)M_GetSetParam_lValue(&stParam);
		M_EvalNextParameter(&stParam);
		stOffset.xX = stParam.uDummy.uParam.stVectorValue.xX;
		stOffset.xY = stParam.uDummy.uParam.stVectorValue.xY;
		stOffset.xZ = stParam.uDummy.uParam.stVectorValue.xZ;
		MJ_JFFTXT_vAddText3D(NumeroVp, StringNumber, &stPosition, xSize, pszString, xParameter, &stOffset);
		return p_stTree;

	}

	case eProc_MultiPlayer_JFFTXT_AfficheOver3DAttenuated:
	{
		long NumeroVp;
		float xSize;
		float xNear;
		float xFar;
		struct MTH3D_tdstVector_ stOffset;
		struct MTH3D_tdstVector_ stCameraPosition;
		float xSqDistance;
		float xRatio, xRange;

		M_EvalNextParameter(&stParam);
		NumeroVp = M_GetSetParam_lValue(&stParam);
		M_EvalNextParameter(&stParam);
		StringNumber = M_GetSetParam_lValue(&stParam);
		if (StringNumber < 0 || StringNumber > 60)
			StringNumber = 0;
		M_EvalNextParameter(&stParam);
		stPosition.xX = stParam.uDummy.uParam.stVectorValue.xX;
		stPosition.xY = stParam.uDummy.uParam.stVectorValue.xY;
		stPosition.xZ = stParam.uDummy.uParam.stVectorValue.xZ;
		M_EvalNextParameter(&stParam);
		stCameraPosition.xX = stParam.uDummy.uParam.stVectorValue.xX;
		stCameraPosition.xY = stParam.uDummy.uParam.stVectorValue.xY;
		stCameraPosition.xZ = stParam.uDummy.uParam.stVectorValue.xZ;
		M_EvalNextParameter(&stParam);
		xSize = (stParam.eType == E_vt_Float) ? M_GetSetParam_xValue(&stParam) : (float)M_GetSetParam_lValue(&stParam);
		M_EvalNextParameter(&stParam);
		pszString = fn_szGetStringFromTextOrStringParam(&stParam);
		M_EvalNextParameter(&stParam);
		stOffset.xX = stParam.uDummy.uParam.stVectorValue.xX;
		stOffset.xY = stParam.uDummy.uParam.stVectorValue.xY;
		stOffset.xZ = stParam.uDummy.uParam.stVectorValue.xZ;
		M_EvalNextParameter(&stParam);
		xNear = stParam.uDummy.uParam.stVectorValue.xX;
		xFar = stParam.uDummy.uParam.stVectorValue.xY;
		xParameter = stParam.uDummy.uParam.stVectorValue.xZ;

		xNear = xNear * xNear;
		xFar = xFar * xFar;
		{
			float xDeltaX, xDeltaY, xDeltaZ;
			xDeltaZ = stCameraPosition.xZ - stPosition.xZ;
			xDeltaY = stCameraPosition.xY - stPosition.xY;
			xDeltaX = stCameraPosition.xX - stPosition.xX;
			xSqDistance = xDeltaX * xDeltaX + xDeltaY * xDeltaY + xDeltaZ * xDeltaZ;
		}
		if (xSqDistance >= xFar)
			MJ_JFFTXT_vAddText3D(NumeroVp, StringNumber, &stPosition, 1.0f, pszString, 0, &stOffset);
		else if (xSqDistance <= xNear)
			MJ_JFFTXT_vAddText3D(NumeroVp, StringNumber, &stPosition, xSize, pszString, xParameter, &stOffset);
		else
		{
			xRatio = xSqDistance - xNear;
			xRange = xFar - xNear;
			if (xRange <= 0.0f)
				xRange = 1.0f;
			xRatio = xRatio / xRange;
			xSize = xSize - (xSize - 1.0f) * xRatio;
			xParameter = xParameter - xParameter * xRatio;
			MJ_JFFTXT_vAddText3D(NumeroVp, StringNumber, &stPosition, xSize, pszString, xParameter, &stOffset);
		}
		return p_stTree;
	}

	case eProc_JffTxt_AfficheVmsInitPause:
		myMenuPause.NumeroVp = 0;
		myMenuPause.xXXXTransparency = 0.0f;
		M_EvalNextParameter(&stParam);
		myMenuPause.iVmsStringNumber = M_GetSetParam_lValue(&stParam);
		M_EvalNextParameter(&stParam);
		myMenuPause.stVmsPosition.xX = stParam.uDummy.uParam.stVectorValue.xX;
		myMenuPause.stVmsPosition.xY = stParam.uDummy.uParam.stVectorValue.xY;
		myMenuPause.stVmsPosition.xZ = stParam.uDummy.uParam.stVectorValue.xZ;
		M_EvalNextParameter(&stParam);
		myMenuPause.pszVmsString = fn_szGetStringFromTextOrStringParam(&stParam);
		M_EvalNextParameter(&stParam);
		myMenuPause.xVmsParameterInit = (stParam.eType == E_vt_Float) ? M_GetSetParam_xValue(&stParam) : (float)M_GetSetParam_lValue(&stParam);
		return p_stTree;

	case eProc_JffTxt_AffichePadInitPause:
		myMenuPause.NumeroVp = 0;
		myMenuPause.xXXXTransparency = 0.0f;
		M_EvalNextParameter(&stParam);
		myMenuPause.iPadStringNumber = M_GetSetParam_lValue(&stParam);
		M_EvalNextParameter(&stParam);
		myMenuPause.stPadPosition.xX = stParam.uDummy.uParam.stVectorValue.xX;
		myMenuPause.stPadPosition.xY = stParam.uDummy.uParam.stVectorValue.xY;
		myMenuPause.stPadPosition.xZ = stParam.uDummy.uParam.stVectorValue.xZ;
		M_EvalNextParameter(&stParam);
		strcpy(myMenuPause.pszPadString, fn_szGetStringFromTextOrStringParam(&stParam));
		M_EvalNextParameter(&stParam);
		myMenuPause.xPadParameterInit = (stParam.eType == E_vt_Float) ? M_GetSetParam_xValue(&stParam) : (float)M_GetSetParam_lValue(&stParam);
		return p_stTree;

	case eProc_JffTxt_AfficheMultitapInitPause:
		myMenuPause.NumeroVp = 0;
		myMenuPause.xXXXTransparency = 0.0f;
		M_EvalNextParameter(&stParam);
		myMenuPause.iPadStringNumber = M_GetSetParam_lValue(&stParam);
		M_EvalNextParameter(&stParam);
		myMenuPause.stPadPosition.xX = stParam.uDummy.uParam.stVectorValue.xX;
		myMenuPause.stPadPosition.xY = stParam.uDummy.uParam.stVectorValue.xY;
		myMenuPause.stPadPosition.xZ = stParam.uDummy.uParam.stVectorValue.xZ;
		M_EvalNextParameter(&stParam);
		M_EvalNextParameter(&stParam);
		myMenuPause.xPadParameterInit = (stParam.eType == E_vt_Float) ? M_GetSetParam_xValue(&stParam) : (float)M_GetSetParam_lValue(&stParam);
		return p_stTree;

	case eProc_JffTxt_DemoPressStart:
		myMenuPause.NumeroVp = 0;
		myMenuPause.xXXXTransparency = 0.0f;
		M_EvalNextParameter(&stParam);
		myMenuPause.iDemoStringNumber = M_GetSetParam_lValue(&stParam);
		M_EvalNextParameter(&stParam);
		myMenuPause.stDemoPosition.xX = stParam.uDummy.uParam.stVectorValue.xX;
		myMenuPause.stDemoPosition.xY = stParam.uDummy.uParam.stVectorValue.xY;
		myMenuPause.stDemoPosition.xZ = stParam.uDummy.uParam.stVectorValue.xZ;
		M_EvalNextParameter(&stParam);
		myMenuPause.pszDemoString = fn_szGetStringFromTextOrStringParam(&stParam);
		M_EvalNextParameter(&stParam);
		myMenuPause.xDemoParameterInit = (stParam.eType == E_vt_Float) ? M_GetSetParam_xValue(&stParam) : (float)M_GetSetParam_lValue(&stParam);
		return p_stTree;

	case eProc_JffTxt_PauseEnable:
		M_EvalNextParameter(&stParam);
		myMenuPause.pauseEnabled = M_GetSetParam_lValue(&stParam);
		return p_stTree;

	case eProc_JffTxt_IAmInTheInventory:
		M_EvalNextParameter(&stParam);
		myMenuPause.lIAmInTheInventory = M_GetSetParam_lValue(&stParam);
		return p_stTree;

	case eProc_JffTxt_PauseInitVars:
		myMenuPause.pauseEnabled = 1;
		myMenuPause.lIAmInTheInventory = 0;
		M_EvalNextParameter(&stParam);
		return p_stTree;

	case eProc_JffTxt_PauseDrawStringGame:
		M_EvalNextParameter(&stParam);
		TXT_PauseGameIWantToDrawThisStringNumber(M_GetSetParam_lValue(&stParam));
		return p_stTree;

	case eProc_JffTxt_PauseDrawStringInv:
		M_EvalNextParameter(&stParam);
		TXT_PauseInvIWantToDrawThisStringNumber(M_GetSetParam_lValue(&stParam));
		return p_stTree;

	case eProc_JffTxt_Affiche:
		M_EvalNextParameter(&stParam);
		StringNumber = M_GetSetParam_lValue(&stParam);
		M_EvalNextParameter(&stParam);
		stPosition.xX = stParam.uDummy.uParam.stVectorValue.xX;
		stPosition.xY = stParam.uDummy.uParam.stVectorValue.xY;
		stPosition.xZ = stParam.uDummy.uParam.stVectorValue.xZ;
		M_EvalNextParameter(&stParam);
		pszString = fn_szGetStringFromTextOrStringParam(&stParam);
		M_EvalNextParameter(&stParam);
		xParameter = (stParam.eType == E_vt_Float) ? M_GetSetParam_xValue(&stParam) : (float)M_GetSetParam_lValue(&stParam);
		JFFTXT_vAddText(StringNumber, &stPosition, pszString, xParameter);
		return p_stTree;

	case eProc_JffTxt_Extend:
		M_EvalNextParameter(&stParam);
		StringNumber = M_GetSetParam_lValue(&stParam);
		M_EvalNextParameter(&stParam);
		ID = M_GetSetParam_lValue(&stParam);
		M_EvalNextParameter(&stParam);
		JFFTXT_vExtendText(StringNumber, ID, (stParam.eType == E_vt_Float) ? M_GetSetParam_xValue(&stParam) : (float)M_GetSetParam_lValue(&stParam));
		return p_stTree;

	case eProc_JffTxt_Modify:
		M_EvalNextParameter(&stParam);
		StringNumber = M_GetSetParam_lValue(&stParam);
		M_EvalNextParameter(&stParam);
		Position = M_GetSetParam_lValue(&stParam);
		M_EvalNextParameter(&stParam);
		JFFTXT_vModifyCaracter(StringNumber, Position, M_GetSetParam_lValue(&stParam));
		return p_stTree;
	}

	return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stJFFTXTSettings(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    unsigned long ulRed;
    unsigned long ulGreen;
    struct tdstGetSetParam_ stParam;
    enum tdeProcedureId_ eProcedureId;
    int StringNumber;

    eProcedureId = (p_stTree - 1)->uDummy.uId.eProcedureId;

    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    StringNumber = stParam.uDummy.uParam.lValue;

    switch (eProcedureId)
    {
    case eProc_JffTxt_SetColor:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        ulRed = stParam.uDummy.uParam.ulValue;
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        ulGreen = stParam.uDummy.uParam.ulValue;
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        TXT_vSetColor(StringNumber, ulRed, ulGreen, stParam.uDummy.uParam.ulValue);
        return p_stTree;
    case eProc_JffTxt_SetTransp:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        TXT_vSetTransparence(StringNumber, stParam.uDummy.uParam.ulValue);
        return p_stTree;
    case eProc_JffTxt_DoFadeIn:
        TXT_vDoFadeIn(StringNumber);
        return p_stTree;
    case eProc_JffTxt_DoFadeOut:
        TXT_vDoFadeOut(StringNumber);
        return p_stTree;
    case eProc_JffTxt_SetFrameMode:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        TXT_vSetFrameMode(StringNumber, stParam.uDummy.uParam.ucValue);
        return p_stTree;
    }

    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stJFFTXTGetBdBox(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
	unsigned char ucVarId;
	struct AI_tdstMind_ *p_stMind;
	struct tdstGetSetParam_ stParam;
	long StringNumber;
	int *x1, *y1f, *x2, *y2;

	M_EvalNextParameter(&stParam);
	StringNumber = M_GetSetParam_ulValue(&stParam);
	M_vEvalNextVarId(p_stMind, ucVarId);
	x1 = (int *)M_GetDsgVarAddr(p_stMind, ucVarId);
	M_vEvalNextVarId(p_stMind, ucVarId);
	y1f = (int *)M_GetDsgVarAddr(p_stMind, ucVarId);
	M_vEvalNextVarId(p_stMind, ucVarId);
	x2 = (int *)M_GetDsgVarAddr(p_stMind, ucVarId);
	M_vEvalNextVarId(p_stMind, ucVarId);
	y2 = (int *)M_GetDsgVarAddr(p_stMind, ucVarId);
	TXT_GetBoundingBox(StringNumber, x1, y1f, x2, y2);
	return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stMultiPlayerProcedure(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    enum tdeProcedureId_ eProcedureId = (p_stTree - 1)->uDummy.uId.eProcedureId;
    struct tdstGetSetParam_ stParam;
    unsigned char ucNumberOfPlayers;
    unsigned char unNumberOfColumns;
    unsigned char ucVpNum;
    unsigned int a2_ulSize[2];
    unsigned int a2_ulPos[2];

    switch (eProcedureId)
    {
    case eProc_MultiPlayer_SetAspectRatio:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        GAM_MultiVP_fn_vSetAspectRatio(stParam.uDummy.uParam.ucValue);
        return p_stTree;

    case eProc_MultiPlayer_SetViewportDisplayOrder:
    {
        unsigned char a4_ucPrio[4];

        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        a4_ucPrio[0] = stParam.uDummy.uParam.ucValue;
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        a4_ucPrio[1] = stParam.uDummy.uParam.ucValue;
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        a4_ucPrio[2] = stParam.uDummy.uParam.ucValue;
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        a4_ucPrio[3] = stParam.uDummy.uParam.ucValue;

        if (a4_ucPrio[0] >= 4 || a4_ucPrio[1] >= 4 || a4_ucPrio[2] >= 4 || a4_ucPrio[3] >= 4)
        {
            g_a4_ucSectorDisplayPriority[0] = 0;
            g_a4_ucSectorDisplayPriority[1] = 1;
            g_a4_ucSectorDisplayPriority[2] = 2;
            g_a4_ucSectorDisplayPriority[3] = 3;
            g_bSectorDisplayPriorityFixed = 0;
        }
        else
        {
            g_a4_ucSectorDisplayPriority[0] = a4_ucPrio[0];
            g_a4_ucSectorDisplayPriority[1] = a4_ucPrio[1];
            g_a4_ucSectorDisplayPriority[2] = a4_ucPrio[2];
            g_a4_ucSectorDisplayPriority[3] = a4_ucPrio[3];
            g_bSectorDisplayPriorityFixed = 1;
        }
        return p_stTree;
    }

    case eProc_MultiPlayer_SetViewportSizeAndPos:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        ucVpNum = stParam.uDummy.uParam.ucValue;
        ucVpNum--;
        if (ucVpNum == 255)
            ucVpNum = 4;
        else if (ucVpNum >= 4)
            ucVpNum = 0;
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        a2_ulSize[0] = (unsigned int)stParam.uDummy.uParam.stVectorValue.xX;
        a2_ulSize[1] = (unsigned int)stParam.uDummy.uParam.stVectorValue.xY;
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        a2_ulPos[0] = (unsigned int)stParam.uDummy.uParam.stVectorValue.xX;
        a2_ulPos[1] = (unsigned int)stParam.uDummy.uParam.stVectorValue.xY;
        GAM_MultiVP_fn_vChangeOneVPSizeAndPositionPercent(ucVpNum, a2_ulSize, a2_ulPos);
        return p_stTree;

    case eProc_MultiPlayer_SetNumberOfPlayers:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        ucNumberOfPlayers = stParam.uDummy.uParam.ucValue;
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        unNumberOfColumns = stParam.uDummy.uParam.ucValue;
        GAM_MultiVP_fn_vSetNumberOfPlayers(ucNumberOfPlayers, unNumberOfColumns);
        GAM_MultiVP_fn_vAutoAssociateMainPlayersForViewPorts();
        return p_stTree;

    case eProc_MultiPlayer_SetPlayerForViewport:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        unNumberOfColumns = stParam.uDummy.uParam.ucValue;
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        GAM_MultiVP_fn_vSetPlayerForViewPort(unNumberOfColumns, fn_h_StandardGameGetSuperObject(stParam.uDummy.uParam.p_stEngObjValue->h_StandardGame));
        return p_stTree;

    case eProc_MultiPlayer_InvertViewports:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        ucVpNum = stParam.uDummy.uParam.ucValue;
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        GAM_MultiVP_fn_vInvertViewPorts(ucVpNum, stParam.uDummy.uParam.ucValue);
        return p_stTree;
    }

    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stRLIProcedure2(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    enum tdeProcedureId_ eProcedureId;
    unsigned int ulDuration;
    unsigned char ucValue, ucMode;
    struct tdstGetSetParam_ stParam;

    eProcedureId = (p_stTree - 1)->uDummy.uId.eProcedureId;

    switch (eProcedureId)
    {
    case eProc_TransitionDeRLI:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        ucValue = (unsigned char)((stParam.eType == E_vt_Float) ? MTH_M_xRealToLong(stParam.uDummy.uParam.xValue) : stParam.uDummy.uParam.lValue);
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        ulDuration = (stParam.eType == E_vt_Float) ? MTH_M_xRealToLong(stParam.uDummy.uParam.xValue) : stParam.uDummy.uParam.lValue;
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        ucMode = (unsigned char)((stParam.eType == E_vt_Float) ? MTH_M_xRealToLong(stParam.uDummy.uParam.xValue) : stParam.uDummy.uParam.lValue);
        IPO_fn_vSetChangeOfRLITable(ucValue, ulDuration, ucMode);
        return p_stTree;
    case eProc_AjoutDeRLI:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        ucValue = (unsigned char)((stParam.eType == E_vt_Float) ? MTH_M_xRealToLong(stParam.uDummy.uParam.xValue) : stParam.uDummy.uParam.lValue);
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        ulDuration = (stParam.eType == E_vt_Float) ? MTH_M_xRealToLong(stParam.uDummy.uParam.xValue) : stParam.uDummy.uParam.lValue;
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        IPO_fn_vSetAddRLITable(ucValue, ulDuration, (stParam.eType == E_vt_Float) ? stParam.uDummy.uParam.xValue : (float)stParam.uDummy.uParam.lValue);
        return p_stTree;
    case eProc_BlockingRLITransitions:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        ucValue = (unsigned char)((stParam.eType == E_vt_Float) ? MTH_M_xRealToLong(stParam.uDummy.uParam.xValue) : stParam.uDummy.uParam.lValue);
        IPO_fn_vSetRLITransitionsBlocking(ucValue);
        return p_stTree;
    }

    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stVideoProcedure(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    enum tdeProcedureId_ eProcedureId;
    char* p_szVideoName;
    char cCanInterrupt;
    char cParam2;
    struct tdstGetSetParam_ stParam;

    eProcedureId = M_eProcedureIdInterpret(p_stTree - 1);

    switch (eProcedureId)
    {
    case eProc_EnqueueVideo:
        M_EvalNextParameter(&stParam);
        p_szVideoName = fn_szGetStringFromTextOrStringParam(&stParam);
        M_EvalNextParameter(&stParam);
        cCanInterrupt = (char)((stParam.eType == E_vt_Float) ? MTH_M_xRealToLong(M_GetSetParam_xValue(&stParam)) : M_GetSetParam_lValue(&stParam));
        M_EvalNextParameter(&stParam);
        cParam2 = (char)((stParam.eType == E_vt_Float) ? MTH_M_xRealToLong(M_GetSetParam_xValue(&stParam)) : M_GetSetParam_lValue(&stParam));
        VID_fn_vNextVideoToPlay(p_szVideoName, cCanInterrupt, cParam2);
        VID_fn_vPlayVideoAfterLevel();
        return p_stTree;
    case eProc_VideoQuality:
        M_EvalNextParameter(&stParam);
        cParam2 = (char)((stParam.eType == E_vt_Float) ? MTH_M_xRealToLong(M_GetSetParam_xValue(&stParam)) : M_GetSetParam_lValue(&stParam));
        VID_fn_vSetVideoQuality(32, cParam2);
        return p_stTree;
    case eProc_PlayVideo:
        VID_fn_vPlayVideoNow();
        return p_stTree;
    case eProc_PlayVideoAfterLevel:
        VID_fn_vPlayVideoAfterLevel();
        return p_stTree;
    }

    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stSetVSyncWait(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    enum tdeProcedureId_ eProcedureId;
    struct tdstGetSetParam_ stParam;
    long lValue;

    eProcedureId = (p_stTree - 1)->uDummy.uId.eProcedureId;

    switch (eProcedureId)
    {
    case eProc_SetVsyncWait:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        if (stParam.eType == E_vt_Float) lValue = MTH_M_xRealToLong(stParam.uDummy.uParam.xValue);

        return p_stTree;
    }
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stBrainActivationProcedure(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    enum tdeProcedureId_ eProcedureId;
    struct tdstBrain_* h_Brain;
    struct tdstGetSetParam_ stParam;

    eProcedureId = (p_stTree - 1)->uDummy.uId.eProcedureId;
    h_Brain = p_SuperObjPerso->hLinkedObject.p_stCharacter->h_Brain;

    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);

    switch (eProcedureId)
    {
    case eProc_ActiveBrainDuringTransitions:
        h_Brain->bActiveDuringTransition = 1;
        return p_stTree;
    case eProc_DeactiveBrainDuringTransitions:
        h_Brain->bActiveDuringTransition = 0;
        return p_stTree;
    }

    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stDisplaySegment(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    enum tdeProcedureId_ eProcedureId;
    struct tdstGetSetParam_ stParam;

    eProcedureId = (p_stTree - 1)->uDummy.uId.eProcedureId;

    switch (eProcedureId)
    {
    case eProc_DisplaySegment:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        return p_stTree;
    }

    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stEndTransitionProcedure(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    fn_vStopTransition();
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stStartCine(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    enum tdeProcedureId_ eProcedureId;
    char* p_szString;
    struct tdstGetSetParam_ stParam;
    struct CINE_tdstCine_* hCine;

    eProcedureId = (p_stTree - 1)->uDummy.uId.eProcedureId;

    switch (eProcedureId)
    {
    case eProc_EndCine:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        p_szString = fn_szGetStringFromTextOrStringParam(&stParam);
        hCine = CINE_fn_pFindCine(p_szString);
        if (hCine != NULL)
            fn_vStopEngineCinematics(hCine);
        return p_stTree;

    case eProc_StartCine:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        p_szString = fn_szGetStringFromTextOrStringParam(&stParam);
        hCine = CINE_fn_pFindCine(p_szString);
        if (hCine != NULL)
            fn_vLaunchEngineCinematics(hCine);
        else
            Erm_fn_iMessageBox("Try to start an undefined cinematic", "Cinematic error", 0x40030);
        return p_stTree;
    }

    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stLoadingLevel(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct tdstGetSetParam_ stParam;
    enum tdeProcedureId_ eProcedureId;
    char cLevel;
    eProcedureId = (p_stTree - 1)->uDummy.uId.eProcedureId;

    if (eProcedureId != eProc_SkipLoading_SetLoadingLevel) return p_stTree;
    else
    {
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);

        if (stParam.eType == E_vt_Float) cLevel = (char)MTH_M_xRealToLong(stParam.uDummy.uParam.xValue);
        else cLevel = (char)stParam.uDummy.uParam.lValue;
        switch (cLevel)
        {
        case 1:
            GAM_fn_vSetLoadingLevel("S");
            break;

        case 2:
            GAM_fn_vSetLoadingLevel("M");
            break;

        default:
            GAM_fn_vSetLoadingLevel(NULL);

        }

    }
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stDataPath(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    char* pszChar;
    struct tdstGetSetParam_ stParam;
    enum tdeProcedureId_ eProcedureId;

    eProcedureId = (p_stTree - 1)->uDummy.uId.eProcedureId;

    switch (eProcedureId)
    {
    case eProc_SetDataPath:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        pszChar = fn_szGetStringFromTextOrStringParam(&stParam);
        fn_vSetGameDataPath(pszChar);
        bChangedGamedataDirectory = 1;
        return p_stTree;
    }

    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stSetGameMode(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    enum tdeProcedureId_ eProcedureId;
    eProcedureId = (p_stTree - 1)->uDummy.uId.eProcedureId;
    switch (eProcedureId) {
    case eProc_SetSingleplayerMode:
        GAM_g_uwLoadingLevel &= ~2;
        GAM_g_uwLoadingLevel |= 1;
        break;
    case eProc_SetMultiplayerMode:
        GAM_g_uwLoadingLevel &= ~1;
        GAM_g_uwLoadingLevel |= 2;
        break;
    }
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stDoNotLoadTextures(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    enum tdeProcedureId_ eProcedureId;
    struct tdstGetSetParam_ stValue;

    eProcedureId = (p_stTree - 1)->uDummy.uId.eProcedureId;

    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);

    switch (eProcedureId)
    {
    case eProc_DoNotLoadTextures:
        fn_vSetUnusedTextures(stValue.uDummy.uParam.lValue);
        break;
    }

    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stSAV2SaveProcedure(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
	enum tdeProcedureId_ eProcedureId = M_eProcedureIdInterpret(p_stTree - 1);
	struct tdstGetSetParam_ stParam;
	char *p_szElementName = NULL;
	char *p_szElementOptions;
	enum SAV2_tdeDataType_ ucType;
	unsigned char bStatic;
	unsigned char bSave;
	unsigned long i;
	struct AI_tdstMind_ *p_stMind;
	unsigned char ucArrayId;
	struct tdstArray_ *p_stArray;
	unsigned long ulMyVarSize;
	enum SAV2_tdeDataType_ eDataType;

	if (eProcedureId != eProc_SAV2_DeleteAllPipeline && eProcedureId != eProc_SAV2_DeleteAll && eProcedureId != eProc_SAV2_ActualizeExistingSave && eProcedureId != eProc_SAV2_GetSaveNameFromSaveNumber && eProcedureId != eProc_SAV2_AutoSaveOnDisk)
	{
		M_EvalNextParameter(&stParam);
		p_szElementName = fn_szGetStringFromTextOrStringParam(&stParam);
	}

	switch (eProcedureId)
	{
	case eProc_SAV2_DeclareField:
		M_EvalNextParameter(&stParam);
		p_szElementOptions = fn_szGetStringFromTextOrStringParam(&stParam);
		M_EvalNextParameter(&stParam);
		ulMyVarSize = (stParam.eType == E_vt_Float) ? MTH_M_xRealToLong(M_GetSetParam_xValue(&stParam)) : M_GetSetParam_lValue(&stParam);
		SAV2_fn_vFindGoodTypeAndOptionsFromString(p_szElementOptions, &eDataType, &bStatic, &bSave);
		SAV2_fn_vDeclareAField(p_szElementName, eDataType, ulMyVarSize, bStatic, bSave);
		return p_stTree;

	case eProc_SAV2_DeleteField:
		SAV2_fn_vDeleteAField(p_szElementName);
		return p_stTree;

	case eProc_SAV2_DeleteAllPipeline:
		SAV2_fn_vDeleteAllPipeline();
		return p_stTree;

	case eProc_SAV2_DeleteAll:
		SAV2_fn_vDeleteAllList();
		return p_stTree;

	case eProc_SAV2_SetValue:
		M_EvalNextParameter(&stParam);
		SAV2_fn_vSetASingleValue(p_szElementName, &stParam);
		return p_stTree;

	case eProc_SAV2_SetValueIndex:
		M_EvalNextParameter(&stParam);
		i = (stParam.eType == E_vt_Float) ? MTH_M_xRealToLong(M_GetSetParam_xValue(&stParam)) : M_GetSetParam_lValue(&stParam);
		M_EvalNextParameter(&stParam);
		SAV2_fn_vSetAValueAtIndex(p_szElementName, i, &stParam);
		return p_stTree;

	case eProc_SAV2_AddSingleValueInPipeline:
		M_EvalNextParameter(&stParam);
		SAV2_fn_vSetValueInPipeline(p_szElementName, &stParam);
		return p_stTree;

	case eProc_SAV2_AddArrayInPipeline:
	case eProc_SAV2_AddArrayForSave:
		M_vEvalNextVarId(p_stMind, ucArrayId);
		p_stArray = (struct tdstArray_ *)M_GetDsgVarAddr(p_stMind, ucArrayId);
		ulMyVarSize = p_stArray->ucMaxSize;
		fn_ucGetDsgVar(ucArrayId, 0, p_stMind, &stParam);
		ucType = SAV2_fn_eGiveElementTypeFromAIType(stParam.eType);
		if (eProcedureId == eProc_SAV2_AddArrayForSave)
			SAV2_fn_vDeclareAField(p_szElementName, ucType, ulMyVarSize, 1, 1);
		else
			SAV2_fn_vDeclareAField(p_szElementName, ucType, ulMyVarSize, 1, 0);
		for (i = 0; i < ulMyVarSize; i++)
		{
			fn_ucGetDsgVar(ucArrayId, i, p_stMind, &stParam);
			SAV2_fn_vSetAValueAtIndex(p_szElementName, i, &stParam);
		}
		return p_stTree;

	case eProc_SAV2_AddSingleValueForSave:
		M_EvalNextParameter(&stParam);
		SAV2_fn_vSetValueForSave(p_szElementName, &stParam);
		return p_stTree;

	case eProc_SAV2_GetValueString:
		M_EvalNextParameter(&stParam);
		SAV2_fn_xGetASingleValue(p_szElementName, &stParam);
		SAV2_fn_vDeletePipelineElement(p_szElementName);
		return p_stTree;

	case eProc_SAV2_GetValueStringIndex:
	{
		unsigned long lIndex;

		M_EvalNextParameter(&stParam);
		if (stParam.eType == E_vt_Float)
			lIndex = MTH_M_xRealToLong(M_GetSetParam_xValue(&stParam));
		else
			lIndex = M_GetSetParam_lValue(&stParam);
		M_EvalNextParameter(&stParam);
		SAV2_fn_xGetAValueAtIndex(p_szElementName, lIndex, &stParam);
		return p_stTree;
	}

	case eProc_SAV2_GetArray:
	{
		M_vEvalNextVarId(p_stMind, ucArrayId);
		p_stArray = (struct tdstArray_ *)M_GetDsgVarAddr(p_stMind, ucArrayId);
		ulMyVarSize = p_stArray->ucMaxSize;
		for (i = 0; i < ulMyVarSize; i++)
		{
			fn_ucGetDsgVar(ucArrayId, i, p_stMind, &stParam);
			SAV2_fn_xGetAValueAtIndex(p_szElementName, i, &stParam);
			fn_ucSetDsgVar(ucArrayId, i, p_stMind, &stParam);
		}
		SAV2_fn_vDeletePipelineElement(p_szElementName);
		return p_stTree;
	}

	case eProc_SAV2_SaveOnDisk:
		FUN_0044b440(p_szElementName);
		return p_stTree;

	case eProc_SAV2_AutoSaveOnDisk:
		if (g_DoAutoSaveWhenChangeMap == 1)
		{
			fn_vR3StoreInitScore();
			FUN_0044b440(g_CurrentSaveName);
		}
		return p_stTree;
	case eProc_SAV2_LoadOnDisk:
		SAV2_fn_bReadAllFromDisk(p_szElementName);
		return p_stTree;

	case eProc_SAV2_RemoveSaveOnDisk:
		SAV2_fn_bRemoveSaveFromDisk(p_szElementName);
		return p_stTree;

	case eProc_SAV2_ActualizeExistingSave:
		SAV2_fn_bActualizeExistingSave();
		return p_stTree;

	case eProc_SAV2_GetSaveNameFromSaveNumber:
		M_EvalNextParameter(&stParam);
		p_szElementOptions = SAV2_fn_p_szGetSaveNameOfSaveNumber(((stParam.eType == E_vt_Float) ? MTH_M_xRealToLong(M_GetSetParam_xValue(&stParam)) : M_GetSetParam_lValue(&stParam)));
		M_EvalNextParameter(&stParam);
		strcpy(fn_szGetStringFromTextOrStringParam(&stParam), p_szElementOptions);
		return p_stTree;
	}

	return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stSCT_UltraProcedure(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct HIE_tdstSuperObject_* hNewSuperObjPerso;
    struct tdstGetSetParam_ stParam;
    enum tdeProcedureId_ eProcedureId;

    eProcedureId = (p_stTree - 1)->uDummy.uId.eProcedureId;

    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId), p_SuperObjPerso, &hNewSuperObjPerso);

    switch (eProcedureId)
    {
    case eProc_SCT_EnableSectorSynchro:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        GAM_fn_vSetObjectSectorSynchro(hNewSuperObjPerso, fn_h_StandardGameGetSuperObject(stParam.uDummy.uParam.p_stEngObjValue->h_StandardGame));
        return p_stTree;

    case eProc_SCT_DisableSectorSynchro:
        GAM_fn_vSetObjectSectorSynchro(hNewSuperObjPerso, NULL);
        return p_stTree;
    }

    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stPortalActivationProcedure(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct HIE_tdstSuperObject_* param0;
    enum tdeProcedureId_ eProcedureId;
    struct tdstGetSetParam_ stParam;

    eProcedureId = (p_stTree - 1)->uDummy.uId.eProcedureId;

    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    param0 = stParam.uDummy.uParam.hSuperObject;

    switch (eProcedureId)
    {
    case eProc_ActivePortal:
        param0->ulTypeOfLinkedObject = 0x40;
        return p_stTree;
    case eProc_DeactivePortal:
        param0->ulTypeOfLinkedObject = 0x20;
        return p_stTree;
    }

    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stLogFileProcedure(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stFFBProcedures(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    enum tdeProcedureId_ eProcedureId = M_eProcedureIdInterpret(p_stTree - 1);
    unsigned long ulCurrentTime = g_stEngineStructure.stEngineTimer.ulCurrentTimerCount;
    struct tdstGetSetParam_ stParam;
    unsigned char ucDevice = 0;

    if (eProcedureId != eProc_FFBDeleteAllPreCreatedEffectForAllPad && eProcedureId != eProc_FFBStopAllEffectForAllPad && eProcedureId != eProc_FFBPauseAllEffectForAllPad && eProcedureId != eProc_FFBResumeAllEffectForAllPad)
    {
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        ucDevice = stParam.uDummy.uParam.ucValue;
        if (ucDevice > 15)
            ucDevice = 0;
    }

    switch (eProcedureId)
    {
    case eProc_FFBDeletePreCreatedEffect:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        IPT_fn_vDeletePreCreatedConstantFFBEffect(ucDevice, M_GetSetParam_cValue(&stParam));
        break;
    case eProc_FFBDeleteAllPreCreatedEffectForAPad:
        IPT_fn_vDeleteAllPreCreatedConstantFFBEffectForDevice(ucDevice);
        break;
    case eProc_FFBDeleteAllPreCreatedEffectForAllPad:
        IPT_fn_vDeleteAllPreCreatedConstantFFBEffectForAllDevices();
        break;
    case eProc_FFBStartPreCreatedEffect:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        IPT_fn_vStartPreCreatedFFBEffect(ulCurrentTime, ucDevice, M_GetSetParam_cValue(&stParam));
        break;
    case eProc_FFBStopPreCreatedEffect:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        IPT_fn_vStopPreCreatedFFBEffect(ulCurrentTime, ucDevice, M_GetSetParam_cValue(&stParam));
        break;
    case eProc_FFBStopAllEffectForAPad:
        IPT_fn_vStopAllConstantFFBEffectForDevice(ulCurrentTime, ucDevice);
        break;
    case eProc_FFBStopAllEffectForAllPad:
        IPT_fn_vStopAllConstantFFBEffectForAllDevices(ulCurrentTime);
        break;
    case eProc_FFBPauseAllEffectForAllPad:
        IPT_fn_vPauseAllConstantFFBEffectForAllDevices(ulCurrentTime);
        break;
    case eProc_FFBResumeAllEffectForAllPad:
        IPT_fn_vResumeAllConstantFFBEffectForAllDevices(ulCurrentTime);
        break;
    case eProc_FFBStopEffect:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        IPT_fn_vStopFFBEffect(ulCurrentTime, ucDevice, M_GetSetParam_cValue(&stParam));
        break;
    }
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stHandleFamilyDynamicLoad(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct tdstFamilyList_* hFamily;
    enum tdeProcedureId_ eProcedureId;
    struct tdstGetSetParam_ stParam;

    eProcedureId = (p_stTree - 1)->uDummy.uId.eProcedureId;

    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);

    hFamily = stParam.uDummy.uParam.hFamily;
    switch (eProcedureId)
    {
    case eProc_SetFamilyToLoad:
        GAM_fn_vSetFamilyToLoad(hFamily);
        break;
    }

    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stHandleActorDynamicLoad(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct tdstEngineObject_* p_stEngineObject;
    enum tdeProcedureId_ eProcedureId;
    struct tdstGetSetParam_ stParam;

    eProcedureId = (p_stTree - 1)->uDummy.uId.eProcedureId;

    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);

    p_stEngineObject = stParam.uDummy.uParam.p_stEngObjValue;
    switch (eProcedureId)
    {
    case eProc_SetActorToLoad:
        GAM_fn_vSetActorToLoad(p_stEngineObject);
        break;
    }

    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stMonitoringStart(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct tdstGetSetParam_ stParam;

    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    fn_bBbStartMonitoring((stParam.eType == E_vt_Float) ? MTH_M_xRealToLong(stParam.uDummy.uParam.xValue) : stParam.uDummy.uParam.lValue);
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stCreateToby(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    long ID;
    struct tdstGetSetParam_ stParam;

    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    ID = (int)((stParam.eType == E_vt_Float) ? MTH_M_xRealToLong(stParam.uDummy.uParam.xValue) : stParam.uDummy.uParam.lValue);

    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    Toby_Allocate(ID, (stParam.eType == E_vt_Float) ? MTH_M_xRealToLong(stParam.uDummy.uParam.xValue) : stParam.uDummy.uParam.lValue);

    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stMonitoringStop(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct tdstGetSetParam_ stParam;

    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    fn_bBbStopMonitoring((stParam.eType == E_vt_Float) ? MTH_M_xRealToLong(stParam.uDummy.uParam.xValue) : stParam.uDummy.uParam.lValue);
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stAddSegmentToToby(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct MTH3D_tdstVector_ stPt1;
    struct MTH3D_tdstVector_ stPt2;
    struct tdstGetSetParam_ stParam;
    int ID;

    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    ID = (stParam.eType == E_vt_Float) ? MTH_M_xRealToLong(stParam.uDummy.uParam.xValue) : stParam.uDummy.uParam.lValue;

    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    stPt1 = stParam.uDummy.uParam.stVectorValue;

    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    stPt2 = stParam.uDummy.uParam.stVectorValue;

    Toby_AddSegment(ID, &stPt1, &stPt2);

    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stTobySetTransparency(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct tdstGetSetParam_ stParam;
    int lValue;
    MTH_tdxReal xValue;

    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    lValue = (stParam.eType == E_vt_Float) ? MTH_M_xRealToLong(stParam.uDummy.uParam.xValue) : stParam.uDummy.uParam.lValue;

    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    xValue = stParam.uDummy.uParam.xValue;

    Toby_SetTransparency(lValue, xValue);

    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stTobyDestroy(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct tdstGetSetParam_ stParam;
    int lValue;

    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    lValue = (stParam.eType == E_vt_Float) ? MTH_M_xRealToLong(stParam.uDummy.uParam.xValue) : stParam.uDummy.uParam.lValue;

    Toby_Destroy(lValue);
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stTobySetMaterial(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct tdstGetSetParam_ stParam;
    int lValue;

    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    lValue = (stParam.eType == E_vt_Float) ? MTH_M_xRealToLong(stParam.uDummy.uParam.xValue) : stParam.uDummy.uParam.lValue;

    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);

    Toby_SetMaterial((void*)lValue, stParam.uDummy.uParam.hVisualMaterial);
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stAddMemoryCardString(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct tdstGetSetParam_ stParam;

    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    fn_szGetStringFromTextOrStringParam(&stParam);
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stValidateMemoryCard(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct tdstGetSetParam_ stParam;
    return fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
}

struct tdstNodeInterpret_* fn_p_stScreenProc(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct tdstGetSetParam_ stParam;
    enum tdeProcedureId_ eProcedureId;

    eProcedureId = (p_stTree - 1)->uDummy.uId.eProcedureId;

    switch (eProcedureId)
    {
    case eProc_SetDisplayFrequency:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        if (stParam.uDummy.uParam.lValue == 50)
            GLI_g_50_or_60_HzMode = 50;
        else
            GLI_g_50_or_60_HzMode = 60;
        break;
    }

    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stMCProc(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    enum tdeProcedureId_ eProcedureId;
    eProcedureId = (p_stTree - 1)->uDummy.uId.eProcedureId;
    switch (eProcedureId)
    {
        case eProc_SetSaveGameAccessType:
        {

            struct tdstGetSetParam_ stParam;
            p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        }
        break;
    }
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stBulletTimeProc(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    enum tdeProcedureId_ eProcedureId;
    eProcedureId = (p_stTree - 1)->uDummy.uId.eProcedureId;
    switch (eProcedureId)
    {
        case eProc_SetFakeSpeedPercentage:
        {

            struct tdstGetSetParam_ stParam;
            p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        }
        break;
    }
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stDemoProc(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    int stParam[4];
    enum tdeProcedureId_ eProcedureId;
    eProcedureId = *(enum tdeProcedureId_*)((char*)p_stTree - 8);
    if (eProcedureId != eProc_ExitFromDemo) {
        return p_stTree;
    }
    return fn_p_stEvalTree(p_SuperObjPerso, p_stTree, (struct tdstGetSetParam_*)&stParam[0]);
}

struct tdstNodeInterpret_* fn_p_stSetCurrentValueAsInit(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct HIE_tdstSuperObject_* hNewSuperObjPerso;
    struct HIE_tdstSuperObject_* p_stResultOwnerPerso;
    enum tdeProcedureId_ eProcedureId = (p_stTree - 1)->uDummy.uId.eProcedureId;

    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId), p_SuperObjPerso, &hNewSuperObjPerso);

    if (p_stTree->eType == 2)
        p_stTree = fn_p_stOperatorGetPerso(p_SuperObjPerso, p_stTree + 1, &p_stResultOwnerPerso);
    else
        p_stResultOwnerPerso = p_SuperObjPerso;

    return p_stTree + 1;
}

struct tdstNodeInterpret_* fn_p_stWaterEffect_SetRandomPerturbationGeneration(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct tdstGetSetParam_ stParam;
    long lValue1, lValue2;

    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    lValue1 = (stParam.eType == E_vt_Float) ? MTH_M_xRealToLong(stParam.uDummy.uParam.xValue) : stParam.uDummy.uParam.lValue;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    lValue2 = (stParam.eType == E_vt_Float) ? MTH_M_xRealToLong(stParam.uDummy.uParam.xValue) : stParam.uDummy.uParam.lValue;

    FUN_00491da0(lValue1, lValue2);

    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stWaterEffect_GenerateImpulse(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct tdstGetSetParam_ stParam;
    struct MTH3D_tdstVector_ stPosition;

    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    stPosition = stParam.uDummy.uParam.stVectorValue;
    FUN_00491c00(&stPosition);

    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stWaterEffect_GenerateSplash(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct tdstGetSetParam_ stParam;
    struct MTH3D_tdstVector_ stPosition;
    MTH_tdxReal xValue;
    long lValue;

    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    stPosition = stParam.uDummy.uParam.stVectorValue;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    xValue = (stParam.eType == E_vt_Float) ? stParam.uDummy.uParam.xValue : MTH_M_xLongToReal(stParam.uDummy.uParam.lValue);
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    lValue = (stParam.eType == E_vt_Float) ? MTH_M_xRealToLong(stParam.uDummy.uParam.xValue) : stParam.uDummy.uParam.lValue;

    FUN_00491dc0(&stPosition, xValue, lValue);

    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stSFX_ActivateLightReflection(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct tdstGetSetParam_ stParam;
    long lValue;

    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    lValue = (stParam.eType == E_vt_Float) ? MTH_M_xRealToLong(stParam.uDummy.uParam.xValue) : stParam.uDummy.uParam.lValue;

    FUN_00470b60(1, lValue);

    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stSFX_ActivateWaterCircles(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct tdstGetSetParam_ stParam;
    long lValue;

    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    lValue = (stParam.eType == E_vt_Float) ? MTH_M_xRealToLong(stParam.uDummy.uParam.xValue) : stParam.uDummy.uParam.lValue;

    FUN_00470b60(2, lValue);

    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stGcSetActiveMcSlot(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    int stParam[4];
    return fn_p_stEvalTree(p_SuperObjPerso, p_stTree, (struct tdstGetSetParam_*)stParam);
}

struct tdstNodeInterpret_* fn_p_stGcResetToIpl(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_st2DMenuProcedure(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    enum tdeProcedureId_ eProcedureId;
    eProcedureId = (p_stTree - 1)->uDummy.uId.eProcedureId;
    switch (eProcedureId) {
    case eProc_Begin2DMenu:
        ActivateInGameMenu2D();
        break;
    case eProc_Begin2DMenuStart:
        ActivateInGameMenu2DStart();
        break;
    case eProc_Begin2DMenuPhoto:
        ActivateInGameMenu2DPhoto();
        break;
    case eProc_Begin2DMenuBonus:
        ActivateInGameMenu2DBonus(0);
        break;
    case eProc_Begin2DMenuBonusExit:
        ActivateInGameMenu2DBonus(1);
        break;
    default:
        break;
    }
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stAllowNormalsRecomputing(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct tdstGetSetParam_ stParam;
    long lValue;

    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    lValue = (stParam.eType == E_vt_Float) ? MTH_M_xRealToLong(stParam.uDummy.uParam.xValue) : stParam.uDummy.uParam.lValue;

    if (lValue == 0)

        p_SuperObjPerso->ulFlags &= ~0x200000;

    else
        p_SuperObjPerso->ulFlags |= 0x200000;
    return p_stTree;
}
