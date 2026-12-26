#ifndef __GLI_SPECIF_PC_QUADS_H__
#define __GLI_SPECIF_PC_QUADS_H__

#include "GLI/Specif/PC_DrawList.h"
#include "GLI/Specif/d3d8.h"
#include "MTH/MTH3d.h"

struct GEO_tdstElementIndexedTriangles_;
struct GLD_tdstViewportAttributes_;
struct GLI_tdstMaterial_;
struct MAT_tdstTransformation_;

extern struct GLI_tdstMaterial_ *DAT_00637dc8;
extern GLI_tdstSpriteVertex *DAT_007e6410;
extern GLI_tdstSpriteVertex *DAT_007e6414;
extern struct MTH3D_tdstVector_ GLI_g_stXVect;
extern struct MTH3D_tdstVector_ GLI_g_stYVect;
extern struct GLD_tdstViewportAttributes_ *DAT_007e6440;

IDirect3DVertexBuffer8 *FUN_0048efc0(long lNbVertices);
IDirect3DIndexBuffer8 *FUN_0048f020(long lNbQuads);
void GLI_v_CalculateInverseCamMat(struct MAT_tdstTransformation_ *p_stInverse, struct GLD_tdstViewportAttributes_ *p_stVpt);
void FUN_0048e1f0(struct GEO_tdstElementIndexedTriangles_ *p_stElement);

#endif
