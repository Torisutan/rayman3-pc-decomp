#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include "AI.h"
#include "COL.h"
#include "ERM.h"
#include "FIL.h"
#include "GAM.h"
#include "GEO.h"
#include "GLI.h"
#include "GMT.h"
#include "HMU.h"
#include "IPO.h"
#include "ISI.h"
#include "MAT.h"
#include "MMG.h"
#include "PCS.h"
#include "PLD.h"
#include "PO.h"
#include "SAI.h"
#include "SCT.h"
#include "SPO.h"
#include "TMP.h"
#include "GAM/Actions/Dynam.h"
#include "GAM/Actions/MSSound.h"
#include "GLI/Specif/light_st.h"

void Erm_fn_v_PrintErrMsg(char* p_cTxt1, char* p_cTxt2) {}
void Erm_fn_v_PrintErrMsgWithPersonalMsg(char* p_cTxt1, char* p_cTxt2, char* p_cTxt3) {}
void FUN_00401100() {}
void GLI_vRemoveLights(void) {}
void GLI_vRemoveScissors(void) {}
void GLI_vSetLensFlareRef(struct HIE_tdstSuperObject_ *hSprObj) {}
void GLI_xComputeLightForObject(struct GEO_tdstGeometricObject_ *p_stObj, struct GEO_tdstColor_ *Tab_stColor, long bShadows) {}
void GLI_xGetMaterialSpecularCoef(ACP_tdxHandleOfMaterial hMaterial, int* p_lSpecularExponent, struct GEO_tdstColor_* p_stColor) {}
void GLI_xSetMaterialSpecularCoef(ACP_tdxHandleOfMaterial hMaterial, int lSpecularExponent, struct GEO_tdstColor_* p_stColor) {}
void Mmg_fn_cCheckAlignmentValidity(void) {}
void PLA_fn_vCleanMorphTargets(struct tdstEngineObject_* p_stObject) {}
void ProcessOldMovieEffect(void) {}
void SND_fn_vChangeVolumeSound(int s32_Handle, int s32_Volume, int s32_TypeId, int s32_ObjectId) {}
void SND_fn_vSetDopplerFactorSound(long lFactor) {}
void SND_fn_vSetMusicFadeOut(float xFadeOut) {}
void SND_fn_vSetStereoSound(int iStereo) {}
void fn_vLightSavedValueSAI(struct tdstMSLight_* h_MSLight) {}
void fn_vMSSoundSavedValueSAI(struct tdstMSSound_* h_MSSound) {}
void fn_vSecondPassOfMindLoading(struct AI_tdstMind_* p_stMind, ACP_tdxBool _bPersoInFix, enum tdeObjectTreeInit_ _eObjectInit) {}
void __stdcall FUN_0043a5a0(void *p_vUnknown) {}

int fn_s32RetObjectCoordinateNull(void) { return 0; }
long GLI_fn_lGetCurrentDisplayMode(void) { return 0; }
struct _SND_tdstBlockEvent* SND_fn_pstGetLastEventForObjectTypeSound(int s32_TypeId) { return NULL; }
int fn_bBbStartMonitoring(void) { return 0; }
int fn_bBbStopMonitoring(void) { return 0; }
long GLI_DRV_bEndScene(void) { return 1; }
long GLI_fn_iSaveCurrentDisplayMode(void) { return 1; }
long GLI_fn_lGetDisplayModeDescription(long lMode, char *szName) { return 1; }
long GLI_fn_lGetNumberOfDisplayModes(void) { return 1; }
long GLI_fn_lRequestNewDisplayMode(long lSlot) { return 1; }
long GLI_fn_vSetBrightness(long lValue) { return 1; }
long GLI_lIsDisplayModeAvailable(long lSlot) { return 1; }
long GLI_fn_lGetBrightness(void) { return 100; }

struct COL_tdstCollideObject_* PCS_fn_hGetZdmGeoObjOfPhysicalCollSet(struct tdstPhysicalCollSet_* _hPhyCollSet)
{
    return PCS_M_hGetZdmGeoObjOfPhysicalCollSet(_hPhyCollSet);
}

struct COL_tdstCollideObject_* PCS_fn_hGetZddGeoObjOfPhysicalCollSet(struct tdstPhysicalCollSet_* _hPhyCollSet)
{
    return PCS_M_hGetZddGeoObjOfPhysicalCollSet(_hPhyCollSet);
}

struct COL_tdstCollideObject_* PCS_fn_hGetZdeGeoObjOfPhysicalCollSet(struct tdstPhysicalCollSet_* _hPhyCollSet)
{
    return PCS_M_hGetZdeGeoObjOfPhysicalCollSet(_hPhyCollSet);
}

