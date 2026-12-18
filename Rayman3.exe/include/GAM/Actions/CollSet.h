#ifndef __GAM_ACTIONS_COLLSET_H__
#define __GAM_ACTIONS_COLLSET_H__

#include "MTH/MTH3d.h"
#include "GAM/Objinit.h"

struct HIE_tdstSuperObject_;
struct MTH3D_tdstVector_;
struct tdstCsaList_;
struct tdstEngineObject_;
struct tdstZdxList_;
struct tdstZoneSetList_;

struct CAM_tdstCameraConstants_ {
    float xRayCameraSphereToGo1;
    float xRayCameraSphereToGo2;
    float xRayCameraSphereToSee1;
    float xRayCameraSphereToSee2;
    float xBaseAngleComputePosNormal;
    float xBaseAngleComputePosFailure;
    float xAverageForComputePos;
    float xAverageForComputeLinearSpeed;
    float xMinLinearSpeedCamera;
    float xMinLinearSpeedTgtPerso;
    float xMinAngularSpeedTgtPerso;
    float xEpsilonDynTgtAngle;
    float xEpsilonDynTgtFocalAngle;
    float xEpsilonForEqualVectors;
    float xOffsetMinDistPerso;
    float xDistanceForNoCut;
    short xNumRayCameraCanGo;
    short xNumRayCameraCanSee;
    short xTickTestVisibility;
    short xTickFindBetterPos;
    short xTickFindBetterPosIfNoMove;
    short xTickFailureCantSee;
    float xDynSpeed_LinearFactNorm;
    float xDynSpeed_LinearMax;
    float xDynSpeed_LinearMulPerso;
    float xDynSpeed_AngularFactNorm;
    float xDynSpeed_AngularMax;
    float xDynSpeed_AngularMulPerso;
    float xDynSpeed_TargetFactNorm;
    float xDynSpeed_TargetMax;
    float xDynSpeed_TargetMulPerso;
    float xBaseCutAngle;
    float xCutAngleFactorPos;
    float xCutAngleFactorTgt;
    short wFlags;
    short wAlign;
};

struct stColliderInfo_ {
    int a_stColliderActors[2];
    struct MTH3D_tdstVector_ a_stColliderVectors[2];
    float a_xColliderReals[2];
    unsigned char ucColliderType;
    unsigned char ucColliderPriority;
    unsigned char a2_ucUnused[2];
};

struct tdstCollSet_ {
    struct tdstZdxList_* hZddList;
    struct tdstZdxList_* hZdeList;
    struct tdstZdxList_* hZdmList;
    struct tdstZdxList_* hZdrList;
    struct tdstCsaList_* hZddActivationList;
    struct tdstCsaList_* hZdeActivationList;
    struct tdstCsaList_* hZdmActivationList;
    struct tdstCsaList_* hZdrActivationList;
    struct tdstZoneSetList_* hZddCurrentActivation;
    struct tdstZoneSetList_* hZdeCurrentActivation;
    struct tdstZoneSetList_* hZdrCurrentActivation;
    struct tdstZoneSetList_* hZdmCurrentActivation;
    unsigned int ulFBZddPriviligedZones;
    unsigned int ulFBZdePriviligedZones;
    unsigned int ulFBZdmPriviligedZones;
    unsigned int ulFBZdrPriviligedZones;
    unsigned char ucCollComputeFrequency;
    unsigned char ucCharacterPriority;
    unsigned char ucCollisionFlag;
    struct stColliderInfo_ stColliderInfo;
};

extern struct CAM_tdstCameraConstants_ CAM_g_stCopyCameraConstants;

