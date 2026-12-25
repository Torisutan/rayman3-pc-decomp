#ifndef __GAM_PLAYANIM_INTERPOL_A3X_MEM_H__
#define __GAM_PLAYANIM_INTERPOL_A3X_MEM_H__

#include "GAM/PlayAnim/Interpol/a3x_intn.h"

struct tdstA3dGENERAL_ForTransitions_;
struct tdstChannel_;
struct tdstKeyFrame_;

struct stInterpolatedPosition {
    float stRot[4];
    float stRotSca[4];
    struct MTH3D_tdstVector_ stPos;
    struct MTH3D_tdstVector_ stVecSca;
    float xPercent;
};

extern struct tdstA3dGENERAL_ForTransitions_ a32_stA3dGENERALTransitionArray[32];
extern unsigned int ulFreePlaceInMergeStack;

struct tdstA3dGENERAL_ForTransitions_* fn_p_GetA3dGENERALForTransitions(unsigned short uwIndex);
struct tdstA3dGENERAL_ForTransitions_* fn_p_stFindFreeMergeA3dGeneral(unsigned short* p_uwIndex);
void fn_vReleaseMergeA3dGeneral(unsigned short _uwIndex);
void fn_v_InitInterpol(void);
void fn_v_InterpolBetweenKeys(struct tdstKeyFrame_* _p_stKey1, struct tdstKeyFrame_* _p_stKey2, struct tdstChannel_* _p_stChannel, struct stInterpolatedPosition* _p_stResult, unsigned char _bHierarchized, float _xT);

#endif
