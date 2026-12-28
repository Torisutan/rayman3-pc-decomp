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
#include "SND.h"
#include "SND/Inc/sndspace.h"

unsigned char g_bUseMarkersForNextRequest = 0;

#define SND_fn_p_stPS2ChangeReverb(_lChannels, _lMode, _lVol, _lDelay, _lFeedBack)

struct tdstNodeInterpret_* fn_p_stSoundProcedureSendRequest(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    enum tdeProcedureId_ e_ProcedureId = M_eProcedureIdInterpret(p_stTree - 1);
    struct tdstGetSetParam_ st_Param;
    struct HIE_tdstSuperObject_* h_UltraAbleObject;
    int s32_SemaphoreId;
    int s32_ObjectId;
    int s32_ChannelId;
    struct tdstFamilyList_* h_Family;
    struct tdstGetSetParam_ stParam1 = {0};
    int s32_TypeId;
    union _SND_tduRefEvt u_RefEvt;

    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(e_ProcedureId), p_SuperObjPerso, &h_UltraAbleObject);

    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &st_Param);
    s32_SemaphoreId = -3;
    s32_ObjectId = -1;
    s32_ChannelId = -1;
    g_bUseMarkersForNextRequest = 0;
    u_RefEvt.pstPtr = st_Param.uDummy.uParam.pSoundEvent;

    switch (e_ProcedureId)
    {
    case eProc_SND_SendSoundRequestSemaphore:
    case eProc_SND_SendVoiceRequestSemaphore:
    case eProc_SND_SendMusicRequestSemaphore:
    case eProc_SND_SendAmbianceRequestSemaphore:
    case eProc_SND_SendMenuSndRequestSemaphore:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &st_Param);
        s32_SemaphoreId = st_Param.uDummy.uParam.lValue;
        break;
    }

    switch (e_ProcedureId)
    {
    case eProc_SND_SendSoundRequestSemaphore:
    case eProc_SND_SendSoundRequest:
        s32_ObjectId = (int)h_UltraAbleObject;
        s32_TypeId = g_lSoundObjectTypeAnim;
        break;
    case eProc_SND_SendVoiceRequestSemaphore:
    case eProc_SND_SendVoiceRequest:
        s32_ObjectId = (int)h_UltraAbleObject;
        s32_TypeId = g_lSoundObjectTypeVoice;
        break;
    case eProc_SND_SendMusicRequestWithMarkers:
        g_bUseMarkersForNextRequest = 2;
    case eProc_SND_SendMusicRequestSemaphore:
    case eProc_SND_SendMusicRequest:
        s32_TypeId = g_lSoundObjectTypeMusic;
        break;
    case eProc_SND_SendAmbianceRequestSemaphore:
    case eProc_SND_SendAmbianceRequest:
    case eProc_SND_SendJingleRequest:
        s32_TypeId = g_lSoundObjectTypeAmbiance;
        break;
    case eProc_SND_SendMenuSndRequestSemaphore:
    case eProc_SND_SendMenuSndRequest:
        s32_TypeId = g_lSoundObjectTypeMenu;
        break;
    case eProc_SND_SendVoiceRequestWithLipsChannelSemaphore:
    case eProc_SND_SendVoiceRequestWithLipsChannel:
        s32_TypeId = g_lSoundObjectTypeVoice;
        g_bUseMarkersForNextRequest = 1;
        s32_ObjectId = (int)h_UltraAbleObject;
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam1);
        s32_ChannelId = stParam1.uDummy.uParam.lValue;
        fn_vTakeControlOfLipChannel(h_UltraAbleObject->hLinkedObject.p_stCharacter, s32_ChannelId);
        s32_ChannelId = (int)fn_hGetChannelSuperObject(M_GetMSHandle(h_UltraAbleObject, 3dData), (unsigned short)s32_ChannelId);
        if (s32_ChannelId == 0)
            s32_ChannelId = -1;
        SND_fn_vResetLastMarker();
        break;
    case eProc_SND_SendVoiceRequestWithLipsAuto:
        s32_ObjectId = (int)h_UltraAbleObject;
        s32_TypeId = g_lSoundObjectTypeVoice;
        h_Family = M_GetMSHandle(h_UltraAbleObject, 3dData)->h_Family;
        g_bUseMarkersForNextRequest = 1;
        if (h_Family->ulLipsChannel != -1)
        {
            fn_vTakeControlOfLipChannel(h_UltraAbleObject->hLinkedObject.p_stCharacter, h_Family->ulLipsChannel);
            s32_ChannelId = (int)fn_hGetChannelSuperObject(M_GetMSHandle(h_UltraAbleObject, 3dData), (unsigned short)h_Family->ulLipsChannel);
            if (s32_ChannelId == 0)
                s32_ChannelId = -1;
        }
        SND_fn_vResetLastMarker();
        break;
    default:
        s32_TypeId = -1;
        break;
    }

    if (e_ProcedureId == eProc_SND_SendJingleRequest)
        SND_fn_s32SendRequestJingle(s32_ObjectId, s32_ChannelId, s32_TypeId, u_RefEvt, 0, 0, g_lSoundVolumeLineMusic);
    else
        SND_fn_s32SendRequestSemaphoreSound(s32_SemaphoreId, s32_ObjectId, s32_ChannelId, s32_TypeId, u_RefEvt, 0, 0);
    g_bUseMarkersForNextRequest = 0;
    return p_stTree;
}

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

