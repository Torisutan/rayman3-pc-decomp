#include <string.h>
#include "AI.h"
#include "MTH.h"
#include "GAM.h"
#include "MAT.h"
#include "COL.h"
#include "FIL.h"
#include "GEO.h"
#include "TMR.h"
#include "GMT.h"
#include "HMU.h"
#include "IPO.h"
#include "IPT.h"
#include "LST.h"
#include "MEC.h"
#include "MOR.h"
#include "PO.h"
#include "SCT.h"
#include "SPO.h"
#include "PLD.h"

extern char DAT_005d2b50[];

CRITICAL_SECTION DAT_007d7a80;
HANDLE DAT_007d7a9c;
HANDLE FUN_00401280(void);

void* (*fn_pvTransitionAllocatorEven)(unsigned int);

void* (*fn_pvTransitionAllocatorOdd)(unsigned int);

int g_lTransitionBloc = 2;
volatile long DAT_005be748 = 1;
unsigned char g_bDoTransition = 0;
unsigned char g_bTransitionIsRunning = 0;
unsigned char g_bLoadInProgress = 0;
unsigned char g_bEngineCallOneTrameWhileLoading = 0;
unsigned char g_bTransitionInProgress = 0;
unsigned char g_bLoadNewLevel = 0;
unsigned char g_bLoadingIsFinished = 0;
unsigned char g_bLevelHasTransitionMemory = 0;
long DAT_005d2b4c = 0;
unsigned long DAT_007d7a98;
struct tdstGraphChainedListNode_* g_p_stCurrentGraphNode;
unsigned char ucCurrentTempMemoryBlockBeforePlayingOneTrame;
unsigned char ucCurrentNormalMemoryBlockBeforePlayingOneTrame;
unsigned char g_bLevelHadTransitionMemory;
int g_xTransitionSector;

__inline void TRA_vChangeFather(struct HIE_tdstSuperObject_* hFather, struct HIE_tdstSuperObject_* hChild)
{
    LST2_M_DynamicAddTail(hFather, hChild);
}

unsigned char fn_bDoTransition(void)
{
    return g_bDoTransition;
}

void fn_vSetDoTransition(unsigned char bValue)
{
    g_bDoTransition = bValue;
}

unsigned char FUN_004475a0(void)
{
    return g_bTransitionIsRunning;
}

void fn_vStopTransition(void)
{
    g_bTransitionIsRunning = 0;
}

void FUN_004475c0(unsigned char bValue)
{
    g_bLoadInProgress = bValue;
}

unsigned char fn_bIsLoadInProgress(void)
{
    return g_bLoadInProgress;
}

unsigned char fn_bIsTransitionInProgress(void)
{
    return g_bTransitionInProgress;
}

unsigned char fn_bLevelHasTransitionMemory(void)
{
    return g_bLevelHasTransitionMemory;
}

void fn_vSetLevelHasTransitionMemory(unsigned char bValue)
{
    g_bLevelHasTransitionMemory = bValue;
}

unsigned char fn_bLevelHadTransitionMemory(void)
{
    return g_bLevelHadTransitionMemory;
}

void FUN_00447620(unsigned char bValue)
{
    g_bLevelHadTransitionMemory = bValue;
}

unsigned char fn_bScriptTransitionDeallocationCondition(void)
{
    return 1;
}

void FUN_00447640(void)
{
    if (!DAT_005d2b4c)
    {
        SuspendThread(FUN_00401280());
        DAT_005d2b4c = 1;
    }
}

void FUN_00447660(void)
{
    if (DAT_005d2b4c == 1)
    {
        DAT_005d2b4c = 0;
        ResumeThread(FUN_00401280());
    }
}

