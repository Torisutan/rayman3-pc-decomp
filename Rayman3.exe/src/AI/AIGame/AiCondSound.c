#include "AI.h"
#include "GAM.h"
#include "SCT.h"
#include "SND.h"

struct tdstNodeInterpret_* fn_p_stIsInStereoMode(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, int* p_lValue)
{
    (void)p_SuperObjPerso;
    *p_lValue = SND_fn_bGetStereoSound();
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stIsTypePlaying(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, int* p_lValue)
{
    enum tdeCondId_ eCondId;
    int s32_TypeId;
    (void)p_SuperObjPerso;
    s32_TypeId = 0;
    eCondId = *(enum tdeCondId_*)((char*)p_stTree - 8);
    switch (eCondId) {
    case 0xaf:
        s32_TypeId = g_lSoundObjectTypeMusic;
        break;
    case 0xb0:
        s32_TypeId = g_lSoundObjectTypeVoice;
        break;
    default:
        break;
    }
    *p_lValue = SND_fn_bIsTypePlayingSound(s32_TypeId);
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stIsEventValid(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, int* p_lValue)
{
    int st_Param[4];
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, (struct tdstGetSetParam_*)st_Param);
    *p_lValue = st_Param[0] ? 1 : 0;
    return p_stTree;
}
