#include <stddef.h>
#include <stdlib.h>
#include "AI.h"
#include "MTH.h"
#include "GAM.h"
#include "acp_base.h"
#include "MAT.h"
#include "COL.h"
#include "GEO.h"
#include "GMT.h"
#include "IPT.h"
#include "MEC.h"
#include "MOR.h"
#include "PO.h"
#include "SCT.h"
#include "SPO.h"
#include "LST.h"
#include "PCS.h"
#include "PIC.h"
#include "ERM.h"
#include "HMU.h"
#include "POS.h"

static __inline struct tdstAChannel_* fn_h3dDataGetChannelSOList(struct tdst3dData_* h_3dData);

struct tdstZoneSetList_* fn_p_stGetCurrentZoneSetOfType2(unsigned char ucZoneType,struct HIE_tdstSuperObject_* hSuperObj);
unsigned short fn_uwGetIndexFromZdxIndexList(struct tdstZdxIndexList_ * p_stZdxIndexList);
void fn_vGetAllCharacterInContactWithThisGeoObj( struct HIE_tdstSuperObject_ *_hSuperObj, struct COL_tdstCollideObject_ *_hGeoObj, struct MAT_tdstTransformation_ *_hMatrix, struct HIE_tdstSuperObject_ **_hSuperObjTable, GMT_tdxMask _wMaterialMask, long _lMaxNumberOfObjects, long *_p_lCurrentNumberOfObjects);
void fn_vGetAllCharactersInContactWithThisModuleZde( struct HIE_tdstSuperObject_ *_hSuperObj, unsigned char _ucChannelNumber, struct HIE_tdstSuperObject_ **_hSuperObjTable, GMT_tdxMask _wMaterialMask, long _lMaxNumberOfObjects, long *_p_lCurrentNumberofObjects);
ACP_tdxBool fn_bIsThisZdeInClashWithCharacterZdeOfTypes(struct COL_tdstCollideObject_ *_hGeoObj, struct MAT_tdstTransformation_ *_hMatrix, struct HIE_tdstSuperObject_ *_hCharacter, GMT_tdxMask _wMaterialMask);
ACP_tdxBool fn_bThisTypeFromOneVsThisTypeFromTwo( struct HIE_tdstSuperObject_ *_hCharacterONE, GMT_tdxMask _wMaterialMaskOfONE, struct HIE_tdstSuperObject_ *_hCharacterTWO, GMT_tdxMask _wMaterialMaskOfTWO);
void fn_vDetectAllObjectsInThisModule( struct HIE_tdstSuperObject_ *_hCharacter, ACP_tdxHandleOfObject _hModule, struct MAT_tdstTransformation_ * _p_stMatrix, struct HIE_tdstSuperObject_ * * _p_hSuperObjTable, long _lMaxNumberOfObjects, long * _lCurrentNumberOfObjects);
struct COL_tdstCollideObject_ *fn_hMakeOneObjectFromManyOthers(unsigned char _ucZoneType, struct HIE_tdstSuperObject_* _hCharacter, struct COL_tdstCollideObject_ *_hTargetObject);
unsigned char fn_eGetPrivilegedActivationZoneOfCharacter(unsigned char ucZoneType, void *hCharacter, short xIndex);
ACP_tdxBool fn_bIsAllDefaultPrivilegedActivationZoneOfCharacter(unsigned char ucZoneType, void *hCharacter);
int fn_lGetZdxListNumberOfElements(unsigned char ucZoneType, struct HIE_tdstSuperObject_* hSuperObj);
struct tdstZoneSetEncapsulation_* fn_p_stCreateZoneSetEncapsulation(void);

static
__inline struct HIE_tdstSuperObject_ *SECT_GetCharacterInList(struct SECT_tdstListOfSOCharacters_* hCharacterList)
    { return(hCharacterList->hPointerOfCharacter); }

__inline struct tdstZoneSetList_* ZDX_hGetZoneSet(struct HIE_tdstSuperObject_* _hCharacter, unsigned char _ucType)
{
    return _hCharacter->hLinkedObject.p_stCharacter->h_CollSet ? fn_hGetCurrentZoneSetOfType(_ucType, _hCharacter->hLinkedObject.p_stCharacter->h_CollSet) : NULL;
}

__inline unsigned char fn_bIsCharacterInGeoObj(struct HIE_tdstSuperObject_* _hCharacter, struct COL_tdstCollideObject_* _hGeoObj, struct MAT_tdstTransformation_* _p_stMatrix)
{
    struct MTH3D_tdstVector_ stPoint;
    struct MAT_tdstTransformation_ stMatrix;

    if ((unsigned char)((_hCharacter->hLinkedObject.p_stCharacter->h_StandardGame->ucMiscFlags & 4) ? 1 : 0) != 1)
        return 0;
    MAT_fn_vInvert(&stMatrix, _p_stMatrix);
    MAT_fn_vApplyOnVertex(&stPoint, &stMatrix, (struct MTH3D_tdstVector_*)&_hCharacter->hGlobalMatrix->stTransformMatrix.stCol_3);
    return INT_fn_bGetInclusionPointInCollideObject(&stPoint, _hGeoObj);
}

struct COL_tdstCollideObject_ *fn_hIsThisZoneActive(struct HIE_tdstSuperObject_ *_hCharacter,
                                           unsigned char _ucZoneType,
                                           unsigned char _ucZoneNumber)
{
    struct tdstCollideZdxList_ *p_stGeoZdxList;
    tdeCollSetPrivilegedActivation ePrivilege;
    struct tdstZoneSetList_ *p_stZoneSet;
    struct tdstZdxList_    *p_stZdxList = NULL;
    struct tdstZdxIndexList_ *p_stZdxIndex;
    int            iIndex, iMax;
    ACP_tdxIndex   xI;

    ePrivilege = fn_eGetPrivilegedActivationZoneOfCharacter(_ucZoneType, _hCharacter, _ucZoneNumber);
    if (ePrivilege == edmPriviligedActivated)
    {
        p_stZdxList    = (struct tdstZdxList_ *)CS_fn_hGetZdxList(_ucZoneType, _hCharacter);
        p_stGeoZdxList = LST2_M_StaticGetFirstElement(&p_stZdxList->hGeoZdxList);
        for (xI = 0; xI < _ucZoneNumber; xI++)
            p_stGeoZdxList = LST2_M_StaticGetNextElement(p_stGeoZdxList);
        return (struct COL_tdstCollideObject_ *)p_stGeoZdxList->hGeoObj;
    }
    else if (ePrivilege == edmPriviligedDefault)
    {

        p_stZoneSet = (struct tdstZoneSetList_ *)fn_p_stGetCurrentZoneSetOfType2(_ucZoneType, _hCharacter);
        if (p_stZoneSet)
        {
            p_stZdxIndex = LST2_M_StaticGetFirstElement(&p_stZoneSet->hZdxIndexList);
            iMax = (int)LST2_M_StaticGetNumberOfElements(&p_stZoneSet->hZdxIndexList);
            iIndex = 0;
            while ((iIndex < iMax) && (_ucZoneNumber > fn_uwGetIndexFromZdxIndexList(p_stZdxIndex)))
            {
                p_stZdxIndex = LST2_M_StaticGetNextElement(p_stZdxIndex);
                iIndex++;
            }
            if ((iIndex < iMax) && (_ucZoneNumber == fn_uwGetIndexFromZdxIndexList(p_stZdxIndex)))
            {
                p_stZdxList    = (struct tdstZdxList_ *)CS_fn_hGetZdxList(_ucZoneType, _hCharacter);
                p_stGeoZdxList = LST2_M_StaticGetFirstElement(&p_stZdxList->hGeoZdxList);
                for (xI = 0; xI < _ucZoneNumber; xI++)
                    p_stGeoZdxList = LST2_M_StaticGetNextElement(p_stGeoZdxList);
                return (struct COL_tdstCollideObject_ *)p_stGeoZdxList->hGeoObj;
            }
        }
    }
    return NULL;
}