DWORD WINAPI fn_vOneTrameThread(LPVOID p_vParam)
{
    for (;;)
    {
        while (FUN_004475a0() || fn_bIsLoadInProgress())
        {
            DAT_005be748 = 0;
            EnterCriticalSection(&DAT_007d7a80);

            HMU_fn_vEnterCriticalSection();
            EnterCriticalSection(&g_MmgCriticalSection);
            FUN_00414260();
            FUN_00447640();
            LeaveCriticalSection(&g_MmgCriticalSection);
            HMU_fn_vLeaveCriticalSection();
            FUN_004142a0();

            ucCurrentNormalMemoryBlockBeforePlayingOneTrame = HMU_fn_ucGetActualNormalMemoryBlockUsed();
            ucCurrentTempMemoryBlockBeforePlayingOneTrame = HMU_fn_ucGetActualTempMemoryBlockUsed();
            MEC_fn_vImposeActorMatrix(MC_fn_hGetCharacterInMainCharacterNode(MC_fn_hGetFirstMainCharNode()));
            fn_vOneTrame();
            HMU_fn_vSetActualNormalMemoryBlock(ucCurrentNormalMemoryBlockBeforePlayingOneTrame);
            HMU_fn_vSetActualTempMemoryBlock(ucCurrentTempMemoryBlockBeforePlayingOneTrame);
            LeaveCriticalSection(&DAT_007d7a80);

            if (fn_bIsLoadInProgress())
            {
                SetThreadPriority(FUN_00401280(), THREAD_PRIORITY_NORMAL);
                SetThreadPriority(DAT_007d7a9c, THREAD_PRIORITY_NORMAL);
                FUN_00447660();
                Sleep(3);
                SetThreadPriority(FUN_00401280(), THREAD_PRIORITY_NORMAL);
                SetThreadPriority(DAT_007d7a9c, THREAD_PRIORITY_ABOVE_NORMAL);
            }
            else if (DAT_005d2b50[0])
            {
                SAV2_fn_bSaveAllOnDisk(DAT_005d2b50);
                DAT_005d2b50[0] = 0;
            }
        }
        SetThreadPriority(DAT_007d7a9c, THREAD_PRIORITY_NORMAL);
        SetThreadPriority(FUN_00401280(), THREAD_PRIORITY_NORMAL);
        DAT_005be748 = 1;
        FUN_00447660();
        Sleep(0);
    }
}

void FUN_004477d0(void)
{
    InitializeCriticalSection(&DAT_007d7a80);
    DAT_007d7a9c = CreateThread(NULL, 0, fn_vOneTrameThread, NULL, CREATE_SUSPENDED, &DAT_007d7a98);
    SetThreadPriority(DAT_007d7a9c, THREAD_PRIORITY_ABOVE_NORMAL);
}

void FUN_00447810(void)
{
    ResumeThread(DAT_007d7a9c);
}

void FUN_00447820(void)
{
    while (!DAT_005be748)
        Sleep(0);
    SuspendThread(DAT_007d7a9c);
    SetThreadPriority(DAT_007d7a9c, THREAD_PRIORITY_ABOVE_NORMAL);
}

void FUN_00447860(void)
{
    SetThreadPriority(FUN_00401280(), THREAD_PRIORITY_NORMAL);
    SetThreadPriority(DAT_007d7a9c, THREAD_PRIORITY_ABOVE_NORMAL);
    EnterCriticalSection(&DAT_007d7a80);
}

void FUN_00447890(void)
{
    LeaveCriticalSection(&DAT_007d7a80);
    Sleep(0);
}

void fn_vPlugMicroOnSO(struct HIE_tdstSuperObject_* hSO)
{
    struct tdstEngineObject_* pEO;
    if (hSO->ulTypeOfLinkedObject == 2) {
        pEO = hSO->hLinkedObject.p_stCharacter;
        if (pEO->h_Micro)
            fn_vMicroInit(pEO, OTI_MapLoaded);
    }
}

void fn_vInitTransitionHierarchy(void)
{
    struct HIE_tdstSuperObject_* hActualWorld;
    struct SECT_tdstSector_* hTransitionSector;
    struct HIE_tdstSuperObject_* hTransitionSectorSO;

    hTransitionSectorSO = GAM_fn_hGetCurrentSector(g_stEngineStructure.h_StdCamCaracter);
    hTransitionSector = hTransitionSectorSO->hLinkedObject.p_stSector;
    g_xTransitionSector = hTransitionSector->xTransition;
    hTransitionSector->stListOfSectorsInCollisionInteraction.lNumberOfElementsSLk = 0;
    hTransitionSector->stListOfSectorsInGraphicInteraction.lNumberOfElementsSLk = 0;
    hTransitionSector->stListOfSectorsInActivityInteraction.lNumberOfElementsSLk = 0;
    HIE_fn_vApplyFunctionOnHierarchy(gp_stDynamicWorld, fn_vPlugMicroOnSO);
    SND_fn_s32SendRequestSound(-1, -1, g_lSoundObjectTypeAmbiance, hTransitionSector->hTransitionSoundEvent, 0, 0);
    gp_stActualWorld->hFirstElementDyn = 0; gp_stActualWorld->hLastElementDyn = 0; gp_stActualWorld->lNumberOfElementsDyn = 0;
    TRA_vChangeFather(gp_stActualWorld, gp_stDynamicWorld);
    TRA_vChangeFather(gp_stActualWorld, gp_stInactiveDynamicWorld);
    hActualWorld = gp_stActualWorld;
    TRA_vChangeFather(hActualWorld, hTransitionSectorSO);
}

