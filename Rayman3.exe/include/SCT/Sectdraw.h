#ifndef __SCT_SECTDRAW_H__
#define __SCT_SECTDRAW_H__

struct GLD_tdstViewportAttributes_;
struct HIE_tdstSuperObject_;
struct MTH3D_tdstVector_;
struct SECT_tdstSector_;

extern unsigned short SECT_g_uwActiveSectorList_NumberOfElements;
extern unsigned int g_bDisplayingActors;
extern struct HIE_tdstSuperObject_* g_pActorBeingDisplayed;

void GLIPS2_vPrepareDisplay(struct GLD_tdstViewportAttributes_* p_stVpt);
int SCT_fn_lSendSectorToViewportStatic(struct MTH3D_tdstVector_* _p_stAbsolutePositionOfCamera, struct GLD_tdstViewportAttributes_* _p_stVpt, struct HIE_tdstSuperObject_* _hSprObjSector, int _lDrawMask);
void SCT_fn_vSendSectorToViewportDynamic(struct MTH3D_tdstVector_* _p_stAbsolutePositionOfCamera, struct GLD_tdstViewportAttributes_* _p_stVpt, struct HIE_tdstSuperObject_* _hSprObjSector, int _lDrawMask, int _lCullingResult);
void SCT_vClearCop0Register24(void);
void SCT_vClearCop0Register24Sync(void);
void SECT_fn_vAddSectorInList(struct HIE_tdstSuperObject_* _hSectorSO);
void SECT_fn_vSendDynamicLightsOfASector(struct GLD_tdstViewportAttributes_* _p_stVpt, struct SECT_tdstSector_* _hSectorObject);
void SECT_fn_vSendFogToViewport(struct GLD_tdstViewportAttributes_* _p_stVpt, struct HIE_tdstSuperObject_* _hSprObjSector);

#endif
