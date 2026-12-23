#ifndef __AGO_AGO_PUB_H__
#define __AGO_AGO_PUB_H__

struct GLD_tdstViewportAttributes_;
struct MTH3D_tdstVector_;

extern float g_AGO_AnimTimeScale;
extern float g_fTimeDifference;
extern float g_ffFrameTime;
extern float g_ffLastFrameTime;

void AGO_vAddParticle(unsigned int PartType, struct MTH3D_tdstVector_* p_stPosition, struct MTH3D_tdstVector_* p_stDirection, void* hVisualMaterial, float parameter);
void AGO_vDisplayGAUGES(struct GLD_tdstViewportAttributes_* p_stVpt);
void AGO_vInit(void);
void AGO_vProcessAllParts(struct GLD_tdstViewportAttributes_* _p_stViewport);
void AGO_vProcessPart(unsigned int ulPartNumber, struct GLD_tdstViewportAttributes_* _p_stViewport);
void JFFTXT_vAddText(int StringNumber, struct MTH3D_tdstVector_* p_stPosition, unsigned char* pszString, unsigned char ucParameter);
void JFFTXT_vExtendText(int StringNumber, int ID, float xParameter);
void JFFTXT_vModifyCaracter(int StringNumber, int Position, unsigned char newcar);

#endif