struct GMT_tdstGameMaterial_* fn_hIsTypeExistsInGeoObj(struct COL_tdstCollideObject_* _hGeoObj, unsigned short _wMaterialMask)
{
    short xIndex;
    short xIndexMax;
    struct GMT_tdstGameMaterial_* hGMT;
    short xNbElements;
    short xNbElementsMax;

    xNbElementsMax = COL_xGetCollideObjectNumberOfElementsMax(_hGeoObj);
    for (xNbElements = 0; xNbElements < xNbElementsMax; xNbElements++)
    {
        switch (COL_xGetElementType(_hGeoObj, xNbElements))
        {
        case 1:
            COL_vGetGameMaterialOfIndexedTriangles(_hGeoObj, xNbElements, &hGMT);
            if (GMT_fn_xMultipleTestCollideIdentifierFromGameMaterial(hGMT, _wMaterialMask))
            {
                return hGMT;
            }
            break;
        case 7:
        {
            xIndexMax = COL_lGetIndexedSphereNbSpheres(_hGeoObj, xNbElements);
            for (xIndex = 0; xIndex < xIndexMax; xIndex++)
            {
                hGMT = COL_hGetGameMaterialOfIndexedSphere(_hGeoObj, xNbElements, xIndex);
                if (GMT_fn_xMultipleTestCollideIdentifierFromGameMaterial(hGMT, _wMaterialMask))
                {
                    return hGMT;
                }
            }
            break;
        }
        case 8:
        {
            xIndexMax = COL_lGetAlignedBoxNbBoxes(_hGeoObj, xNbElements);
            for (xIndex = 0; xIndex < xIndexMax; xIndex++)
            {
                hGMT = COL_hGetGameMaterialOfIndexedAlignedBox(_hGeoObj, xNbElements, xIndex);
                if (GMT_fn_xMultipleTestCollideIdentifierFromGameMaterial(hGMT, _wMaterialMask))
                {
                    return hGMT;
                }
            }
            break;
        }
        case 0:
            break;
        }
    }
    return NULL;
}

ACP_tdxBool fn_bIsCharacterInZdd(struct COL_tdstCollideObject_ *_hGeoObj,struct MAT_tdstTransformation_ * _p_stMatrix,struct HIE_tdstSuperObject_ *_hCharacter)
{
   struct MAT_tdstTransformation_ stMatrix;
   struct MTH3D_tdstVector_ stPosition;


	if(!M_ObjectIsActive ((struct tdstEngineObject_*)HIE_fn_hGetSuperObjectObject(_hCharacter)) )
	   return FALSE;



   POS_fn_vInvertMatrix(&stMatrix,_p_stMatrix);
   POS_fn_vMulMatrixVertex(&stPosition,&stMatrix,POS_fn_p_stGetTranslationVector(HIE_fn_hGetSuperObjectGlobalMatrix(_hCharacter)));


   return( INT_fn_bGetInclusionPointInGeometricObject(&stPosition,_hGeoObj) );
}

struct tdstZoneSetList_* fn_p_stGetCurrentZoneSetOfType2(unsigned char ucZoneType,struct HIE_tdstSuperObject_* hSuperObj)
{
   if( M_GetMSHandle(hSuperObj,CollSet) )
      return( fn_hGetCurrentZoneSetOfType(ucZoneType,M_GetMSHandle(hSuperObj,CollSet)) );
   return NULL;
}

void __cdecl fn_vUpdateCurrentActivationForCharacter(struct HIE_tdstSuperObject_ *_hCharacter)
{
   ACP_tdxIndex xIndex,xI;
   struct tdstZoneSetEncapsulation_ * p_stZSE;
   struct tdstCsaList_* hCsaList = NULL;
   struct tdstState_ *hStateTmp, *hFirstState;
   MS_tdxHandleToCollSet hCollSet;
   struct LST2_tdstAnchorTotdxHandleToStateOpt *hAnchor;

   hCollSet = M_GetMSHandle(_hCharacter,CollSet);
   if( !hCollSet )
      return;

   hFirstState = fn_h3dDataGetCurrentState(M_GetMSHandle(_hCharacter,3dData));
   if( hFirstState->p_stAnim && hFirstState->p_stAnim->ucFlagMergeAnim == 1 )
      return;
   hAnchor=& fn_h3dDataGetFamily(M_GetMSHandle(_hCharacter,3dData))->hForStateArray;
   LST3_M_StaticWhatElementNumber(hFirstState,hAnchor,hStateTmp,xIndex);

   hCsaList=CS_fn_hGetActivationList(C_ucTypeZdd,_hCharacter);
   if( hCsaList )
   {
      LST2_M_StaticGetElementNumber(&hCsaList->hZoneSetEncapsulationList,p_stZSE,xIndex,xI);
      fn_vSetCurrentZoneSetOfType(C_ucTypeZdd,hCollSet,(struct tdstZoneSetList_*)p_stZSE->p_stZoneSetList);
   }
   else
   {
      fn_vSetCurrentZoneSetOfType(C_ucTypeZdd,hCollSet,(struct tdstZoneSetList_*)NULL);
   }

   hCsaList=CS_fn_hGetActivationList(C_ucTypeZde,_hCharacter);
   if( hCsaList )
   {
      LST2_M_StaticGetElementNumber(&hCsaList->hZoneSetEncapsulationList,p_stZSE,xIndex,xI);
      fn_vSetCurrentZoneSetOfType(C_ucTypeZde,hCollSet,(struct tdstZoneSetList_*)p_stZSE->p_stZoneSetList);
   }
   else
   {
      fn_vSetCurrentZoneSetOfType(C_ucTypeZde,hCollSet,(struct tdstZoneSetList_*)NULL);
   }

   hCsaList=CS_fn_hGetActivationList(C_ucTypeZdr,_hCharacter);
   if( hCsaList )
   {
      LST2_M_StaticGetElementNumber(&hCsaList->hZoneSetEncapsulationList,p_stZSE,xIndex,xI);
      fn_vSetCurrentZoneSetOfType(C_ucTypeZdr,hCollSet,(struct tdstZoneSetList_*)p_stZSE->p_stZoneSetList);
   }
   else
   {
      fn_vSetCurrentZoneSetOfType(C_ucTypeZdr,hCollSet,(struct tdstZoneSetList_*)NULL);
   }

   hCsaList=CS_fn_hGetActivationList(C_ucTypeZdm,_hCharacter);
   if( hCsaList )
   {
      LST2_M_StaticGetElementNumber(&hCsaList->hZoneSetEncapsulationList,p_stZSE,xIndex,xI);
      fn_vSetCurrentZoneSetOfType(C_ucTypeZdm,hCollSet,(struct tdstZoneSetList_*)p_stZSE->p_stZoneSetList);
   }
   else
   {
      fn_vSetCurrentZoneSetOfType(C_ucTypeZdm,hCollSet,(struct tdstZoneSetList_*)NULL);
   }
}