struct tdstNodeInterpret_* fn_p_stSoundProcedure(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct HIE_tdstSuperObject_* h_MechaCharacter;
    struct tdstEngineObject_* pst_Object;
    int s32_SemaphoreId;
    char* pch_BankName;
    struct HIE_tdstSuperObject_* h_UltraAbleObject;
    union _SND_tduRefEvt u_RefEvtSaved;
    struct tdstGetSetParam_ st_Param;
    enum tdeProcedureId_ e_ProcedureId;

    e_ProcedureId = (p_stTree - 1)->uDummy.uId.eProcedureId;
    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(e_ProcedureId), p_SuperObjPerso, &h_UltraAbleObject);

    switch (e_ProcedureId)
    {
    case eProc_SND_KillSemaphore:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &st_Param);
        SND_fn_bRemoveSemaphoreSound(st_Param.uDummy.uParam.lValue);
        break;
    case eProc_SND_SaveCurrentTheme:
        SND_fn_vSaveLastTheme();
        break;
    case eProc_SND_RestoreLastTheme:
        if (SND_fn_bGetLastTheme(&u_RefEvtSaved) == 1)
        {
            SND_fn_s32SendRequestSound(-1, -1, g_lSoundObjectTypeMusic, u_RefEvtSaved, 0, NULL);
        }
        break;
    case eProc_SND_LoadBank:
    case eProc_SND_UnloadBank:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &st_Param);
        pch_BankName = FON_fn_szGetTextPointerForHandle(st_Param.uDummy.uParam.lValue);
        if (e_ProcedureId == eProc_SND_LoadBank)
            SND_fn_bLoadBank(pch_BankName);
        if (e_ProcedureId == eProc_SND_UnloadBank)
            SND_fn_bUnloadBank(pch_BankName);
        break;
    case eProc_SND_SetSemaphoreCapacity:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &st_Param);
        s32_SemaphoreId = st_Param.uDummy.uParam.lValue;
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &st_Param);
        SND_fn_s32AddSemaphoreSound(s32_SemaphoreId, st_Param.uDummy.uParam.lValue);
        break;
    case eProc_SND_SetMicroActivation:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &st_Param);
        pst_Object = h_UltraAbleObject->hLinkedObject.p_stCharacter;
        fn_vMicroSetActivationFlag(pst_Object, pst_Object->h_Micro, st_Param.uDummy.uParam.ucValue);
        break;
    case eProc_SND_SetMechaSoundCharacter:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &st_Param);
        h_MechaCharacter = fn_h_StandardGameGetSuperObject(st_Param.uDummy.uParam.p_stEngObjValue->h_StandardGame);
        pst_Object = h_UltraAbleObject->hLinkedObject.p_stCharacter;
        if (pst_Object->h_MSSound != NULL)
            fn_vMSSoundSetMechaCharacter(pst_Object->h_MSSound, h_MechaCharacter);
        break;
    default:
        fn_vOnAIErm_M_UpdateLastError(40, 0);
        break;
    }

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

