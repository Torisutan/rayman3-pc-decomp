#ifndef __GAM_PLAYANIM_INTERPOL_A3X_INT_H__
#define __GAM_PLAYANIM_INTERPOL_A3X_INT_H__

struct tdstA3dGENERAL_;

extern struct tdstA3dGENERAL_* gp_stA3dGENERAL;
extern float a4_xQuater1[4];

void fn_v_ExpandQuat(float* _a4_xQuatD, short* _a4_xQuatS);
void fn_v_QuatSlerp(float* _a4_xQuatD, float* _a4_xQuatS1, float* _a4_xQuatS2, float _xT);
void fn_v_QuatToMatrix(float (*_a3a3_xMtx)[3], float* _a4_xQuat);
float fn_xRModulus(float xValue, float xModulus);

#endif
