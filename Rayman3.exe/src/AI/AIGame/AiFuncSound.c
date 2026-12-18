#include <stddef.h>
#include "AI.h"
#include "AI/AIBase/ActParam.h"
#include "MAT.h"
#include "GAM.h"
#include "COL.h"
#include "GEO.h"
#include "GMT.h"
#include "IPT.h"
#include "MOR.h"
#include "PO.h"
#include "SCT.h"
#include "SPO.h"
#include "AI/AIBase/Specif/ActTable.h"
#include "MEC.h"
#include "MTH.h"
#include "PLD.h"
#include "AI/AIBase/AIMacros.h"

struct tdstNodeInterpret_* fn_p_stOptionGetHandle(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    (void)p_SuperObjPerso;
    *(int*)p_stValue = SND_fn_hGetCurrentSoundHandle();
    p_stValue->eType = 6;
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stIsSoundPlaying(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    union _SND_tduRefEvt u_RefEvt;
    unsigned char bIsPlaying;
    struct tdstGetSetParam_ st_Param;

    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &st_Param);
    u_RefEvt.Id = st_Param.uDummy.uParam.ulValue;

    bIsPlaying = SND_fn_bIsSoundPlaying(u_RefEvt);

    p_stValue->uDummy.uParam.lValue = bIsPlaying;
    p_stValue->eType = E_vt_Integer;
    return p_stTree;
}
