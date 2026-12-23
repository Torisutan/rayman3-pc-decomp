#ifndef __SPO_HIESPOBJ_H__
#define __SPO_HIESPOBJ_H__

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
#include "AI/AIGame/ConvFild.h"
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
#include "LST/LstDef2.h"
#include "MAT/matspscl.h"
#include "MEC/DNMCame.h"
#include "MEC/DNMMTH.h"
#include "MEC/MECBase.h"
#include "MOR/specif/morph.h"
#include "MTH/MTH_Real.h"
#include "PO/Specif/PhObjs.h"
#include "SCT/Sectdraw.h"
#include "SCT/Sectmir.h"
#include "SPO/HieDef.h"
#include "SPO/HieDraw.h"
#include "AI/AIBase/Specif/ActTable.h"
#include "GLI/Specif/cache.h"
#include "SCT/Sector.h"
#include "SPO/HieConst.h"

struct COL_tdstCollideObject_;
struct GEO_tdstGeometricObject_;
struct HIE_tdstSuperObject_;
struct MAT_tdstTransformation_;
struct MTH3D_tdstVector_;
struct tdstPhysicalCollSet_;

struct HIE_tdstPickInfo_ {
    struct HIE_tdstSuperObject_* hSprObject;
    struct GEO_tdstGeometricObject_* hGeoObject;
    struct COL_tdstCollideObject_* hCollideObject;
    struct PIC_tdstPickedObject_ stPickedObject;
};

#define HIE_M_vPopMatrix() \
    if (HIE_g_lNbMatrixInStack) { \
        HIE_g_lNbMatrixInStack--; \
        g_p_stCurrentMatrix = HIE_g_hCurrentMatrix = HIE_g_a_hMatrixStack[HIE_g_lNbMatrixInStack - 1]; \
    }

extern unsigned int g_ulSpoMask;
extern short g_xFixIndex;
extern unsigned char SHW_g_bCurrentlyDrawingShadow;
extern struct MAT_tdstTransformation_ PS2_MatStack[51];
extern unsigned int PS2_MatStackIndex;
extern int gd_hFixSPOSave[32];
extern struct MAT_tdstTransformation_* g_pstMatrix;
extern unsigned char gd_ucContextOfSPOSave[32];
extern struct HIE_tdstSuperObject_* gd_hFixSPO[32];

struct COL_tdstCollideObject_* PCS_fn_hGetZdrGeoObjOfPhysicalCollSet(struct tdstPhysicalCollSet_* _hPCS);
void HIE_fn_SO_SetSuperImposedClipping(struct HIE_tdstSuperObject_* _hSO, int _lTop, int _lLeft, int _lBottom, int _lRight);
void HIE_fn_SO_SwitchSuperImposedTab(int lParam);
void HIE_fn_SO_UnsetSuperImposedClipping(struct HIE_tdstSuperObject_* _hSO);
void HIE_fn_SO_vClearSuperimposedFlag(struct HIE_tdstSuperObject_* _hSO);
void HIE_fn_SO_vSetOutLineMode(struct HIE_tdstSuperObject_* _hSO, unsigned char bMode, unsigned int ulColor);
void HIE_fn_SO_vSetSuperimposedFlag(struct HIE_tdstSuperObject_* _hSO);
struct HIE_tdstSuperObject_* HIE_fn_hForceGetSuperObjectNextBrother(struct HIE_tdstSuperObject_* _hSprObj);
struct HIE_tdstSuperObject_* HIE_fn_hForceGetSuperObjectPrevBrother(struct HIE_tdstSuperObject_* _hSprObj);
struct HIE_tdstSuperObject_* HIE_fn_hGetChildNumber(struct HIE_tdstSuperObject_* _hParent, int _lNumber);
struct HIE_tdstSuperObject_* HIE_fn_hGetElementFormFixViewport(ACP_tdxIndex xIndex);
struct MAT_tdstTransformation_* HIE_fn_pGetCurrentInCamCoordsMatrix(void);
struct MAT_tdstTransformation_* HIE_fn_pGetCurrentInCamCoordsMatrixFastPS2(void);
struct HIE_tdstSuperObject_* HIE_fn_p_stCreateSuperObjectTab(int lSize);
void HIE_fn_vApplyFunctionOnHierarchy(struct HIE_tdstSuperObject_* _hSprObj, void (*_fn_vApplyFunction)(struct HIE_tdstSuperObject_*));
void HIE_fn_vChangeFather(struct HIE_tdstSuperObject_* _hSprObj, struct HIE_tdstSuperObject_* _hNewFather, ACP_tdxBool _bAtHead);
void HIE_fn_vComputeNewRelativeMatrix(struct HIE_tdstSuperObject_* _hSprObj);
void HIE_fn_vInitGlobalMatrixFrameCounter(int lValue);
void HIE_fn_vInitPS2MatStack(void);
void HIE_fn_vInvalidateAllGlobalMatrices(void);
void HIE_fn_vInvalidateHierarchy(struct HIE_tdstSuperObject_* _hSprObj);
void HIE_fn_vInvalidateOneGlobalMatrix(struct HIE_tdstSuperObject_* _hSprObj);
void HIE_fn_vIsolate(struct HIE_tdstSuperObject_* _hSprObj);
void HIE_fn_vPushMatrix(struct HIE_tdstSuperObject_* _hSprObj);
int HIE_fn_vRecUpdateGlobalMatrix(struct HIE_tdstSuperObject_* hSO);
void HIE_fn_vRefreshHierarchy(struct HIE_tdstSuperObject_* _hSprObj);
void HIE_fn_vStartPS2MatStack(void);
void HIE_fn_vUpdateGlobalMatrix(struct HIE_tdstSuperObject_* hSO);
void MAT_M_vApplyOnVertex(struct MTH3D_tdstVector_* VectDest, struct MAT_tdstTransformation_* _hTransform, struct MTH3D_tdstVector_* VectA);
short fn_xIntersectSegmentWithRepositioningSuperObject(struct MTH3D_tdstVector_* p_stVertexA, struct MTH3D_tdstVector_* p_stVectAB, struct HIE_tdstSuperObject_* _hSprObj, struct HIE_tdstPickInfo_* p_stPickInfo, short* p_xNbPickInfo);