struct COL_tdstCollideObject_* PCS_fn_hGetZdrGeoObjOfPhysicalCollSet(struct tdstPhysicalCollSet_* _hPhyCollSet)
{
    return PCS_M_hGetZdrGeoObjOfPhysicalCollSet(_hPhyCollSet);
}

struct GEO_tdstVisualSet_* PO_fn_hGetVisualSet(struct PO_tdstPhysicalObject_* _hPhysicalObject)
{
    return _hPhysicalObject->_hVisualSet;
}

struct tdstPhysicalCollSet_* PO_fn_hGetCollideSet(struct PO_tdstPhysicalObject_* _hPhysicalObject)
{
    return _hPhysicalObject->_hCollideSet;
}

struct GEO_tdstBoundingSphere_* PO_fn_hGetBoundingVolume(struct PO_tdstPhysicalObject_* _hPhysicalObject)
{
    return (struct GEO_tdstBoundingSphere_*)_hPhysicalObject->_hVisualBoundingVolume;
}

int IPO_fn_hGetRadiosity(struct IPO_tdstInstanciatedPhysicalObject_* _hInstanciatedPhysicalObject)
{
    return (int)_hInstanciatedPhysicalObject->_hCurrentRadiosity;
}

void IPO_fn_vSetRadiosity(struct IPO_tdstInstanciatedPhysicalObject_* _hInstanciatedPhysicalObject, ACP_tdxHandleToRadiosity _hRadiosity)
{
    _hInstanciatedPhysicalObject->_hCurrentRadiosity = _hRadiosity;
}

int fn_xMSSoundGetBackGroundDistance(struct tdstMSSound_* h_MSSound)
{
    return h_MSSound->stRollOff.rDistBackGround;
}

void fn_vDynamSetDynamics(struct tdstDynam_* h_Dynam, struct DNM_stDynamics* p_stDynam)
{
    h_Dynam->p_stDynamics = p_stDynam;
}

void fn_vDynamSetParsingDatas(struct tdstDynam_* h_Dynam, struct DNM_stParsingDatas* p_stParsingDatas)
{
    h_Dynam->p_stParsingDatas = p_stParsingDatas;
}

float GLI_fn_xFogGetNear(struct GLI_tdstLight_* p_stLight)
{
    return p_stLight->xNear;
}

float GLI_fn_xFogGetFar(struct GLI_tdstLight_* p_stLight)
{
    return p_stLight->xFar;
}

void GLI_xGetLightColor(struct GLI_tdstLight_* p_stLight, struct GEO_tdstColor_* p_stColor)
{
    *p_stColor = p_stLight->stColor;
}

void GLI_xSetMaterialType(ACP_tdxHandleOfMaterial hMaterial, unsigned int xMType)
{
    hMaterial->ulMaterialType = xMType;
}

struct MTH3D_tdstVector_ *COL_fn_pGetCenterPointOfBoundingSphere(struct COL_tdstBoundingSphere_ *_hBoundingSphere)
{
    return &_hBoundingSphere->stCenterPoint;
}

MTH_tdxReal COL_fn_xGetRadiusOfBoundingSphere(struct COL_tdstBoundingSphere_ *_hBoundingSphere)
{
    return _hBoundingSphere->xRadius;
}

ACP_tdxIndex ISI_fn_xGetNbLOD(ACP_tdxHandleToRadiosity hRLI)
{
    return ((struct ISI_tdstISI_*)hRLI)->xNbISILOD;
}

void GEO_vSetGameMaterialOfIndexedCone(ACP_tdxHandleOfObject hObject, ACP_tdxHandleOfElement hElement, ACP_tdxIndex xNumberOfCone, struct GMT_tdstGameMaterial_* hMaterial)
{
    GEO_vSetVisualMaterialOfIndexedCone(hObject, hElement, xNumberOfCone, (struct GLI_tdstMaterial_*)hMaterial);
}

void GEO_vGetGameMaterialOfIndexedTriangles(ACP_tdxHandleOfObject hObject, ACP_tdxHandleOfElement hElement, struct GMT_tdstGameMaterial_* *p_hMaterial)
{
    COL_vGetGameMaterialOfIndexedTriangles((struct COL_tdstCollideObject_*)hObject, hElement, p_hMaterial);
}

int fn_bObjectPositionNull(int s32_ObjectId, int s32_ChannelId, struct _stVector* pst_Vector)
{
    int b_Answer = 0;

    if (pst_Vector != NULL)
    {
        pst_Vector->f32x = 0.0f;
        pst_Vector->f32y = 0.0f;
        pst_Vector->f32z = 0.0f;
        b_Answer = 1;
    }
    return b_Answer;
}