void CAM_fn_vLoadCameraConstants(void);
unsigned char CS_fn_eGetPrivilegedActivationZone(unsigned char _ucZoneType, struct tdstCollSet_* _hCollSet, short _wIndex);
struct tdstCsaList_* CS_fn_hGetActivationList(unsigned char ucZoneType, struct HIE_tdstSuperObject_* hSuperObj);
struct tdstZdxList_* CS_fn_hGetZdxList(unsigned char ucZoneType, struct HIE_tdstSuperObject_* hSuperObj);
unsigned char CS_fn_ucGetCharacterPriority(struct tdstCollSet_* _hCollSet);
unsigned int CS_fn_ulGetPrivilegedActivationZoneInCollSet(unsigned char _ucZoneType, struct tdstCollSet_* _hCollSet);
void CS_fn_vSetCharacterPriority(struct tdstCollSet_* hCollSet, unsigned char _ucPriority);
void CS_fn_vSetPrivilegedActivationZone(unsigned char _ucZoneType, struct tdstCollSet_* _hCollSet, short _wIndex, unsigned char _ePrivilege);
unsigned char fn_bCollSetGetCharacterNoCollisionWithMainCharacter(struct tdstCollSet_* _hCollSet);
unsigned char fn_bCollSetGetCharacterNoCollisionWithMap(struct tdstCollSet_* _hCollSet);
unsigned char fn_bCollSetGetCharacterNoCollisionWithOtherSectors(struct tdstCollSet_* _hCollSet);
unsigned char fn_bCollSetGetCharacterNoCollisionWithProjectile(struct tdstCollSet_* _hCollSet);
unsigned char fn_bCollSetGetCharacterNoCollisionWithSecondaryCharacter(struct tdstCollSet_* _hCollSet);
unsigned char fn_bCollSetGetCharacterNoCollisionZdeWithProjectile(struct tdstCollSet_* _hCollSet);
unsigned char fn_bGetCharacterForceCollisionWhenNotMoving(struct HIE_tdstSuperObject_* _hSuperObject);
struct tdstZoneSetList_* fn_hGetCurrentZoneSetOfType(unsigned char _ucZoneType, struct tdstCollSet_* _hCollSet);
struct tdstCollSet_* fn_h_CollSetRealAlloc(void);
struct HIE_tdstSuperObject_* fn_stCollSetGetColliderActor(struct tdstCollSet_* _hCollSet, short _wIndex);
struct MTH3D_tdstVector_ fn_stCollSetGetColliderVector(struct tdstCollSet_* _hCollSet, short _wIndex);
unsigned char fn_ucCollSetGetCollComputeFrequency(struct tdstCollSet_* _hCollSet);
unsigned char fn_ucCollSetGetCollComputeFrequencySO(struct HIE_tdstSuperObject_* hSuperObj);
unsigned char fn_ucCollSetGetColliderPriority(struct tdstCollSet_* _hCollSet);
unsigned char fn_ucCollSetGetColliderType(struct tdstCollSet_* _hCollSet);
void fn_vCollSetAlloc(struct tdstEngineObject_* p_stObject);
void fn_vCollSetCopyClone(struct tdstEngineObject_* _p_stObjectDest, struct tdstEngineObject_* _p_stObjectSrc);
void fn_vCollSetDesinit(struct tdstEngineObject_* p_stObject);
void fn_vCollSetFree(struct tdstEngineObject_* p_stObject);
void fn_vCollSetInit(struct tdstEngineObject_* p_stObject, enum tdeObjectTreeInit_ eObjectInit);
void fn_vCollSetSetCharacterNoCollisionWithMainCharacter(struct tdstCollSet_* _hCollSet, unsigned char _bValue);
void fn_vCollSetSetCharacterNoCollisionWithMap(struct tdstCollSet_* _hCollSet, unsigned char _bValue);
void fn_vCollSetSetCharacterNoCollisionWithOtherSectors(struct tdstCollSet_* _hCollSet, unsigned char _bValue);
void fn_vCollSetSetCharacterNoCollisionWithProjectile(struct tdstCollSet_* _hCollSet, unsigned char _bValue);
void fn_vCollSetSetCharacterNoCollisionWithSecondaryCharacter(struct tdstCollSet_* _hCollSet, unsigned char _bValue);
void fn_vCollSetSetCharacterNoCollisionZdeWithProjectile(struct tdstCollSet_* _hCollSet, unsigned char _bValue);
void fn_vCollSetSetCollComputeFrequency(struct tdstCollSet_* _hCollSet, unsigned char _ucFrequency);
void fn_vCollSetSetColliderActor(struct tdstCollSet_* _hCollSet, short _wIndex, struct HIE_tdstSuperObject_* _hActor);
void fn_vCollSetSetColliderPriority(struct tdstCollSet_* _hCollSet, unsigned char _ucPri);
void fn_vCollSetSetColliderReal(struct tdstCollSet_* _hCollSet, short _wIndex, float _xReal);
void fn_vCollSetSetColliderType(struct tdstCollSet_* _hCollSet, unsigned char _ucType);
void fn_vCollSetSetColliderVector(struct tdstCollSet_* _hCollSet, short _wIndex, struct MTH3D_tdstVector_* _p_stVector);
void fn_vCorrectAllActivationLists(struct tdstEngineObject_* _p_stObject);
void fn_vSetCurrentZoneSetOfType(unsigned char _ucZoneType, struct tdstCollSet_* _hCollSet, struct tdstZoneSetList_* _hCurrentZoneSet);
float fn_xCollSetGetColliderReal(struct tdstCollSet_* _hCollSet, short _wIndex);

#define C_wCollsetNbCollisionReals	2

#endif
