#include <stddef.h>
#include "AI.h"
#include "MTH.h"
#include "GAM.h"
#include "MAT.h"
#include "COL.h"
#include "ERM.h"
#include "FIL.h"
#include "GEO.h"
#include "TMR.h"
#include "GLI.h"
#include "GMT.h"
#include "IPT.h"
#include "LST.h"
#include "MEC.h"
#include "MOR.h"
#include "PO.h"
#include "SCT.h"
#include "SPO.h"
#include "PLD.h"
#include "ago.h"

static int p_stGeoCurr4Gendoors;

static int p_stGeoModel4Gendoors;

void fn_vSetCinemascopeRatio(unsigned int ulRatio)
{
    if (ulRatio > 0 && ulRatio <= 100)
        g_ulMinSize = ulRatio;
}

void GAM_fn_vCheckIfDebugCamera(struct HIE_tdstSuperObject_** hCamera)
{
    if (g_ucDebugCamera != 0)
        *hCamera = g_stEngineStructure.h_StdCamCaracter;
}

void fn_vLastDesinitFamilyStructure(void)
{
    struct tdstFamilyList_* param0;
    struct tdstFamilyList_* p_stNextFamily;

    for (param0 = g_stEngineStructure.hFamilyList.hFirstElementDyn, p_stNextFamily = param0 ? param0->hNextBrotherDyn : NULL; param0;
         param0 = p_stNextFamily, p_stNextFamily = param0 ? param0->hNextBrotherDyn : NULL)
    {
        LST2_M_DynamicIsolate(param0);
    }
}
