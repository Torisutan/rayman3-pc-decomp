#include <stddef.h>
#include "AI.h"
#include "Ago.h"
#include "ERM.h"
#include "GAM.h"
#include "GLI.h"
#include "IPT.h"

static int p_stGeoCurr4Gendoors;

static int p_stGeoModel4Gendoors;

void fn_vLastDesinitFamilyStructure(void)
{
    struct tdstFamilyList_* param0;
    struct tdstFamilyList_* p_stNextFamily;

    for (param0 = g_stEngineStructure.hFamilyList.hFirstElementDyn, p_stNextFamily = param0 ? param0->hNextBrotherDyn : NULL; param0;
         param0 = p_stNextFamily, p_stNextFamily = param0 ? param0->hNextBrotherDyn : NULL)
    {
        if (param0->hNextBrotherDyn) param0->hNextBrotherDyn->hPrevBrotherDyn = param0->hPrevBrotherDyn; if (param0->hPrevBrotherDyn) param0->hPrevBrotherDyn->hNextBrotherDyn = param0->hNextBrotherDyn; if (param0->hFatherDyn) { param0->hFatherDyn->lNumberOfElementsDyn--; if (param0->hFatherDyn->hFirstElementDyn == param0) param0->hFatherDyn->hFirstElementDyn = param0->hNextBrotherDyn; if (param0->hFatherDyn->hLastElementDyn == param0) param0->hFatherDyn->hLastElementDyn = param0->hPrevBrotherDyn; } param0->hNextBrotherDyn = NULL; param0->hPrevBrotherDyn = NULL; param0->hFatherDyn = NULL;
    }
}