long fn_bHadToCorrectActivationList(struct tdstCsaList_ *_p_stCsaList, long _lNumberOfState)
{
   struct tdstZoneSetEncapsulation_* p_stZSENew;
   struct tdstZoneSetEncapsulation_* p_stZSECurrent;
   struct tdstZoneSetEncapsulation_* p_stZSENext;
   unsigned short uwIndex, uwNextIndex;
   long bResult;

   if (LST2_M_StaticGetNumberOfElements(&_p_stCsaList->hZoneSetEncapsulationList) != _lNumberOfState)
      bResult = TRUE;
   else
   {
      bResult = FALSE;
      for (uwIndex = 0, p_stZSECurrent = LST2_M_StaticGetFirstElement(&_p_stCsaList->hZoneSetEncapsulationList); p_stZSECurrent != LST2_C_StaticInvalid; p_stZSECurrent = LST2_M_StaticGetNextElement(p_stZSECurrent), uwIndex++)
         if (p_stZSECurrent->uwIndex != uwIndex)
            p_stZSECurrent->uwIndex = uwIndex;
   }

   if (LST2_M_StaticGetNumberOfElements(&_p_stCsaList->hZoneSetEncapsulationList) == 0)
   {

      for (uwIndex = 0; uwIndex < _lNumberOfState; uwIndex++)
      {
         p_stZSENew = fn_p_stCreateZoneSetEncapsulation();
         p_stZSENew->uwIndex = uwIndex;
         LST2_M_StaticAddTail(&_p_stCsaList->hZoneSetEncapsulationList, p_stZSENew);
      }
   }
   else
   {

      p_stZSECurrent = LST2_M_StaticGetFirstElement(&_p_stCsaList->hZoneSetEncapsulationList);
      uwIndex = p_stZSECurrent->uwIndex;
      while (uwIndex > 0)
      {
         uwIndex--;
         p_stZSENew = fn_p_stCreateZoneSetEncapsulation();
         p_stZSENew->uwIndex = uwIndex;
         LST2_M_StaticAddHead(&_p_stCsaList->hZoneSetEncapsulationList, p_stZSENew);
      }

      p_stZSENext = LST2_M_StaticGetNextElement(p_stZSECurrent);
      while (p_stZSENext != LST2_C_StaticInvalid)
      {
         uwIndex = (unsigned short)(p_stZSECurrent->uwIndex + 1);
         uwNextIndex = p_stZSENext->uwIndex;
         while (uwIndex < uwNextIndex)
         {
            p_stZSENew = fn_p_stCreateZoneSetEncapsulation();
            p_stZSENew->uwIndex = uwIndex;
            LST3_M_StaticInsertBetween(&_p_stCsaList->hZoneSetEncapsulationList, p_stZSENew, p_stZSECurrent, p_stZSENext);
            p_stZSECurrent = p_stZSENew;
            uwIndex++;
         }
         p_stZSECurrent = p_stZSENext;
         p_stZSENext = LST2_M_StaticGetNextElement(p_stZSENext);
      }

      p_stZSECurrent = LST2_M_StaticGetLastElement(&_p_stCsaList->hZoneSetEncapsulationList);
      uwIndex = (unsigned short)(p_stZSECurrent->uwIndex + 1);
      while (uwIndex < _lNumberOfState)
      {
         p_stZSENew = fn_p_stCreateZoneSetEncapsulation();
         p_stZSENew->uwIndex = uwIndex;
         LST2_M_StaticAddTail(&_p_stCsaList->hZoneSetEncapsulationList, p_stZSENew);
         uwIndex++;
      }
   }
   if (LST2_M_StaticGetNumberOfElements(&_p_stCsaList->hZoneSetEncapsulationList) > _lNumberOfState)
   {
		M_GameWarningError(E_uwGameBadNumberOfStatesInActivationList);
		Erm_M_ClearLastError(C_ucErmDefaultChannel);
   }
   return bResult;
}

unsigned short fn_uwGetIndexFromZdxIndexList(struct tdstZdxIndexList_ * p_stZdxIndexList)
{
   return( p_stZdxIndexList->uwZdxIndex );
}

struct COL_tdstCollideObject_ *fn_hGetGeometricZdxOfTypeAtIndex(
                  unsigned char ucZoneType,
                  unsigned short uwIndex,
                  struct HIE_tdstSuperObject_* hSuperObj)
{
   struct tdstCollideZdxList_ * p_stGeoZdxList;
   struct tdstZdxList_ * p_stZdxList;
   unsigned short uwI;

   p_stZdxList=(struct tdstZdxList_ *)CS_fn_hGetZdxList(ucZoneType,hSuperObj);

   LST2_M_StaticGetElementNumber(&p_stZdxList->hGeoZdxList,p_stGeoZdxList,uwIndex,uwI);
   return(p_stGeoZdxList->hGeoObj);
}

void fn_vGetAllCharactersInContactWithThisZde(struct HIE_tdstSuperObject_* _hSuperObj, unsigned char _ucModuleOrCharacter, unsigned char _ucChannelNumber, struct HIE_tdstSuperObject_** _hSuperObjTable, unsigned short* _p_uwNumber, unsigned short _wMaterialMask)
{
    int lCurrentNumberOfObjects;
    int lMaxNumberOfObjects;
    struct COL_tdstCollideObject_* hGeoObj;

    lMaxNumberOfObjects = *_p_uwNumber;
    lCurrentNumberOfObjects = 0;

    if (_ucModuleOrCharacter)
    {
        fn_vGetAllCharactersInContactWithThisModuleZde(_hSuperObj, _ucChannelNumber, _hSuperObjTable, _wMaterialMask, lMaxNumberOfObjects, &lCurrentNumberOfObjects);
    }
    else
    {
        hGeoObj = fn_hIsThisZoneActive(_hSuperObj, 2, _ucChannelNumber - 1);
        if (hGeoObj)
        {
            fn_vGetAllCharacterInContactWithThisGeoObj(_hSuperObj, hGeoObj, _hSuperObj->hGlobalMatrix, _hSuperObjTable, _wMaterialMask, lMaxNumberOfObjects, &lCurrentNumberOfObjects);
        }
    }
    *_p_uwNumber = lCurrentNumberOfObjects;
}

void fn_vGetAllCharacterInContactWithThisGeoObj(
   struct HIE_tdstSuperObject_ *_hSuperObj,
   struct COL_tdstCollideObject_ *_hGeoObj,
   struct MAT_tdstTransformation_ *_hMatrix,
   struct HIE_tdstSuperObject_ **_hSuperObjTable,
   GMT_tdxMask _wMaterialMask,
   long _lMaxNumberOfObjects,
   long *_p_lCurrentNumberOfObjects)
{
    struct SECT_tdstListOfSOCharacters_* hCharacterList;
    struct SECT_tdstListOfSOSectorsInCollisionInteraction_* hCollisionList;
    unsigned long ulI, ulJ;
    struct HIE_tdstSuperObject_ *hCharInList;

    int bThisActorIsAProjectile    = fn_ulStandardGameGetCustomBits(M_GetMSHandle(_hSuperObj,StandardGame)) & GAM_C_CustBitProjectile;
    int bNoCollisionWithProjectile = fn_bCollSetGetCharacterNoCollisionZdeWithProjectile(M_GetMSHandle(_hSuperObj,CollSet));



    SECT_M_ForEachCharListInSector(fn_h_SectInfoGetCurrentSector(M_GetMSHandle(_hSuperObj,SectInfo)),hCharacterList,ulI)
    {
        if( *_p_lCurrentNumberOfObjects < _lMaxNumberOfObjects )
        {
            hCharInList = SECT_GetCharacterInList(hCharacterList);
            if( _hSuperObj != hCharInList )
            {
                if( M_ObjectIsActive ((struct tdstEngineObject_ *)HIE_fn_hGetSuperObjectObject(hCharInList)) )
                {
                    {

                        struct tdstCollSet_* hCollSet;
                        if (bThisActorIsAProjectile && ((hCollSet = M_GetMSHandle(hCharInList,CollSet)) != 0) && fn_bCollSetGetCharacterNoCollisionZdeWithProjectile(hCollSet))
                            continue;


                        if (bNoCollisionWithProjectile && (fn_ulStandardGameGetCustomBits(M_GetMSHandle(hCharInList,StandardGame)) & GAM_C_CustBitProjectile))
                            continue;
                    }

                    if( fn_bIsThisZdeInClashWithCharacterZdeOfTypes(_hGeoObj,_hMatrix,hCharInList,_wMaterialMask) )
                    {

                        _hSuperObjTable[(*_p_lCurrentNumberOfObjects)++] = hCharInList;
                    }
                }
            }
        }
        else
        {
            return;
        }
    }

    if( (*_p_lCurrentNumberOfObjects < _lMaxNumberOfObjects) )
    {

        SECT_M_ForEachCollisionNodeInCollisionInteractionList(fn_h_SectInfoGetCurrentSector(M_GetMSHandle(_hSuperObj,SectInfo)),hCollisionList,ulI)
        {
            SECT_M_ForEachCharListInSector(SECT_GetSectorInCollisionList(hCollisionList),hCharacterList,ulJ)
            {
                if( (*_p_lCurrentNumberOfObjects < _lMaxNumberOfObjects) )
                {
                    hCharInList = SECT_GetCharacterInList(hCharacterList);
                    if( M_ObjectIsActive ((struct tdstEngineObject_ *)HIE_fn_hGetSuperObjectObject(hCharInList)) )
                    {
                        {

                            struct tdstCollSet_* hCollSet;
                            if (bThisActorIsAProjectile && ((hCollSet = M_GetMSHandle(hCharInList,CollSet)) != 0) && fn_bCollSetGetCharacterNoCollisionZdeWithProjectile(hCollSet))
                                continue;


                            if (bNoCollisionWithProjectile && (fn_ulStandardGameGetCustomBits(M_GetMSHandle(hCharInList,StandardGame)) & GAM_C_CustBitProjectile))
                                continue;
                        }

                        if( fn_bIsThisZdeInClashWithCharacterZdeOfTypes(_hGeoObj,_hMatrix,hCharInList,_wMaterialMask) )
                        {

                            _hSuperObjTable[(*_p_lCurrentNumberOfObjects)++] = hCharInList;
                        }
                    }
                }
                else
                {
                    return;
                }
            }
        }
    }
}

