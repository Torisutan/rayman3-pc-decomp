#include "GAM.h"

#include "PCS.h"
#include "COL.h"
#include "SPO.h"
#include "PO.h"

#include "MTH.h"
#include "SCT.h"

#define COL_PC_C_wStaticObject         0
#define COL_PC_C_wMobileObject         1

struct GEO_tdstBoundingSphere_
{
	struct MTH3D_tdstVector_	stCenterPoint;
	MTH_tdxReal			xRadius;
};

int COL_g_lMaxNumberOfCollisions = COL_C_xMaxNumberOfCollisions;
static __inline ACP_tdxBool HIE_fn_SO_bHasABoxBoundingVolume(struct HIE_tdstSuperObject_ *_hSO)
{
	return (ACP_tdxBool)(_hSO->ulFlags & HIE_C_Flag_ulTypeOfBoundingVolume);
}

unsigned char fn_bIsGeometricObjectValidForCollision(struct COL_tdstCollideObject_* _hGeometricObject)
{
    return (unsigned char)(COL_xGetCollideObjectNumberOfPoints(_hGeometricObject) >= 1);
}

int COL_lHaveITakeSThgIntoTheMug(struct DNM_stMecObstacle* _a_stResultObstacle, struct HIE_tdstSuperObject_* _p_stSupObj, struct MAT_tdstTransformation_* _p_stStartPosition, struct MAT_tdstTransformation_* _p_stEndPosition)
{
    static MTH_tdxReal xSlideCoef = MTH_C_ZERO;
    static MTH_tdxReal xReboundCoef = MTH_C_ZERO;
    ACP_tdxIndex i;
    long lResult = 0;
    long lParameter2 = 0;
    struct DNM_stMecObstacle* p_stCurrentResultObstacle;

    if (g_ucIsEdInGhostMode && CAM_fn_bSuperObjectIsACamera(_p_stSupObj))
    {
        DNM_M_eObstacleGetType(&_a_stResultObstacle[0]) = 0;
        return 0;
    }

    if (M_GetMSHandle(_p_stSupObj, CollSet) && CS_fn_hGetZdxList(C_ucTypeZdm, _p_stSupObj))
    {
        COL_g_stCollisionCaseReal = (struct COL_tdstCollisionCase_*)_a_stResultObstacle;
        COL_g_lNbElementsInTable = 0;
        COL_fn_vResetNbCollidedEdges();
        COL_fn_vNewStaticCollisionForCharacter(_p_stSupObj, fn_h_SectInfoGetCurrentSector(M_GetMSHandle(_p_stSupObj, SectInfo)), _p_stStartPosition, _p_stEndPosition);

        for (i = 0, p_stCurrentResultObstacle = _a_stResultObstacle; i < COL_g_lNbElementsInTable; i++, p_stCurrentResultObstacle++)
        {
            lParameter2 = p_stCurrentResultObstacle->m_eType;
            if ((lParameter2 & 0x1) == COL_PC_C_wMobileObject)
                p_stCurrentResultObstacle->m_eType = 2;
            else
                p_stCurrentResultObstacle->m_eType = 1;
            if (lParameter2 & 0x2)
                p_stCurrentResultObstacle->m_eType |= 4;
            p_stCurrentResultObstacle->m_stProperties.m_xSlide = xSlideCoef;
            p_stCurrentResultObstacle->m_stProperties.m_xRebound = xReboundCoef;
            lResult = i + 1;
        }
    }
    return lResult;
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

void fn_vNewTestStaticCollideFor2Characters(struct HIE_tdstSuperObject_* hCharacter, struct COL_tdstCollideObject_* _hDynamicZdm, struct HIE_tdstSuperObject_* hStaticCharacter, struct MAT_tdstTransformation_* p_stStartMatrix, struct MAT_tdstTransformation_* p_stEndMatrix)
{
    struct COL_tdstBoundingSphere_* hBoundingVolumeCharacter;
    struct COL_tdstBoundingSphere_* hBoundingVolumeStaticCharacter;
    struct tdstAChannel_* hChannel;
    struct tdstCollSet_* hStaticCollSet;
    struct tdstCollSet_* hDynamicCollSet;
    struct HIE_tdstSuperObject_* hMainChar;

    if (!M_ObjectIsActive((struct tdstEngineObject_*)HIE_fn_hGetSuperObjectObject(hStaticCharacter)))
        return;

    if (HIE_fn_SO_bIsNotPickable(hStaticCharacter))
        return;

    hDynamicCollSet = M_GetMSHandle(hCharacter, CollSet);
    hStaticCollSet = M_GetMSHandle(hStaticCharacter, CollSet);

    if (CS_fn_ucGetCharacterPriority(hDynamicCollSet) < (hStaticCollSet ? CS_fn_ucGetCharacterPriority(hStaticCollSet) : 0))
        return;

    hMainChar = MC_fn_hGetCharacterInMainCharacterNode(MC_fn_hGetFirstMainCharNode());

    if (hDynamicCollSet)
    {
        if (fn_bCollSetGetCharacterNoCollisionWithProjectile(hDynamicCollSet) && (fn_ulStandardGameGetCustomBitsSO(hStaticCharacter) & GAM_C_CustBitProjectile))
            return;

        if (hStaticCharacter == hMainChar)
        {
            if (fn_bCollSetGetCharacterNoCollisionWithMainCharacter(hDynamicCollSet))
                return;
        }
        else
        {
            if (fn_bCollSetGetCharacterNoCollisionWithSecondaryCharacter(hDynamicCollSet) && !fn_ucIsAnAlwaysObject((struct tdstEngineObject_*)HIE_fn_hGetSuperObjectObject(hStaticCharacter)))
                return;
        }
    }

    if (hStaticCollSet)
    {
        if (fn_bCollSetGetCharacterNoCollisionWithProjectile(hStaticCollSet) && (fn_ulStandardGameGetCustomBitsSO(hCharacter) & GAM_C_CustBitProjectile))
            return;

        if (hMainChar == hCharacter)
        {
            if (fn_bCollSetGetCharacterNoCollisionWithMainCharacter(hStaticCollSet))
                return;
        }
        else
        {
            if (fn_bCollSetGetCharacterNoCollisionWithSecondaryCharacter(hStaticCollSet) && !fn_ucIsAnAlwaysObject((struct tdstEngineObject_*)HIE_fn_hGetSuperObjectObject(hCharacter)))
                return;
        }
    }

    hBoundingVolumeCharacter = (struct COL_tdstBoundingSphere_*)HIE_fn_hGetSuperObjectBoundingVolume(hCharacter);
    hBoundingVolumeStaticCharacter = (struct COL_tdstBoundingSphere_*)HIE_fn_hGetSuperObjectBoundingVolume(hStaticCharacter);

    if (hBoundingVolumeCharacter && hBoundingVolumeStaticCharacter)
        if (!COL_fn_bDetectCollisionStaticGeomObjWithStaticGeomObj(
                hBoundingVolumeCharacter, p_stEndMatrix,
                (void*)hBoundingVolumeStaticCharacter,
                HIE_fn_hGetSuperObjectGlobalMatrix(hStaticCharacter),
                (ACP_tdxBool)HIE_fn_SO_bHasNoTransformationMatrix(hStaticCharacter),
                (ACP_tdxBool)HIE_fn_SO_bHasZoomInsteadOfScale(hCharacter),
                FALSE))
            return;

    if (hStaticCollSet)
    {
        struct COL_tdstCollideObject_* hStaticZdr = fn_hStaticMakeOneObjectFromManyZdx(C_ucTypeZdr, hStaticCharacter);

        if (fn_bIsGeometricObjectValidForCollision(hStaticZdr))
        {
            COL_fn_vCollideStaticGeomObj1WithStaticGeomObj2(
                _hDynamicZdm, p_stStartMatrix, p_stEndMatrix,
                hStaticZdr, HIE_fn_hGetSuperObjectGlobalMatrix(hStaticCharacter),
                (void*)hStaticCharacter, COL_PC_C_wMobileObject,
                (ACP_tdxBool)HIE_fn_SO_bHasNoTransformationMatrix(hStaticCharacter),
                (ACP_tdxBool)HIE_fn_SO_bHasZoomInsteadOfScale(hCharacter));
        }
    }

    hChannel = fn_h3dDataGetFirstActiveChannel(M_GetMSHandle(hStaticCharacter, 3dData));
    while (hChannel)
    {
        struct HIE_tdstSuperObject_* hModule = hChannel->hZoomSupObject ? hChannel->hZoomSupObject : hChannel->hSupObject;

        if ((HIE_fn_ulGetSuperObjectType(hModule) == HIE_C_ulPO) && !(HIE_M_xGetSuperObjectMember(hModule, ulFlags) & HIE_C_Flag_ulHidden))
        {
            fn_vCollideStaticCharacterWithStaticPhysicals(hCharacter, _hDynamicZdm, hModule, p_stStartMatrix, p_stEndMatrix);
        }
        hChannel = hChannel->p_stNextActiveChannel;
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

void __cdecl COL_fn_vStaticCollisionWithPartOfTreeForSector(struct HIE_tdstSuperObject_ *_p_stEngineObj,
                                                            struct HIE_tdstSuperObject_ *_p_stSuperObj,
                                                            ACP_tdxHandleOfObject _p_stDynamicGeoColl,
                                                            struct MAT_tdstTransformation_ *_p_stStartMatrix,
                                                            struct MAT_tdstTransformation_ *_p_stEndMatrix)
{
  unsigned long p;
  struct HIE_tdstSuperObject_ *pChild;
  void *p_stStaticGeoColl;
  void *hPhysicalObject;
  void *hPhyCollSet;
  struct GEO_tdstBoundingSphere_* hBoundingVolumeCharacter = NULL;
  struct GEO_tdstParallelBox_* hParallelBoxStatic = NULL;
  struct GEO_tdstBoundingSphere_* hBoundingSphereStatic = NULL;
  void *hBoundingVolumeStatic;
  long lType;

  if (HIE_fn_SO_bIsNotPickable(_p_stSuperObj))
  {
      return;
  }

  hBoundingVolumeCharacter = HIE_fn_hGetSuperObjectBoundingVolume(_p_stEngineObj);
  if (HIE_fn_SO_bHasABoxBoundingVolume(_p_stSuperObj))
  {
      hParallelBoxStatic = (struct GEO_tdstParallelBox_*)HIE_fn_hGetSuperObjectBoundingVolume(_p_stSuperObj);
      hBoundingVolumeStatic = (void *)hParallelBoxStatic;
  }
  else
  {
      hBoundingSphereStatic = (struct GEO_tdstBoundingSphere_*)HIE_fn_hGetSuperObjectBoundingVolume(_p_stSuperObj);
      hBoundingVolumeStatic = (void *)hBoundingSphereStatic;
  }

  if (hBoundingVolumeCharacter && hBoundingVolumeStatic)
  {
      if (! COL_fn_bDetectCollisionStaticGeomObjWithStaticGeomObj(hBoundingVolumeCharacter, _p_stEndMatrix,
                 hBoundingVolumeStatic, HIE_fn_hGetSuperObjectGlobalMatrix(_p_stSuperObj),
                 (ACP_tdxBool) HIE_fn_SO_bHasNoTransformationMatrix(_p_stSuperObj),
                 (ACP_tdxBool) HIE_fn_SO_bHasZoomInsteadOfScale(_p_stEngineObj),
                 (ACP_tdxBool) HIE_fn_SO_bHasABoxBoundingVolume(_p_stSuperObj)))
      {
          if (HIE_fn_SO_bCheckChildren(_p_stSuperObj))
          {
              HIE_M_ForEachChildOf(_p_stSuperObj, pChild, p)
              {
                  COL_fn_vStaticCollisionWithPartOfTreeForSector(_p_stEngineObj, pChild, _p_stDynamicGeoColl, _p_stStartMatrix, _p_stEndMatrix);
              }
              return;
          }
          else
              return;
      }
  }

  lType = HIE_fn_ulGetSuperObjectType(_p_stSuperObj);

  if (lType & (HIE_C_ulIPO | HIE_C_ulIPO_Mirror))
  {
      hPhysicalObject = IPO_fn_hGetPhysicalObject(HIE_fn_hGetSuperObjectObject(_p_stSuperObj));
      hPhyCollSet = PO_fn_hGetCollideSet(hPhysicalObject);
      if (hPhyCollSet)
      {
          p_stStaticGeoColl = PCS_fn_hGetZdrGeoObjOfPhysicalCollSet(hPhyCollSet);
          COL_fn_vCollideStaticGeomObj1WithStaticGeomObj2(_p_stDynamicGeoColl, _p_stStartMatrix, _p_stEndMatrix,
              (ACP_tdxHandleOfObject)p_stStaticGeoColl, HIE_fn_hGetSuperObjectGlobalMatrix(_p_stSuperObj),
              (void *) _p_stSuperObj, COL_PC_C_wStaticObject,
              (ACP_tdxBool) HIE_fn_SO_bHasNoTransformationMatrix(_p_stSuperObj),
              (ACP_tdxBool) HIE_fn_SO_bHasZoomInsteadOfScale(_p_stEngineObj));
      }
  }

  HIE_M_ForEachChildOf(_p_stSuperObj, pChild, p)
  {
      COL_fn_vStaticCollisionWithPartOfTreeForSector(_p_stEngineObj, pChild, _p_stDynamicGeoColl, _p_stStartMatrix, _p_stEndMatrix);
  }
}
