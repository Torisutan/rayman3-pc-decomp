#ifndef __GAM_PLAYANIM_PLAYANIM_H__
#define __GAM_PLAYANIM_PLAYANIM_H__

#include <string.h>

#include "MTH/MTH3d.h"
#include "acp_base.h"

struct GEO_tdstGeometricObject_;
struct HIE_tdstSuperObject_;
struct LST2_tdstAnchorToCINE_tdxHandleToChannelLinkDyn;
struct MTH3D_tdstMatrix_;
struct MTH3D_tdstVector_;
struct PO_tdstPhysicalObject_;
struct stMorphData;
struct tdst3dData_;
struct tdstAnim3d_;
struct tdstEngineObject_;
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

struct tdstPLA_DeformationLink_ {
    unsigned short wChannel1;
    unsigned short wBorder1;
    unsigned short wChannel2;
    unsigned short wBorder2;
};

struct tdstPLA_Deformation_ {
    unsigned int ulNbOfDeformationLinks;
    struct tdstPLA_DeformationLink_* d_stDeformationLinks;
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
void FastPS2Copy(void* pDest_, void* pSrc_, unsigned int NbChars);
void GLI_PS2GL_CleanSpecifForPO(struct PO_tdstPhysicalObject_* PO);
void GLI_vApplyChangesToObjectVertices(struct GEO_tdstGeometricObject_* p_stObject, unsigned char bWithShadow);
void GLI_vCleanDispTemporaryDataSPO(struct HIE_tdstSuperObject_* h_SuperObject);
unsigned char PLA_bCheckDistForDEnv(struct HIE_tdstSuperObject_* p_stActorSO);
unsigned char PLA_bCheckDistForMorph(struct HIE_tdstSuperObject_* p_stActorSO);
ACP_tdxBool PLA_fn_bDoAnimPlayerForCharacter(struct HIE_tdstSuperObject_* p_stSuperObject, ACP_tdxBool bNoDisplay, ACP_tdxBool _bHandleSkippedEventsIfRelevant);
ACP_tdxBool PLA_fn_bSetNewState(struct HIE_tdstSuperObject_* p_stSuperObject, struct tdstState_* h_WantedState, ACP_tdxBool _bForce, ACP_tdxBool _bHandleSkippedEventsIfRelevant, unsigned char _bIgnoreTransitions, unsigned int ulNbFrameForIntermAnim, float xNLParameter, unsigned char bProportionnal);
ACP_tdxBool PLA_fn_bSetNewStateWithRandom(struct HIE_tdstSuperObject_* p_stSuperObject, struct tdstState_* h_WantedState);
ACP_tdxBool PLA_fn_bSkipCurrentFrame(struct HIE_tdstSuperObject_* p_stSuperObject);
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

#define PLA_C_wRandomFrame	 -32768
#define __PLA_LIM_SUPOBJ_ALLOC__	512L
#define __PLA_NB_MAX_SUPOBJ__		1024L

#endif
