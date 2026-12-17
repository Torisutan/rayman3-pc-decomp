#ifndef __GLI_SPECIF_U_DRAW_H__
#define __GLI_SPECIF_U_DRAW_H__

struct GLD_tdstViewportAttributes_;
struct GLI_tdstMaterial_;
struct MTH3D_tdstVector_;

extern void GLI_vDisplayFrame(float* a3_fPosition, float* a3_fDirection, float fTransparency, struct GLD_tdstViewportAttributes_* p_stVpt);
extern int GLI_vDrawWorldOrthoPlanarSprite(struct MTH3D_tdstVector_* param0, struct GLI_tdstMaterial_* hVisualMaterial, float SizeX, float SizeY, struct GLD_tdstViewportAttributes_* _p_stViewport, unsigned int AnimTime, struct MTH3D_tdstVector_* p_stV1, struct MTH3D_tdstVector_* p_stV2, int param8);
extern int GLI_vDrawWorldPlanarSprite(struct MTH3D_tdstVector_* p_stPos, struct GLI_tdstMaterial_* hMaterial, float SizeX, float SizeY, struct GLD_tdstViewportAttributes_* p_stVpt, unsigned int AnimTime);

#endif