void fn_vGetAllCharactersInContactWithThisModuleZde(
 struct HIE_tdstSuperObject_ *_hSuperObj,
 unsigned char _ucChannelNumber,
 struct HIE_tdstSuperObject_ **_hSuperObjTable,
 GMT_tdxMask _wMaterialMask,
 long _lMaxNumberOfObjects,
 long *_p_lCurrentNumberofObjects)
{
    struct HIE_tdstSuperObject_ *hModule;
    struct COL_tdstCollideObject_ *hGeoObj;
    void *hPhysical;
    void *hPhyCollSet;

    hModule = fn_hGetSuperObjectInChannel(fn_h3dDataGetChannelSOList(M_GetMSHandle(_hSuperObj,3dData)), _ucChannelNumber);
    if( ! hModule || HIE_fn_ulGetSuperObjectType ( hModule ) != HIE_C_ulPO )
    {
        hModule = fn_hGetZoomSuperObjectInChannel(fn_h3dDataGetChannelSOList(M_GetMSHandle(_hSuperObj,3dData)), (unsigned short)(_ucChannelNumber));
        if ( !hModule || HIE_fn_ulGetSuperObjectType(hModule) != HIE_C_ulPO )
            return;
    }
    hPhysical = HIE_fn_hGetSuperObjectObject(hModule);
    hPhyCollSet = PO_fn_hGetCollideSet(hPhysical);
    if( !hPhyCollSet )
        return;
    hGeoObj = PCS_fn_hGetZdeGeoObjOfPhysicalCollSet(hPhyCollSet);
    if( !hGeoObj )
        return;

    fn_vGetAllCharacterInContactWithThisGeoObj(_hSuperObj,hGeoObj,HIE_fn_hGetSuperObjectGlobalMatrix(hModule),_hSuperObjTable,_wMaterialMask,_lMaxNumberOfObjects,_p_lCurrentNumberofObjects);
}

ACP_tdxBool fn_bIsThisZdeInClashWithCharacterZdeOfTypes(struct COL_tdstCollideObject_ *_hGeoObj,
                                                        struct MAT_tdstTransformation_ *_hMatrix,
                                                        struct HIE_tdstSuperObject_ *_hCharacter,
                                                        GMT_tdxMask _wMaterialMask)
{
    ACP_tdxIndex xI;
    struct tdstZdxIndexList_ *p_stZdxIndex;
    struct tdstZoneSetList_ *p_stZoneSet;
    struct COL_tdstCollideObject_ *hStaticGeoObj;
    void *hPhysical;
    void *hPhyCollSet;
    struct GMT_tdstGameMaterial_ *hMat1, *hMat2;
    struct tdstAChannel_* hChannel;
    ACP_tdxIndex xIndex;
    struct HIE_tdstSuperObject_ *hModule;
    long lType;
    tdeCollSetPrivilegedActivation ePrivilege;
    unsigned short uwCurrentIndexInActivation;


    if (!M_ObjectIsActive((struct tdstEngineObject_ *)HIE_fn_hGetSuperObjectObject(_hCharacter)))
        return FALSE;



    hStaticGeoObj = NULL;
    hPhysical = NULL;
    hPhyCollSet = NULL;
    hMat1 = NULL;
    hMat2 = NULL;
    hChannel = NULL;
    xIndex = 0;
    hModule = NULL;
    lType = 0;
    xI = 0;
    p_stZoneSet = fn_p_stGetCurrentZoneSetOfType2(C_ucTypeZde, _hCharacter);

    if (fn_bIsAllDefaultPrivilegedActivationZoneOfCharacter(C_ucTypeZde, _hCharacter))
    {

        if (p_stZoneSet)
        {
            ZDX_M_ForEachZdxIndexListOfTypeInZoneSet(C_ucTypeZde,p_stZoneSet,p_stZdxIndex,xI)
            {
                hStaticGeoObj = fn_hGetGeometricZdxOfTypeAtIndex(C_ucTypeZde, fn_uwGetIndexFromZdxIndexList(p_stZdxIndex), _hCharacter);
                if (hStaticGeoObj && ((_wMaterialMask == 0) || fn_hIsTypeExistsInGeoObj(hStaticGeoObj, _wMaterialMask)))
                {

                    if (INT_fn_bDetectIntersectGeomObjWithGeomObj(_hGeoObj, _hMatrix, hStaticGeoObj, HIE_fn_hGetSuperObjectGlobalMatrix(_hCharacter), &hMat1, &hMat2))
                    {

                        if ((_wMaterialMask == 0) || GMT_fn_xMultipleTestCollideIdentifierFromGameMaterial(hMat2, _wMaterialMask))
                        {
                            return TRUE;
                        }
                    }
                }
            }
        }
    }
    else
    {
        p_stZdxIndex = (p_stZoneSet ? LST2_M_StaticGetFirstElement( &p_stZoneSet->hZdxIndexList ) : LST2_C_StaticInvalid);
        uwCurrentIndexInActivation = (unsigned short)((p_stZdxIndex == NULL) ? -1 : fn_uwGetIndexFromZdxIndexList(p_stZdxIndex));
        while (xI < fn_lGetZdxListNumberOfElements(C_ucTypeZde, _hCharacter))
        {
            ePrivilege = fn_eGetPrivilegedActivationZoneOfCharacter(C_ucTypeZde, _hCharacter, xI);
            if ((ePrivilege == edmPriviligedActivated) ||
                ((ePrivilege == edmPriviligedDefault) && (uwCurrentIndexInActivation == xI)))
            {
                hStaticGeoObj = fn_hGetGeometricZdxOfTypeAtIndex(C_ucTypeZde, xI, _hCharacter);

                if (hStaticGeoObj && ((_wMaterialMask == 0) || fn_hIsTypeExistsInGeoObj(hStaticGeoObj, _wMaterialMask)))
                {

                    if (INT_fn_bDetectIntersectGeomObjWithGeomObj(_hGeoObj, _hMatrix, hStaticGeoObj, HIE_fn_hGetSuperObjectGlobalMatrix(_hCharacter), &hMat1, &hMat2))
                    {

                        if ((_wMaterialMask == 0) || GMT_fn_xMultipleTestCollideIdentifierFromGameMaterial(hMat2, _wMaterialMask))
                        {
                            return TRUE;
                        }
                    }
                }
            }

            xI++;
            if ((p_stZdxIndex != NULL) && (uwCurrentIndexInActivation < xI))
            {
                p_stZdxIndex = LST2_M_StaticGetNextElement( p_stZdxIndex );
                uwCurrentIndexInActivation = (unsigned short)((p_stZdxIndex == NULL) ? -1 : fn_uwGetIndexFromZdxIndexList(p_stZdxIndex));
            }
        }
    }



    {
        struct tdstObjectsTablesList_* hObjectTable;
        if ((hObjectTable = fn_h3dDataGetCurrentObjectsTable(M_GetMSHandle(_hCharacter, 3dData))) == NULL ||
            fn_bObjectTableHasZde(hObjectTable) == FALSE)
        {
            return FALSE;
        }
    }



    hChannel = fn_h3dDataGetFirstActiveChannel(M_GetMSHandle(_hCharacter, 3dData));
    while (hChannel)
    {
        if (hChannel->hZoomSupObject)
            hModule = hChannel->hZoomSupObject;
        else
            hModule = hChannel->hSupObject;

        lType = HIE_fn_ulGetSuperObjectType(hModule);
        if (lType & (HIE_C_ulPO | HIE_C_ulPO_Mirror))
        {
            hPhysical = HIE_fn_hGetSuperObjectObject(hModule);
            hPhyCollSet = PO_fn_hGetCollideSet(hPhysical);
            if (hPhyCollSet)
            {
                hStaticGeoObj = PCS_fn_hGetZdeGeoObjOfPhysicalCollSet(hPhyCollSet);

                if (hStaticGeoObj && ((_wMaterialMask == 0) || fn_hIsTypeExistsInGeoObj(hStaticGeoObj, _wMaterialMask)))
                {

                    if (INT_fn_bDetectIntersectGeomObjWithGeomObj(_hGeoObj, _hMatrix, hStaticGeoObj, HIE_fn_hGetSuperObjectGlobalMatrix(hModule), &hMat1, &hMat2))
                    {

                        if ((_wMaterialMask == 0) || GMT_fn_xMultipleTestCollideIdentifierFromGameMaterial(hMat2, _wMaterialMask))
                            return TRUE;
                    }
                }
            }
        }
        hChannel = hChannel->p_stNextActiveChannel;
    }
    return FALSE;
}