#define HIE_C_ulActor	0x00000002

#define HIE_fn_vInvalidateSuperObject(hSuperObject) {(*hSuperObject)=HIE_C_InvalidSuperObject;}

static __inline ACP_tdxBool HIE_fn_SO_bHasNoTransformationMatrix(struct HIE_tdstSuperObject_ *_hSO)
{
	return (ACP_tdxBool) (_hSO->ulFlags & HIE_C_Flag_ulNoTransformationMatrix);
}

static __inline unsigned long HIE_fn_SO_ulGetFlags( struct HIE_tdstSuperObject_ *_hSO )
{
	return _hSO->ulFlags;
}

static __inline ACP_tdxBool HIE_fn_bIsGlobalMatrixValid(struct HIE_tdstSuperObject_ *_hSprObj)
{
	long lFrame;

	lFrame = HIE_M_xGetSuperObjectMember(_hSprObj,lLastComputeFrame);
	return (ACP_tdxBool) (lFrame == HIE_gs_lCurrentFrame || lFrame == HIE_C_lCounterNotValid);
}

static __inline MTH_tdxReal HIE_fn_fGetSuperObjectTransparenceLevel(struct HIE_tdstSuperObject_ *_hSuperObj)
{
	return( HIE_M_xGetSuperObjectMember( _hSuperObj,fTransparenceLevel ) );
}

static __inline long HIE_fn_hGetIndexFromSuperObjectTabAndElement(struct HIE_tdstSuperObject_ *_hTab, struct HIE_tdstSuperObject_ *_hElement)
{
	return _hElement-_hTab;
}

static __inline struct HIE_tdstSuperObject_ *HIE_fn_hGetSuperObjectFirstChild(struct HIE_tdstSuperObject_ *_hSprObj)
{
	return HIE_M_hFirstChild(_hSprObj);
}

static __inline long HIE_fn_lGetSuperObjectDrawMask(struct HIE_tdstSuperObject_ *_hSprObj)
{
	return HIE_M_xGetSuperObjectMember(_hSprObj, lDrawModeMask);
}

static __inline unsigned long HIE_fn_ulGetSuperObjectType(struct HIE_tdstSuperObject_ *_hSprObj)
{
    return HIE_M_xGetSuperObjectMember(_hSprObj,ulTypeOfLinkedObject);
}

static __inline void HIE_fn_vValidateGlobalMatrix(struct HIE_tdstSuperObject_ *_hSprObj)
{
	HIE_M_vSetSuperObjectMember(_hSprObj, lLastComputeFrame, HIE_gs_lCurrentFrame);
}

__inline float MAT_M_xGetMaxScale(struct MAT_tdstTransformation_* _hTransform)
{
    if ((unsigned int)(_hTransform->eType - MAT_eTransform_Identity) <= 1 || _hTransform->eType == MAT_eTransform_Rotation)
        return 1.0f;
    return MAT_fn_xGetMaxScaleNonOpt(_hTransform);
}

#endif
