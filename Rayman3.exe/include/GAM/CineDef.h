#ifndef __GAM_CINEDEF_H__
#define __GAM_CINEDEF_H__

#include "GAM/Actions/3dData.h"

struct CINE_tdstChannelLink_;
struct HIE_tdstSuperObject_;
struct MAT_tdstTransformation_;
struct tdstComport_;
struct tdstEngineObject_;
struct tdstState_;
struct tdstSubAnimInUse_;

struct LST2_tdstAnchorToCINE_tdxHandleToChannelLinkDyn {
    struct CINE_tdstChannelLink_* hFirstElementDyn;
    struct CINE_tdstChannelLink_* hLastElementDyn;
    int lNumberOfElementsDyn;
};

struct CINE_tdstCineActor_ {
    struct tdstSubAnim_ stSubAnim;
    struct tdstSubAnimInUse_* hSubAnimInUse;
    char szAnimation[255];
    struct tdstEngineObject_* p_stActor;
    struct tdstState_* p_stStateAfterCine;
    struct tdstState_* p_stStateDuringCine;
    struct tdstState_* p_stTmpStateForActor;
    unsigned char bSkipIA;
    unsigned char bSkipMeca;
    unsigned char bPreviousIAState;
    unsigned char bPreviousMecaState;
    unsigned char ucRepeatAnimation;
    signed char scSpeedAnim;
    unsigned char bMoveActorAtTheBegin;
    struct HIE_tdstSuperObject_* hSPORef;
    unsigned char bMoveActorAtTheEnd;
    unsigned short usChannel;
    unsigned char bPlayingAnim;
    unsigned char bIsASubAnim;
    unsigned char bChangeComportBegin;
    struct tdstComport_* p_stIntelBegin;
    unsigned char bChangeReflexBegin;
    struct tdstComport_* p_stReflexBegin;
    unsigned char bChangeComportEnd;
    struct tdstComport_* p_stIntelEnd;
    unsigned char bChangeReflexEnd;
    struct tdstComport_* p_stReflexEnd;
    unsigned char bUseSoundRequestBegin;
    unsigned char bUseVoiceRequestBegin;
    unsigned char bUseMusicRequestBegin;
    unsigned char bUseAmbianceRequestBegin;
    struct _SND_tdstBlockEvent* pSoundRequestBegin;
    struct _SND_tdstBlockEvent* pVoiceRequestBegin;
    struct _SND_tdstBlockEvent* pMusicRequestBegin;
    struct _SND_tdstBlockEvent* pAmbianceRequestBegin;
    unsigned char bUseSoundRequestEnd;
    unsigned char bUseVoiceRequestEnd;
    unsigned char bUseMusicRequestEnd;
    unsigned char bUseAmbianceRequestEnd;
    struct _SND_tdstBlockEvent* pSoundRequestEnd;
    struct _SND_tdstBlockEvent* pVoiceRequestEnd;
    struct _SND_tdstBlockEvent* pMusicRequestEnd;
    struct _SND_tdstBlockEvent* pAmbianceRequestEnd;
    struct CINE_tdstCine_* pCine;
    struct LST2_tdstAnchorToCINE_tdxHandleToChannelLinkDyn hChannelLink;
    struct CINE_tdstCineActor_* hNextBrotherDyn;
    struct CINE_tdstCineActor_* hPrevBrotherDyn;
    struct LST2_tdstAnchorToCINE_tdxHandleToCineActorDyn* hFatherDyn;
};

struct LST2_tdstAnchorToCINE_tdxHandleToCineActorDyn {
    struct CINE_tdstCineActor_* hFirstElementDyn;
    struct CINE_tdstCineActor_* hLastElementDyn;
    int lNumberOfElementsDyn;
};

struct CINE_tdstCine_ {
    struct LST2_tdstAnchorToCINE_tdxHandleToCineActorDyn hActorList;
    struct CINE_tdstCine_* hNextBrotherDyn;
    struct CINE_tdstCine_* hPrevBrotherDyn;
    struct LST2_tdstAnchorToCINE_tdxHandleToCineDyn* hFatherDyn;
    unsigned char bPlaying;
    int lGenerateEvent;
    char szName[255];
};

struct LST2_tdstAnchorToCINE_tdxHandleToCineDyn {
    struct CINE_tdstCine_* hFirstElementDyn;
    struct CINE_tdstCine_* hLastElementDyn;
    int lNumberOfElementsDyn;
};

struct tdstDemoCompressedTransform_ {
    unsigned short uwType;
    short a_sCoef[20];
};

void CINE_CheckEndCineActor(struct CINE_tdstCineActor_* hCineActor);
void CINE_SendRequestsBeginSounds(struct CINE_tdstCineActor_* hElement);
void CINE_SendRequestsEndSounds(struct CINE_tdstCineActor_* hElement);
struct CINE_tdstCine_* CINE_fn_hGetCineAtIndex(int iPos);
struct CINE_tdstCine_* CINE_fn_pFindCine(char* szName);
void CINE_fn_pResetCineList(void);
void SND_fn_vSetPan(int b_pan);
float fn_fUncompressNumber(short n);
void fn_vDecompressTransform(struct MAT_tdstTransformation_* hTransform, struct tdstDemoCompressedTransform_* _p_stCompressedTransform);
void fn_vLaunchEngineCinematics(struct CINE_tdstCine_* hCine);
void fn_vStopEngineCinematics(struct CINE_tdstCine_* hCine);

#endif
