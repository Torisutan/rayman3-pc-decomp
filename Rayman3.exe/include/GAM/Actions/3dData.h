#ifndef __GAM_ACTIONS_3DDATA_H__
#define __GAM_ACTIONS_3DDATA_H__

#include "GAM/Objinit.h"

struct CINE_tdstCine_;
struct HIE_tdstSuperObject_;
struct MAT_tdstTransformation_;
struct tdst3dData_;
struct tdstAnim3d_;
struct tdstBrain_;
struct tdstCineinfo_;
struct tdstCollSet_;
struct tdstDynam_;
struct tdstMSLight_;
struct tdstMSSound_;
struct tdstMSWay_;
struct tdstMicro_;
struct tdstSectInfo_;
struct tdstStandardGame_;

struct LST2_tdstAnchorTotdxHandleToSubAnimInUseDyn {
    struct tdstSubAnimInUse_* hFirstElementDyn;
    struct tdstSubAnimInUse_* hLastElementDyn;
    int lNumberOfElementsDyn;
};

struct tdstEngineObject_ {
    struct tdst3dData_* h_3dData;
    struct tdstStandardGame_* h_StandardGame;
    struct tdstDynam_* h_Dynam;
    struct tdstBrain_* h_Brain;
    struct tdstCineinfo_* h_Cineinfo;
    struct tdstCollSet_* h_CollSet;
    struct tdstMSWay_* h_MSWay;
    struct tdstMSLight_* h_MSLight;
    struct tdstSectInfo_* h_SectInfo;
    struct tdstMicro_* h_Micro;
    struct tdstMSSound_* h_MSSound;
};

struct tdstSubAnimInUse_ {
    struct tdstSubAnimInUse_* hNextBrotherDyn;
    struct tdstSubAnimInUse_* hPrevBrotherDyn;
    struct LST2_tdstAnchorTotdxHandleToSubAnimInUseDyn* hFatherDyn;
    struct tdstSubAnim_* p_stTheSubAnim;
    unsigned char* d_ucEventActivation;
    unsigned int ulStartFrame;
    unsigned int ulCustombit;
    unsigned int ulLoop;
    float xFrameNumber;
    unsigned char ucNextEvent;
    unsigned char bStop;
    unsigned char bMerge;
};

struct tdstSubAnim_ {
    struct tdstSubAnim_* hNextBrotherSLk;
    struct tdstAnim3d_* p_stSubAnim;
};

extern float g_fGlobalAccelerationFactorForAnims;

unsigned char CINE_fn_bIsCinePlaying(struct CINE_tdstCine_* hCine);
unsigned char fn_b3dDataCanComputeBrain(struct HIE_tdstSuperObject_* _hCharacter);
int fn_b3dDataGetUserEventFlag(struct tdst3dData_* h_3dData, unsigned char _ucFlagIndex, struct MAT_tdstTransformation_* _p_stPosition);
int fn_bSubAnimRunning(struct HIE_tdstSuperObject_* _hCharacter);
int fn_bTestCustomBitSubAnim(struct HIE_tdstSuperObject_* _hCharacter, unsigned int ulNumberOfSubAnim, unsigned int ulBitNumber);
int fn_bTestSubAnim(struct HIE_tdstSuperObject_* _hCharacter, unsigned int ulNumberOfSubAnim);
int fn_bTestSubAnimNearEnd(struct HIE_tdstSuperObject_* _hCharacter, unsigned int ulNumberOfSubAnim);
struct tdst3dData_* fn_h_3dDataRealAlloc(void);
unsigned int fn_ul3dDataSizeOf(void);
void fn_v3dDataCopyClone(struct tdstEngineObject_* _p_stObjectDest, struct tdstEngineObject_* _p_stObjectSrc);
void fn_v3dDataDesinit(struct tdstEngineObject_* p_stObject, enum tdeObjectTreeInit_ eObjectInit);
void fn_v3dDataFactorFrameRate(struct tdst3dData_* _h3dData, unsigned int _ulFactor100);
void fn_v3dDataFree(struct tdstEngineObject_* p_stObject);
void fn_v3dDataInit(struct tdstEngineObject_* p_stObject, enum tdeObjectTreeInit_ eObjectInit);
void fn_v3dDataInitValueSAI(struct tdst3dData_* h_3dData);
void fn_v3dDataSetBrainComputationFrequency(struct tdst3dData_* h_3dData, unsigned char _ucFrequency);
void fn_v3dDataSetFrameRate(struct tdst3dData_* h_3dData, unsigned char ucFrameRate);
void fn_v3dDataSetGlobalAccelerationFactor(float fFactor);
void fn_v3dDataSetLightComputationFrequency(struct tdst3dData_* h_3dData, unsigned char _ucFrequency);
void fn_v3dDataSetUserEventFlag(struct tdst3dData_* h_3dData, unsigned char _ucFlagIndex, int _bSet, struct MAT_tdstTransformation_* _p_stPosition);
void fn_v3dDataUpdateBrainCounter(struct HIE_tdstSuperObject_* _hCharacter);
void fn_vAddSubAnimation(struct HIE_tdstSuperObject_* _hCharacter, unsigned int ulNumberOfSubAnim, unsigned char bStop, unsigned int ulLoop, unsigned char bMerge, float xFrame);
void fn_vAllocArrayOfElts3d(struct tdst3dData_* h_3dData, unsigned short _wNumberOfElts3d);
void fn_vFreeArrayOfElts3d(struct tdst3dData_* h_3dData);
void fn_vRemoveAllSubAnimations(struct HIE_tdstSuperObject_* _hCharacter);
void fn_vRemoveSubAnimation(struct HIE_tdstSuperObject_* _hCharacter, unsigned int ulNumberOfSubAnim);
void fn_vSetCustombitSubAnim(struct HIE_tdstSuperObject_* _hCharacter, unsigned int ulNumberOfSubAnim, unsigned int ulBitNumber, int bValue);
void fn_vStopSubAnimationAtEnd(struct HIE_tdstSuperObject_* _hCharacter, unsigned int ulNumberOfSubAnim);

#endif
