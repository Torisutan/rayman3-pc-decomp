#ifndef __GAM_SPECIF_GAMEDISP_H__
#define __GAM_SPECIF_GAMEDISP_H__

struct GLD_tdstViewportAttributes_;

char GAM_MultiVP_fn_bWriteFrameToViewPort(unsigned char _ucIndex);
int GLD_bBeginWriteToDevice(short hDevice);
int GLD_bRequestWriteToViewport(short hDevice, short hViewport, struct GLD_tdstViewportAttributes_* p_stAttr, int* p_bWriteEnabled);
void GLI_vClearViewportRegion(struct GLD_tdstViewportAttributes_* p_stAttr);

#endif
