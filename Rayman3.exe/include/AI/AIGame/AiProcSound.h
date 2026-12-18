#ifndef __AI_AIGAME_AIPROCSOUND_H__
#define __AI_AIGAME_AIPROCSOUND_H__

#include "GAM/GameMenu2D/SoundMenu2D.h"

struct HIE_tdstSuperObject_;
struct _RollOffParam;
union _SND_tduRefEvt;
struct tdstNodeInterpret_;

struct stMusicMarkerSlot {
    char szName[32];
    int szBuffer;
    int iBufferSize;
};

extern int g_lSoundObjectTypeVoice;
extern int g_lSoundObjectTypeAmbiance;
extern int g_lSoundObjectTypeMenu;
extern unsigned char g_bUseMarkersForNextRequest;

struct stMusicMarkerSlot* SND_fn_p_stGetMusicMarkerSlots(void);
int __stdcall SND_fn_bGetLastTheme(union _SND_tduRefEvt* p_RefEvt);
int __stdcall SND_fn_bRemoveSemaphoreSound(int s32_SemaphoreId);
void SND_fn_p_stPS2SetReverbOn(int s32_Channels, int s32_On);
struct _SND_tdstBlockEvent* SND_fn_pstGetLastEventForObjectTypeSound(int s32_TypeId);
int __stdcall SND_fn_s32AddSemaphoreSound(int s32_SemaphoreId, int s32_SemaphoreSize);
int __stdcall SND_fn_s32SendRequestJingle(int s32_ObjectId, int s32_ChannelId, int s32_TypeId, union _SND_tduRefEvt u_RefEvt, int s32_Prio, void (*pfn_Proc)(int), int s32_VolumeLine);
int __stdcall SND_fn_s32SendRequestSemaphoreSound(int s32_SemaphoreId, int s32_ObjectId, int s32_ChannelId, int s32_TypeId, union _SND_tduRefEvt u_RefEvt, int s32_Prio, void (*pfn_Proc)(int));
void SND_fn_vChangeVolumeSound(int s32_Handle, int s32_Volume, int s32_TypeId, int s32_ObjectId);
void SND_fn_vPauseAllObjectTypeSound(int s32_TypeId);
void SND_fn_vResumeAllObjectTypeSound(int s32_TypeId);
void __stdcall SND_fn_vSaveLastTheme(void);
void __stdcall SND_fn_vSetDefaultRollOff(struct _RollOffParam* pst_RollOff);
void SND_fn_vSetDopplerFactorSound(long lFactor);
void SND_fn_vSetMusicFadeOut(float xFadeOut);
struct tdstNodeInterpret_* fn_p_stLipsChannelControl(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stMusicMarkerSlotControlProcedure(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stSaveCurrentSoundRequest(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stSetDopplerEffect(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stSetInStereoMode(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stSetPrevMusicFadeOut(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stSetRollOffDistances(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stSoundProcedure(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stSoundProcedureChangeVolume(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stSoundProcedureChangeVolumeId(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stSoundProcedurePS2ChangeReverb(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stSoundProcedurePS2SetReverbOn(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stSoundProcedurePause(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stSoundProcedureResume(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stSoundProcedureSendRequest(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stSoundProcedureSetVolume(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stSoundProcedureStopRequest(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);

#endif
