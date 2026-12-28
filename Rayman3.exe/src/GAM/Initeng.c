#include <direct.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>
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

#include "SND.h"

#include "DPT.h"
#include "GLI/Specif/PC_DrawBuf.h"
#include "GLI/Specif/PC_DrawObj.h"

void FUN_00486a30(struct GEO_tdstGeometricObject_** d_hObjects, void** d_hRadiosities, void** d_pvUnknown, long lNbObjects, void* pvUnknown, long lUnknown);

enum tdeDisplayFixMode_
{
 DFM_DisplayAll       = 0xff,
 DFM_DisplayHitPoints = 0x01,
 DFM_DisplayGameSave  = 0x02,
 DFM_DisplayNothing   = 0x00,
 DFM_NumberOfMode
};
enum tdeInputMode_
{
 IM_Normal,
 IM_Commands,
 IM_NumberOfMode
};

CDAPFN_DECLARE_GLOBAL(fn_vInitDeadLoop);
void fn_vInitDeadLoop(void);
CDAPFN_DEFINE_RECORDS(fn_vInitDeadLoop);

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

int bFirst = TRUE;
struct tdstStructureHandleFunction_ g_a_stStructureHandleFunction[12] =
{
    { fn_v3dDataCopyClone, fn_ul3dDataSizeOf, fn_v3dDataAlloc, fn_v3dDataFree, fn_v3dDataInit, fn_v3dDataDesinit },
    { fn_vStdGameCopyClone, fn_ulStdGameSizeOf, fn_vStdGameAlloc, fn_vStdGameFree, fn_vStdGameInit, fn_vStdGameDesinit },
    { fn_vDynamCopyClone, fn_ulDynamSizeOf, fn_vDynamAlloc, fn_vDynamFree, fn_vDynamInit, fn_vDynamDesinit },
    { fn_vBrainCopyClone, fn_ulBrainSizeOf, fn_vBrainAlloc, fn_vBrainFree, fn_vBrainInit, fn_vBrainDesinit },
    { CAM_fn_vCineinfoCopyClone, CAM_fn_ulCineinfoSizeOf, CAM_fn_vCineinfoAlloc, CAM_fn_vCineinfoFree, CAM_fn_vCineinfoInit, CAM_fn_vCineinfoDesinit },
    { fn_vCollSetCopyClone, fn_ulCollSetSizeOf, fn_vCollSetAlloc, fn_vCollSetFree, fn_vCollSetInit, fn_vCollSetDesinit },
    { fn_vMSWayCopyClone, fn_ulMSWaySizeOf, fn_vMSWayAlloc, fn_vMSWayFree, fn_vMSWayInit, fn_vMSWayDesinit },
    { fn_vLightCopyClone, fn_ulLightSizeOf, fn_vLightAlloc, fn_vLightFree, fn_vLightInit, fn_vLightDesinit },
    { fn_vSectInfoCopyClone, fn_ulSectInfoSizeOf, fn_vSectInfoAlloc, fn_vSectInfoFree, fn_vSectInfoInit, fn_vSectInfoDesinit },
    { fn_vMicroCopyClone, fn_ulMicroSizeOf, fn_vMicroAlloc, fn_vMicroFree, fn_vMicroInit, fn_vMicroDesinit },
    { fn_vMSSoundCopyClone, fn_ulMSSoundSizeOf, fn_vMSSoundAlloc, fn_vMSSoundFree, fn_vMSSoundInit, fn_vMSSoundDesinit },
    { (void*)1, (void*)2, (void*)3, (void*)4, (void*)5, (void*)6 }
};
struct HIE_tdstSuperObject_* g_hLoadedSuperObjectRoot = NULL;
unsigned char g_bBeginMapSoundEventFlag = FALSE;
unsigned char g_bFrozenWhenStart = 0;
unsigned long DAT_005d2690 = 0;
int g_bMinimalLoading = 0;
union _SND_tduRefEvt g_stBeginMapSoundEvent;
unsigned char DAT_007db015;
void* DAT_007db020[512];
void* DAT_007db820[512];
struct GEO_tdstGeometricObject_* DAT_007dc020[512];

void FUN_00442e20(struct HIE_tdstSuperObject_* _hSuperObject)
{
    struct HIE_tdstSuperObject_* hChild;
    long i;

    if (!(_hSuperObject->ulFlags & HIE_C_Flag_ulNoTransformationMatrix))
    {
        g_a50_stDynSpoInitialPos[DAT_005d2690].hDynSpo = _hSuperObject;
        g_a50_stDynSpoInitialPos[DAT_005d2690].stMatrix = *_hSuperObject->hLocalMatrix;
        DAT_005d2690++;
    }
    LST2_M_DynamicForEachElementOf(_hSuperObject, hChild, i)
        FUN_00442e20(hChild);
}

void FUN_00442e80(void)
{
    memset(g_a50_stDynSpoInitialPos, 0, sizeof(g_a50_stDynSpoInitialPos));
    DAT_005d2690 = 0;
    FUN_00442e20(SECT_hFatherSector);
}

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

