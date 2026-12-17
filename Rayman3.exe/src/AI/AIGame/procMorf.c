#include <stddef.h>
#include "AI.h"
#include "MTH.h"
#include "AI/AIBase/ActParam.h"
#include "MAT.h"
#include "GAM.h"
#include "COL.h"
#include "ERM.h"
#include "GEO.h"
#include "GMT.h"
#include "IPT.h"
#include "MOR.h"
#include "PO.h"
#include "SCT.h"
#include "SPO.h"
#include "AI/AIBase/Specif/ActTable.h"
#include "MEC.h"

struct tdstNodeInterpret_* fn_p_stStopMorph(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct tdstMorphChannelList_* p_stMorph_Next;
    struct tdstMorphChannelList_* p_stMorph;
    struct HIE_tdstSuperObject_* hNewSuperObjPerso;
    enum tdeProcedureId_ eProcId;
    struct tdstGetSetParam_ stValue;

    eProcId = (p_stTree - 1)->uDummy.uId.eProcedureId;

    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcId), p_SuperObjPerso, &hNewSuperObjPerso);

    switch (eProcId)
    {

    case eProc_StopMorph:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);

        MOR_fn_xStopMorph(p_SuperObjPerso, stValue.uDummy.uParam.wValue);

        break;

    case eProc_StopAllMorph:
        for (p_stMorph = p_SuperObjPerso->hLinkedObject.p_stCharacter->h_3dData->hMorphChannelList->hFirstElementDyn, p_stMorph_Next = p_stMorph ? p_stMorph->hNextBrotherDyn : NULL; p_stMorph; p_stMorph = p_stMorph_Next, p_stMorph_Next = p_stMorph ? p_stMorph->hNextBrotherDyn : NULL)
        {
            MOR_fn_xStopMorph(p_SuperObjPerso, p_stMorph->uwChannelNumber);
        }
        break;
    }

    return p_stTree;
}
