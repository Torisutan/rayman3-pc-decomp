#ifndef __GLI_SPECIF_PC_DRAWAGO2_H__
#define __GLI_SPECIF_PC_DRAWAGO2_H__

struct MAT_tdstTransformation_;
struct MTH3D_tdstVector_;

void GLI_v_CalculateVectorsFor3DRain(struct MAT_tdstTransformation_ *p_stInvertedCam, struct MTH3D_tdstVector_ *pDirection, float sx, float sy);

#endif
