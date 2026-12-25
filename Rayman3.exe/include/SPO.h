#ifndef __SPO_H__
#define __SPO_H__

#include "SPO/HieConst.h"
#include "SPO/HieDef.h"
#include "SPO/HieDraw.h"
#include "SPO/HieExt.h"
#include "SPO/HieMacro.h"
#include "SPO/HieMtStk.h"
#include "SPO/HiePick.h"
#include "SPO/HieSpObj.h"
#include "SPO/Specif/HieFunc.h"
#include "SPO/Specif/HiePcDrw.h"

#include "MAT/matsprot.h"

struct GEO_tdstGeometricObject_;
struct GLI_tdstLight_;
struct HIE_tdstSuperObject_;

extern float VoidReal;
extern struct GEO_tdstGeometricObject_* GeoHandle;
extern struct HIE_tdstSuperObject_* g_hFakeInstance;
extern int gs_CurrentNumberOfLightInViewport;
extern struct GLI_tdstLight_* gs_aDEF_p_CurrentListOfLight[300];
extern struct MAT_tdstTransformation_ Global_tempCamStackMatrix;

#endif
