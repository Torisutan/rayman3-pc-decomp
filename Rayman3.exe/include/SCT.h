#ifndef __SCT_H__
#define __SCT_H__

#include "SCT/Sector.h"
#include "SCT/SectExt.h"
#include "SCT/SectList.h"
#include "SCT/Sectdraw.h"
#include "SCT/Sectmir.h"

struct GLD_tdstViewportAttributes_;
struct SECT_tdstSector_;

extern unsigned char g_bMirrorOnly;
extern int SCT_a10_hSectorChangeHistory[10];
extern short SCT_xNbChange;
extern unsigned char g_ucSCTModuleId;

void GLIPS2_vPrepareCullingForThisFrame(struct GLD_tdstViewportAttributes_* p_stVpt);
void GLI_vDMASendObject(unsigned int hSdl);
void GLI_vDMASendTransparentObject(unsigned int DisplayList);
void GLI_vSetModifierIntensity(int lMul, int lAdd);
void GLI_vSetOptimizedSDC(int flag);
void GLI_vUpdateFogFromSector(struct SECT_tdstSector_* hSectorObject);
void SCT_vClearCop0Register24Open(void);

#endif