struct COL_tdstCollideObject_ * ZDX_fn_hGetGeoObjOfTypeAndMatrixFromZdxInfos(
            struct HIE_tdstSuperObject_* _hCharacter,
            unsigned char _ucZoneType,
            unsigned char _ucModuleOrCharacter,
            unsigned char _ucChannelNumber,
            struct MAT_tdstTransformation_ **_p_hMatrix)
{
    struct COL_tdstCollideObject_ * hGeoObj;
    struct HIE_tdstSuperObject_  *hModule, *hModuleIfZoom;
    long                  lType;
    void                 *hPhysical;
    void                 *hPhyCollSet;

    if (_ucModuleOrCharacter)
    {
        hModuleIfZoom = hModule = fn_hGetSuperObjectInChannel(
            fn_h3dDataGetChannelSOList(M_GetMSHandle(_hCharacter, 3dData)), _ucChannelNumber);
        if (!hModule)
            return NULL;
        lType = HIE_fn_ulGetSuperObjectType(hModule);
        if ((lType & (HIE_C_ulPO | HIE_C_ulPO_Mirror)) == 0)
        {
            hModuleIfZoom = fn_hGetSuperObjectInChannel(
                fn_h3dDataGetChannelSOList(M_GetMSHandle(_hCharacter, 3dData)),
                (unsigned short)(_ucChannelNumber + C_wMaskForZoom));
            if (!hModuleIfZoom)
                return NULL;
        }
        hPhysical   = HIE_fn_hGetSuperObjectObject(hModuleIfZoom);
        hPhyCollSet = PO_fn_hGetCollideSet(hPhysical);
        if (!hPhyCollSet)
            return NULL;
        hGeoObj = PCS_fn_hGetGeoObjOfPhysicalCollSet(_ucZoneType, hPhyCollSet);
        if (!hGeoObj)
            return NULL;

        *_p_hMatrix = HIE_fn_hGetSuperObjectGlobalMatrix(hModule);
        return hGeoObj;
    }
    else
    {

        hGeoObj = fn_hIsThisZoneActive(_hCharacter, _ucZoneType, (unsigned char)(_ucChannelNumber - 1));
        if (hGeoObj)
        {
            *_p_hMatrix = HIE_fn_hGetSuperObjectGlobalMatrix(_hCharacter);
            return hGeoObj;
        }
    }
    return NULL;
}

ACP_tdxBool fn_bThisZdeFromOneVsAllZdeFromTwo(
            struct HIE_tdstSuperObject_ *_hCharacterONE,
            unsigned char _ucModuleOrCharacter,
            unsigned char _ucChannelNumber,
            struct HIE_tdstSuperObject_ *_hCharacterTWO,
            GMT_tdxMask _wMaterialMask)
{
   struct MAT_tdstTransformation_ *p_stMatrix;
   struct COL_tdstCollideObject_ *hGeoObj;

   hGeoObj = ZDX_fn_hGetGeoObjOfTypeAndMatrixFromZdxInfos(_hCharacterONE,C_ucTypeZde,_ucModuleOrCharacter,_ucChannelNumber,&p_stMatrix);
   if( !hGeoObj )
      return FALSE;
   return( fn_bIsThisZdeInClashWithCharacterZdeOfTypes(hGeoObj,p_stMatrix,_hCharacterTWO,_wMaterialMask) );
}

ACP_tdxBool fn_bThisZdeFromOneVsThisZdeFromTwo(
            struct HIE_tdstSuperObject_ *_hCharacterONE,
            unsigned char _ucModuleOrCharacterForONE,
            unsigned char _ucChannelNumberForONE,
            struct HIE_tdstSuperObject_ *_hCharacterTWO,
            unsigned char _ucModuleOrCharacterForTWO,
            unsigned char _ucChannelNumberForTWO)
{
   struct MAT_tdstTransformation_ *p_stMatrix1,*p_stMatrix2;
   ACP_tdxHandleOfObject hGeoObj1,hGeoObj2;
   struct GMT_tdstGameMaterial_ *hMat1, *hMat2;

   hGeoObj1 = ZDX_fn_hGetGeoObjOfTypeAndMatrixFromZdxInfos(_hCharacterONE,C_ucTypeZde,_ucModuleOrCharacterForONE,_ucChannelNumberForONE,&p_stMatrix1);
   hGeoObj2 = ZDX_fn_hGetGeoObjOfTypeAndMatrixFromZdxInfos(_hCharacterTWO,C_ucTypeZde,_ucModuleOrCharacterForTWO,_ucChannelNumberForTWO,&p_stMatrix2);
   if( !hGeoObj1 || !hGeoObj2 )
      return FALSE;
   if( INT_fn_bDetectIntersectGeomObjWithGeomObj(hGeoObj1,p_stMatrix1,hGeoObj2,p_stMatrix2,&hMat1,&hMat2) )
      return TRUE;
   else
      return FALSE;
}

void fn_vThisTypeVsThisType(
   struct HIE_tdstSuperObject_* _hCharacter,
   GMT_tdxMask _wCharacterMask,
   GMT_tdxMask _wOthersMask,
   struct HIE_tdstSuperObject_* * _p_hObjectTable,
   unsigned short * _p_uwNumber)
{
   struct SECT_tdstListOfSOCharacters_* hCharacterList;
   struct HIE_tdstSuperObject_* hSOTmp;
   struct SECT_tdstListOfSOSectorsInCollisionInteraction_* hCollisionList;
   unsigned long ulI,ulJ;
   unsigned short uwCurrentNumber = 0;
   unsigned short uwMaxNumber = *_p_uwNumber;

   SECT_M_ForEachCharListInSector(fn_h_SectInfoGetCurrentSector(M_GetMSHandle(_hCharacter,SectInfo)),hCharacterList,ulI)
   {
      hSOTmp = SECT_GetCharacterInList(hCharacterList);
		if( _hCharacter!=hSOTmp )
		{
			if( M_ObjectIsActive ((struct tdstEngineObject_*)HIE_fn_hGetSuperObjectObject(hSOTmp)) )
			{
            if( uwCurrentNumber<uwMaxNumber )
            {
               if( fn_bThisTypeFromOneVsThisTypeFromTwo(_hCharacter,
                  _wCharacterMask,hSOTmp,_wOthersMask) )
               {
                  _p_hObjectTable[uwCurrentNumber++] = hSOTmp;
               }
            }
            else
            {
               *_p_uwNumber = uwMaxNumber;
               return;
            }
         }
      }
   }

   SECT_M_ForEachCollisionNodeInCollisionInteractionList(fn_h_SectInfoGetCurrentSector(M_GetMSHandle(_hCharacter,SectInfo)),hCollisionList,ulI)
   {
      SECT_M_ForEachCharListInSector(SECT_GetSectorInCollisionList(hCollisionList),hCharacterList,ulJ)
      {
         if( uwCurrentNumber<uwMaxNumber )
         {
            hSOTmp = SECT_GetCharacterInList(hCharacterList);
            if( M_ObjectIsActive ((struct tdstEngineObject_*)HIE_fn_hGetSuperObjectObject(hSOTmp)) )
            {
               if( fn_bThisTypeFromOneVsThisTypeFromTwo(_hCharacter,
                  _wCharacterMask,hSOTmp,_wOthersMask) )
               {
                  _p_hObjectTable[uwCurrentNumber++] = hSOTmp;
               }
            }
         }
         else
         {
            *_p_uwNumber = uwMaxNumber;
            return;
         }
      }
   }
   *_p_uwNumber = uwCurrentNumber;
}

