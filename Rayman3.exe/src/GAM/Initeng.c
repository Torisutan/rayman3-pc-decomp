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
