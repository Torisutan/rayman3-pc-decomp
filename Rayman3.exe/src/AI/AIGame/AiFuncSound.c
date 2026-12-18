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

struct tdstNodeInterpret_* fn_p_stOptionGetHandleState(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    enum tdeFuncId_ eFuncId;
    int s32_TypeId;
    int s32_ObjectId;
    struct tdstGetSetParam_ st_Param;

    eFuncId = (p_stTree - 1)->uDummy.uId.eFuncId;
    s32_ObjectId = (int)p_SuperObjPerso;

    switch (eFuncId)
    {
        case eFunc_SND_GetSendSoundRequestHandleState:
            s32_TypeId = g_lSoundObjectTypeAnim;
            break;
        case eFunc_SND_GetSendVoiceRequestHandleState:
            s32_TypeId = g_lSoundObjectTypeVoice;
            break;
        case eFunc_SND_GetSendMusicRequestHandleState:
            s32_TypeId = g_lSoundObjectTypeMusic;
            break;
        case eFunc_SND_GetSendAmbianceRequestHandleState:
            s32_TypeId = g_lSoundObjectTypeAmbiance;
            break;
        case eFunc_SND_GetSendMenuSndRequestHandleState:
            s32_TypeId = g_lSoundObjectTypeMenu;
            break;
        default:
            s32_TypeId = -1;
            break;
    }

    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &st_Param);

    p_stValue->uDummy.uParam.lValue = SND_fn_s32GetSoundHandleState(s32_ObjectId, s32_TypeId, st_Param.uDummy.uParam.lValue); p_stValue->eType = E_vt_Integer;
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stOptionGetTypeVolume(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    int s32_LineId;
    enum tdeFuncId_ eFuncId;

    eFuncId = (p_stTree - 1)->uDummy.uId.eFuncId;

    switch (eFuncId)
    {
        case eFunc_SND_GetMenuSndVolume:
            s32_LineId = g_lSoundVolumeLineMenu;
            break;
        case eFunc_SND_GetMusicVolume:
            s32_LineId = g_lSoundVolumeLineMusic;
            break;
        case eFunc_SND_GetSoundVolume:
            s32_LineId = g_lSoundVolumeLineSound;
            break;
        case eFunc_SND_GetVoiceVolume:
            s32_LineId = g_lSoundVolumeLineVoices;
            break;
        case eFunc_SND_GetAmbianceVolume:
            s32_LineId = g_lSoundVolumeLineAmbiance;
            break;
        default:
            s32_LineId = -1;
            break;
    }

    p_stValue->uDummy.uParam.lValue = SND_fn_s32GetVolumeLineSound(s32_LineId); p_stValue->eType = E_vt_Integer;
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

struct tdstNodeInterpret_* fn_p_stMusicMarkerSlotControlFunction(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    enum tdeFuncId_ eFuncId = (p_stTree - 1)->uDummy.uId.eFuncId;
    int lSlotId;
    struct stMusicMarkerSlot* p_stMarkerSlots;

    switch (eFuncId)
    {

        case eProc_SND_GetMusicMarker:
            p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, p_stValue);
            lSlotId = (p_stValue->eType == E_vt_Float ? MTH_M_xRealToLong(p_stValue->uDummy.uParam.xValue) : p_stValue->uDummy.uParam.lValue) - 1;

            if (lSlotId < SND_fn_iGetNbMusicMarkerSlots() && lSlotId >= 0)
            {
                p_stMarkerSlots = SND_fn_p_stGetMusicMarkerSlots();
                p_stValue->uDummy.uParam.szString = *(int*)((char*)&p_stMarkerSlots[0].szBuffer + lSlotId * 40); p_stValue->eType = E_vt_String;

            }
            break;
        default:
            fn_vOnAIErm_M_UpdateLastError(39, NULL);
    }
    return p_stTree;
}
