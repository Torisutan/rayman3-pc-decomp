#ifndef __SPO_H__
#define __SPO_H__

#include "SPO/HieDraw.h"
#include "SPO/HieMtStk.h"
#include "SPO/HiePick.h"
#include "SPO/HieSpObj.h"
#include "SPO/Specif/HiePcDrw.h"

#include "Mat/matsprot.h"

struct GEO_tdstGeometricObject_;

extern float VoidReal;
extern struct GEO_tdstGeometricObject_* GeoHandle;
extern int g_hFakeInstance;
extern int gs_CurrentNumberOfLightInViewport;
extern int gs_aDEF_p_CurrentListOfLight[300];
extern struct MAT_tdstTransformation_ Global_tempCamStackMatrix;

#endif
