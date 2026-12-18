#ifndef __COL_INTERSED_H__
#define __COL_INTERSED_H__

#include "acp_base.h"

struct MTH3D_tdstVector_;

unsigned char INT_fn_bFastRejectIntersectSemiaxeWithSphere(struct MTH3D_tdstVector_* p_stVertex1, struct MTH3D_tdstVector_* p_stVect12, struct MTH3D_tdstVector_* p_stSphereCenter, float xSphereRadius);
ACP_tdxBool INT_fn_bIntersectSemiAxeWithSphere(struct MTH3D_tdstVector_* p_stVertex1, struct MTH3D_tdstVector_* p_stVect12, struct MTH3D_tdstVector_* p_stSphereCenter, float xSphereRadius, unsigned char* bBack, float* p_xT, struct MTH3D_tdstVector_* p_stHit, struct MTH3D_tdstVector_* p_stNormal);

#endif
