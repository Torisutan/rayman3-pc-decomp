#ifndef __GAM_GAMEDISP_H__
#define __GAM_GAMEDISP_H__

struct HIE_tdstSuperObject_;

extern unsigned long SCT_g_ulDisplayingAgos;
extern unsigned int g_ulMinSize;

void GAM_MultiVP_fn_vDisplayAllInOneViewPort(unsigned char _ucIndex);
void GAM_fn_vCheckIfDebugCamera(struct HIE_tdstSuperObject_** hCamera);
void fn_vSetCinemascopeRatio(unsigned int ulRatio);

#endif
