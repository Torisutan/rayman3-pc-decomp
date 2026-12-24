#ifndef __SHW_SHADDRAW_H__
#define __SHW_SHADDRAW_H__

#include "HDL.h"

struct GEO_tdstGeometricObject_;
struct GLD_tdstViewportAttributes_;
struct HIE_tdstSuperObject_;

extern short g_xIndexOfShadow;
extern struct HIE_tdstSuperObject_* p_hHandleOfShadowedSuperObject[10];

void GLI_SendShadowElementToViewport(struct GLD_tdstViewportAttributes_* p_stVpt, struct GEO_tdstGeometricObject_* p_stObj, int lDrawModeMask);
void GLI_fn_vApplyChangesToObjectVerticesAndUvs(struct GEO_tdstGeometricObject_* _p_stObj);
unsigned char SHW_bDidCharacterHaveAShadowLastFrame(struct HIE_tdstSuperObject_* _hHandleOfCharacter);
void SHW_fn_vGlobalInitShadowCounter(void);
void SHW_fn_vSentToViewPort(struct GLD_tdstViewportAttributes_* _p_stVpt, struct HIE_tdstSuperObject_* _hHandleOfCharacter, void* _p_vUnused, int _lSectorDrawmask, ACP_tdxHandleOfObject _hHandleOfGeometricShadowObject);
void SHW_vClearCop0Register24(void);
void SHW_vClearCop0Register24Sync(void);
void shw_fn_vInternalDrawShadow(struct GLD_tdstViewportAttributes_* _p_stVpt, struct HIE_tdstSuperObject_* _hHandleOfCharacter, struct HIE_tdstSuperObject_* _hSprObjSector, int _lSectorDrawmask);

#endif
