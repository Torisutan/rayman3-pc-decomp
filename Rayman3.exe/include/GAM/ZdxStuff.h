#ifndef __GAM_ZDXSTUFF_H__
#define __GAM_ZDXSTUFF_H__

#include <stdlib.h>

#include "SCT/Sector.h"

struct COL_tdstCollideObject_;
struct GMT_tdstGameMaterial_;
struct HIE_tdstSuperObject_;
struct MAT_tdstTransformation_;
struct tdstCsaList_;

extern int g_hCollisionGeoObj;
extern int g_hStaticCollisionGeoObj;

void qsort(void*, unsigned int, unsigned int, int (*)(void*, void*));
ACP_tdxBool fn_bThisZdeFromOneVsThisZdeFromTwo(struct HIE_tdstSuperObject_* _hCharacterONE, unsigned char _ucModuleOrCharacterForONE, unsigned char _ucChannelNumberForONE, struct HIE_tdstSuperObject_* _hCharacterTWO, unsigned char _ucModuleOrCharacterForTWO, unsigned char _ucChannelNumberForTWO);
struct COL_tdstCollideObject_* ZDX_fn_hGetGeoObjOfTypeAndMatrixFromZdxInfos(struct HIE_tdstSuperObject_* _hCharacter, unsigned char _ucZoneType, unsigned char _ucModuleOrCharacter, unsigned char _ucChannelNumber, struct MAT_tdstTransformation_** _p_hMatrix);
int fn_bHadToCorrectActivationList(struct tdstCsaList_* _p_stCsaList);
ACP_tdxBool fn_bIsCharacterTWODetectedByCharacterOne(struct HIE_tdstSuperObject_* _hCharacterONE, struct HIE_tdstSuperObject_* _hCharacterTWO);
ACP_tdxBool fn_bIsCharacterTWODetectedByThisZddOfCharacterOne(struct HIE_tdstSuperObject_* _hCharacterONE, unsigned char _ucModuleOrCharacter, unsigned char _ucChannelNumber, struct HIE_tdstSuperObject_* _hCharacterTWO);
ACP_tdxBool fn_bIsThisZdeInClashWithCharacterZdeOfTypes(struct COL_tdstCollideObject_* _hGeoObj, struct MAT_tdstTransformation_* _hMatrix, struct HIE_tdstSuperObject_* _hCharacter, unsigned short _wMaterialMask);
ACP_tdxBool fn_bThisTypeFromOneVsThisTypeFromTwo(struct HIE_tdstSuperObject_* _hCharacterONE, unsigned short _wMaterialMaskOfONE, struct HIE_tdstSuperObject_* _hCharacterTWO, unsigned short _wMaterialMaskOfTWO);
ACP_tdxBool fn_bThisZdeFromOneVsAllZdeFromTwo(struct HIE_tdstSuperObject_* _hCharacterONE, unsigned char _ucModuleOrCharacter, unsigned char _ucChannelNumber, struct HIE_tdstSuperObject_* _hCharacterTWO, unsigned short _wMaterialMask);
struct COL_tdstCollideObject_* fn_hGetCollideZdxOfTypeAtIndex(unsigned char ucZoneType, unsigned short uwIndex, struct HIE_tdstSuperObject_* hSuperObj);
struct GMT_tdstGameMaterial_* fn_hIsTypeExistsInGeoObj(struct COL_tdstCollideObject_* _hGeoObj, unsigned short _wMaterialMask);
struct COL_tdstCollideObject_* fn_hMakeOneObjectFromManyOthers(unsigned char _ucZoneType, struct HIE_tdstSuperObject_* _hCharacter, struct COL_tdstCollideObject_* _hTargetObject);
struct COL_tdstCollideObject_* fn_hMakeOneObjectFromManyZdx(unsigned char _ucZoneType, struct HIE_tdstSuperObject_* _hCharacter);
struct COL_tdstCollideObject_* fn_hStaticMakeOneObjectFromManyZdx(unsigned char _ucZoneType, struct HIE_tdstSuperObject_* _hCharacter);
int fn_iCmpZoneSetIndex(void* p_stZSE1, void* p_stZSE2);
int fn_lGetZdxListNumberOfElements(unsigned char ucZoneType, struct HIE_tdstSuperObject_* hSuperObj);
void fn_vDetectAllObjectsInThisModule(struct HIE_tdstSuperObject_* _hCharacter, struct COL_tdstCollideObject_* _hModule, struct MAT_tdstTransformation_* _p_stMatrix, struct HIE_tdstSuperObject_** _p_hSuperObjTable, int _lMaxNumberOfObjects, int* _lCurrentNumberOfObjects);
void fn_vFirstTimeInitCollisionGeometricObject(void);
void fn_vGetAllCharacterInContactWithThisGeoObj(struct HIE_tdstSuperObject_* _hSuperObj, struct COL_tdstCollideObject_* _hGeoObj, struct MAT_tdstTransformation_* _hMatrix, struct HIE_tdstSuperObject_** _hSuperObjTable, unsigned short _wMaterialMask, int _lMaxNumberOfObjects, int* _p_lCurrentNumberOfObjects);
void fn_vGetAllCharactersInContactWithThisModuleZde(struct HIE_tdstSuperObject_* _hSuperObj, unsigned char _ucChannelNumber, struct HIE_tdstSuperObject_** _hSuperObjTable, unsigned short _wMaterialMask, int _lMaxNumberOfObjects, int* _p_lCurrentNumberofObjects);
void fn_vGetAllCharactersInContactWithThisZde(struct HIE_tdstSuperObject_* _hSuperObj, unsigned char _ucModuleOrCharacter, unsigned char _ucChannelNumber, struct HIE_tdstSuperObject_** _hSuperObjTable, unsigned short* _p_uwNumber, unsigned short _wMaterialMask);
void fn_vThisTypeVsThisType(struct HIE_tdstSuperObject_* _hCharacter, unsigned short _wCharacterMask, unsigned short _wOthersMask, struct HIE_tdstSuperObject_** _p_hObjectTable, unsigned short* _p_uwNumber);
void fn_vUpdateCurrentActivationForCharacter(struct HIE_tdstSuperObject_* _hCharacter);
struct COL_tdstCollideObject_* fn_hIsThisZoneActive(struct HIE_tdstSuperObject_* _hCharacter, unsigned char _ucZoneType, unsigned char _ucZoneNumber);

#define C_ucTypeZdm                          (unsigned char)1
#define ZDX_M_ForEachZdxIndexListOfTypeInZoneSet(_ZoneType,_hZoneSet,_hZdxIndexList,_i) \
	LST2_M_StaticForEachElementOf(&_hZoneSet->hZdxIndexList, _hZdxIndexList, _i)

__inline struct HIE_tdstSuperObject_* fn_hGetChannelModule(struct tdstAChannel_* _hChannel)
{
    return _hChannel->hZoomSupObject ? _hChannel->hZoomSupObject : _hChannel->hSupObject;
}

#endif
