#ifndef __GAM_ACTIONS_3DDATA_H__
#define __GAM_ACTIONS_3DDATA_H__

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
#include "GAM/Actions/CollSet.h"
#include "GAM/Actions/Dynam.h"
#include "GAM/Actions/MSSound.h"
#include "GAM/Actions/MSWay.h"
#include "GAM/Actions/MS_Micro.h"
#include "GAM/Actions/MSlight.h"
#include "GAM/Actions/SectInfo.h"
#include "GAM/TYPECAM.H"
#include "GAM/Actions/cineinfo.h"
#include "GAM/Family.h"
#include "GAM/GameEng.h"
#include "GAM/GameMenu2D/DisplayMenu2D.h"
#include "GAM/ObjsTbls.h"
#include "GAM/PlayAnim/Interpol/a3x_mem.h"
#include "GAM/SOL.h"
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

struct CINE_tdstCine_;
struct HIE_tdstSuperObject_;
struct MAT_tdstTransformation_;
struct tdst3dData_;
struct tdstEngineObject_;

extern float g_fGlobalAccelerationFactorForAnims;

unsigned char CINE_fn_bIsCinePlaying(struct CINE_tdstCine_* hCine);
ACP_tdxBool fn_b3dDataCanComputeBrain(struct HIE_tdstSuperObject_* _hCharacter);
int fn_b3dDataGetUserEventFlag(struct tdst3dData_* h_3dData, unsigned char _ucFlagIndex, struct MAT_tdstTransformation_* _p_stPosition);
int fn_bSubAnimRunning(struct HIE_tdstSuperObject_* _hCharacter);
int fn_bTestCustomBitSubAnim(struct HIE_tdstSuperObject_* _hCharacter, long ulNumberOfSubAnim, unsigned int ulBitNumber);
int fn_bTestSubAnim(struct HIE_tdstSuperObject_* _hCharacter, long ulNumberOfSubAnim);
int fn_bTestSubAnimNearEnd(struct HIE_tdstSuperObject_* _hCharacter, long ulNumberOfSubAnim);
struct tdst3dData_* fn_h_3dDataRealAlloc(void);
unsigned int fn_ul3dDataSizeOf(void);
void fn_v3dDataCopyClone(struct tdstEngineObject_* _p_stObjectDest, struct tdstEngineObject_* _p_stObjectSrc);
void fn_v3dDataDesinit(struct tdstEngineObject_* p_stObject, enum tdeObjectTreeInit_ eObjectInit);
void fn_v3dDataFactorFrameRate(struct tdst3dData_* _h3dData, unsigned int _ulFactor100);
void fn_v3dDataFree(struct tdstEngineObject_* p_stObject);
void fn_v3dDataInit(struct tdstEngineObject_* p_stObject, enum tdeObjectTreeInit_ eObjectInit);
void fn_v3dDataInitValueSAI(struct tdst3dData_* h_3dData);
void fn_v3dDataSetBrainComputationFrequency(struct tdst3dData_* h_3dData, unsigned char _ucFrequency);
void fn_v3dDataSetFrameRate(struct tdst3dData_* h_3dData, unsigned char ucFrameRate);
void fn_v3dDataSetGlobalAccelerationFactor(float fFactor);
void fn_v3dDataSetLightComputationFrequency(struct tdst3dData_* h_3dData, unsigned char _ucFrequency);
void fn_v3dDataSetUserEventFlag(struct tdst3dData_* h_3dData, unsigned char _ucFlagIndex, int _bSet, struct MAT_tdstTransformation_* _p_stPosition);
void fn_v3dDataUpdateBrainCounter(struct HIE_tdstSuperObject_* _hCharacter);
void fn_vAddSubAnimation(struct HIE_tdstSuperObject_* _hCharacter, long ulNumberOfSubAnim, unsigned char bStop, unsigned int ulLoop, unsigned char bMerge, float xFrame);
void fn_vAllocArrayOfElts3d(struct tdst3dData_* h_3dData, unsigned short _wNumberOfElts3d);
void fn_vFreeArrayOfElts3d(struct tdst3dData_* h_3dData);
void fn_vRemoveAllSubAnimations(struct HIE_tdstSuperObject_* _hCharacter);
void fn_vRemoveSubAnimation(struct HIE_tdstSuperObject_* _hCharacter, long ulNumberOfSubAnim);
void fn_vSetCustombitSubAnim(struct HIE_tdstSuperObject_* _hCharacter, long ulNumberOfSubAnim, unsigned int ulBitNumber, int bValue);
void fn_vStopSubAnimationAtEnd(struct HIE_tdstSuperObject_* _hCharacter, long ulNumberOfSubAnim);

static __inline
struct tdstAChannel_* fn_h3dDataGetFirstActiveChannel(struct tdst3dData_* h_3dData)
{
	return h_3dData->hFirstActiveChannel;
}

#endif
