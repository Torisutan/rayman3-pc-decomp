#ifndef __GLI_SPECIF_PC_DRAWOBJ_H__
#define __GLI_SPECIF_PC_DRAWOBJ_H__

#include "GLI/Specif/PC_DrawList.h"
#include "GLI/Specif/d3d8.h"
#include "HDL.h"

struct GEO_tdstColor_;
struct GEO_tdstElementIndexedTriangles_;
struct GEO_tdstGeometricObject_;
struct GEO_tdstIndexedSprite_;
struct GLD_tdstViewportAttributes_;
struct GLI_tdstDrawMatrix_;
struct GLI_tdstMaterial_;
struct HIE_tdstSuperObject_;
struct MTH3D_tdstVector_;

extern GLI_tdstSpriteVertex *DAT_007eb1ec;
extern unsigned long DAT_00637dbc;
extern IDirect3DIndexBuffer8 *DAT_00637dc0;
extern IDirect3DIndexBuffer8 *DAT_00637dc4;

void FUN_00472310(unsigned long ulNbVertices);
void FUN_00472420(void);
void FUN_00472430(void);
void FUN_004725a0(void);
void FUN_00472740(struct GLD_tdstViewportAttributes_ *p_stVpt, struct GEO_tdstGeometricObject_ *p_stObj, struct GEO_tdstIndexedSprite_ *p_stSprite, struct GLI_tdstDrawMatrix_ *p_stMatrix);
void GLI_vDrawWorldTwoTrianglesWithUVs(struct GLD_tdstViewportAttributes_ *p_stVpt, struct MTH3D_tdstVector_ *p_stA, struct MTH3D_tdstVector_ *p_stB, struct MTH3D_tdstVector_ *p_stC, float xU0, float xV0, float xU1, float xV1, struct MTH3D_tdstVector_ *p_stD, struct MTH3D_tdstVector_ *p_stE, struct MTH3D_tdstVector_ *p_stF, float xU2, float xV2, float xU3, float xV3, struct GLI_tdstMaterial_ *hMaterial);
void FUN_004782e0(float (*d_a4_xCorner)[4], float (*d_a2_xUV)[2]);
void GLI_vAddLifeBars(float PosRightX, float PosBottomY, float CirclePerCent, float CurrentLife, float MaxLife, float CenterIcon, struct GLI_tdstMaterial_ *pMat, float fAlpha);
void GLI_vAddBigBossLifeBars(float PosRightX, float PosBottomY, float CurrentLife, float MaxLife, float CenterIcon, struct GLI_tdstMaterial_ *pMat, float fAlpha);
void FUN_0047a6e0(struct GLD_tdstViewportAttributes_ *p_stVpt, unsigned long ulTopInPercent, unsigned long ulHeightInPercent);
void FUN_0047b550(BOOL bInvert, struct GEO_tdstColor_ *p_stColor, float xDepth);
void FUN_0047b600(struct GLD_tdstViewportAttributes_ *p_stVpt);
void FUN_00486710(void);
unsigned long FUN_00486810(struct GEO_tdstElementIndexedTriangles_ *p_stElement);
long FUN_004869f0(struct GEO_tdstGeometricObject_ *p_stObj);
void FUN_004870e0(void);
void FUN_004fb380(struct tdstFamilyList_ *hFamily, void *p_vUnknown, ACP_tdxHandleOfObject *d_hObjects, void **d_pvUnknown, long *p_lNbObjects, long lMaxObjects);
void FUN_004fb410(struct HIE_tdstSuperObject_ *hSprObj, ACP_tdxHandleOfObject *d_hObjects, void **d_hRadiosities, void **d_pvUnknown, long *p_lNbObjects, long lMaxObjects);

#endif
