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
