#include "GAM.h"

#include "PCS.h"
#include "SPO.h"
#include "PO.h"
#define COL_PC_C_wMobileObject         1
static __inline GEO_tdxHandleToMatrix HIE_fn_hGetSuperObjectGlobalMatrix(struct HIE_tdstSuperObject_ *_hSprObj)
{
	return HIE_M_xGetSuperObjectMember(_hSprObj,hGlobalMatrix);
}

void fn_vCollideStaticCharacterWithStaticPhysicals(
    struct HIE_tdstSuperObject_      *_hDynamicCharacter,
    ACP_tdxHandleOfObject     _hDynamicGeoCol,
    struct HIE_tdstSuperObject_      *_hModule,
    struct MAT_tdstTransformation_ *p_stStartMatrix,
    struct MAT_tdstTransformation_ *p_stEndMatrix)
{
	struct tdstPhysicalCollSet_* hStaticCollSet = PO_fn_hGetCollideSet ( ( struct PO_tdstPhysicalObject_* ) HIE_fn_hGetSuperObjectObject ( _hModule ) ) ;

    if (hStaticCollSet)
    {
		struct GEO_tdstGeometricObject_ * p_stStaticGeoColl = PCS_fn_hGetGeoObjOfPhysicalCollSet ( C_ucTypeZdr , hStaticCollSet ) ;

        if (p_stStaticGeoColl)
        {
            COL_fn_vCollideStaticGeomObj1WithStaticGeomObj2(
                _hDynamicGeoCol, p_stStartMatrix, p_stEndMatrix, p_stStaticGeoColl,
                HIE_fn_hGetSuperObjectGlobalMatrix(_hModule),
                (void *)_hModule, COL_PC_C_wMobileObject,
                (ACP_tdxBool)HIE_fn_SO_bHasNoTransformationMatrix(_hModule),
                (ACP_tdxBool)HIE_fn_SO_bHasZoomInsteadOfScale(_hDynamicCharacter));
        }
    }
}