ACP_tdxBool fn_bThisTypeFromOneVsThisTypeFromTwo(
            struct HIE_tdstSuperObject_ *_hCharacterONE,
            GMT_tdxMask _wMaterialMaskOfONE,
            struct HIE_tdstSuperObject_ *_hCharacterTWO,
            GMT_tdxMask _wMaterialMaskOfTWO)
{
    ACP_tdxIndex xI;
    struct tdstZdxIndexList_ *p_stZdxIndex;
    struct tdstZoneSetList_ *p_stZoneSet;
    struct COL_tdstCollideObject_ *hGeoObj1;
    void *hPhysical;
    void *hPhyCollSet;
    struct tdstAChannel_* hChannel;
    ACP_tdxIndex xIndex;
    long lType;
    struct HIE_tdstSuperObject_ *hModule;

    tdeCollSetPrivilegedActivation ePrivilege;
    unsigned short uwCurrentIndexInActivation;


    hGeoObj1 = NULL;
    hPhysical = NULL;
    hPhyCollSet = NULL;
    hChannel = NULL;
    xIndex = 0;
    hModule = NULL;
    lType = 0;
    xI = 0;
    p_stZoneSet = fn_p_stGetCurrentZoneSetOfType2(C_ucTypeZde, _hCharacterONE);

    if (fn_bIsAllDefaultPrivilegedActivationZoneOfCharacter(C_ucTypeZde, _hCharacterONE))
    {
        if (p_stZoneSet)
        {
            ZDX_M_ForEachZdxIndexListOfTypeInZoneSet(C_ucTypeZde,p_stZoneSet,p_stZdxIndex,xI)
            {
                hGeoObj1 = fn_hGetGeometricZdxOfTypeAtIndex(C_ucTypeZde, fn_uwGetIndexFromZdxIndexList(p_stZdxIndex), _hCharacterONE);
                if (hGeoObj1 && fn_hIsTypeExistsInGeoObj(hGeoObj1, _wMaterialMaskOfONE))
                {
                    if (fn_bIsThisZdeInClashWithCharacterZdeOfTypes(hGeoObj1, HIE_fn_hGetSuperObjectGlobalMatrix(_hCharacterONE), _hCharacterTWO, _wMaterialMaskOfTWO))
                        return TRUE;
                }
            }
        }
    }
    else
    {
        p_stZdxIndex = (p_stZoneSet ? LST2_M_StaticGetFirstElement( &p_stZoneSet->hZdxIndexList ) : LST2_C_StaticInvalid);
        uwCurrentIndexInActivation = (unsigned short)((p_stZdxIndex == LST2_C_StaticInvalid) ? -1 : fn_uwGetIndexFromZdxIndexList(p_stZdxIndex));
        while (xI < fn_lGetZdxListNumberOfElements(C_ucTypeZde, _hCharacterONE))
        {
            ePrivilege = fn_eGetPrivilegedActivationZoneOfCharacter(C_ucTypeZde, _hCharacterONE, xI);
            if ((ePrivilege == edmPriviligedActivated) ||
                ((ePrivilege == edmPriviligedDefault) && (uwCurrentIndexInActivation == xI)))
            {
                hGeoObj1 = fn_hGetGeometricZdxOfTypeAtIndex(C_ucTypeZde, xI, _hCharacterONE);
                if (hGeoObj1 && fn_hIsTypeExistsInGeoObj(hGeoObj1, _wMaterialMaskOfONE))
                {
                    if (fn_bIsThisZdeInClashWithCharacterZdeOfTypes(hGeoObj1, HIE_fn_hGetSuperObjectGlobalMatrix(_hCharacterONE), _hCharacterTWO, _wMaterialMaskOfTWO))
                        return TRUE;
                }
            }

            xI++;
            if ((p_stZdxIndex != LST2_C_StaticInvalid) && (uwCurrentIndexInActivation < xI))
            {
                p_stZdxIndex = LST2_M_StaticGetNextElement( p_stZdxIndex );
                uwCurrentIndexInActivation = (unsigned short)((p_stZdxIndex == LST2_C_StaticInvalid) ? -1 : fn_uwGetIndexFromZdxIndexList(p_stZdxIndex));
            }
        }
    }


    hChannel = fn_h3dDataGetFirstActiveChannel(M_GetMSHandle(_hCharacterONE, 3dData));
    while (hChannel)
    {
        if (hModule && hChannel->hZoomSupObject)
        {
            hModule = hChannel->hZoomSupObject;
        }
        else
        {
            hModule = hChannel->hSupObject;
        }
        lType = HIE_fn_ulGetSuperObjectType(hModule);
        if (lType & (HIE_C_ulPO | HIE_C_ulPO_Mirror))
        {
            hPhysical = HIE_fn_hGetSuperObjectObject(hModule);
            hPhyCollSet = PO_fn_hGetCollideSet(hPhysical);
            if (hPhyCollSet)
            {
                hGeoObj1 = PCS_fn_hGetZdeGeoObjOfPhysicalCollSet(hPhyCollSet);
                if (hGeoObj1 && fn_hIsTypeExistsInGeoObj(hGeoObj1, _wMaterialMaskOfONE))
                {
                    if (fn_bIsThisZdeInClashWithCharacterZdeOfTypes(hGeoObj1, HIE_fn_hGetSuperObjectGlobalMatrix(hModule), _hCharacterTWO, _wMaterialMaskOfTWO))
                        return TRUE;
                }
            }
        }
        hChannel = hChannel->p_stNextActiveChannel;
    }
    return FALSE;
}

ACP_tdxBool fn_bIsCharacterTWODetectedByThisZddOfCharacterOne(
            struct HIE_tdstSuperObject_ *_hCharacterONE,
            unsigned char _ucModuleOrCharacter,
            unsigned char _ucChannelNumber,
            struct HIE_tdstSuperObject_ *_hCharacterTWO)
{
   struct MAT_tdstTransformation_ * p_stMatrix;
   ACP_tdxHandleOfObject hGeoObj;

   hGeoObj = ZDX_fn_hGetGeoObjOfTypeAndMatrixFromZdxInfos(_hCharacterONE,C_ucTypeZdd,_ucModuleOrCharacter,_ucChannelNumber,&p_stMatrix);
   if( !hGeoObj )
      return FALSE;
   return( fn_bIsCharacterInZdd(hGeoObj,p_stMatrix,_hCharacterTWO) );
}

ACP_tdxBool fn_bIsCharacterTWODetectedByCharacterOne(
            struct HIE_tdstSuperObject_ *_hCharacterONE,
            struct HIE_tdstSuperObject_ *_hCharacterTWO)
{
	ACP_tdxIndex xI;
	struct tdstZdxIndexList_ *p_stZdxIndex;
	struct tdstZoneSetList_ *p_stZoneSet;
	struct COL_tdstCollideObject_ *hGeoObj1;
	void *hPhysical;
	void *hPhyCollSet;
	struct tdstAChannel_* hChannel;
	ACP_tdxIndex xIndex;
	long lType;
	struct HIE_tdstSuperObject_ *hModule;

	tdeCollSetPrivilegedActivation ePrivilege;
	unsigned short uwCurrentIndexInActivation;


