#ifndef __GAM_ACTIONS_MSSOUND_H__
#define __GAM_ACTIONS_MSSOUND_H__

#include "GAM/Objinit.h"

struct GEO_tdstGeometricObject_;
struct HIE_tdstSuperObject_;
struct tdstEngineObject_;

struct _RollOffParam {
    int rDistSatur;
    int rDistBackGround;
    unsigned char ucBackgroundVol;
};

struct tdstMSSound_ {
    struct _RollOffParam stRollOff;
    struct HIE_tdstSuperObject_* hMechaCharacter;
};

struct HIE_tdstSuperObject_* fn_hMSSoundGetMechaCharacter(struct tdstMSSound_* h_MSSound);
struct GEO_tdstGeometricObject_* fn_pCreateSphere(float x, float y, float z, float xRadius);
void fn_vMSSoundAlloc(struct tdstEngineObject_* p_stObject);
void fn_vMSSoundCopyClone(struct tdstEngineObject_* _p_stObjectDest, struct tdstEngineObject_* _p_stObjectSrc);
void fn_vMSSoundDesinit(struct tdstEngineObject_* p_stObject);
void fn_vMSSoundFree(struct tdstEngineObject_* p_stObject);
void fn_vMSSoundInit(struct tdstEngineObject_* p_stObject, enum tdeObjectTreeInit_ eObjectInit);
void fn_vMSSoundSetBackGroundDistance(struct tdstMSSound_* h_MSSound, int _xBackGroundDistance);
void fn_vMSSoundSetMechaCharacter(struct tdstMSSound_* h_MSSound, struct HIE_tdstSuperObject_* _hMechaCharacter);
void fn_vMSSoundSetSaturationDistance(struct tdstMSSound_* h_MSSound, int _xSaturationDistance);
int fn_xMSSoundGetBackGroundDistance(struct tdstMSSound_* h_MSSound);
int fn_xMSSoundGetSaturationDistance(struct tdstMSSound_* h_MSSound);

#endif
