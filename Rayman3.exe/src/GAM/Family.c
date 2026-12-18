#include <stddef.h>
#include "AI.h"
#include "COL.h"
#include "GAM.h"
#include "IPT.h"
#include "MEC.h"

void fn_vDesinitFamilyStructureForPriority(unsigned char ucPriority)
{
    struct tdstFamilyList_* p_stThisFamily;
    struct tdstFamilyList_* p_stNextFamily;

    for (p_stThisFamily = g_stEngineStructure.hFamilyList.hFirstElementDyn, p_stNextFamily = p_stThisFamily ? p_stThisFamily->hNextBrotherDyn : NULL; p_stThisFamily;
         p_stThisFamily = p_stNextFamily, p_stNextFamily = p_stThisFamily ? p_stThisFamily->hNextBrotherDyn : NULL)
    {
        if (p_stThisFamily->ucPriority == ucPriority)
        {
            if (p_stThisFamily->hNextBrotherDyn) p_stThisFamily->hNextBrotherDyn->hPrevBrotherDyn = p_stThisFamily->hPrevBrotherDyn; if (p_stThisFamily->hPrevBrotherDyn) p_stThisFamily->hPrevBrotherDyn->hNextBrotherDyn = p_stThisFamily->hNextBrotherDyn; if (p_stThisFamily->hFatherDyn) { p_stThisFamily->hFatherDyn->lNumberOfElementsDyn--; if (p_stThisFamily->hFatherDyn->hFirstElementDyn == p_stThisFamily) p_stThisFamily->hFatherDyn->hFirstElementDyn = p_stThisFamily->hNextBrotherDyn; if (p_stThisFamily->hFatherDyn->hLastElementDyn == p_stThisFamily) p_stThisFamily->hFatherDyn->hLastElementDyn = p_stThisFamily->hPrevBrotherDyn; } p_stThisFamily->hNextBrotherDyn = NULL; p_stThisFamily->hPrevBrotherDyn = NULL; p_stThisFamily->hFatherDyn = NULL;
        }
    }
}

struct COL_tdstBoundingSphere_* fn_vGetBoundingVolumeOfFamily(struct tdstFamilyList_* h_Family)
{
    return h_Family->hBoundingSphere;
}

struct tdstObjectsTablesList_* fn_hGetObjectsTableOfFamilyByIndex(struct tdstFamilyList_* _hFamily, short _xIndex)
{
    short xForMacro = 0;
    struct tdstObjectsTablesList_* hTable;

    for (xForMacro = 0, hTable = _hFamily->hForObjectsTablesList.hFirstElementSLk; xForMacro < _xIndex; xForMacro++, hTable = hTable->hNextBrotherSLk);

    return hTable;
}

unsigned char fn_bGetFamilyProperty(struct tdstFamilyList_* h_Family, unsigned char ucPropertyMask)
{
    return (unsigned char)(h_Family->ucProperties & ucPropertyMask);
}
