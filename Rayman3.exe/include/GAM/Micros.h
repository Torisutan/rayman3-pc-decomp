#ifndef __GAM_MICROS_H__
#define __GAM_MICROS_H__

#include "GAM/GameMenu2D/SoundMenu2D.h"

struct GEO_tdstGeometricObject_;
struct GLI_tdstLight_;
struct HIE_tdstSuperObject_;
struct IPO_tdstInstanciatedPhysicalObject_;
struct PO_tdstPhysicalObject_;
struct SECT_tdstSector_;
struct _RollOffParam;
struct _stVector;
struct tdstEngineObject_;

struct HIE_tdstModifierObject_ {
    struct GEO_tdstGeometricObject_* p_stGeometricObject;
    int lMulIntensity;
    int lAddIntensity;
};

union HIE_tduLinkedObject_ {
    float xFloat;
    struct HIE_tdstSuperObject_* p_stSuperObject;
    struct GEO_tdstGeometricObject_* p_stGeometricObject;
    struct PO_tdstPhysicalObject_* p_stPhysicalObject;
    struct IPO_tdstInstanciatedPhysicalObject_* p_stInstanciatedPhysicalObject;
    struct SECT_tdstSector_* p_stSector;
    struct tdstEngineObject_* p_stCharacter;
    struct GLI_tdstLight_* p_stLight;
    struct HIE_tdstModifierObject_* p_stModifierObject;
    int p_Void;
};

struct LST2_tdstAnchorToSECT_tdxHandleOfElementLstSoundInteractionOpt {
    struct SECT_tdstListOfSOSectorsInSoundInteraction_* hFirstElementSLk;
    struct SECT_tdstListOfSOSectorsInSoundInteraction_* hLastElementSLk;
    int lNumberOfElementsSLk;
};

struct SECT_tdstListOfSOSectorsInSoundInteraction_ {
    struct SECT_tdstListOfSOSectorsInSoundInteraction_* hNextBrotherSLk;
    struct HIE_tdstSuperObject_* hPointerOfSectorSO;
    int lVolume;
};

extern int g_lSoundObjectTypeMusic;
extern int g_lSoundVolumeLineAmbiance;
extern int g_lSoundVolumeLineMenu;
extern int g_lSoundVolumeLineMusic;
extern int g_lSoundVolumeLineSound;
extern int g_lSoundVolumeLineVoices;
extern int ga_pstBlockEventSlotMemory[10];

void SND_fn_vSetVolumeLineSound(int s32_LineId, int s32_VolValue);
int GAM_fn_bInitSoundTypes(void);
void GAM_fn_vSaveBlockEventSlotMemory(struct _SND_tdstBlockEvent* pst_BlockEvent, int s32_Index);
struct _SND_tdstBlockEvent* GAM_p_stGetBlockEventSlotMemory(int s32_Index);
unsigned char MC_fn_ucIsCharacterInMainCharacterList(struct HIE_tdstSuperObject_* hCharacter);
int SND_fn_lAddObjectTypeSound2(struct _tdstAllRetObjectSound* pst_IActor, int s32_LineId);
int __stdcall SND_fn_s32AddVolumeLineSound(void);
void __stdcall SND_fn_vGetDefaultRollOff(struct _RollOffParam* pst_RollOff);
int fn_bObjectPositionNull(int s32_Unused0, int s32_Unused1, struct _stVector* pst_Vector);
int fn_bObjectTypeAmbianceInfo(int s32_ObjectId, int s32_Unused, char* pch_Buffer, int s32_Size);
int fn_bObjectTypeAnimationInfo(int s32_ObjectId, int s32_Unused, char* pch_String, int s32_Size);
int fn_bObjectTypeAnimationLink(int objet, int micro);
int fn_bObjectTypeAnimationLinkBis(int s32_Unused, int s32_ObjectId, int s32_MicroId);
int fn_bObjectTypeAnimationPosition(int s32_ObjectId, int s32_ChannelId, struct _stVector* pst_Vector);
int fn_bObjectTypeAnimationRollOff(int s32_ObjectId, int s32_Unused, struct _RollOffParam* pst_RollOff);
int fn_bObjectTypeAnimationVelocity(int s32_ObjectId, int s32_ChannelId, struct _stVector* pst_Vector);
int fn_bObjectTypeMusicInfo(int s32_ObjectId, int s32_Unused, char* pch_String, int s32_Size);
int fn_bObjectTypeVoiceInfo(int s32_ObjectId, int s32_Unused, char* pch_String, int s32_Size);
int fn_bRetObjectLinkBisNull(int s32_ObjectId, int s32_MicroId, int s32_InfoId);
int fn_bRetObjectLinkNull(int s32_ObjectId, int s32_MicroId);
int fn_bRetObjectRollOffNull(int s32_Unused0, int s32_Unused1, struct _RollOffParam* pst_RollOff);
struct HIE_tdstSuperObject_* fn_hGetSuperObjectActorHandle(int s32_ObjectId);
void fn_s32ObjectTypeAnimationExtraCoef(int s32_ObjectId, union _SND_tduRefEvt u_RefEvt, int* pr_Pitch, int* pr_Pan, int* pr_Vol);
int fn_s32ObjectTypeAnimationSwitch(int s32_ObjectId, int s32_InfoId);
int fn_s32ObjectTypeAnimationVX(int s32_ObjectId);
int fn_s32ObjectTypeAnimationVY(int s32_ObjectId);
int fn_s32ObjectTypeAnimationVZ(int s32_ObjectId);
int fn_s32ObjectTypeAnimationX(int s32_ObjectId);
int fn_s32ObjectTypeAnimationY(int s32_ObjectId);
int fn_s32ObjectTypeAnimationZ(int s32_ObjectId);
int fn_s32RetObjectSwitchNull(int s32_ObjectId, int s32_InfoId);
unsigned char fn_u8RetObjectReverbNull(int s32_ObjectId);
void fn_vRetObjectExtraCoefNull(int s32_Unused, union _SND_tduRefEvt u_Unused, int* pr_Pitch, int* pr_Pan, int* pr_Vol);

#endif
