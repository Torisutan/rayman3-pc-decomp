#ifndef __MEC_DNMDYNAM_H__
#define __MEC_DNMDYNAM_H__

#include "HDL.h"
#include "MTH/MTH3d.h"

struct DNM_stDynamics;
struct MTH3D_tdstVector_;

union CAM_tduVectorCopy_ {
    struct MTH3D_tdstVector_ stVector;
    unsigned int auWords[3];
};

float CAM_fn_xComputeHorizontalAngle(struct MTH3D_tdstVector_* _p_stOrgVector, struct MTH3D_tdstVector_* _p_stDestVector, struct MTH3D_tdstVector_* _p_stAxisZ);
void DNM_fn_vChangeIdCard(struct DNM_stDynamics* _p_stDynamics, DNM_tdxHandleToMecIdentityCard _hNewIdCard);
void DNM_fn_vDynamicsCopyClone(struct DNM_stDynamics* _p_stDst, struct DNM_stDynamics* _p_stSrc);
void DNM_fn_vInitBaseMechanic(struct DNM_stDynamics* p_stDynamic);
void DNM_fn_vInitDynamic(struct DNM_stDynamics* p_stDynamic, DNM_tdxHandleToMecIdentityCard hIdCard);

#endif