	hGeoObj1					= NULL;
	hPhysical					= NULL;
	hPhyCollSet					= NULL;
	hChannel					= NULL;
	xIndex						= 0;
	hModule						= NULL;
	lType						= 0;
	xI							= 0;
	p_stZoneSet					= fn_p_stGetCurrentZoneSetOfType2(C_ucTypeZdd,_hCharacterONE);
	p_stZdxIndex				= (p_stZoneSet ? LST2_M_StaticGetFirstElement( &p_stZoneSet->hZdxIndexList ) : LST2_C_StaticInvalid);
	uwCurrentIndexInActivation	= (unsigned short)((p_stZdxIndex == LST2_C_StaticInvalid) ? -1 : fn_uwGetIndexFromZdxIndexList(p_stZdxIndex));
	while( xI < fn_lGetZdxListNumberOfElements(C_ucTypeZdd,_hCharacterONE) )
	{
		ePrivilege = fn_eGetPrivilegedActivationZoneOfCharacter(C_ucTypeZdd,_hCharacterONE,xI);
		if( (ePrivilege == edmPriviligedActivated) ||
			((ePrivilege == edmPriviligedDefault) && (uwCurrentIndexInActivation == xI)) )
		{
			hGeoObj1 = fn_hGetGeometricZdxOfTypeAtIndex(C_ucTypeZdd,xI,_hCharacterONE);
			if( hGeoObj1 )
			{
				if( fn_bIsCharacterInZdd(hGeoObj1,HIE_fn_hGetSuperObjectGlobalMatrix(_hCharacterONE),_hCharacterTWO) )
					return TRUE;
			}
		}

		xI++;
		if( (p_stZdxIndex != LST2_C_StaticInvalid) && (uwCurrentIndexInActivation < xI) )
		{
			p_stZdxIndex = LST2_M_StaticGetNextElement( p_stZdxIndex );
			uwCurrentIndexInActivation	= (unsigned short)((p_stZdxIndex == LST2_C_StaticInvalid) ? -1 : fn_uwGetIndexFromZdxIndexList(p_stZdxIndex));
		}
	}

	hChannel = fn_h3dDataGetFirstActiveChannel(M_GetMSHandle(_hCharacterONE,3dData));
	while (hChannel)
	{
		if ( hModule && hChannel->hZoomSupObject)
		{
			hModule = hChannel->hZoomSupObject;
		}
		else
		{
			hModule = hChannel->hSupObject;
		}
		lType = HIE_fn_ulGetSuperObjectType(hModule);
		if( lType & (HIE_C_ulPO | HIE_C_ulPO_Mirror ))
		{
			hPhysical = HIE_fn_hGetSuperObjectObject(hModule);
			hPhyCollSet = PO_fn_hGetCollideSet(hPhysical);
			if( hPhyCollSet )
			{
				hGeoObj1 = PCS_fn_hGetZddGeoObjOfPhysicalCollSet( hPhyCollSet );
				if( hGeoObj1  )
				{
					if( fn_bIsCharacterInZdd(hGeoObj1,HIE_fn_hGetSuperObjectGlobalMatrix(hModule),_hCharacterTWO) )
						return TRUE;
				}
			}
		}
	   hChannel = hChannel->p_stNextActiveChannel;
	}
	return FALSE;
}

void fn_vGetAllObjectsInModuleZdd(
   struct HIE_tdstSuperObject_ *hSuperObj,
   unsigned char _ucChannelNumber,
   struct HIE_tdstSuperObject_ * * p_hSuperObjTable,
   long _lNumberMaxOfObjects,
   long * _p_lCurrentNumberOfObjects)
{
	struct HIE_tdstSuperObject_ *hModule,*hModuleIfZoom;
	struct MAT_tdstTransformation_ * p_stMatrix;
	struct COL_tdstCollideObject_ *hGeoObj;
	void *hPhysical;

	hModuleIfZoom = hModule = fn_hGetSuperObjectInChannel( fn_h3dDataGetChannelSOList(M_GetMSHandle(hSuperObj,3dData)),_ucChannelNumber);
	if( !hModule ) return;
	if( HIE_fn_ulGetSuperObjectType(hModule) != HIE_C_ulPO )
	{
		hModuleIfZoom = fn_hGetSuperObjectInChannel( fn_h3dDataGetChannelSOList(M_GetMSHandle(hSuperObj,3dData)),(unsigned short)(_ucChannelNumber+C_wMaskForZoom));
		if( !hModuleIfZoom ) return;
	}

	hPhysical = HIE_fn_hGetSuperObjectObject(hModuleIfZoom);

	hGeoObj = PCS_fn_hGetZddGeoObjOfPhysicalCollSet( PO_fn_hGetCollideSet(hPhysical) );
	if( !hGeoObj )
		return;

	p_stMatrix = HIE_fn_hGetSuperObjectGlobalMatrix(hModule);
	fn_vDetectAllObjectsInThisModule(hSuperObj,hGeoObj,p_stMatrix,p_hSuperObjTable,_lNumberMaxOfObjects,_p_lCurrentNumberOfObjects);
}

void fn_vDetectAllObjectsInThisModule(
   struct HIE_tdstSuperObject_ *_hCharacter,
   ACP_tdxHandleOfObject _hModule,
   struct MAT_tdstTransformation_ * _p_stMatrix,
   struct HIE_tdstSuperObject_ * * _p_hSuperObjTable,
   long _lMaxNumberOfObjects,
   long * _lCurrentNumberOfObjects)
{
	struct SECT_tdstListOfSOCharacters_* hCharacterList;
	struct SECT_tdstListOfSOSectorsInActivityInteraction_* hActivityList;
	long i,j;
	struct HIE_tdstSuperObject_ *hCharInList;



	SECT_M_ForEachCharListInSector(fn_h_SectInfoGetCurrentSector(M_GetMSHandle(_hCharacter,SectInfo)),hCharacterList,i)
	{
		hCharInList = SECT_GetCharacterInList(hCharacterList);
		if( _hCharacter != hCharInList )
		{
			if( M_ObjectIsActive ((struct tdstEngineObject_*)HIE_fn_hGetSuperObjectObject(hCharInList)) )
			{
				if( fn_bIsCharacterInZdd(_hModule,_p_stMatrix,hCharInList) )
				{
					if( (*_lCurrentNumberOfObjects)< _lMaxNumberOfObjects )
					{
						_p_hSuperObjTable[(*_lCurrentNumberOfObjects)++] = hCharInList;
					}
					else
						break;
				}
			}
		}
	}

	if( *_lCurrentNumberOfObjects < _lMaxNumberOfObjects )
	{

		SECT_M_ForEachActivityNodeInActivityInteractionList(fn_h_SectInfoGetCurrentSector(M_GetMSHandle(_hCharacter,SectInfo)),hActivityList,i)
		{
			if( *_lCurrentNumberOfObjects < _lMaxNumberOfObjects )
			{
				SECT_M_ForEachCharListInSector(SECT_GetSectorInActivityList(hActivityList),hCharacterList,j)
				{
					hCharInList = SECT_GetCharacterInList(hCharacterList);
					if( M_ObjectIsActive ((struct tdstEngineObject_*)HIE_fn_hGetSuperObjectObject(hCharInList)) )
					{
						if( fn_bIsCharacterInZdd(_hModule,_p_stMatrix,hCharInList) )
						{
							if( *_lCurrentNumberOfObjects < _lMaxNumberOfObjects )
							{
								_p_hSuperObjTable[(*_lCurrentNumberOfObjects)++] = hCharInList;
							}
							else
								break;
						}
					}
				}
			}
			else
				break;
		}
	}
}

