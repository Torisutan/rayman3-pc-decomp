#ifndef __RM3_H__
#define __RM3_H__

#include "RM3/engmain.h"
#include "RM3/gameitf.h"
#include "RM3/overlib.h"

#include "GEO/GEO_Ed/ElemEd.h"
#include "MAT/matsprot.h"

extern float g_fVersionNum;
extern short g_h_AllCm_MainDisplayViewPort;
extern struct GLI_tdstSpecificAttributesFor3D_ g_st_AllCm_Attributes3D;
extern unsigned int g_ulDeviceMode;
extern unsigned int g_ulHeigh;
extern unsigned int g_ulWidth;
extern struct MAT_tdstTransformation_ g_aDEF_stMatrixStack[1];
extern int g_lNbMatrixInStack;
extern unsigned char g_ucGLDModuleId;

#endif
