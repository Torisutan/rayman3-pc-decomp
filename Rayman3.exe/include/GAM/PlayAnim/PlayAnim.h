#ifndef __GAM_PLAYANIM_PLAYANIM_H__
#define __GAM_PLAYANIM_PLAYANIM_H__

#include <string.h>

#include "MTH/MTH3d.h"
#include "Mat/matsprot.h"
#include "GAM/Actions/3dData.h"

struct CINE_tdstCineActor_;
struct GEO_tdstGeometricObject_;
struct GLI_tdstMaterial_;
struct GLI_tdstTexture_;
struct HIE_tdstSuperObject_;
struct LST2_tdstAnchorToCHN_tdxHandleToMorphElementDyn;
struct LST2_tdstAnchorToCINE_tdxHandleToChannelLinkDyn;
struct MOR_stMorphObject_;
struct MTH3D_tdstMatrix_;
struct MTH3D_tdstVector_;
struct PO_tdstPhysicalObject_;
struct stMorphData;
struct tdstAChannel_;
struct tdstAnim3d_;
struct tdstElement3d_;
struct tdstEngineObject_;
struct tdstFamilyList_;
struct tdstObjectsTablesList_;
struct tdstState_;

struct CINE_tdstChannelLink_ {
    struct HIE_tdstSuperObject_* hSPOLinked;
    int lIndexOfChannel;
    struct CINE_tdstChannelLink_* hNextBrotherDyn;
    struct CINE_tdstChannelLink_* hPrevBrotherDyn;
    struct LST2_tdstAnchorToCINE_tdxHandleToChannelLinkDyn* hFatherDyn;
};

struct GEO_tdstDeformationBorder_ {
    struct MTH3D_tdstVector_ stLinkNeutralPosition;
    struct MTH3D_tdstMatrix_ stLinkNeutralOrientation;
    int p_xVertexTable;
    unsigned short uwNumberOfVertices;
    unsigned char ucLinkIndex;
    unsigned char Align;
};

struct GEO_tdstDeformationInfluence_ {
    unsigned short uwInfluence;
    unsigned char ucLinkNumber;
    unsigned char Align;
};

struct GEO_tdstDeformationVertex_ {
    struct GEO_tdstDeformationInfluence_* p_stInfluenceTable;
    short xVertexIndex;
    unsigned char ucNumberOfInfluences;
    unsigned char Align;
};

struct GEO_tdstElementDeformationSetInfo_ {
    struct GEO_tdstDeformationVertex_* p_stDeformationVertexTable;
    struct GEO_tdstDeformationBorder_* p_stBorderTable;
    short xNumberOfDeformationVertex;
    unsigned char ucNumberOfLinks;
    unsigned char Align;
};

union GEO_tduVSObject_ {
    struct GEO_tdstGeometricObject_* p_stGeometricObject;
    struct MOR_stMorphObject_* p_stMorphObject;
};

struct tdstPLA_Deformation_ {
    unsigned int ulNbOfDeformationLinks;
    struct tdstPLA_DeformationLink_* d_stDeformationLinks;
};

struct tdstPLA_Hierarchy_ {
    unsigned int ulNbOfCouples;
    struct tdstCouple_* d_stCouples;
};

struct tdstFrame3d_ {
    struct tdstElement3d_* p_stArrayOfElts3d;
    struct MTH3D_tdstMatrix_* p_stAngularSpeedMatrix;
    struct MTH3D_tdstVector_* p_stLinearSpeedVector;
    struct tdstPLA_Hierarchy_ stHierarchy;
    struct tdstPLA_Deformation_ stDeformation;
    struct tdstAnim3d_* p_stAnim;
    unsigned short uwFrameNumber;
    unsigned char ucMatrixUpdated;
    unsigned char ucCacheEntry;
};

