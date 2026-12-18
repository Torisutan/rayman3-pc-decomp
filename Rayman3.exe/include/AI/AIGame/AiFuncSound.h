#ifndef __AI_AIGAME_AIFUNCSOUND_H__
#define __AI_AIGAME_AIFUNCSOUND_H__

#include "GAM/GameMenu2D/SoundMenu2D.h"

struct HIE_tdstSuperObject_;
struct tdstGetSetParam_;
struct tdstNodeInterpret_;

int __stdcall SND_fn_bIsSoundPlaying(union _SND_tduRefEvt u_RefEvt);
int __stdcall SND_fn_s32GetSoundHandleState(int s32_ObjectId, int s32_TypeId, int s32_HandleId);
int SND_fn_s32GetVolumeLineSound(int s32_LineId);
struct tdstNodeInterpret_* fn_p_stIsSoundPlaying(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue);
struct tdstNodeInterpret_* fn_p_stMusicMarkerSlotControlFunction(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue);
struct tdstNodeInterpret_* fn_p_stOptionGetHandle(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue);
struct tdstNodeInterpret_* fn_p_stOptionGetHandleState(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue);
struct tdstNodeInterpret_* fn_p_stOptionGetTypeVolume(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue);

#endif
