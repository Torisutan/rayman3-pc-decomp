#include "AI.h"
#include "ERM.h"
#include "GAM.h"
#include "MAT.h"
#include "MTH.h"
#include "GEO.h"
#include "IPT.h"

static struct MTH3D_tdstVector_ gs_stGlobalNormPlaneNear;

static struct MTH3D_tdstVector_ gs_stGlobalNormPlaneDown;

static struct MTH3D_tdstVector_ gs_stGlobalNormPlaneUp;

static struct MTH3D_tdstVector_ gs_stGlobalNormPlaneRight;

static struct MTH3D_tdstVector_ gs_stGlobalNormPlaneLeft;

#define M_Min(a, b) (((a) < (b)) ? (a) : (b))

#define M_Max(a, b) (((a) > (b)) ? (a) : (b))

__inline unsigned char MAT_M_bTransformHasScale(struct MAT_tdstTransformation_* _hTransform)
{
    return _hTransform->eType == MAT_eTransform_Scale || _hTransform->eType == MAT_eTransform_Zoom
        || _hTransform->eType == MAT_eTransform_RotationScale || _hTransform->eType == MAT_eTransform_RotationZoom
        || _hTransform->eType == MAT_eTransform_ComplexRotationScale;
}

void GEO_vSetZFarTransparencyZone(float _xZ)
{
    GEO_g_xZFarTransparencyZone = _xZ;
    if (_xZ)
        GEO_g_xOoZFarTransparencyZone = 1.0f / _xZ;
}

void GEO_xInitGEOError(void)
{
    if (g_ucGEOModuleId == 255)
        g_ucGEOModuleId = Erm_fn_ucInitErrMsg();
    GLI_vSignalCurrentMemoryChannel(255);
}
