#include <stddef.h>
#include <string.h>
#include "AI.h"
#include "MTH.h"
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
#include "PLD.h"
#include "AI/AIBase/AIMacros.h"
#include "LDR/Specif/u_string.h"

struct tdstNodeInterpret_* fn_p_stSoundProcedureChangeVolumeId(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    enum tdeProcedureId_ e_ProcedureId;
    struct tdstGetSetParam_ st_Param;
    int s32_ObjectId;
    int s32_TypeId;
    int s32_Volume;
    int s32_Handle;
    struct HIE_tdstSuperObject_* h_UltraAbleObject;

    e_ProcedureId = (p_stTree - 1)->uDummy.uId.eProcedureId;
    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(e_ProcedureId), p_SuperObjPerso, &h_UltraAbleObject);
    s32_Handle = (int)h_UltraAbleObject;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &st_Param);
    s32_Volume = st_Param.uDummy.uParam.lValue;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &st_Param);
    s32_ObjectId = st_Param.uDummy.uParam.lValue;

    switch (e_ProcedureId)
    {
    case eProc_SND_ChangeVolumeIdAmbiance:
        s32_TypeId = g_lSoundObjectTypeAmbiance;
        s32_Handle = -1;
        break;
    case eProc_SND_ChangeVolumeIdVoice:
        s32_TypeId = g_lSoundObjectTypeVoice;
        break;
    case eProc_SND_ChangeVolumeIdMusic:
        s32_TypeId = g_lSoundObjectTypeMusic;
        s32_Handle = -1;
        break;
    default:
        s32_TypeId = -1;
        s32_Handle = s32_TypeId;
        break;
    }

    SND_fn_vChangeVolumeSound(s32_Handle, s32_Volume, s32_TypeId, s32_ObjectId);
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stSoundProcedureStopRequest(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    int s32_TypeId;
    enum tdeProcedureId_ e_ProcedureId;

    e_ProcedureId = (p_stTree - 1)->uDummy.uId.eProcedureId;

    switch (e_ProcedureId)
    {
    case eProc_SND_StopMenuSnd:
        s32_TypeId = g_lSoundObjectTypeMenu;
        break;
    case eProc_SND_StopSound:
        s32_TypeId = g_lSoundObjectTypeAnim;
        break;
    case eProc_SND_StopMusic:
        s32_TypeId = g_lSoundObjectTypeMusic;
        break;
    case eProc_SND_StopAmbiance:
        s32_TypeId = g_lSoundObjectTypeAmbiance;
        break;
    case eProc_SND_StopVoice:
        s32_TypeId = g_lSoundObjectTypeVoice;
        break;
    case eProc_SND_StopAllRequests:
        s32_TypeId = -2;
        break;
    default:
        s32_TypeId = -1;
    }

    SND_fn_vKillAllObjectTypeSound(s32_TypeId);

    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stSoundProcedurePause(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    int s32_TypeId;
    struct tdstGetSetParam_ st_Param;
    enum tdeProcedureId_ e_ProcedureId;

    e_ProcedureId = (p_stTree - 1)->uDummy.uId.eProcedureId;

    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &st_Param);

    switch (e_ProcedureId)
    {
    case eProc_SND_PauseSound:
        s32_TypeId = g_lSoundObjectTypeAnim;
        break;
    case eProc_SND_PauseVoice:
        s32_TypeId = g_lSoundObjectTypeVoice;
        break;
    case eProc_SND_PauseMusic:
        s32_TypeId = g_lSoundObjectTypeMusic;
        break;
    case eProc_SND_PauseAmbiance:
        s32_TypeId = g_lSoundObjectTypeAmbiance;
        break;
    case eProc_SND_PauseMenuSound:
        s32_TypeId = g_lSoundObjectTypeMenu;
        break;
    case eProc_SND_PauseAllRequests:
        s32_TypeId = -2;
        break;
    default:
        s32_TypeId = -1;
    }

    if (s32_TypeId == -2) { SND_fn_vPauseSound(); return p_stTree; }
    SND_fn_vPauseAllObjectTypeSound(s32_TypeId);
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stSoundProcedureResume(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    int s32_TypeId;
    struct tdstGetSetParam_ st_Param;
    enum tdeProcedureId_ e_ProcedureId;

    e_ProcedureId = (p_stTree - 1)->uDummy.uId.eProcedureId;

    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &st_Param);

    switch (e_ProcedureId)
    {
    case eProc_SND_ResumeSound:
        s32_TypeId = g_lSoundObjectTypeAnim;
        break;
    case eProc_SND_ResumeVoice:
        s32_TypeId = g_lSoundObjectTypeVoice;
        break;
    case eProc_SND_ResumeMusic:
        s32_TypeId = g_lSoundObjectTypeMusic;
        break;
    case eProc_SND_ResumeAmbiance:
        s32_TypeId = g_lSoundObjectTypeAmbiance;
        break;
    case eProc_SND_ResumeMenuSound:
        s32_TypeId = g_lSoundObjectTypeMenu;
        break;
    case eProc_SND_ResumeAllRequests:
        s32_TypeId = -2;
        break;
    default:
        s32_TypeId = -1;
    }

    if (s32_TypeId == -2) { SND_fn_vResumeSound(); return p_stTree; }
    SND_fn_vResumeAllObjectTypeSound(s32_TypeId);
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stSoundProcedureChangeVolume(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    int s32_LineId;
    int s32_Volume;
    struct HIE_tdstSuperObject_* h_UltraAbleObject;
    struct tdstGetSetParam_ st_Param;
    enum tdeProcedureId_ e_ProcedureId;

    e_ProcedureId = (p_stTree - 1)->uDummy.uId.eProcedureId;

    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(e_ProcedureId), p_SuperObjPerso, &h_UltraAbleObject);
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &st_Param);
    s32_Volume = st_Param.uDummy.uParam.lValue;

    switch (e_ProcedureId)
    {
    case eProc_SND_ChangeVolumeSound:
        s32_LineId = g_lSoundVolumeLineSound;
        break;
    case eProc_SND_ChangeVolumeVoice:
        s32_LineId = g_lSoundVolumeLineVoices;
        break;
    case eProc_SND_ChangeVolumeMusic:
        s32_LineId = g_lSoundVolumeLineMusic;
        break;
    case eProc_SND_ChangeVolumeAmbiance:
        s32_LineId = g_lSoundVolumeLineAmbiance;
        break;
    case eProc_SND_ChangeVolumeMenuSnd:
        s32_LineId = g_lSoundVolumeLineMenu;
        break;
    default:
        s32_LineId = -1;
    }

    SND_fn_vSetVolumeLineSound(s32_LineId, s32_Volume);
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stSoundProcedureSetVolume(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct tdstGetSetParam_ st_Param;
    int s32_Volume;
    enum tdeProcedureId_ e_ProcedureId;

    e_ProcedureId = (p_stTree - 1)->uDummy.uId.eProcedureId;

    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &st_Param);
    s32_Volume = st_Param.uDummy.uParam.lValue;

    switch (e_ProcedureId)
    {
    case eProc_SND_SetVolumeSound:
        GAM_fn_vSetVolumeSound(s32_Volume);
        break;
    case eProc_SND_SetVolumeVoice:
        GAM_fn_vSetVolumeVoice(s32_Volume);
        break;
    case eProc_SND_SetVolumeMusic:
        GAM_fn_vSetVolumeMusic(s32_Volume);
        break;
    case eProc_SND_SetVolumeAmbiance:
        GAM_fn_vSetVolumeAmbiance(s32_Volume);
        break;
    case eProc_SND_SetVolumeMenuSnd:
        GAM_fn_vSetVolumeMenu(s32_Volume);
        break;
    default:
        fn_vOnAIErm_M_UpdateLastError(39, 0);
    }

    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stSetDopplerEffect(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct tdstGetSetParam_ st_Param;

    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &st_Param);

    SND_fn_vSetDopplerFactorSound((long)(st_Param.uDummy.uParam.xValue * 65536.0f));
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stSetInStereoMode(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct tdstGetSetParam_ stParam;

    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    SND_fn_vSetStereoSound(stParam.uDummy.uParam.ucValue);
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stSetPrevMusicFadeOut(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct tdstGetSetParam_ stParam;

    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    SND_fn_vSetMusicFadeOut((double)stParam.uDummy.uParam.xValue);
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stLipsChannelControl(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    enum tdeProcedureId_ e_ProcedureId = (p_stTree - 1)->uDummy.uId.eProcedureId;
    struct tdstGetSetParam_ stParam1 = {0};
    struct HIE_tdstSuperObject_* h_UltraAbleObject;

    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(e_ProcedureId), p_SuperObjPerso, &h_UltraAbleObject);

    switch (e_ProcedureId)
    {
    case eProc_SND_StopLipsChannel:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam1);
        fn_vLooseControlOfLipChannel(h_UltraAbleObject->hLinkedObject.p_stCharacter, stParam1.uDummy.uParam.uwValue);
        break;
    case eProc_SND_StopLipsChannelAuto:
        if (h_UltraAbleObject->hLinkedObject.p_stCharacter->h_3dData->h_Family->ulLipsChannel != (unsigned int)-1)
        {
            fn_vLooseControlOfLipChannel(h_UltraAbleObject->hLinkedObject.p_stCharacter,
                                         (unsigned short)h_UltraAbleObject->hLinkedObject.p_stCharacter->h_3dData->h_Family->ulLipsChannel);
        }
        break;
    default:
        fn_vOnAIErm_M_UpdateLastError(39, 0);
        break;
    }

    return p_stTree;
}
