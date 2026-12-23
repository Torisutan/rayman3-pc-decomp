#ifndef __GEO_GEOBDVOL_H__
#define __GEO_GEOBDVOL_H__

#include "HDL.h"

struct MTH3D_tdstVector_;

void GEO_fn_vAddObjectToSphere(ACP_tdxHandleOfObject _hGeometricObject, struct MTH3D_tdstVector_* _p_stSphereCenter, float* _p_xSphereRadius);
void GEO_fn_vComputeBoundingSphereOfTwoSpheres(struct MTH3D_tdstVector_* _p_stReturnedSphereCenter, float* _p_xReturnedSphereRadius, struct MTH3D_tdstVector_* _p_stFirstSphereCenter, float _xFirstSphereRadius, struct MTH3D_tdstVector_* _p_stSecondSphereCenter, float _xSecondSphereRadius);

#endif