void fn_vGetAllObjectsInZdd(struct HIE_tdstSuperObject_ *_hSuperObj,
							unsigned char _ucModuleOrCharacter,
							unsigned char _ucChannelNumber,
							struct HIE_tdstSuperObject_ * * _p_hSuperObjTable,
							unsigned short * _p_uwNumber)
{
   struct COL_tdstCollideObject_ *hGeoObj;
   long lMaxNumberOfObjects;
   long lCurrentNumberOfObjects;

   lMaxNumberOfObjects = (long)(*_p_uwNumber);
   lCurrentNumberOfObjects = 0;

   if( _ucModuleOrCharacter )
   {
      fn_vGetAllObjectsInModuleZdd(_hSuperObj,_ucChannelNumber,_p_hSuperObjTable,lMaxNumberOfObjects,&lCurrentNumberOfObjects);
   }
   else
   {

      hGeoObj = fn_hIsThisZoneActive(_hSuperObj,C_ucTypeZdd,(unsigned char)(_ucChannelNumber-1));
      if( hGeoObj )
      {
         fn_vDetectAllObjectsInThisModule(_hSuperObj,hGeoObj,HIE_fn_hGetSuperObjectGlobalMatrix(_hSuperObj),_p_hSuperObjTable,lMaxNumberOfObjects,&lCurrentNumberOfObjects);
      }
   }
   *_p_uwNumber = (unsigned short)lCurrentNumberOfObjects;
}

struct COL_tdstCollideObject_* fn_hMakeOneObjectFromManyZdx(unsigned char _ucZoneType, struct HIE_tdstSuperObject_* _hCharacter)
{
    return fn_hMakeOneObjectFromManyOthers(_ucZoneType, _hCharacter,
        (struct COL_tdstCollideObject_*)g_hCollisionGeoObj);
}

struct COL_tdstCollideObject_* fn_hStaticMakeOneObjectFromManyZdx(unsigned char _ucZoneType, struct HIE_tdstSuperObject_* _hCharacter)
{
    return fn_hMakeOneObjectFromManyOthers(_ucZoneType, _hCharacter,
        (struct COL_tdstCollideObject_*)g_hStaticCollisionGeoObj);
}

struct COL_tdstCollideObject_ *fn_hMakeOneObjectFromManyOthers(unsigned char _ucZoneType, struct HIE_tdstSuperObject_* _hCharacter, struct COL_tdstCollideObject_ *_hTargetObject)
{
    short xIndex;
    struct COL_tdstCollideObject_ *a10_hTable[10];
    struct COL_tdstCollideObject_ *hGeoObj;
    short xI;
    struct tdstZdxIndexList_ *p_stZdxIndex;
    struct tdstZoneSetList_ *p_stZoneSet;
    unsigned char ePrivilege;
    unsigned short uwCurrentIndexInActivation;

    xIndex = 0;
    hGeoObj = NULL;
    p_stZoneSet = fn_p_stGetCurrentZoneSetOfType2(_ucZoneType, _hCharacter);
    if (fn_bIsAllDefaultPrivilegedActivationZoneOfCharacter(_ucZoneType, _hCharacter))
    {
        if (p_stZoneSet)
        {
            ZDX_M_ForEachZdxIndexListOfTypeInZoneSet(_ucZoneType, p_stZoneSet, p_stZdxIndex, xI)
            {
                hGeoObj = fn_hGetGeometricZdxOfTypeAtIndex(_ucZoneType, fn_uwGetIndexFromZdxIndexList(p_stZdxIndex), _hCharacter);
                if (hGeoObj && xIndex < 10) a10_hTable[xIndex++] = hGeoObj;
            }
        }
    }
    else
    {
        xI = 0;
        p_stZdxIndex = (p_stZoneSet ? LST2_M_StaticGetFirstElement(&p_stZoneSet->hZdxIndexList) : LST2_C_StaticInvalid);
        uwCurrentIndexInActivation = (unsigned short)((p_stZdxIndex == LST2_C_StaticInvalid) ? -1 : fn_uwGetIndexFromZdxIndexList(p_stZdxIndex));
        while (xI < fn_lGetZdxListNumberOfElements(_ucZoneType, _hCharacter))
        {
            ePrivilege = fn_eGetPrivilegedActivationZoneOfCharacter(_ucZoneType, _hCharacter, xI);
            if ((ePrivilege == 1) || ((ePrivilege == 0) && (uwCurrentIndexInActivation == xI)))
            {
                hGeoObj = fn_hGetGeometricZdxOfTypeAtIndex(_ucZoneType, xI, _hCharacter);
                if (hGeoObj && xIndex < 10) a10_hTable[xIndex++] = hGeoObj;
            }
            xI++;
            if ((p_stZdxIndex != LST2_C_StaticInvalid) && (uwCurrentIndexInActivation < xI))
            {
                p_stZdxIndex = LST2_M_StaticGetNextElement(p_stZdxIndex);
                uwCurrentIndexInActivation = (unsigned short)((p_stZdxIndex == LST2_C_StaticInvalid) ? -1 : fn_uwGetIndexFromZdxIndexList(p_stZdxIndex));
            }
        }
    }
    COL_fn_hTransformTableOfObjectInOneObjectForGAM(_hTargetObject, a10_hTable, xIndex);
    return _hTargetObject;
}

void fn_vFirstTimeInitCollisionGeometricObject(void)
{
    short hElement;

    COL_vCreateCollideObject((struct COL_tdstCollideObject_**)&g_hCollisionGeoObj, 30, 4);
    COL_vCreateElementSpheres((struct COL_tdstCollideObject_*)g_hCollisionGeoObj, &hElement, 10);
    COL_vCreateElementAlignedBoxes((struct COL_tdstCollideObject_*)g_hCollisionGeoObj, &hElement, 10);
    COL_vEndModifyObject((struct COL_tdstCollideObject_*)g_hCollisionGeoObj);

    COL_vCreateCollideObject((struct COL_tdstCollideObject_**)&g_hStaticCollisionGeoObj, 30, 4);
    COL_vCreateElementSpheres((struct COL_tdstCollideObject_*)g_hStaticCollisionGeoObj, &hElement, 10);
    COL_vCreateElementAlignedBoxes((struct COL_tdstCollideObject_*)g_hStaticCollisionGeoObj, &hElement, 10);
    COL_vEndModifyObject((struct COL_tdstCollideObject_*)g_hStaticCollisionGeoObj);
}

unsigned char fn_eGetPrivilegedActivationZoneOfCharacter(unsigned char ucZoneType,
                                                         void *hCharacter, short xIndex)
{
   register struct tdstCollSet_* hCollSet = M_GetMSHandle(hCharacter,CollSet);

   if( hCollSet )
      return( CS_fn_eGetPrivilegedActivationZone(ucZoneType,hCollSet,xIndex) );

   return 3;
}

ACP_tdxBool fn_bIsAllDefaultPrivilegedActivationZoneOfCharacter(unsigned char ucZoneType,
                                                                void *hCharacter)
{
   register struct tdstCollSet_* hCollSet = M_GetMSHandle(hCharacter,CollSet);

   if( hCollSet )
      return((ACP_tdxBool)( CS_fn_ulGetPrivilegedActivationZoneInCollSet(ucZoneType,hCollSet) == 0 ));

   return TRUE;
}

int fn_lGetZdxListNumberOfElements(unsigned char ucZoneType, struct HIE_tdstSuperObject_* hSuperObj)
{
    struct tdstZdxList_* hZdxList;
    hZdxList = CS_fn_hGetZdxList(ucZoneType, hSuperObj);
    return hZdxList ? hZdxList->hGeoZdxList.lNumberOfElementsSLk : 0;
}

unsigned short fn_uwGetIndexFromZdxIndexList(struct tdstZdxIndexList_ * p_stZdxIndexList);
static __inline
struct tdstAChannel_* fn_h3dDataGetChannelSOList(struct tdst3dData_* h_3dData)
{
	return (h_3dData->hArrayOfChannels);
}

struct tdstZoneSetEncapsulation_* fn_p_stCreateZoneSetEncapsulation(void)
{
    struct tdstZoneSetEncapsulation_* p_stZSE;

    p_stZSE = (struct tdstZoneSetEncapsulation_*)
        M_p_GameMallocInHLM(sizeof(struct tdstZoneSetEncapsulation_));
    p_stZSE->hNextBrotherSLk = NULL;
    p_stZSE->p_stZoneSetList = NULL;
    p_stZSE->uwIndex = 0;
    return p_stZSE;
}
