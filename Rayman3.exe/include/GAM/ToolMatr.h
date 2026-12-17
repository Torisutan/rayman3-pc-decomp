#ifndef __GAM_TOOLMATR_H__
#define __GAM_TOOLMATR_H__

struct HIE_tdstSuperObject_;
struct MAT_tdstTransformation_;

struct HIE_tdstSuperObject_* CAM_fn_hGetActiveCamera(int _lViewportNumber);
void fn_vTurnMatrixY(struct MAT_tdstTransformation_* _p_stMatrix, float _xAngle);
void fn_vTurnMatrixZ(struct MAT_tdstTransformation_* _p_stMatrix, float _xAngle);
void fn_vTurnMatrixX(struct MAT_tdstTransformation_* _p_stMatrix, float _xAngle);

#endif
