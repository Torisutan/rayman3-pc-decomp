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

struct tdstNodeInterpret_* fn_p_stPrepareMorph(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct tdstGetSetParam_ stValue[5];
    float xStart;
    float xEnd;
    struct HIE_tdstSuperObject_* hNewSuperObjPerso;
    short xEndIndexInObjectTable;
    enum tdeProcedureId_ eProcedureId = (p_stTree - 1)->uDummy.uId.eProcedureId;

    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId), p_SuperObjPerso, &hNewSuperObjPerso);

    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue[0]);
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue[1]);
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue[2]);
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue[3]);
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue[4]);

    xEndIndexInObjectTable = stValue[1].uDummy.uParam.wValue;

    xStart = 0.0f;
    xEnd = 1.0f;

    if (MOR_fn_xPrepareMorph(p_SuperObjPerso, stValue[0].uDummy.uParam.wValue, &xEndIndexInObjectTable, 1, stValue[2].uDummy.uParam.lValue, &xStart, &xEnd, stValue[3].uDummy.uParam.cValue, stValue[4].uDummy.uParam.wValue) == -1)
    {
        Erm_fn_v_UpdateLastError(0x43, g_ucAIModuleId, 0, 0x4D, -1, 0xFF, 0, "Morphing requires two objects with the same number of points"); Erm_fn_ClearLastError(0);
    }

    return p_stTree;
}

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

struct tdstNodeInterpret_* fn_p_stIsMorphing(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, int* p_lValue)
{
    struct HIE_tdstSuperObject_* hNewSuperObjPerso;
    struct tdstGetSetParam_ stValue;
    enum tdeCondId_ eCondId = (p_stTree - 1)->uDummy.uId.eCondId;

    fn_vGetUltraOperatorPerso(fn_ucGetConditionUltraOperator(eCondId), p_SuperObjPerso, &hNewSuperObjPerso);

    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);

    *p_lValue = (long)MOR_fn_bIsChannelMorphed(p_SuperObjPerso, stValue.uDummy.uParam.wValue);

    return p_stTree;
}
