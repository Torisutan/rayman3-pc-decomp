#ifndef __GAM_TOOLMATR_H__
#define __GAM_TOOLMATR_H__

struct MAT_tdstTransformation_;

void fn_vTurnMatrixY(struct MAT_tdstTransformation_* _p_stMatrix, float _xAngle);
void fn_vTurnMatrixZ(struct MAT_tdstTransformation_* _p_stMatrix, float _xAngle);
void fn_vTurnMatrixX(struct MAT_tdstTransformation_* _p_stMatrix, float _xAngle);

#endif