struct tdst3dData_ {
    struct tdstState_* h_InitialState;
    struct tdstState_* h_CurrentState;
    struct tdstState_* h_FirstStateOfAction;
    struct tdstObjectsTablesList_* h_InitialObjectsTable;
    struct tdstObjectsTablesList_* h_CurrentObjectsTable;
    struct tdstFamilyList_* h_Family;
    unsigned char _unknown_00[8];
    struct MAT_tdstTransformation_ stGLIObjectMatrix;
    struct MAT_tdstTransformation_* p_stGLIObjectAbsoluteMatrix;
    float xCurrentFrame;
    unsigned char ucRepeatAnimation;
    unsigned char ucNextEvent;
    unsigned char* d_ucEventActivation;
    struct tdstCouple_* p_stCurrentHieCouples;
    unsigned short wCurrentHieNbCouples;
    unsigned short wSizeOfArrayOfElts3d;
    struct tdstState_* h_StateInLastFrame;
    struct tdstState_* h_WantedState;
    float xForcedFrame;
    unsigned char ucFlagEndState;
    unsigned char ucFlagEndOfAnim;
    struct tdstAChannel_* hArrayOfChannels;
    unsigned int ulNumberOfChannels;
    struct tdstAChannel_* hFirstActiveChannel;
    struct tdstFrame3d_ stFrame3d;
    struct LST2_tdstAnchorToCHN_tdxHandleToMorphElementDyn* hMorphChannelList;
    unsigned int ulStartTime;
    unsigned int ulTimeDelay;
    unsigned int ulTimePreviousFrame;
    float xLastFrame;
    unsigned char bStateJustModified;
    unsigned char bSkipCurrentFrame;
    struct GLI_tdstMaterial_* p_stShadowVisualMaterial;
    struct GLI_tdstTexture_* p_stShadowTexture;
    float xShadowScaleX;
    float xShadowScaleY;
    short xShadowQuality;
    unsigned short uwNbEngineFrameSinceLastMechEvent;
    unsigned char ucFrameRate;
    unsigned char ucFlagModifState;
    int lDrawMaskInit;
    int lDrawMask;
    int lLastComputeFrame;
    unsigned char _unknown_01[12];
    struct MAT_tdstTransformation_ stLastEventGlobalPosition;
    unsigned char bAnimMatrixChanged;
    unsigned char ucUserEventFlags;
    unsigned char ucBrainComputationFrequency;
    char cBrainCounter;
    unsigned short uwBrainMainCounter;
    unsigned char ucTransparency;
    unsigned char bDiscreetSpeed;
    struct MTH3D_tdstVector_ stLightDirForDynamicShadow;
    unsigned char ucIsShadowClosed;
    unsigned char ucShadowRecLevel;
    unsigned char ucLightComputationFrequency;
    char cLightCounter;
    struct MTH3D_tdstVector_ stSHWDeformationVector;
    float xSHWHeight;
    float xDistNoInterpol;
    float xDistNoMorphing;
    float xDistNoDEnv;
    struct LST2_tdstAnchorTotdxHandleToSubAnimInUseDyn hForSubAnimInUseArray;
    struct CINE_tdstCineActor_* h_CurrentCineActor;
    int hSkinMaterial[4];
    unsigned int NbSkinMaterials;
    short xSkinIndex[4];
};

struct tdstCouple_ {
    unsigned short wChild;
    unsigned short wFather;
};

struct tdstPLA_DeformationLink_ {
    unsigned short wChannel1;
    unsigned short wBorder1;
    unsigned short wChannel2;
    unsigned short wBorder2;
};

extern struct tdst3dData_* gh_st3dData;
extern struct stMorphData* gp_stMorphData;
extern unsigned int GLI_g_ForceDestructAllSDLs;
extern unsigned int PLA_g_ulMaxOccupationOfChannels;
extern unsigned int PLA_g_ulMaxOccupationOfSupObjHeap;
extern unsigned int g_Randomhandle;
extern int g_bAnimConstantSpeed;
extern struct MTH3D_tdstVector_ stVectorStack[11000];

