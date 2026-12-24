#include "AI.h"
#include "GAM.h"
#include "HDL.h"
#include "MAT.h"
#include "MTH.h"
#include "COL.h"
#include "GEO.h"
#include "GMT.h"
#include "IPT.h"
#include "SCT.h"
#include "SPO.h"
#include "MEC.h"
#include "SHW.h"
#include "ago.h"

void SHW_fn_vGlobalInitShadowCounter(void)
{
    g_xIndexOfShadow = 0;
}

void SECT_fn_vGetMinPointInBorder(struct SECT_tdstSector_* _hSector, struct MTH3D_tdstVector_* _p_stMinPoint)
{
    MTH3D_M_vCopyVector(_p_stMinPoint, &_hSector->stMinMaxPoints[0]);
}

void FUN_0051a900(short hDevice)
{
    long i;
    struct GEO_tdstGeometricObject_ **p_hHandleGeoShwObj = g_p_hHandleOfGeometricShadowObject;

    for (i = 10; i != 0; i--, p_hHandleGeoShwObj++)
    {
        if (*p_hHandleGeoShwObj)
            FUN_00489500(*p_hHandleGeoShwObj);
    }
    FUN_00495a30();
}

void SHW_fn_vInitShadowCounter(void)
{
    g_xIndexOfShadow = 0;
}

MTH_tdxReal SHW_fn_vComputeZofShadowPoint (struct MTH3D_tdstVector_	*_p_stPickedPoint,
										   struct MTH3D_tdstVector_	*_p_stGlobalNormalOfPickedFace,
										   MTH_tdxReal		_xInvGlobalNormalxZ,
										   MTH_tdxReal		_xOffsetX,
										   MTH_tdxReal		_xOffsetY)
{
	return (MTH_M_xSub (_p_stPickedPoint->xZ,
		MTH_M_xMul(_xInvGlobalNormalxZ,
			   MTH_M_xAdd(
				  MTH_M_xMul(_p_stGlobalNormalOfPickedFace->xX, MTH_M_xSub(_xOffsetX, _p_stPickedPoint->xX)),
				  MTH_M_xMul(_p_stGlobalNormalOfPickedFace->xY, MTH_M_xSub(_xOffsetY, _p_stPickedPoint->xY))
											 )
								  )
						)
		   );
}

unsigned char SHW_bDidCharacterHaveAShadowLastFrame(struct HIE_tdstSuperObject_* _hHandleOfCharacter)
{
    int i;
    i = 0;
    while (i < g_xIndexOfShadow) {
        if ((struct HIE_tdstSuperObject_*)p_hHandleOfShadowedSuperObject[i] == _hHandleOfCharacter) {
            return 1;
        }
        i++;
    }
    return 0;
}