void FUN_00442f70(long _lPass)
{
    struct tdstFamilyList_* hFamily;
    struct tdstFamilyList_* hNextFamily;
    struct tdstObjectsTablesList_* hTable;
    struct PO_tdstPhysicalObject_* hPhysicalObject;
    struct GEO_tdstVisualSet_* hVisualSet;
    struct GEO_tdstGeometricObject_* hObject;
    float xThreshold;
    long lNbObjects;
    long i, lFamily;
    unsigned long ulObject;

    lNbObjects = 0;
    DAT_007db015 = 1;
    LST2_M_DynamicForEachMovingElementOf(&g_stEngineStructure.hFamilyList, hFamily, hNextFamily, lFamily)
    {
        lNbObjects = 0;
        FUN_004fb380(hFamily, NULL, DAT_007dc020, DAT_007db020, &lNbObjects, 512);
        if ((_lPass && DAT_007db020[0] != NULL) || (!_lPass && DAT_007db020[0] == NULL))
        {
            for (i = 0; i < lNbObjects; i++)
                DAT_007db820[i] = NULL;
            for (hTable = hFamily->hForObjectsTablesList.hFirstElementSLk; hTable; hTable = hTable->hNextBrotherSLk)
            {
                for (i = 0; i < hTable->wNumberOfElement; i++)
                {
                    if (hTable->d_stObjectsTable[i].wTypeOfTarget == C_wTdO_PhysicalObject || hTable->d_stObjectsTable[i].wTypeOfTarget == C_wTdO_Mirror)
                    {
                        hPhysicalObject = hTable->d_stObjectsTable[i].h_Target;
                        hVisualSet = PO_fn_hGetVisualSet(hPhysicalObject);
                        GLI_vGetVisualSetLOD(hVisualSet, 0, &xThreshold, &hObject);
                        for (ulObject = 0; hObject != DAT_005f5e74[ulObject] && ulObject < DAT_005f5e78; ulObject++)
                            ;
                        if (ulObject != DAT_005f5e78)
                            DAT_005f5e7c[ulObject] = GLI_hGetRLI(hVisualSet, 0);
                    }
                }
            }
            for (i = 0; i < lNbObjects; i++)
            {
                FUN_00486a30(&DAT_007dc020[i], &DAT_007db820[i], &DAT_007db020[i], 1, DAT_007db020[0], 0);
                if ((void*)_lPass == DAT_007db020[i])
                    FUN_00488210(DAT_007dc020[i], DAT_007db820[i], DAT_007db020[i], (void*)1);
                FUN_004870e0();
            }
        }
    }
}