void fn_vComputeDeformationPS2(struct GEO_tdstGeometricObject_* p_stGeoObj, unsigned int ulNbVertices, unsigned int ulChannelNumber, struct tdstPLA_Deformation_* p_stDeformation, struct GEO_tdstElementDeformationSetInfo_* p_stDeformationSetInfo);
void ANI_fn_vFreeze(struct HIE_tdstSuperObject_* hSuperObjPerso);
void FastPS2Copy(void* pDest_, void* pSrc_, unsigned int NbChars);
void GLI_PS2GL_CleanSpecifForPO(struct PO_tdstPhysicalObject_* PO);
void GLI_vApplyChangesToObjectVertices(struct GEO_tdstGeometricObject_* p_stObject, unsigned char bWithShadow);
void GLI_vCleanDispTemporaryDataSPO(struct HIE_tdstSuperObject_* h_SuperObject);
unsigned char PLA_bCheckDistForInterpol(struct HIE_tdstSuperObject_* p_stActorSO);
unsigned char PLA_fn_bDoAnimPlayerForCharacter(struct HIE_tdstSuperObject_* p_stSuperObject, unsigned char bNoDisplay, unsigned char _bHandleSkippedEventsIfRelevant);
unsigned char PLA_fn_bSetNewState(struct HIE_tdstSuperObject_* p_stSuperObject, struct tdstState_* h_WantedState, unsigned char _bForce, unsigned char _bHandleSkippedEventsIfRelevant, unsigned char _bIgnoreTransitions, unsigned int ulNbFrameForIntermAnim, float xNLParameter, unsigned char bProportionnal);
unsigned char PLA_fn_bSetNewStateWithRandom(struct HIE_tdstSuperObject_* p_stSuperObject, struct tdstState_* h_WantedState);
unsigned char PLA_fn_bSkipCurrentFrame(struct HIE_tdstSuperObject_* p_stSuperObject);
int PLA_fn_bTestCurrentAction(struct HIE_tdstSuperObject_* p_stSuperObject, struct tdstState_* h_FirstStateOfAction);
int PLA_fn_bTestIfActorIsInSmoothAnim(struct HIE_tdstSuperObject_* p_stSuperObject);
int PLA_fn_bTestIfEndOfAction(struct HIE_tdstSuperObject_* p_stSuperObject);
int PLA_fn_bTestIfEndOfAnim(struct HIE_tdstSuperObject_* p_stSuperObject);
int PLA_fn_bTestNewState(struct HIE_tdstSuperObject_* p_stSuperObject, struct tdstState_* h_WantedState);
struct HIE_tdstSuperObject_* PLA_fn_hFindNextFreeSupObj(void);
struct MTH3D_tdstMatrix_* PLA_fn_stGetAngularSpeedMatrix(struct HIE_tdstSuperObject_* p_stSuperObject, float xLastFrame);
struct MTH3D_tdstVector_* PLA_fn_stGetLinearSpeedVector(struct HIE_tdstSuperObject_* p_stSuperObject, float xLastFrame);
unsigned short PLA_fn_uwGetNbFrameInCurrAnim(struct HIE_tdstSuperObject_* p_stSuperObject);
void PLA_fn_vCleanMorphTargets(struct tdstEngineObject_* p_stObject);
void PLA_fn_vComputeNextFrame(struct HIE_tdstSuperObject_* p_stSuperObject);
void PLA_fn_vCreateAndInitHeaps(void);
void PLA_fn_vDesInitAllChildOfCharacter(struct HIE_tdstSuperObject_* p_stSuperObject, struct tdstEngineObject_* p_stObject);
void PLA_fn_vDoFrame(struct tdstAnim3d_* p_stCurrentAnim, float xCurrentFrame, struct HIE_tdstSuperObject_* p_stSuperObject);
void PLA_fn_vInitAllChildInHeapNewAnim(struct HIE_tdstSuperObject_* p_stSuperObject, struct tdstAnim3d_* p_stCurrentAnim, unsigned short _uwFrameNumber);
void PLA_fn_vInitHeaps(void);
int PLA_fn_vInitNewState(struct HIE_tdstSuperObject_* p_stSuperObject, struct tdstState_* h_State);
void PLA_fn_vRefreshFrameNumber(struct HIE_tdstSuperObject_* p_stSuperObject);
void PLA_fn_vRefreshGlobalMatrixOfAnimsHierarchy(struct HIE_tdstSuperObject_* _hSprObj);
void PLA_fn_vRefreshGlobalMatrixUnderCharacter(struct HIE_tdstSuperObject_* _hSprObj);
void PLA_fn_vReleaseAllObjectsInHeap(void);
void PLA_fn_vSetCurrFrame(struct HIE_tdstSuperObject_* p_stSuperObject, short _wFrame);
void PLA_fn_vStopCurrentMorphAnim(struct HIE_tdstSuperObject_* p_stSuperObject);
void PLA_fn_vUpdateTransparencyForModules(struct HIE_tdstSuperObject_* p_stSuperObject);
void* bsearch(const void* key, const void* base, unsigned int num, unsigned int width, int (*compare)(const void*, const void*));
struct tdstState_* fn_hMergeAnimForInterpolation(struct tdstAnim3d_* p_stPreviousAnim, unsigned short uwPreviousFrame, struct tdstState_* h_WantedState, unsigned short uwFirstFrameInWantedState, struct HIE_tdstSuperObject_* p_stSuperObject, unsigned int ulNbFramesForIntermAnim, float xNLParameter);
int fn_iCompareMorphData(struct stMorphData* p_stFirstElement, struct stMorphData* p_stSecondElement);
void fn_vChangeStorageBank(unsigned char ucStorageBank);
void fn_vClearPlayanimTempGeometricObjects(void);
void fn_vComputeGeometricJobs(struct HIE_tdstSuperObject_* p_stActorSO);
void fn_vGetDeformationInfoForChannel(unsigned int ulChannelNumber, struct tdstPLA_Deformation_* p_stDeformation);
void fn_vPutBackOldGeometricObjectsBeforeAnimPlayer(void);
int memcmp(const void* s1, const void* s2, unsigned int n);

#endif
