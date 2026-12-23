#ifndef __SND_SOUND3D_H__
#define __SND_SOUND3D_H__

struct HIE_tdstSuperObject_;

int SND_fn_bGetStereoSound(void);
struct _SND_tdstBlockEvent* SND_fn_pstGetLastEventForObjectTypeSound(int s32_TypeId);
void SND_fn_vChangeVolumeSound(int s32_Handle, int s32_Volume, int s32_TypeId, int s32_ObjectId);
void SND_fn_vKillAllObjectTypeSound(int s32_TypeId);
void SND_fn_vPauseSound(void);
void SND_fn_vResumeSound(void);
void SND_fn_vSetDopplerFactorSound(long lFactor);
void SND_fn_vSetVolumeLineSound(int s32_LineId, int s32_VolValue);
int SND_fn_lCreateMicroSound(void);
void SND_fn_vDestroyMicroSound(int s32_MicroId);
void SND_fn_vSetRetMicroSound(struct _tdstAllRetMicroSound* pst_IMicro);
void __stdcall SND_fn_vKillAllObjectSound(void);
void SND_fn_vSetStereoSound(int iStereo);
extern void SND_fn_vKillObjectSound2(struct HIE_tdstSuperObject_* p_stSuperObject, int s32_TypeId);
void SND_fn_vSynchroSound(void);
int SND_fn_lAddObjectTypeSound2(struct _tdstAllRetObjectSound* pst_IActor, int s32_LineId);

#endif
