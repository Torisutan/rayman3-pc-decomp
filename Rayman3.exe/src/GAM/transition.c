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

void* (*fn_pvTransitionAllocatorEven)(unsigned int);

void* (*fn_pvTransitionAllocatorOdd)(unsigned int);

__inline void TRA_vChangeFather(struct HIE_tdstSuperObject_* hFather, struct HIE_tdstSuperObject_* hChild)
{
    struct HIE_tdstSuperObject_* hTmp;
    if ((hTmp = hChild->hNextBrotherDyn) != 0) hTmp->hPrevBrotherDyn = hChild->hPrevBrotherDyn;
    if (hChild->hPrevBrotherDyn) hChild->hPrevBrotherDyn->hNextBrotherDyn = hChild->hNextBrotherDyn;
    if (hChild->hFatherDyn) { hChild->hFatherDyn->lNumberOfElementsDyn--;
    if (hChild->hFatherDyn->hFirstElementDyn == hChild) hChild->hFatherDyn->hFirstElementDyn = hChild->hNextBrotherDyn;
    if (hChild->hFatherDyn->hLastElementDyn == hChild) hChild->hFatherDyn->hLastElementDyn = hChild->hPrevBrotherDyn;
    } hChild->hNextBrotherDyn = 0;
    hChild->hPrevBrotherDyn = 0;
    hChild->hFatherDyn = 0;
    hChild->hNextBrotherDyn = 0;
    hChild->hPrevBrotherDyn = hFather->hLastElementDyn;
    hChild->hFatherDyn = hFather;
    if (hFather->hFirstElementDyn == 0) hFather->hFirstElementDyn = hChild;
    else hFather->hLastElementDyn->hNextBrotherDyn = hChild;
    hFather->hLastElementDyn = hChild;
    hFather->lNumberOfElementsDyn++;

}

void fn_vSetDoTransition(unsigned char bValue)
{
    g_bDoTransition = bValue;
}

void fn_vStopTransition(void)
{
    g_bTransitionIsRunning = 0;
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

unsigned char fn_bScriptTransitionDeallocationCondition(void)
{
    return 1;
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
    HIE_fn_vApplyFunctionOnHierarchy((struct HIE_tdstSuperObject_*)gp_stDynamicWorld, fn_vPlugMicroOnSO);
    SND_fn_s32SendRequestSound(-1, -1, g_lSoundObjectTypeAmbiance, hTransitionSector->hTransitionSoundEvent, 0, 0);
    ((struct HIE_tdstSuperObject_*)gp_stActualWorld)->hFirstElementDyn = 0; ((struct HIE_tdstSuperObject_*)gp_stActualWorld)->hLastElementDyn = 0; ((struct HIE_tdstSuperObject_*)gp_stActualWorld)->lNumberOfElementsDyn = 0;
    TRA_vChangeFather((struct HIE_tdstSuperObject_*)gp_stActualWorld, (struct HIE_tdstSuperObject_*)gp_stDynamicWorld);
    TRA_vChangeFather((struct HIE_tdstSuperObject_*)gp_stActualWorld, (struct HIE_tdstSuperObject_*)gp_stInactiveDynamicWorld);
    hActualWorld = (struct HIE_tdstSuperObject_*)gp_stActualWorld;
    TRA_vChangeFather(hActualWorld, hTransitionSectorSO);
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
