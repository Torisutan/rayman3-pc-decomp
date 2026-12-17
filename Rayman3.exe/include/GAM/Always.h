#ifndef __GAM_ALWAYS_H__
#define __GAM_ALWAYS_H__

#include "GAM/Objinit.h"

struct HIE_tdstSuperObject_;
struct MAT_tdstTransformation_;
struct tdstAlwaysActiveCharacter_;
struct tdstEngineObject_;

struct LST2_tdstAnchorToALW_tdxHandleToModelListDyn {
    struct tdstAlwaysModelList_* hFirstElementDyn;
    struct tdstAlwaysModelList_* hLastElementDyn;
    int lNumberOfElementsDyn;
};

struct tdstAlwaysModelList_ {
    struct tdstAlwaysModelList_* hNextBrotherDyn;
    struct tdstAlwaysModelList_* hPrevBrotherDyn;
    struct LST2_tdstAnchorToALW_tdxHandleToModelListDyn* hFatherDyn;
    int otObjectModelType;
    struct tdstEngineObject_* p_stAlwaysObject;
};

struct tdstAlways_ {
    unsigned int ulMaxNumberOfAlways;
    struct LST2_tdstAnchorToALW_tdxHandleToModelListDyn ALW_h_LstAlwaysModel;
    struct HIE_tdstSuperObject_* d_stAlwaysSuperObject;
    struct tdstEngineObject_* d_stAlwaysEngineObjectInit;
    struct HIE_tdstSuperObject_** d_hAlwaysGenerator;
};

extern int g_bMinimalLoading;
extern struct tdstAlways_ g_stAlways;

extern void GLI_fnv_CleanAlwaysSO(struct HIE_tdstSuperObject_* h_SuperObject);
struct HIE_tdstSuperObject_* fn_hGetCharacterInAlwaysActiveCharacterNode(struct tdstAlwaysActiveCharacter_* hCharNode);
struct HIE_tdstSuperObject_* fn_p_stAllocateAlways(int otObjectModelType, struct HIE_tdstSuperObject_* p_stFatherSuperObject, struct HIE_tdstSuperObject_* _hGenerator, unsigned short uwAction, struct MAT_tdstTransformation_* p_stMatrix);
struct HIE_tdstSuperObject_* fn_p_stDemoAllocateAlways(int otObjectModelType, struct HIE_tdstSuperObject_* p_stFatherSuperObject, struct HIE_tdstSuperObject_* _hGenerator, unsigned short uwAction, struct MAT_tdstTransformation_* p_stMatrix, short wAlwaysNumber);
unsigned char fn_ucIsAlwaysGeneratedByMe(struct HIE_tdstSuperObject_* _hAlways, struct HIE_tdstSuperObject_* _hGenerator);
unsigned char fn_ucIsAnAlwaysModel(struct tdstEngineObject_* p_stEngineObject);
unsigned char fn_ucIsAnAlwaysObject(struct tdstEngineObject_* p_stEngineObject);
unsigned int fn_ulGetNumberOfAlwaysBelongingToMe(struct HIE_tdstSuperObject_* _hGenerator);
void fn_vClearUnusedAlwaysInDemoMode(void);
void fn_vInitAlwaysModel(enum tdeObjectTreeInit_ eObjIniType);
void fn_vKillAllAlways(void);
void fn_vKillAllAlwaysInNonActiveSectors(void);
void fn_vKillAllAlwaysModel(void);
void fn_vKillAllAlwaysSDLs(void);
void fn_vKillAlwaysByPersonalType(int otPersonalType);

#endif
