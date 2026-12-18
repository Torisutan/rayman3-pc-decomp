#ifndef __SPO_SPECIF_HIEPCDRW_H__
#define __SPO_SPECIF_HIEPCDRW_H__

#include "acp_base.h"
#include "HDL.h"

struct GEO_tdstVisualSet_;
struct GLD_tdstViewportAttributes_;
struct HIE_tdstSuperObject_;

extern unsigned char bViewingInMirror;
extern int Global_CharacterModuleBeingDisplayed;
extern short g_xFixIndexSave;
extern unsigned char g_ucContext;
extern int g_cDrawAModifier;
extern long g_lDisplayPriority;

void GLI_lSendVisualSetToViewportWithRLI2(struct GLD_tdstViewportAttributes_* p_stVpt, struct GEO_tdstVisualSet_* p_stVisualSet, int lUnused, int lDrawModeMask, ACP_tdxHandleToRadiosity hISI);
void GLI_fn_vDrawMirror(int bMirror);
ACP_tdxHandleToRadiosity GLI_hComputeBlendRLI(struct GEO_tdstVisualSet_* hVisualSet, unsigned char ucIndex1, unsigned char ucIndex2, ACP_tdxIndex xNumISILOD, float xPercent);
int GLI_hGetRLI(struct GEO_tdstVisualSet_* hVisualSet, unsigned char ucIndex);
void GLI_lSendVisualSetToViewport2(struct GLD_tdstViewportAttributes_* p_stVpt, struct GEO_tdstVisualSet_* p_stVisualSet, int lUnused, int lDrawModeMask);
void GLI_lSendVisualSetToViewportWithRLI2Flag(struct GLD_tdstViewportAttributes_* p_stVpt, struct GEO_tdstVisualSet_* p_stVisualSet, int lUnused, int lDrawModeMask, void* hISI, unsigned int ulSuperObjectFlag);
void SPO_ReinitSuperimposedArray(void);
void fn_vSendOneModuleToViewPort(GLD_tdxHandleToViewportAttributes _hVpt, struct HIE_tdstSuperObject_* _hSprObj, int _lDrawMask);

#endif
