#ifndef __SPO_HIESPOBJ_H__
#define __SPO_HIESPOBJ_H__

#include "MAT/matsp.h"
#include "MAT/matsprot.h"
#include "MAT/matspscl.h"
#include "PO/Specif/PhObjs.h"
#include "acp_base.h"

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

__inline float MAT_M_xGetMaxScale(struct MAT_tdstTransformation_* _hTransform)
{
    if ((unsigned int)(_hTransform->eType - MAT_eTransform_Identity) <= 1 || _hTransform->eType == MAT_eTransform_Rotation)
        return 1.0f;
    return MAT_fn_xGetMaxScaleNonOpt(_hTransform);
}

#define HIE_C_ulActor	0x00000002

#endif
