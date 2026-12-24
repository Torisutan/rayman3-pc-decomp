#ifndef __SPO_SPECIF_HIEPCDRW_H__
#define __SPO_SPECIF_HIEPCDRW_H__

struct GEO_tdstVisualSet_;
struct GLD_tdstViewportAttributes_;
struct MTH3D_tdstVector_;

extern unsigned char bViewingInMirror;
extern int Global_CharacterModuleBeingDisplayed;
extern short g_xFixIndexSave;
extern unsigned char g_ucContext;
extern int g_cDrawAModifier;
extern long g_lDisplayPriority;

void GLI_fn_vDrawMirror(int bMirror);
void GLI_lSendVisualSetToViewportWithRLI2Flag(struct GLD_tdstViewportAttributes_* p_stVpt, struct GEO_tdstVisualSet_* p_stVisualSet, struct MTH3D_tdstVector_* p_xCenter, int lDrawModeMask, void* hISI, unsigned int ulSuperObjectFlag);

#endif
