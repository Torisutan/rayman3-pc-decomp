#ifndef __VIG_SPECIF_PC_VIGNETTE_H__
#define __VIG_SPECIF_PC_VIGNETTE_H__

extern struct GLI_PC_stProgressUi VIG_g_stActualVignette;

void VIG_fn_vDisplayVignette(unsigned char bFade);
void VIG_fn_vRefreshBarToVignette(unsigned long old_progress, unsigned long new_progress);
void VIG_fn_vSetPointToMemoryBuffer(long lX, long lY, float *a_xColor);
void VIG_fn_vAddBarToVignette(void);
void VIG_fn_vFreeVignette(void);
void VIG_fn_vOpenBigFileVignette(char *p_szArchivePath);
void VIG_fn_vCloseBigFileVignette(void);
void VIG_fn_vRefreshActualVignette(void);
void GLI_RefreshUiSurfaceUnsynchronized(void);
void VIG_fn_vAddToProgressBar(long lIncrement);
void VIG_fn_vLoadVignetteInStructure(char *p_szName);

#endif
