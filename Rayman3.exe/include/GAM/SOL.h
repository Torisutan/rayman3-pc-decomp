#ifndef __GAM_SOL_H__
#define __GAM_SOL_H__

#include "AI/AIGame/ConvFild.h"
#include "MAT/matsp.h"
#include "MAT/matsprot.h"
#include "MTH/MTH3d.h"

struct DNM_stDynamics;
struct HIE_tdstSuperObject_;
struct MAT_tdstTransformation_;
struct MTH3D_tdstVector_;
struct MTH4D_tdstVector_;
struct WP_tdstWayPoint_;

enum tdeSOL_ObjPersistence_ {
    eSOL_UnknownPersistence = 0,
    eSOL_Persistent = 1,
    eSOL_NonPersistent = 2,
};

enum tdeSOL_ObjType_ {
    eSOL_Error = 0,
    eSOL_SPO = 1,
    eSOL_Character = 2,
    eSOL_Waypoint = 3,
};

struct tdstSuperObjectLinks_ {
    struct HIE_tdstSuperObject_* h_SPORef;
    struct MAT_tdstTransformation_ POS_SPO_Init;
    unsigned int ulNbLinkedObjects;
    unsigned int ulNbLinksAllocated;
    int LinkedObj;
    enum tdeSOL_ObjType_* eTypeOfLinkedObj;
    struct MAT_tdstTransformation_* POS_InitOfLinkedObj;
    enum tdeSOL_ObjPersistence_* ePersistenceOfLinkedObj;
};

extern int HIE_gs_lCurrentFrame;
extern unsigned int g_bNoInterpolationForThisSPOMove;
extern int GAM_a_hSolTableOfMovedOnesInTrame[150];
extern struct MTH3D_tdstVector_ GAM_a_stSolTableOfMoves[150];
extern unsigned char GAM_g_ucNbMovedOnes;

unsigned int GAM_AlreadyReferencedInSOLinks(struct tdstSuperObjectLinks_* _hSOL, void* _pLinkedObj);
unsigned char GAM_fn_bIsMovedOne(struct HIE_tdstSuperObject_* _hSpo, struct MTH3D_tdstVector_* _p_stMove);
void GAM_fn_vAddMovedOneToTable(struct HIE_tdstSuperObject_* _hSpo, struct MTH3D_tdstVector_* _p_stMove);
void GAM_fn_vAddObjetToSOLinks(struct tdstSuperObjectLinks_* _hSOL, void* _pLinkedObj, enum tdeSOL_ObjType_ _eType, struct MAT_tdstTransformation_* p_MatrixInit, enum tdeSOL_ObjPersistence_ _ePersistence);
void GAM_fn_vDeleteObjetFromSOLinks(struct tdstSuperObjectLinks_* _hSOL, unsigned int ulPos);
void GAM_fn_vReAllocSOL(struct tdstSuperObjectLinks_* _hSOL, unsigned int Increment);
void GLIPS2_vSetNoInterpolationForSPO(struct HIE_tdstSuperObject_*);
void MTH4D_fn_vCopy3DTo4DVector(struct MTH4D_tdstVector_*, struct MTH3D_tdstVector_*);
void MTH4D_fn_vCopy4DTo3DVector(struct MTH3D_tdstVector_*, struct MTH4D_tdstVector_*);
struct tdstSuperObjectLinks_* SOL_SearchSOLFromSPO(struct HIE_tdstSuperObject_* _hSPO);
int fn_b_ObjectAlreadyTreatedWithSPO(int _iNbOfTreatedObjects, void** _p_a_TreatedObjects, void* hObject);
void fn_vReinitSOL(struct tdstSuperObjectLinks_* _hSOL);
void fn_vReinitSOLRotation(struct tdstSuperObjectLinks_* _hSOL);
void fn_vReinitSOLTranslation(struct tdstSuperObjectLinks_* _hSOL);
void fn_v_RotateMechanicsLinkedToOneSPO(struct DNM_stDynamics* _p_stDynamic, struct MAT_tdstTransformation_* _p_Transformation);
void fn_v_RotateOneCharacterLinkedToOneSPO(struct HIE_tdstSuperObject_* _hPerso, struct MAT_tdstTransformation_* _p_Transformation);
void fn_v_RotateOneSpoLinkedToOneSPO(struct HIE_tdstSuperObject_* _hLinkedSpo, struct MAT_tdstTransformation_* p_Transformation);
void fn_v_SetOneSpoImmediateTeleportation(struct HIE_tdstSuperObject_* _hLinkedSpo, struct MTH3D_tdstVector_* _p_stTranslation);
void fn_v_SetRotationMechanicsImmediateTeleportation(struct DNM_stDynamics* _p_stDynamic, struct HIE_tdstSuperObject_* _p_stSpo, struct MTH3D_tdstVector_* _p_stI, struct MTH3D_tdstVector_* _p_stJ, struct MTH3D_tdstVector_* _p_stK);
void fn_v_SetRotationOneCharacterImmediateTeleportation(struct HIE_tdstSuperObject_* _hPerso, struct MTH3D_tdstVector_* _p_stI, struct MTH3D_tdstVector_* _p_stJ, struct MTH3D_tdstVector_* _p_stK);
void fn_v_TranslateMechanicsImmediateTeleportation(struct DNM_stDynamics* _p_stDynamic, struct MTH3D_tdstVector_* _p_stVector);
void fn_v_TranslateOneCharacterImmediateTeleportation(struct HIE_tdstSuperObject_* _hPerso, struct MTH3D_tdstVector_* _p_stTranslation);
void fn_v_TranslateOneCharacterWithMechanicsImmediateTeleportation(struct HIE_tdstSuperObject_* _hPerso, struct MTH3D_tdstVector_* _p_stTranslation);
void fn_v_TranslateOneSpoImmediateTeleportation(struct HIE_tdstSuperObject_* _hLinkedSpo, struct MTH3D_tdstVector_* _p_stTranslation);
void fn_v_TranslateOneWaypointImmediateTeleportation(struct WP_tdstWayPoint_* _hWP, struct MTH3D_tdstVector_* _p_stTranslation);
void fn_v_TranslateSOL(struct tdstSuperObjectLinks_* _hSOL, struct MTH3D_tdstVector_* _p_stTranslation);

__inline void MAT_M_vGetTranslation(struct MAT_tdstTransformation_* _hMatrix, struct MTH3D_tdstVector_* _p_stTrans)
{
    ((int*)_p_stTrans)[0] = *(int*)&((struct MTH3D_tdstVector_*)&_hMatrix->stTransformMatrix.stCol_3)->xX; ((int*)_p_stTrans)[1] = *(int*)&((struct MTH3D_tdstVector_*)&_hMatrix->stTransformMatrix.stCol_3)->xY; ((int*)_p_stTrans)[2] = *(int*)&((struct MTH3D_tdstVector_*)&_hMatrix->stTransformMatrix.stCol_3)->xZ;
}

__inline void MAT_M_vSetTranslation(struct MTH4D_tdstVector_* p_stDest, struct MTH3D_tdstVector_* p_stSrc)
{
    *(int*)&p_stDest->xX = *(int*)&p_stSrc->xX; *(int*)&p_stDest->xY = *(int*)&p_stSrc->xY; *(int*)&p_stDest->xZ = *(int*)&p_stSrc->xZ;
}

#endif
