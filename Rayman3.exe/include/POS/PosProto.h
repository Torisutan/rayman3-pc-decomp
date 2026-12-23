#ifndef __POS_POSPROTO_H__
#define __POS_POSPROTO_H__

#include "MAT/matsprot.h"
#include "MTH/MTH3d.h"

void POS_fn_vInvertMatrix(struct MAT_tdstTransformation_* _hDest, struct MAT_tdstTransformation_* _hSource);
#define M_CheckPointer(a)

static __inline struct MTH3D_tdstVector_ *POS_fn_vGetTranslationVectorReadOnly(struct MAT_tdstTransformation_* _hMatrix)
{
	return (struct MTH3D_tdstVector_ *)&_hMatrix->stTransformMatrix.stCol_3;
}

#endif
