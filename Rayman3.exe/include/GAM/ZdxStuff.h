#ifndef __GAM_ZDXSTUFF_H__
#define __GAM_ZDXSTUFF_H__

#include <stdlib.h>

#include "AI/AIBase/AI_Struc.h"
#include "MTH/MTH3d.h"
#include "AI/AIBase/GSParam.h"
#include "AI/AIBase/ActParam.h"
#include "AI/AIBase/ActTable.h"
#include "AI/AIGame/EnumVar.h"
#include "MAT/matsp.h"
#include "MAT/matsprot.h"
#include "GAM/Objinit.h"
#include "AI/AIBase/DsgMem.h"
#include "AI/AIGame/EnumAct.h"
#include "AI/AIGame/EnumCond.h"
#include "AI/AIGame/EnumFild.h"
#include "AI/AIGame/EnumFunc.h"
#include "AI/AIGame/EnumKey.h"
#include "AI/AIGame/EnumOper.h"
#include "AI/AIGame/EnumProc.h"
#include "AI/AIBase/StrIntel.h"
#include "AI/AIBase/WParc.h"
#include "AI/AIBase/WPgraphe.h"
#include "GAM/GameMenu2D/SoundMenu2D.h"
#include "GAM/Micros.h"
#include "acp_base.h"
#include "AI/AIGame/Procedur.h"
#include "COL/CollGO.h"
#include "COL/CollObj.h"
#include "COL/OctreeGO.h"
#include "GAM/Actions/3dData.h"
#include "GAM/Actions/CollSet.h"
#include "GAM/Actions/Dynam.h"
#include "GAM/Actions/MSSound.h"
#include "GAM/Actions/MSWay.h"
#include "GAM/Actions/MS_Micro.h"
#include "GAM/Actions/MSlight.h"
#include "GAM/Actions/SectInfo.h"
#include "GAM/Actions/StdGame.h"
#include "GAM/TYPECAM.H"
#include "GAM/Actions/cineinfo.h"
#include "GAM/ChanList.h"
#include "GAM/CineDef.h"
#include "GAM/Family.h"
#include "GAM/GameEng.h"
#include "GAM/GameMenu2D/DisplayMenu2D.h"
#include "GAM/ObjsTbls.h"
#include "GAM/PlayAnim/Interpol/a3x_mem.h"
#include "GAM/PlayAnim/PlayAnim.h"
#include "GAM/SOL.h"
#include "GAM/STRUCTUR/Anim_s.h"
#include "GAM/STRUCTUR/Specif/Elem_3d.h"
#include "GAM/State.h"
#include "GEO/GEO_Ed/GeoObjEd.h"
#include "GEO/GeoObj.h"
#include "GMT/GmtFunc.h"
#include "IPO/IPO_RLI.h"
#include "IPT/IPT_Str.h"
#include "MEC/DNMCame.h"
#include "MEC/DNMMTH.h"
#include "MEC/MECBase.h"
#include "MOR/specif/morph.h"
#include "PO/Specif/PhObjs.h"
#include "SCT/Sectdraw.h"
#include "SCT/Sectmir.h"
#include "SCT/Sector.h"
#include "SPO/HieDraw.h"
#include "AI/AIBase/Specif/ActTable.h"
#include "GLI/Specif/cache.h"
#include "MEC/MECTools.h"

struct COL_tdstCollideObject_;
struct GMT_tdstGameMaterial_;
struct HIE_tdstSuperObject_;
struct MAT_tdstTransformation_;
struct tdstCsaList_;
struct tdstPhysicalCollSet_;

extern int g_hCollisionGeoObj;
extern int g_hStaticCollisionGeoObj;

void qsort(void*, unsigned int, unsigned int, int (*)(void*, void*));
struct COL_tdstCollideObject_* PCS_fn_hGetZdeGeoObjOfPhysicalCollSet(struct tdstPhysicalCollSet_* _hPhyCollSet);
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
void fn_vGetAllObjectsInZdd(struct HIE_tdstSuperObject_* _hSuperObj, unsigned char _ucModuleOrCharacter, unsigned char _ucChannelNumber, struct HIE_tdstSuperObject_** _p_hSuperObjTable, unsigned short* _p_uwNumber);
void fn_vThisTypeVsThisType(struct HIE_tdstSuperObject_* _hCharacter, unsigned short _wCharacterMask, unsigned short _wOthersMask, struct HIE_tdstSuperObject_** _p_hObjectTable, unsigned short* _p_uwNumber);
void fn_vUpdateCurrentActivationForCharacter(struct HIE_tdstSuperObject_* _hCharacter);

__inline struct HIE_tdstSuperObject_* fn_hGetChannelModule(struct tdstAChannel_* _hChannel)
{
    return _hChannel->hZoomSupObject ? _hChannel->hZoomSupObject : _hChannel->hSupObject;
}

#endif