void fn_vBeginTransition(void)
{
    g_bTransitionInProgress = 1;
    g_bTransitionIsRunning = 1;
    FUN_004475c0(1);
    g_bLoadingIsFinished = 0;
    g_bEngineCallOneTrameWhileLoading = 1;
    FUN_00447810();
}

void FUN_00447af0(void)
{
    g_bEngineCallOneTrameWhileLoading = 0;
    FUN_00447820();
}

void fn_vEndTransition(void)
{
    struct tdstGraphChainedListNode_* p_GraphChainedListNode;
    struct HIE_tdstSuperObject_* hNextCharacter;
    struct HIE_tdstSuperObject_* hCharacter;
    struct HIE_tdstSuperObject_* hNewFather;

    g_bTransitionInProgress = 0;
    FUN_00447af0();
    memset(g_a_hSOCurrentMainSector, 0, sizeof(g_a_hSOCurrentMainSector));
    FUN_004704a0();
    FUN_004867e0();
    fn_vRemoveAllMicros();

    for (hCharacter = gp_stDynamicWorld->hFirstElementDyn, hNextCharacter = HIE_fn_hForceGetSuperObjectNextBrother(hCharacter);
         hCharacter;
         hCharacter = hNextCharacter, hNextCharacter = HIE_fn_hForceGetSuperObjectNextBrother(hCharacter))
    {
        if (hCharacter->ulTypeOfLinkedObject == HIE_C_ulActor)
        {
            hCharacter->hLinkedObject.p_stCharacter->h_SectInfo->hNodeInSector->hPrevBrotherDyn = 0;
            hCharacter->hLinkedObject.p_stCharacter->h_SectInfo->hNodeInSector->hNextBrotherDyn = 0;
            hCharacter->hLinkedObject.p_stCharacter->h_SectInfo->hNodeInSector->hFatherDyn = 0;
            fn_vDesinitOneObject(M_GetEngineObject(hCharacter), OTI_MapLoaded);
            hNewFather = gp_stNewDynamicWorld;
            LST2_M_DynamicIsolate(hCharacter);
            LST2_M_DynamicAddTail(hNewFather, hCharacter);
        }
    }

    gp_stActualWorld = gp_stNewActualWorld;
    gp_stDynamicWorld = gp_stNewDynamicWorld;
    gp_stInactiveDynamicWorld = gp_stNewInactiveDynamicWorld;
    SECT_hFatherSector = SECT_hNewFatherSector;

    for (p_GraphChainedListNode = g_stEngineStructure.p_GraphChainedList; p_GraphChainedListNode; p_GraphChainedListNode = p_GraphChainedListNode->p_NextGraphChainedListNode)
    {
        if (p_GraphChainedListNode->p_NextGraphChainedListNode == g_p_stCurrentGraphNode)
        {
            p_GraphChainedListNode->p_NextGraphChainedListNode = 0;
            break;
        }
    }

    g_stEngineStructure.hMainCharacterList = g_pstMainCharacterList;
    PLD_fn_vUnLoadTransition();
    g_stEngineStructure.a_hViewportArray = g_pstBinaryViewport;
    g_stEngineStructure.stCineManager = g_stNewCineManager;
    FUN_00470f20();
    MOR_fn_vRemoveAllMorphedObjects();
    fn_vLastDeinitMorphTaskList();
    fn_vSetDoTransition(0);
}

int fn_lGetTransitionBloc(void)
{
    return g_lTransitionBloc;
}

void fn_vSetTransitionBloc(int lBloc)
{
    g_lTransitionBloc = lBloc;
}

void fn_vPushAllocModeAccordingToEngineObject(struct tdstEngineObject_* p_stObject)
{
    enum GAM_eLoadingMode eCurrentMode;
    eCurrentMode = GAM_fn_uwGetEngineLoading();
    if (fn_bIsInFix(p_stObject))
        GAM_fn_vPushAllocMode(GAM_eFixLoading);
    else
        GAM_fn_vPushAllocMode(eCurrentMode);
}

void fn_vPushAllocModeAccordingToObject(void* _p_stSuperObject)
{
    if (_p_stSuperObject == NULL)
        GAM_fn_vPushAllocMode(GAM_eFixLoading);
    else
        fn_vPushAllocModeAccordingToEngineObject(M_GetEngineObject((struct HIE_tdstSuperObject_*)_p_stSuperObject));
}
