#ifndef __GLI_SPECIF_PC_WATEREFFECT_H__
#define __GLI_SPECIF_PC_WATEREFFECT_H__

#include "GLI/Specif/d3d8.h"

struct GEO_tdstElementIndexedTriangles_;
struct MTH3D_tdstVector_;

extern BOOL DAT_0063be24;

void FUN_00491810(void);
void FUN_00491da0(unsigned long ulUnknown1, unsigned long ulUnknown2);
BOOL FUN_00491510(D3DCAPS8 *p_stCaps);
void FUN_00491c00(struct MTH3D_tdstVector_ *p_stPosition);
void FUN_00491dc0(struct MTH3D_tdstVector_ *p_stPosition, float fRadius, unsigned long ulNbImpulses);
void FUN_00492090(void);
long FUN_00492580(struct GEO_tdstElementIndexedTriangles_ *p_stElement);

#endif