struct tdstNodeInterpret_* fn_p_stSetRollOffDistances(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct tdstMSSound_* h_MSSound;
    struct _RollOffParam st_RollOff;
    struct tdstGetSetParam_ stParam;
    enum tdeProcedureId_ eProcedureId;
    float xSatur;
    float xBackGround;

    eProcedureId = (p_stTree - 1)->uDummy.uId.eProcedureId;

    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    xSatur = (stParam.eType == 8) ? stParam.uDummy.uParam.xValue : (float)stParam.uDummy.uParam.lValue;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    xBackGround = (stParam.eType == 8) ? stParam.uDummy.uParam.xValue : (float)stParam.uDummy.uParam.lValue;

    st_RollOff.rDistSatur = (int)(65536.0f * xSatur);
    st_RollOff.rDistBackGround = (int)(65536.0f * xBackGround);

    switch (eProcedureId)
    {
    case eProc_SND_SetRollOffDistances:
        {
            struct HIE_tdstSuperObject_* h_UltraAbleObject;

            fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId), p_SuperObjPerso, &h_UltraAbleObject);
            h_MSSound = h_UltraAbleObject->hLinkedObject.p_stCharacter->h_MSSound;
            if (h_MSSound != NULL)
            {
                fn_vMSSoundSetSaturationDistance(h_MSSound, st_RollOff.rDistSatur);
                fn_vMSSoundSetBackGroundDistance(h_MSSound, st_RollOff.rDistBackGround);
            }
        }
        break;
    case eProc_SND_SetDefaultRollOffDistances:
        SND_fn_vSetDefaultRollOff(&st_RollOff);
        break;
    default:
        fn_vOnAIErm_M_UpdateLastError(39, 0);
        break;
    }

    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stSaveCurrentSoundRequest(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    union _SND_tduRefEvt u_RefEvt;
    struct _SND_tdstBlockEvent* pst_BlockEvent;
    enum tdeProcedureId_ eProcedureId;
    int s32_Index;
    struct tdstGetSetParam_ stParam;

    eProcedureId = (p_stTree - 1)->uDummy.uId.eProcedureId;

    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    s32_Index = stParam.uDummy.uParam.lValue;

    switch (eProcedureId)
    {
    case eProc_SND_SaveSoundEventInSlotMemory:
        pst_BlockEvent = SND_fn_pstGetLastEventForObjectTypeSound(g_lSoundObjectTypeMusic);
        GAM_fn_vSaveBlockEventSlotMemory(pst_BlockEvent, s32_Index);
        break;
    case eProc_SND_RestoreSoundEventInSlotMemory:
        u_RefEvt.pstPtr = GAM_p_stGetBlockEventSlotMemory(s32_Index);
        SND_fn_s32SendRequestSemaphoreSound(-3, -1, -1, g_lSoundObjectTypeMusic, u_RefEvt, 0, 0);
        break;
    default:
        fn_vOnAIErm_M_UpdateLastError(40, 0);
        break;
    }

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

struct tdstNodeInterpret_* fn_p_stMusicMarkerSlotControlProcedure(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct stMusicMarkerSlot* p_stMarkerSlots;
    int s32_Index;
    struct tdstGetSetParam_ stParam;
    enum tdeProcedureId_ eProcedureId;

    eProcedureId = (p_stTree - 1)->uDummy.uId.eProcedureId;

    switch (eProcedureId)
    {
    case eProc_SND_ResetMusicMarkerSlot:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        s32_Index = stParam.uDummy.uParam.lValue - 1;

        if (s32_Index < SND_fn_iGetNbMusicMarkerSlots() && s32_Index >= 0)
        {
            p_stMarkerSlots = SND_fn_p_stGetMusicMarkerSlots();
            strcpy((char*)p_stMarkerSlots[s32_Index].szBuffer, "");
        }
        break;
    default:
        fn_vOnAIErm_M_UpdateLastError(40, 0);
        break;
    }

    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stSoundProcedurePS2ChangeReverb(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    enum tdeProcedureId_ eProcedureId;
    struct tdstGetSetParam_ stParam;
    int s32_Channels;
    int s32_Mode;
    int s32_Vol;
    int s32_Delay;
    int s32_FeedBack;

    eProcedureId = (p_stTree - 1)->uDummy.uId.eProcedureId;

    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    s32_Channels = stParam.uDummy.uParam.lValue;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    s32_Mode = stParam.uDummy.uParam.lValue;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    s32_Vol = stParam.uDummy.uParam.lValue;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    s32_Delay = stParam.uDummy.uParam.lValue;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    s32_FeedBack = stParam.uDummy.uParam.lValue;

    switch (eProcedureId)
    {
    case eProc_SND_PS2ChangeReverb:
        SND_fn_p_stPS2ChangeReverb(s32_Channels, s32_Mode, s32_Vol, s32_Delay, s32_FeedBack);
        break;
    default:
        fn_vOnAIErm_M_UpdateLastError(40, 0);
        break;
    }

    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stSoundProcedurePS2SetReverbOn(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    enum tdeProcedureId_ eProcedureId;
    struct tdstGetSetParam_ stParam;
    int s32_Channels;
    int s32_On;

    eProcedureId = (p_stTree - 1)->uDummy.uId.eProcedureId;

    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    s32_Channels = stParam.uDummy.uParam.lValue;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    s32_On = stParam.uDummy.uParam.lValue;

    switch (eProcedureId)
    {
    case eProc_SND_PS2SetReverbOn:
        break;
    default:
        fn_vOnAIErm_M_UpdateLastError(40, 0);
        break;
    }

    return p_stTree;
}