void Erm_fn_vSetWndHdl4Request(HWND hWin)
{
    void FUN_0043e620(int _lValue);
    FUN_0043e620((int)hWin);
}

void FUN_0044e900(void)
{
    void DEMO_fn_vDesInitGame(void);
    DEMO_fn_vDesInitGame();
}

void FUN_0045dc00(void *p_vBlock)
{
    TMP_M_Free(p_vBlock);
}

void fn_vFreeMorphListElement(void *p_stMorphList)
{
    TMP_M_Free(p_stMorphList);
}

unsigned char FUN_0055ac80(char *_p_szStartPath, char *_p_szFileName)
{
    unsigned char __cdecl FIL_fn_bValidatePath(char *_p_szStartPath, char *_p_szFileName);
    return FIL_fn_bValidatePath(_p_szStartPath, _p_szFileName);
}

struct COL_tdstCollideObject_* fn_hGetCollideZdxOfTypeAtIndex(unsigned char ucZoneType, unsigned short uwIndex, struct HIE_tdstSuperObject_* hSuperObj)
{
    struct COL_tdstCollideObject_ *fn_hGetGeometricZdxOfTypeAtIndex(unsigned char ucZoneType,unsigned short uwIndex,struct HIE_tdstSuperObject_ * hSuperObj);
    return fn_hGetGeometricZdxOfTypeAtIndex(ucZoneType, uwIndex, hSuperObj);
}

ACP_tdxBool fn_bIsInFix(struct tdstEngineObject_* p_stObject)
{
    return PLD_fn_bIsInFix(p_stObject);
}

unsigned char CINE_fn_bIsCinePlaying(struct CINE_tdstCine_* hCine)
{
    unsigned char CINE_bCheckEndAllActors(struct CINE_tdstCine_* hCine);
    return CINE_bCheckEndAllActors(hCine);
}

void GLI_fn_SinusEffect_vSetFreqMesh(int _lXFreq, int _lYFreq, int _lZFreq)
{
    void GLI_fn_SinusEffect_vSetFreq(long _lXFreq, long _lYFreq, long _lZFreq);
    GLI_fn_SinusEffect_vSetFreq(_lXFreq, _lYFreq, _lZFreq);
}

void __cdecl fn_vInsertDsgvarOneDsgVarInSAI(char *p_MyVarAddr, enum tdeDsgVarTypeId_ eDsgVarType, SAI_tdeFlags eFlags)
{
    void fn_vInsertOneDsgVarInSAI(void *p_vAddr, enum tdeDsgVarTypeId_ eDsgVarType, SAI_tdeFlags eFlags);
    fn_vInsertOneDsgVarInSAI(p_MyVarAddr, eDsgVarType, eFlags);
}

void GEO_xComputeObjectSphereBox(ACP_tdxHandleOfObject hObject, struct MTH3D_tdstVector_* p_stCenter, float* p_xRadius)
{
    GEO_fn_vAddObjectToSphere(hObject, p_stCenter, p_xRadius);
}

void GEO_fn_vUpdateMinMaxBoxWithPoint(struct MTH3D_tdstVector_* p_stMinPoint, struct MTH3D_tdstVector_* p_stMaxPoint, struct MTH3D_tdstVector_* p_stPoint)
{
    COL_fn_vUpdateMinMaxBoxWithPoint(p_stMinPoint, p_stMaxPoint, p_stPoint);
}

void HIE_fn_vComputeNewRelativeScaleMatrix(struct HIE_tdstSuperObject_* _hSprObj)
{
    HIE_fn_vComputeNewRelativeMatrix(_hSprObj);
}

void HIE_fn_vPopMatrix(void)
{
    HIE_fn_bPopMatrix();
}

void HIE_fn_vPopOnCameraMatrixStack()
{
    ACP_tdxBool HIE_fn_bPopOnCameraMatrixStack(void);
    HIE_fn_bPopOnCameraMatrixStack();
}

ACP_tdxBool INT_fn_bGetInclusionPointInGeometricObject(struct MTH3D_tdstVector_ *p_stPoint, struct COL_tdstCollideObject_ *p_stGeomObj)
{
    ACP_tdxBool INT_fn_bGetInclusionPointInCollideObject(struct MTH3D_tdstVector_ *p_stPoint, struct COL_tdstCollideObject_ *p_stGeomObj);
    return INT_fn_bGetInclusionPointInCollideObject(p_stPoint, p_stGeomObj);
}

