#include "GAM.h"

#include "PCS.h"
#include "SPO.h"
#include "PO.h"

#include "MTH.h"
#include "SCT.h"
#define MTH3D_M_xNormVector( VectA )                                            \
                        MTH_M_xSqrt( MTH3D_M_xSqrVector( VectA ) )
#define MTH3D_M_xSqrVector( VectA)                                              \
                MTH_M_xAdd(                                                     \
                 MTH_M_xAdd(                                                    \
                        MTH_M_xSqr((VectA)->xX),                                \
            MTH_M_xSqr((VectA)->xY)                                             \
                           ),                                                   \
                MTH_M_xSqr((VectA)->xZ) )
struct GEO_tdstBoundingSphere_
{
	struct MTH3D_tdstVector_	stCenterPoint;
	MTH_tdxReal			xRadius;
};
static __inline ACP_tdxBool HIE_fn_SO_bHasABoxBoundingVolume(struct HIE_tdstSuperObject_ *_hSO)
{
	return (ACP_tdxBool)(_hSO->ulFlags & HIE_C_Flag_ulTypeOfBoundingVolume);
}

typedef struct tdstCollSet_* MS_tdxHandleToCollSet;
static
__inline struct HIE_tdstSuperObject_ *SECT_GetCharacterInList(struct SECT_tdstListOfSOCharacters_* hCharacterList)
    { return(hCharacterList->hPointerOfCharacter); }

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

void __cdecl COL_fn_vNewStaticCollisionForCharacter(struct HIE_tdstSuperObject_ *_hCharacter,
                                                   struct HIE_tdstSuperObject_ *_hSector,
                                                   struct MAT_tdstTransformation_ *_p_stStartMatrix,
                                                   struct MAT_tdstTransformation_ *_p_stEndMatrix)
{
    struct tdstCollSet_* hCollSet;
    struct SECT_tdstListOfSOCharacters_* hCharacterList;
    struct SECT_tdstListOfSOSectorsInCollisionInteraction_* hCollisionList;
    ACP_tdxHandleOfObject hDynamicZDM;
    struct HIE_tdstSuperObject_ *hStaticCharacter;
    struct GEO_tdstParallelBox_* hParallelBoxStatic = NULL;
    struct GEO_tdstBoundingSphere_* hBoundingSphereStatic = NULL;
    struct MTH3D_tdstVector_ stMove;
    struct GEO_tdstParallelBox_ stBackupParallelBox;
    MTH_tdxReal xBackupSphereRadius = MTH_C_ONE;

    long i, j;

    hDynamicZDM = fn_hMakeOneObjectFromManyZdx(C_ucTypeZdm, _hCharacter);

    hCollSet = M_GetMSHandle(_hCharacter, CollSet);

    MTH3D_M_vSubVector(&stMove, (struct MTH3D_tdstVector_ *)&_p_stEndMatrix->stTransformMatrix.stCol_3, (struct MTH3D_tdstVector_ *)&_p_stStartMatrix->stTransformMatrix.stCol_3);

    if (HIE_fn_SO_bHasABoxBoundingVolume(_hCharacter))
    {
        hParallelBoxStatic = (struct GEO_tdstParallelBox_*)_hCharacter->hCollideBoundingVolume;
        memcpy(&stBackupParallelBox, hParallelBoxStatic, sizeof(struct GEO_tdstParallelBox_));
        if (MTH_M_bGreaterZero(MTH3D_M_xGetXofVector(&stMove)))
            MTH3D_M_vSetXofVector(&(hParallelBoxStatic->stMaxPoint), MTH_M_xAdd(MTH3D_M_xGetXofVector(&(hParallelBoxStatic->stMaxPoint)), MTH3D_M_xGetXofVector(&stMove)))
        else
            MTH3D_M_vSetXofVector(&(hParallelBoxStatic->stMinPoint), MTH_M_xAdd(MTH3D_M_xGetXofVector(&(hParallelBoxStatic->stMinPoint)), MTH3D_M_xGetXofVector(&stMove)))

        if (MTH_M_bGreaterZero(MTH3D_M_xGetYofVector(&stMove)))
            MTH3D_M_vSetYofVector(&(hParallelBoxStatic->stMaxPoint), MTH_M_xAdd(MTH3D_M_xGetYofVector(&(hParallelBoxStatic->stMaxPoint)), MTH3D_M_xGetYofVector(&stMove)))
        else
            MTH3D_M_vSetYofVector(&(hParallelBoxStatic->stMinPoint), MTH_M_xAdd(MTH3D_M_xGetYofVector(&(hParallelBoxStatic->stMinPoint)), MTH3D_M_xGetYofVector(&stMove)))

        if (MTH_M_bGreaterZero(MTH3D_M_xGetZofVector(&stMove)))
            MTH3D_M_vSetZofVector(&(hParallelBoxStatic->stMaxPoint), MTH_M_xAdd(MTH3D_M_xGetZofVector(&(hParallelBoxStatic->stMaxPoint)), MTH3D_M_xGetZofVector(&stMove)))
        else
            MTH3D_M_vSetZofVector(&(hParallelBoxStatic->stMinPoint), MTH_M_xAdd(MTH3D_M_xGetZofVector(&(hParallelBoxStatic->stMinPoint)), MTH3D_M_xGetZofVector(&stMove)))
    }
    else
    {
        hBoundingSphereStatic = (struct GEO_tdstBoundingSphere_*)_hCharacter->hCollideBoundingVolume;
        xBackupSphereRadius = hBoundingSphereStatic->xRadius;
        hBoundingSphereStatic->xRadius = MTH_M_xAdd(hBoundingSphereStatic->xRadius, MTH3D_M_xNormVector(&stMove));
    }

