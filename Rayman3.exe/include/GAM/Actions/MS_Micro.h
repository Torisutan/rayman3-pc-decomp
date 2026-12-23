#ifndef __GAM_ACTIONS_MS_MICRO_H__
#define __GAM_ACTIONS_MS_MICRO_H__

#include "MTH/MTH3d.h"
#include "GAM/Objinit.h"

struct HIE_tdstSuperObject_;
struct MAT_tdstTransformation_;
struct tdstEngineObject_;

typedef union {
    struct MTH3D_tdstVector_ v;
    int i[3];
} MSMicroVector;

struct _stVector {
    float f32x;
    float f32y;
    float f32z;
};

struct tdstMicro_ {
    struct MAT_tdstTransformation_* hMicroMatrix;
    unsigned char bIsActive;
};

void GAM_fn_vChangeCharacterForMicro(struct HIE_tdstSuperObject_* _hCharacter);
int RetMicroSonoreFILTRE(void);
int SND_fn_lCreateMicroSound(void);
void SND_fn_vDestroyMicroSound(int s32_MicroId);
void SND_fn_vSetRetMicroSound(struct _tdstAllRetMicroSound* pst_IMicro);
int fn_bGetMicroNormal(int s32_ObjectId, struct _stVector* pst_Vector);
int fn_bGetMicroTangent(int s32_ObjectId, struct _stVector* pst_Vector);
int fn_bGetMicroVelocity(int s32_ObjectId, struct _stVector* pst_Vector);
struct tdstEngineObject_* fn_hReturnHandleMicroFromIndex(int lIndex);
float fn_rClampValue(float r_Value);
int fn_rGetMicroCoordinateX(int s32_ObjectId);
int fn_rGetMicroCoordinateY(int s32_ObjectId);
int fn_rGetMicroCoordinateZ(int s32_ObjectId);
int fn_rGetMicroNormalX(int s32_ObjectId);
int fn_rGetMicroNormalY(int s32_ObjectId);
int fn_rGetMicroNormalZ(int s32_ObjectId);
int fn_rGetMicroTangentX(int s32_ObjectId);
int fn_rGetMicroTangentY(int s32_ObjectId);
int fn_rGetMicroTangentZ(int s32_ObjectId);
int fn_rGetMicroVelocityX(int s32_ObjectId);
int fn_rGetMicroVelocityY(int s32_ObjectId);
int fn_rGetMicroVelocityZ(int s32_ObjectId);
unsigned int fn_ulMSWaySizeOf(void);
void fn_vAddMicro(struct tdstEngineObject_* hEngObj);
void fn_vDeleteMicro(struct tdstEngineObject_* _hEngObj);
void fn_vInitMicrosFunction(void);
void fn_vMicroAlloc(struct tdstEngineObject_* p_stObject);
void fn_vMicroCopyClone(struct tdstEngineObject_* _p_stObjectDest, struct tdstEngineObject_* _p_stObjectSrc);
void fn_vMicroDesinit(struct tdstEngineObject_* p_stObject);
void fn_vMicroFree(struct tdstEngineObject_* p_stObject);
void fn_vMicroInit(struct tdstEngineObject_* p_stObject, enum tdeObjectTreeInit_ eObjectInit);
void fn_vMicroSetActivationFlag(struct tdstEngineObject_* hEngObj, struct tdstMicro_* h_MS_Micro, unsigned char _bActive);
void fn_vRemoveAllMicros(void);

typedef struct tdstIndexMicros_ *MIC_tdxHandleToMicro;

#endif
