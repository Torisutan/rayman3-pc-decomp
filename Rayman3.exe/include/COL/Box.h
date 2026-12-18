#ifndef __COL_BOX_H__
#define __COL_BOX_H__

#include "acp_base.h"

struct MTH3D_tdstVector_;

ACP_tdxBool COL_fn_bDetectCollisionBetweenTwoParallelBoxes(struct MTH3D_tdstVector_* _p_stFirstBoxMaxPoint, struct MTH3D_tdstVector_* _p_stFirstBoxMinPoint, struct MTH3D_tdstVector_* _p_stSecondBoxMaxPoint, struct MTH3D_tdstVector_* _p_stSecondBoxMinPoint);
void COL_fn_vComputeBoundingBoxOfSphere(struct MTH3D_tdstVector_* p_stMinBounding, struct MTH3D_tdstVector_* p_stMaxBounding, struct MTH3D_tdstVector_* p_stSphereCenter, float xSphereRadius);
void COL_fn_vComputeBoundingBoxOfSphereAndBox(struct MTH3D_tdstVector_* p_stMinBounding, struct MTH3D_tdstVector_* p_stMaxBounding, struct MTH3D_tdstVector_* p_stSphereCenter, struct MTH3D_tdstVector_* p_stMinPoint, struct MTH3D_tdstVector_* p_stMaxPoint, float xSphereRadius);
void COL_fn_vMinMaxBox2VerticesBox(struct MTH3D_tdstVector_* a8_stBoxDest, struct MTH3D_tdstVector_* p_stMinPoint, struct MTH3D_tdstVector_* p_stMaxPoint);

#endif
