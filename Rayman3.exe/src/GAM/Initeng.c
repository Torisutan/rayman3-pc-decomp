#include <stddef.h>
#include "AI.h"
#include "MAT.h"
#include "MTH.h"
#include "GAM.h"
#include "COL.h"
#include "FIL.h"
#include "FMN.h"
#include "TMR.h"
#include "GEO.h"
#include "GMT.h"
#include "IPO.h"
#include "IPT.h"
#include "MEC.h"
#include "MOR.h"
#include "PO.h"
#include "SCT.h"
#include "SPO.h"
#include "GLI.h"
#include "PLD.h"
#include "RM3.h"
#include "SAI.h"
#include "ago.h"
#include "cdapfn.h"

typedef struct tdst3dData_* MS_tdxHandleTo3dData;

CDAPFN_DECLARE_GLOBAL(fn_vInitDeadLoop);

struct _SND_tdstInitStruct {
    int iNbIrxPath;
    int ppchIrxPath;
    int iNbIrxName;
    int ppchIrxName;
    struct _stIDisplay* pstIDisp;
};

struct _stIDisplay {
    int (*pfn_iGsInitialize)(unsigned short, unsigned short, unsigned short);
    void (*pfn_vStartLoop)(void);
    void (*pfn_vEndLoop)(void);
    void (*pfn_vTextDisplay)(int, int, char*);
};

struct stDynSpoInitialPosition {
    struct HIE_tdstSuperObject_* hDynSpo;
    struct MAT_tdstTransformation_ stMatrix;
};

struct stDynSpoInitialPosition g_a50_stDynSpoInitialPos[300];

void fn_vInitGameLoop(void)
{
    unsigned char ucEngineMode;

    ucEngineMode = g_stEngineStructure.eEngineMode;

    GAM_fn_vSetEngineInLevelMode();

    fn_vReinitEngineClock();
    HIE_fn_vInitGlobalMatrixFrameCounter(0);

    if (fn_bIsNextLevelNameValid())
    {
        fn_vSetLevelName(fn_p_szGetNextLevelName());
        fn_vFreeNextLevelName();
    }
    else
    {
        fn_vSetLevelName(fn_p_szGetFirstLevelName());
    }

    fn_vInitAllObjectsWhenNewGameStart();
    SAI_fn_bInitAllWhen(1);

    fn_vChangeEngineMode(5);

    fn_vInitLevelLoop();
    fn_vChangeEngineMode(ucEngineMode);

    fn_vTestUnusedComport();
    TFMT_vInitTextAfficheStructure();
    GAM_MultiVP_fn_vInitMultiPlayerMode();
}

void fn_vDesInitDeadLoop(void)
{
    fn_vDestructAllFatherSonLinks();
    fn_vKillAllAlways();
    AGO_vInit();
}

void fn_vReinitTheStaticHierarchie(struct HIE_tdstSuperObject_* hSuperObject)
{
    struct HIE_tdstSuperObject_* hChild;

    hSuperObject->lDrawModeMask |= 0xEE7FFFFF;
    for (hChild = hSuperObject->hFirstElementDyn; hChild != NULL; hChild = hChild->hNextBrotherDyn)
        fn_vReinitTheStaticHierarchie(hChild);
}

unsigned char EngineIsFrozen(void)
{
    return g_stEngineStructure.bEngineFrozen;
}

void CDAPFN0506_X_fn_vInitDeadLoop(void)
{
    CDAPFN_ENDMARK_X(fn_vInitDeadLoop);
}

void fn_vInitDeadLoop(void)
{
    int i;
    union _SND_tduRefEvt uSoundEvent;
    unsigned char uc_ViewPortIndex;
    struct HIE_tdstSuperObject_* hMaincharacter;

    g_stEngineStructure.stEngineTimer.ulTrameNumber = 0;
    g_stEngineStructure.bEngineFrozen = 0;
    g_stEngineStructure.cCameraMode = 0;
    InitListOfCheapCharacterList();
    fn_vStartEngineClock();
    fn_vReinitTheStaticHierarchie((struct HIE_tdstSuperObject_*)SECT_hFatherSector);

    for (i = 0; i < 300; i++)
    {
        if (g_a50_stDynSpoInitialPos[i].hDynSpo != NULL)
            *g_a50_stDynSpoInitialPos[i].hDynSpo->hLocalMatrix = g_a50_stDynSpoInitialPos[i].stMatrix;
    }

    for (i = 0; i < 300; i++)
    {
        if (g_a50_stDynSpoInitialPos[i].hDynSpo != NULL)
            HIE_fn_vUpdateGlobalMatrix(g_a50_stDynSpoInitialPos[i].hDynSpo);
    }

    for (uc_ViewPortIndex = 0; uc_ViewPortIndex < 4; uc_ViewPortIndex++) CAM_fn_vActualizeAViewport(uc_ViewPortIndex);

    SECT_fn_vInitActivationSector((struct HIE_tdstSuperObject_*)g_hLoadedSuperObjectRoot);

    if (g_stEngineStructure.eEngineMode != EM_ModeEnterLevel && g_stEngineStructure.eEngineMode != EM_ModeEnterGame)
    {
        hMaincharacter = MC_fn_hGetCharacterInMainCharacterNode(MC_fn_hGetFirstMainCharNode());
        if (hMaincharacter->hLinkedObject.p_stCharacter->h_StandardGame->ucHitPoints > 0)
        {
            SAI_fn_bInitAllWhen(SAI_eInitWhenPlayerDead);
            fn_vInitAllObjectsWhenPlayerDead();
            IPT_fn_vActivateAllEntryElements();
        }
        else
        {
            fn_vReinitTheMap();
            fn_vInitAllObjectsWhenMapJustLoaded();
        }

        if (g_stEngineStructure.bResurection)
        {
            *fn_p_st3dDataGetMatrixInit(M_GetMSHandle(hMaincharacter, 3dData)) = g_stEngineStructure.stMainCharacterPosition;
            if (g_stEngineStructure.h_StdCamCaracter != NULL)
            {
                *fn_p_st3dDataGetMatrixInit(M_GetMSHandle(g_stEngineStructure.h_StdCamCaracter, 3dData)) = g_stEngineStructure.stMainCameraPosition;
            }
        }

        g_stEngineStructure.bResurection = 0;
        for (i = 0; i < 4; i++)
            g_a_hSOCurrentMainSector[i] = NULL;
        GLI_cGlobalFogIsOn = 0;
        GLI_vInitWaterplaneModule();
    }

    fn_vReputCharacterSuperObjectAtTheWorld(MC_fn_hGetCharacterInMainCharacterNode(MC_fn_hGetFirstMainCharNode()));

    if (g_stEngineStructure.eEngineMode == EM_ModeDeadLoop && g_bBeginMapSoundEventFlag)
    {
        uSoundEvent.pstPtr = GAM_p_stGetBlockEventSlotMemory(0);
        SND_fn_s32SendRequestSound(-1, -1, g_lSoundObjectTypeMusic, uSoundEvent, NULL, NULL);
    }

    GAM_MultiVP_fn_vInitMultiPlayerMode();
    IPO_fn_vLevelReInitRLI();
    CAM_fn_vAssignCameraToAViewport(4, g_stEngineStructure.h_StdCamCaracter);
    CDAPFN_ENDMARK(fn_vInitDeadLoop);
}