    if (! fn_bCollSetGetCharacterNoCollisionWithProjectile         (hCollSet) ||
        ! fn_bCollSetGetCharacterNoCollisionWithSecondaryCharacter (hCollSet) ||
        ! fn_bCollSetGetCharacterNoCollisionWithMainCharacter      (hCollSet))
    {

        SECT_M_ForEachCharListInSector ( _hSector, hCharacterList, i )
        {
            hStaticCharacter = SECT_GetCharacterInList ( hCharacterList ) ;
            if ( _hCharacter != hStaticCharacter )
            {
                fn_vNewTestStaticCollideFor2Characters (
                    _hCharacter , hDynamicZDM , hStaticCharacter ,
                    _p_stStartMatrix , _p_stEndMatrix
                ) ;
            }
        }

        if (! fn_bCollSetGetCharacterNoCollisionWithOtherSectors (hCollSet))
        {
            SECT_M_ForEachCollisionNodeInCollisionInteractionList ( _hSector , hCollisionList , i )
            {
                SECT_M_ForEachCharListInSector ( SECT_GetSectorInCollisionList ( hCollisionList ) , hCharacterList, j )
                {
                    hStaticCharacter = SECT_GetCharacterInList ( hCharacterList ) ;

                    if ( _hCharacter != hStaticCharacter )
                    {
                        fn_vNewTestStaticCollideFor2Characters (
                            _hCharacter , hDynamicZDM , hStaticCharacter ,
                            _p_stStartMatrix , _p_stEndMatrix
                        ) ;
                    }
                }
            }
        }
    }

    if (! fn_bCollSetGetCharacterNoCollisionWithMap (hCollSet) && ! SECT_fn_bIsThisSectorVirtual (_hSector))
    {

        COL_fn_vStaticCollisionWithPartOfTreeForSector (_hCharacter, _hSector, hDynamicZDM, _p_stStartMatrix, _p_stEndMatrix);

        if (! fn_bCollSetGetCharacterNoCollisionWithOtherSectors (hCollSet))
        {
            SECT_M_ForEachCollisionNodeInCollisionInteractionList ( _hSector, hCollisionList, i )
            {
                struct HIE_tdstSuperObject_ *hSectorToCollide = SECT_GetSectorInCollisionList (hCollisionList);
                if (! SECT_fn_bIsThisSectorVirtual (hSectorToCollide))
                {
                    COL_fn_vStaticCollisionWithPartOfTreeForSector (_hCharacter, hSectorToCollide, hDynamicZDM,
                        _p_stStartMatrix, _p_stEndMatrix);
                }
            }
        }
    }

    if (HIE_fn_SO_bHasABoxBoundingVolume(_hCharacter))
    {
        hParallelBoxStatic = (struct GEO_tdstParallelBox_*)_hCharacter->hCollideBoundingVolume;
        memcpy(hParallelBoxStatic, &stBackupParallelBox, sizeof(struct GEO_tdstParallelBox_));
    }
    else
    {
        hBoundingSphereStatic = (struct GEO_tdstBoundingSphere_*)_hCharacter->hCollideBoundingVolume;
        hBoundingSphereStatic->xRadius = xBackupSphereRadius;
    }

    return;

}
