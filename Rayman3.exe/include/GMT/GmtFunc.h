#ifndef __GMT_GMTFUNC_H__
#define __GMT_GMTFUNC_H__

struct GMT_tdstCollideMaterial_;
struct MTH3D_tdstVector_;

extern unsigned char g_ucGmtModuleId;

struct MTH3D_tdstVector_* GMT_fn_p_stGetCollideMaterialDirectionHandle(struct GMT_tdstCollideMaterial_* hCollideMaterial);
unsigned short GMT_fn_wGetCollideMaterialTypeForAi(struct GMT_tdstCollideMaterial_* hCollideMaterial);
float GMT_fn_xGetCollideMaterialCoeff(struct GMT_tdstCollideMaterial_* hCollideMaterial);

#endif
