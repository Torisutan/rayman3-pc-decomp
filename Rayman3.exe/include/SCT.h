#ifndef __SCT_H__
#define __SCT_H__

#include "SCT/SectList.h"
#include "SCT/Sectdraw.h"
#include "SCT/Sectmir.h"
#include "SCT/Sector.h"

struct GLD_tdstViewportAttributes_;
struct HIE_tdstSuperObject_;
struct MTH3D_tdstVector_;

extern unsigned char g_bMirrorOnly;
extern int SCT_a10_hSectorChangeHistory[10];
extern short SCT_xNbChange;
extern unsigned char g_ucSCTModuleId;

void SCT_vClearCop0Register24Open(void);
void SCT_fn_vSendSectorWhereIAmToViewportWithMirror(struct MTH3D_tdstVector_* _p_stAbsolutePositionOfCamera, short _hDevice, short _hViewport, struct GLD_tdstViewportAttributes_* _p_stVpt, struct HIE_tdstSuperObject_* _hSprObjSector, int _lDrawMask);

#endif
