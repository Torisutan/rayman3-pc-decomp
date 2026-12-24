#ifndef __GEO_CULLING_H__
#define __GEO_CULLING_H__

#include "MTH/MTH3d.h"

struct GLD_tdstViewportAttributes_;
struct MAT_tdstTransformation_;
struct MTH3D_tdstVector_;

extern float GEO_g_xOoZFarTransparencyZone;
extern float GEO_g_xZFar;
extern float GEO_g_xZFarTransparencyLevel;
extern float GEO_g_xZFarTransparencyZone;
extern struct MTH3D_tdstVector_ gs_stCameraPosInGlobal;

void GEO_fn_vComputeCameraParametersForCulling(struct GLD_tdstViewportAttributes_* p_stVpt, float _xZFar);
int GEO_lCullingBox(struct GLD_tdstViewportAttributes_* p_stVpt, struct MTH3D_tdstVector_* p_stMin, struct MTH3D_tdstVector_* p_stMax, int _lCullingResult);
void GEO_vSetZFar(float _xZ);
void GEO_vSetZFarTransparencyZone(float _xZ);
float GEO_xGetZFarTransparencyLevel(void);
float GEO_xGetZFarTransparencyZone(void);
void GEO_xReinitZFarTransparencyLevel(void);
float GEO_xGetZFar(void);
int GEO_lCullingSphere(struct GLD_tdstViewportAttributes_* p_stVpt, struct MTH3D_tdstVector_* p_stSphereCenter, float xRadius, struct MAT_tdstTransformation_* p_stMatrix, int _lCullingResult);

#define GEO_C_lCullingDown			0x08
#define GEO_C_lCullingFar				0x20
#define GEO_C_lCullingIn				0x7f
#define GEO_C_lCullingIntersect	0x40
#define GEO_C_lCullingLeft			0x01
#define GEO_C_lCullingNear			0x10
#define GEO_C_lCullingOut				0x00
#define GEO_C_lCullingRight			0x02
#define GEO_C_lCullingUp				0x04

#endif
