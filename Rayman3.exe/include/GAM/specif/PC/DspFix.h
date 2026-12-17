#ifndef __GAM_SPECIF_PC_DSPFIX_H__
#define __GAM_SPECIF_PC_DSPFIX_H__

struct GLD_tdstViewportAttributes_;
struct MAT_tdstTransformation_;

struct tdstSubMapPosition_ {
    int lSubMap;
    struct MAT_tdstTransformation_* hPosition;
    struct tdstSubMapPosition_* p_stNextPosition;
};

extern unsigned int GAM_g_dwClipping_Bottom;
extern unsigned int GAM_g_dwClipping_Left;
extern unsigned int GAM_g_dwClipping_Right;
extern unsigned int GAM_g_dwClipping_Top;
extern unsigned int GAM_g_dwOldBottom;
extern unsigned int GAM_g_dwOldLeft;
extern unsigned int GAM_g_dwOldRight;
extern unsigned int GAM_g_dwOldTop;

struct MAT_tdstTransformation_* GAM_fn_hGetSubMapPosition(int _lSubMapNumber, int _lEntryNumber);
void GAM_fn_vClipFixObject(struct GLD_tdstViewportAttributes_* _p_stFixViewportAttr);
void GAM_fn_vResetClipFixObject(struct GLD_tdstViewportAttributes_* _p_stFixViewportAttr);
void GAM_fn_vSetFixClippingCoordinates(int _lTop, int _lLeft, int _lBottom, int _lRight);

#endif
