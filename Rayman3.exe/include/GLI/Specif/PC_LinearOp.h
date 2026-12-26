#ifndef __GLI_SPECIF_PC_LINEAROP_H__
#define __GLI_SPECIF_PC_LINEAROP_H__

struct GLI_tdstAligned3DVector_;
struct MAT_tdstTransformation_;
struct MTH3D_tdstVector_;

void GLI_xSerialLinearOp(long lNbOfVertex, struct MTH3D_tdstVector_ *p_stSource, struct GLI_tdstAligned3DVector_ *p_stDest, struct MAT_tdstTransformation_ *p_stMatrix);

#endif
