#ifndef __AI_AIGAME_AITOOLS_H__
#define __AI_AIGAME_AITOOLS_H__

struct MAT_tdstTransformation_;
struct MTH3D_tdstVector_;

void MAT_fn_vApplyOnVertexInlined(struct MTH3D_tdstVector_* VectDest, struct MAT_tdstTransformation_* _hTransform, struct MTH3D_tdstVector_* VectA);

#endif
