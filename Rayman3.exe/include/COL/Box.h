#ifndef __COL_BOX_H__
#define __COL_BOX_H__

#include "acp_base.h"

struct MTH3D_tdstVector_;

ACP_tdxBool COL_fn_bDetectCollisionBetweenTwoParallelBoxes(struct MTH3D_tdstVector_* _p_stFirstBoxMaxPoint, struct MTH3D_tdstVector_* _p_stFirstBoxMinPoint, struct MTH3D_tdstVector_* _p_stSecondBoxMaxPoint, struct MTH3D_tdstVector_* _p_stSecondBoxMinPoint);
void COL_fn_vComputeBoundingBoxOfSphere(struct MTH3D_tdstVector_* p_stMinBounding, struct MTH3D_tdstVector_* p_stMaxBounding, struct MTH3D_tdstVector_* p_stSphereCenter, float xSphereRadius);
void COL_fn_vComputeBoundingBoxOfSphereAndBox(struct MTH3D_tdstVector_* p_stMinBounding, struct MTH3D_tdstVector_* p_stMaxBounding, struct MTH3D_tdstVector_* p_stSphereCenter, struct MTH3D_tdstVector_* p_stMinPoint, struct MTH3D_tdstVector_* p_stMaxPoint, float xSphereRadius);
void COL_fn_vMinMaxBox2VerticesBox(struct MTH3D_tdstVector_* a8_stBoxDest, struct MTH3D_tdstVector_* p_stMinPoint, struct MTH3D_tdstVector_* p_stMaxPoint);

#define COL_C_ulNullMask 0x00
#define COL_C_ulXMaxMask 0x02
#define COL_C_ulXMinMask 0x01
#define COL_C_ulYMaxMask 0x08
#define COL_C_ulYMinMask 0x04
#define COL_C_ulZMaxMask 0x20
#define COL_C_ulZMinMask 0x10
#define COL_C_xNbVerticesPerBox 8
#define COL_C_xXMaxYMaxZMax 7
#define COL_C_xXMaxYMaxZMin 6
#define COL_C_xXMaxYMinZMax 5
#define COL_C_xXMaxYMinZMin 4
#define COL_C_xXMinYMaxZMax 3
#define COL_C_xXMinYMaxZMin 2
#define COL_C_xXMinYMinZMax 1
#define COL_C_xXMinYMinZMin 0

#endif
