#ifndef __SPO_HIEEXT_H__
#define __SPO_HIEEXT_H__

#include "acp_base.h"

struct HIE_tdstSuperObject_;

struct HIE_tdstSuperObject_* HIE_fn_hForceGetSuperObjectNextBrother(struct HIE_tdstSuperObject_* _hSprObj);
struct HIE_tdstSuperObject_* HIE_fn_hForceGetSuperObjectPrevBrother(struct HIE_tdstSuperObject_* _hSprObj);
struct HIE_tdstSuperObject_* HIE_fn_hGetChildNumber(struct HIE_tdstSuperObject_* _hParent, int _lNumber);
struct HIE_tdstSuperObject_* HIE_fn_p_stCreateSuperObjectTab(int lSize);
void HIE_fn_vChangeFather(struct HIE_tdstSuperObject_* _hSprObj, struct HIE_tdstSuperObject_* _hNewFather, ACP_tdxBool _bAtHead);
void HIE_fn_vComputeNewRelativeMatrix(struct HIE_tdstSuperObject_* _hSprObj);
void HIE_fn_vInitGlobalMatrixFrameCounter(int lValue);
void HIE_fn_vInvalidateAllGlobalMatrices(void);
void HIE_fn_vInvalidateHierarchy(struct HIE_tdstSuperObject_* _hSprObj);
void HIE_fn_vInvalidateOneGlobalMatrix(struct HIE_tdstSuperObject_* _hSprObj);
void HIE_fn_vIsolate(struct HIE_tdstSuperObject_* _hSprObj);
void HIE_fn_vPushMatrix(struct HIE_tdstSuperObject_* _hSprObj);
void HIE_fn_vRefreshHierarchy(struct HIE_tdstSuperObject_* _hSprObj);

#define HIE_M_ForEachMovingChildOf(_hSprObj,_hChild,_hNextChild,_i) \
for														\
(														\
	(_i)=0,(_hChild)=HIE_fn_hGetSuperObjectFirstChild(_hSprObj),(_hNextChild)=HIE_fn_hForceGetSuperObjectNextBrother(_hChild);		\
	HIE_fn_bIsSuperObjectValid(_hChild);									\
	(_i)++,(_hChild)=(_hNextChild),(_hNextChild)=HIE_fn_hForceGetSuperObjectNextBrother(_hChild)			\
)

#endif
