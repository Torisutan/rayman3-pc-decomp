#ifndef __AI_AIBASE_ACTPARAM_H__
#define __AI_AIBASE_ACTPARAM_H__

#include "AI/AIBase/GSParam.h"

struct HIE_tdstSuperObject_;
struct MTH3D_tdstVector_;
struct tdstState_;

struct tdstActionParam_ {
    union tduGetSetParam_ a_uParam[8];
};

int fn_lGetActionParamlValue(unsigned char ucN, struct HIE_tdstSuperObject_* p_SuperObjPerso);
struct MTH3D_tdstVector_* fn_p_stGetActionParamp_stVertex(unsigned char ucN, struct HIE_tdstSuperObject_* p_SuperObjPerso);
void fn_vSetActionParamStateValue(unsigned char ucN, struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstState_* hState);
void fn_vSetActionParamlValue(unsigned char ucN, struct HIE_tdstSuperObject_* p_SuperObjPerso, int lValue);
void fn_vSetActionParamp_stVertex(unsigned char ucN, struct HIE_tdstSuperObject_* p_SuperObjPerso, struct MTH3D_tdstVector_* p_stVertex);
struct tdstState_* fn_xGetActionParamStateValue(unsigned char ucN, struct HIE_tdstSuperObject_* p_SuperObjPerso);
float fn_xGetActionParamxValue(unsigned char ucN, struct HIE_tdstSuperObject_* p_SuperObjPerso);
void fn_vSetActionParamxValue(unsigned char ucN, struct HIE_tdstSuperObject_* p_SuperObjPerso, float xValue);

#endif
