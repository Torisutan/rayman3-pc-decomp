#ifndef __AI_AIGAME_PROCRAY2_H__
#define __AI_AIGAME_PROCRAY2_H__

#include "AI/AIGame/EnumProc.h"

struct HIE_tdstSuperObject_;
struct MAT_tdstTransformation_;
struct MTH3D_tdstVector_;
struct WP_tdstWayPoint_;
struct tdstGetSetParam_;
struct tdstNodeInterpret_;
struct tdstSuperObjectLinks_;

extern float TEXT_gaf_FloatParameters[10];
extern int TEXT_gai_IntParameters[10];
extern char TEXT_gc_ViewportFixed;

void DEMO_fn_vAllocateMemory(void);
void DEMO_fn_vAskToLoadDemo(char*);
void DEMO_fn_vLoadFromFile(char*);
void DEMO_fn_vPrepareForRead(int);
void DEMO_fn_vSetMapToLoadWhenDemoFinished(char*);
void DEMO_fn_vSetTestInputDuringDemo(int);
struct tdstNodeInterpret_* fn_p_stACTSetRangeValue(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stActiveJoystickAnal(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stBaseFrequenceForMenu(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stCallSubRoutine(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stCapabilityProcedure(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stCode4AirPointsProcedures(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stCode4ChangeCaractere(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stCode4FormateTexte(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stCode4InternalLights(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stCode4MagicPointsProcedures(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stFixePositionFade(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stFreezeAnim(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stManageFrame(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stMiscProcOnTypeOfWP(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stPS2SetLanguageProc(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stPlayAutoDemo(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stPlayDemo(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stRLIProcedure(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stReinitGraphProcedure(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stSHWSetDynShadow(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stSOLEdit(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stSPOChangeSighting(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stSPORotate(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stSPORotateToIdentity(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stSPOSuperimpoed(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stSaveSinusEffectContext(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stSetCharacterMaskedForResearch(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stSetCinemascopeRatio(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stSetCoordWP(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stSetDiscreetSpeed(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stSetLight(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stSetLocalLight(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stSetLocalLightOnOff(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stSetOutlineMode(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stSetRadiusWP(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stSetSOLCoordinates_SOLParam(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stSetSOLCoordinates_SPOParam(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stSetSPOCoordinates(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stSetScrollSpeed(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stSetTooFarLimit(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stSetTransparencyZone(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stSetZDxSize(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stSortArray(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stSubAnimProc(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stTextIntegerParameter(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stTextRealParameter(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stTextSuperImposed(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stToggleCinemascope(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stTractionFactorProcedure(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stTurnToPosition(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stWPSetRangeValue(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
void fn_vComputeRotationMatrix(int iProcId, float xRelativeAngle, struct MTH3D_tdstVector_* pstAxis, struct MAT_tdstTransformation_* hRotationMatrix);
struct tdstNodeInterpret_* fn_v_RotateObjectsLinkedToSpos(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stParam, struct MAT_tdstTransformation_* p_stLocalSPORotation, struct HIE_tdstSuperObject_* _hSpo, unsigned char _ucNbArrays);
struct tdstNodeInterpret_* fn_v_TranslateObjectsLinkedToSpos(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stParam, struct MTH3D_tdstVector_* _p_stTranslation, struct HIE_tdstSuperObject_* _hSpo, unsigned char _ucNbArrays);
void fn_v_TranslateSOL_FromWhere(struct tdstSuperObjectLinks_* _hSOL, struct MTH3D_tdstVector_* _p_stCoordinatesAfter, enum tdeProcedureId_ _eProcId);
int fni_CompareFloatGreater(void* _pv_Elem1, void* _pv_Elem2);
int fni_CompareFloatLess(void* _pv_Elem1, void* _pv_Elem2);
int fni_CompareIntegerGreater(void* _pv_Elem1, void* _pv_Elem2);
int fni_CompareIntegerLess(void* _pv_Elem1, void* _pv_Elem2);
void fn_v_RotateOneWayPointLinkedToOneSPO(struct WP_tdstWayPoint_* _hWP, struct MAT_tdstTransformation_* p_Transformation);

__inline float AI_xCrossComponent(float _xA, float _xB, float _xC, float _xD)
{
    float _xResult;
    _xResult = _xA * _xB - _xC * _xD;
    return _xResult;
}

#endif
