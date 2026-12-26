#ifndef __GLI_SPECIF_PC_SHADOWVOL_H__
#define __GLI_SPECIF_PC_SHADOWVOL_H__

#include "HDL.h"

struct GLD_tdstViewportAttributes_;

extern ACP_tdxHandleOfMaterial GLI_g_hShadowMaterial;
extern unsigned char GLI_g_bDynShadowIsOn;

unsigned char FUN_0048b170(void *p_vElement, long lUnknown);
void FUN_0048ca60(void);
void FUN_0048caa0(struct GLD_tdstViewportAttributes_ *p_stVpt);

#endif
