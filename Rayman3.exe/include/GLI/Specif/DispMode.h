#ifndef __GLI_SPECIF_DISPMODE_H__
#define __GLI_SPECIF_DISPMODE_H__

typedef struct GLI_tdstDisplayMode_ {
    unsigned char bFullScreen;
    long lWidth;
    long lHeight;
    long lBitsPerPixel;
} GLI_tdstDisplayMode;

extern GLI_tdstDisplayMode GLI_g_stDisplayMode;

long GLI_fn_lIsFullScreenMode(void);
long GLI_fn_lDisplayModeWidth(void);
long GLI_fn_lDisplayModeHeight(void);
long GLI_fn_lDisplayModeBPP(void);
void GLI_fn_vDoCompleteFadeOut(unsigned long ulNumberOfFrame);
void GLI_fn_vDoCompleteFadeIn(unsigned long ulNumberOfFrame);
void GLI_fn_vInitInstantFadeIn(unsigned int ulNumberOfFrame);

#endif
