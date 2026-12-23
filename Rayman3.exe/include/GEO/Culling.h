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

#endif
