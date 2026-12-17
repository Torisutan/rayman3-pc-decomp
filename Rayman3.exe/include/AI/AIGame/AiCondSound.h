#ifndef __AI_AIGAME_AICONDSOUND_H__
#define __AI_AIGAME_AICONDSOUND_H__

struct HIE_tdstSuperObject_;
struct tdstNodeInterpret_;

int SND_fn_bIsTypePlayingSound(int s32_TypeId);
struct tdstNodeInterpret_* fn_p_stIsEventValid(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, int* p_lValue);
struct tdstNodeInterpret_* fn_p_stIsInStereoMode(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, int* p_lValue);
struct tdstNodeInterpret_* fn_p_stIsTypePlaying(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, int* p_lValue);

#endif