void FUN_00443120(long _lPass)
{
    struct HIE_tdstSuperObject_* hChild;
    long lNbObjects;
    long i;

    lNbObjects = 0;
    if (SECT_hFatherSector == NULL)
        return;
    DAT_007db015 = 0;
    LST2_M_DynamicForEachElementOf(SECT_hFatherSector, hChild, i)
        FUN_004fb410(hChild, DAT_007dc020, DAT_007db820, DAT_007db020, &lNbObjects, 512);
    if (_lPass == 0)
    {
        FUN_00486a30(DAT_007dc020, DAT_007db820, DAT_007db020, lNbObjects, NULL, 0);
        for (i = 0; i < lNbObjects; i++)
        {
            if (DAT_007db020[i] == NULL && !DAT_007dc020[i]->ucUnknown0C && !DAT_007dc020[i]->ucUnknown0D)
                FUN_00488210(DAT_007dc020[i], DAT_007db820[i], DAT_007db020[i], NULL);
        }
        for (i = 0; i < lNbObjects; i++)
        {
            if (DAT_007db020[i] == NULL && (DAT_007dc020[i]->ucUnknown0C || DAT_007dc020[i]->ucUnknown0D))
            {
                FUN_00486a30(&DAT_007dc020[i], &DAT_007db820[i], &DAT_007db020[i], 1, NULL, 1);
                FUN_00488210(DAT_007dc020[i], DAT_007db820[i], DAT_007db020[i], NULL);
            }
        }
    }
    else
    {
        FUN_00486a30(DAT_007dc020, DAT_007db820, DAT_007db020, lNbObjects, (void*)1, 0);
        for (i = 0; i < lNbObjects; i++)
        {
            if (DAT_007db020[i] != NULL)
                FUN_00488210(DAT_007dc020[i], DAT_007db820[i], DAT_007db020[i], NULL);
        }
    }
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
    fn_vReinitTheStaticHierarchie(SECT_hFatherSector);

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

    SECT_fn_vInitActivationSector(g_hLoadedSuperObjectRoot);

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

void fn_vDesInitDeadLoop(void)
{
    fn_vDestructAllFatherSonLinks();
    fn_vKillAllAlways();
    AGO_vInit();
}

void fn_vReinitTheMap(void)
{
    unsigned char uc_ViewPortIndex;
    int i;

    GLD_bSetBackgroundColorForDevice(fn_hGetGLDDevice(0), 0);
    InitListOfCheapCharacterList();
    SND_fn_vKillAllObjectTypeSound(g_lSoundObjectTypeAnim);
    SND_fn_vKillAllObjectSound();
    fn_vRemoveAllMicros();
    MAT_fn_vSetIdentity(&g_stEngineStructure.stMainCharacterPosition);
    MAT_fn_vSetIdentity(&g_stEngineStructure.stMainCameraPosition);
    g_stEngineStructure.bResurection = 0;
    fn_vKillAllAlways();
    fn_vDestructAllFatherSonLinks();
    SAI_fn_bInitAllWhen(0x10);
    fn_vForceReinitAllObjects();
    fn_vReinitTheStaticHierarchie(SECT_hFatherSector);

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

    WPG_fn_vReinitAllGraphs();

    for (uc_ViewPortIndex = 0; uc_ViewPortIndex < 4; uc_ViewPortIndex++)
        CAM_fn_vActualizeAViewport(uc_ViewPortIndex);

    GLI_vInitWaterplaneModule();

    if (g_bBeginMapSoundEventFlag)
    {
        GAM_fn_vSaveBlockEventSlotMemory(g_stBeginMapSoundEvent.pstPtr, 0);
        SND_fn_s32SendRequestSound(-1, -1, g_lSoundObjectTypeMusic, g_stBeginMapSoundEvent, NULL, NULL);
    }

    MOR_fn_vRemoveAllMorphedObjects();
    GLI_cGlobalFogIsOn = 0;
    SPO_ReinitSuperimposedArray();
    iNumLoop = 0;
    memset(g_a_hSOCurrentMainSector, 0, sizeof(g_a_hSOCurrentMainSector));

    IPT_fn_vActivateAllEntryElements();
    TFMT_vInitTextAfficheStructure();
    AGO_vInit();

    for (uc_ViewPortIndex = 0; uc_ViewPortIndex < 4; uc_ViewPortIndex++)
        GLD_bClearViewportWithChoice(g_stEngineStructure.hGLDDevice, g_stEngineStructure.a_hGLDViewport[uc_ViewPortIndex], 1);

    fn_vStartEngineClock();
    if (g_bFrozenWhenStart)
    {
        fn_vSaveEngineClock();
        g_stEngineStructure.bEngineFrozen = 1;
    }

    SECT_fn_vInitActivationSector(g_hLoadedSuperObjectRoot);

    if (g_ucDebugCamera)
    {
        g_ucDebugCamera = 0;
        CAM_fn_vAssignCameraToAViewport(0, g_stEngineStructure.h_DbgCamCharacter);
        CAM_fn_vAssignCameraToAViewport(1, g_stEngineStructure.h_StdCamCaracter);
        g_stEngineStructure.h_StdCamCaracter = g_stEngineStructure.h_DbgCamCharacter;
    }

    fn_vReInitAllDynamicAlwaysActiveState();
    IPO_fn_vLevelReInitRLI();
    GLI_fn_vInitInstantFadeIn(4);
}

void fn_vReinitTheStaticHierarchie(struct HIE_tdstSuperObject_* hSuperObject)
{
    struct HIE_tdstSuperObject_* hChild;

    hSuperObject->lDrawModeMask |= 0xEE7FFFFF;
    for (hChild = hSuperObject->hFirstElementDyn; hChild != NULL; hChild = hChild->hNextBrotherDyn)
        fn_vReinitTheStaticHierarchie(hChild);
}

void fn_vVerifySomeProgramVariables(void)
{
    if (g_a_stStructureHandleFunction[sizeof(struct tdstEngineObject_) / sizeof(void*)].p_fn_vCopyCloneMSFunction != (void*)1
     || g_a_stStructureHandleFunction[sizeof(struct tdstEngineObject_) / sizeof(void*)].p_fn_ulSizeOfFunction != (void*)2
     || g_a_stStructureHandleFunction[sizeof(struct tdstEngineObject_) / sizeof(void*)].p_fn_vAllocFunction != (void*)3
     || g_a_stStructureHandleFunction[sizeof(struct tdstEngineObject_) / sizeof(void*)].p_fn_vFreeFunction != (void*)4
     || g_a_stStructureHandleFunction[sizeof(struct tdstEngineObject_) / sizeof(void*)].p_fn_vInitFunction != (void*)5
     || g_a_stStructureHandleFunction[sizeof(struct tdstEngineObject_) / sizeof(void*)].p_fn_vDesinitFunction != (void*)6)
    {
        Erm_fn_ClearLastError(0);
        Erm_fn_v_UpdateLastError(0x30, g_ucGameModuleId, 0, 0x15, -1, 0xFF, 0xFF, NULL);
    }
}

unsigned char EngineIsFrozen(void)
{
    return g_stEngineStructure.bEngineFrozen;
}