void __cdecl FIL_PC_fn_vSearchOneDirectory(struct FIL_tdstFileNameList_* hFileNameList, char *szPattern, unsigned long ulAttrib)
{
    void __cdecl FIL_fn_vSearchInFile(struct FIL_tdstFileNameList_* hFileNameList, char *szPattern, unsigned long ulAttrib);
    FIL_fn_vSearchInFile(hFileNameList, szPattern, ulAttrib);
}

void POS_fn_vSetIdentityMatrix(struct MAT_tdstTransformation_* _hMatrix)
{
    MAT_fn_vSetIdentity(_hMatrix);
}

void MAT_fn_vApplyOnVertexInlined(struct MTH3D_tdstVector_* VectDest, struct MAT_tdstTransformation_* _hTransform, struct MTH3D_tdstVector_* VectA)
{
    MAT_fn_vApplyOnVertex(VectDest, _hTransform, VectA);
}

void POS_fn_vMulMatrixVertex(struct MTH3D_tdstVector_ *_p_stDest, struct MAT_tdstTransformation_* _hMatrix, struct MTH3D_tdstVector_ *_p_stSource)
{
    MAT_fn_vApplyOnVertex(_p_stDest, _hMatrix, _p_stSource);
}

void POS_fn_vMulMatrixVector(struct MTH3D_tdstVector_ *_p_stDest, struct MAT_tdstTransformation_* _hMatrix, struct MTH3D_tdstVector_ *_p_stSource)
{
    MAT_fn_vApplyOnVector(_p_stDest, _hMatrix, _p_stSource);
}

void POS_fn_vRotateVector(struct MTH3D_tdstVector_ *_p_stDest, struct MAT_tdstTransformation_* _hMatrix, struct MTH3D_tdstVector_ *_p_stSource)
{
    MAT_fn_vRotateVector(_p_stDest, _hMatrix, _p_stSource);
}

void POS_fn_vInvertMatrix(struct MAT_tdstTransformation_* _hDest, struct MAT_tdstTransformation_* _hSource)
{
    MAT_fn_vInvert(_hDest, _hSource);
}

void POS_fn_vInvertIsoMatrix(struct MAT_tdstTransformation_* _hDest, struct MAT_tdstTransformation_* _hSource)
{
    MAT_fn_vInvertRotation(_hDest, _hSource);
}

void POS_fn_vMulMatrixMatrix(struct MAT_tdstTransformation_* _hDest, struct MAT_tdstTransformation_* _hA, struct MAT_tdstTransformation_* _hB)
{
    MAT_fn_vCompose(_hDest, _hA, _hB);
}

void POS_fn_vRotatePositionAroundAxis(struct MAT_tdstTransformation_* _hPos, struct MTH3D_tdstVector_* _p_stAxisVector, MTH_tdxReal _xAngle)
{
    void MAT_fn_vRotateAroundAxis(struct MAT_tdstTransformation_* _hTransform, struct MTH3D_tdstVector_* _p_stAxisVector, float _xAngle);
    MAT_fn_vRotateAroundAxis(_hPos, _p_stAxisVector, _xAngle);
}

void POS_fn_vGetRotationMatrix(struct MAT_tdstTransformation_* _hMatrix, struct MTH3D_tdstVector_ *_p_stI, struct MTH3D_tdstVector_ *_p_stJ, struct MTH3D_tdstVector_ *_p_stK)
{
    MAT_fn_vGetRotationVectors(_hMatrix, _p_stI, _p_stJ, _p_stK);
}

void POS_fn_vSetRotationMatrix(struct MAT_tdstTransformation_* _hMatrix, struct MTH3D_tdstVector_ *_p_stI, struct MTH3D_tdstVector_ *_p_stJ, struct MTH3D_tdstVector_ *_p_stK)
{
    MAT_fn_vSetRotationVectors(_hMatrix, _p_stI, _p_stJ, _p_stK);
}

MTH_tdxReal POS_fn_xGetMaxScale(struct MAT_tdstTransformation_* _hMatrix)
{
    MTH_tdxReal MAT_fn_xGetMaxScale(struct MAT_tdstTransformation_ *_hTransform);
    return MAT_fn_xGetMaxScale(_hMatrix);
}

char* Strchr(char* p_cString, int cChar)
{
    return strchr(p_cString, cChar);
}

FILE* s_fopen(const char* szFileName, const char* szMode)
{
    return fopen(szFileName, szMode);
}

#ifdef _WIN32
int strcasecmp(const char* szString1, const char* szString2)
{
    return _stricmp(szString1, szString2);
}
#endif
