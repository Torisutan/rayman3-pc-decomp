#ifndef __GAM_MULTIVP_H__
#define __GAM_MULTIVP_H__

#include "GAM/AlwAct.h"
#include "GAM/Family.h"
#include "MTH/MTH3d.h"
#include "Mat/matsprot.h"
#include "GAM/GameMenu2D/DisplayMenu2D.h"
#include "GAM/MainChar.h"
#include "GAM/ToolCam.h"
#include "GEO/GEO_Ed/ElemEd.h"
#include "TMR/Struct.h"

struct CINE_Manager_;
struct FIL_tdstFileNameList_;
struct GLD_tdstViewportAttributes_;
struct GLI_tdstSpecificAttributesFor3D_;
struct HIE_tdstSuperObject_;
struct MAT_tdstTransformation_;
struct tdstGraphChainedListNode_;
struct tdstLanguageStructure_;
struct tdstSuperObjectLinks_;
struct tdstViewportManagement_;

struct stPOINT {
    int x;
    int y;
};

struct stRECT {
    int left;
    int top;
    int right;
    int bottom;
};

struct GLD_tdstDeviceAttributes_ {
    unsigned int dwHeight;
    unsigned int dwWidth;
    float xPixelDimensionX;
    float xPixelDimensionY;
    int p_cVirtualScreen;
    int lPitch;
    int p_sZBuffer;
    unsigned int dwFullScreenModeX;
    unsigned int dwFullScreenModeY;
    unsigned int dwFullScreenModeBpp;
    int hFullScreenModeWnd;
    int hNormalModeWnd;
    int bFullScreen;
    unsigned int uiTypeDriver;
    struct stPOINT pClientOnPrimary;
    struct stRECT rtClientRect;
    struct stRECT rtWindowRect;
};

struct GLI_tdst2DVertex_ {
    float xX;
    float xY;
    float xOoZ;
};

struct GLI_tdstCamera_ {
    int lCameraMode;
    unsigned char _unknown_00[12];
    struct MAT_tdstTransformation_ stMatrix;
    float xAlphaX;
    float xAlphaY;
    float xNear;
    float xFar;
    float xScreen;
    struct GLI_tdst2DVertex_ stScale;
    struct GLI_tdst2DVertex_ stTrans;
    float xXProjectionRatio;
    float xYProjectionRatio;
    struct MTH3D_tdstVector_ stNormPlaneLeft;
    float xDistPlaneLeft;
    struct MTH3D_tdstVector_ stNormPlaneRight;
    float xDistPlaneRight;
    struct MTH3D_tdstVector_ stNormPlaneUp;
    float xDistPlaneUp;
    struct MTH3D_tdstVector_ stNormPlaneDown;
    float xDistPlaneDown;
    float xRatio;
    unsigned char ucCameraTransparency;
    float xTranspDist;
    unsigned char bCameraIsMirrored;
};

struct tdstEngineTimerStructure_ {
    unsigned int ulTrameNumber;
    short sTimerHandle;
    unsigned int ulCurrentTimerCount;
    unsigned int ulDeltaTimerCount;
    unsigned int a_ulCounter[16];
    unsigned int ulUsefulDeltaTime;
    unsigned int ulPauseTime;
    float xFrameLength;
    unsigned char _unknown_00[4];
    struct _stTimerCount stRealTimeCount;
    struct _stTimerCount stPauseTime;
    unsigned int ulTickPerMS;
};

struct tdstEngineStructure_ {
    unsigned char eEngineMode;
    char szLevelName[30];
    char szNextLevelName[30];
    char szFirstLevelName[30];
    unsigned char eInputMode;
    unsigned char eDisplayFixMode;
    unsigned int ulDisplayMode;
    unsigned char _unknown_00[4];
    struct tdstEngineTimerStructure_ stEngineTimer;
    unsigned char ucNumberOfPlayersInMultiMode;
    unsigned char ucNumberOfColumnsInMultiMode;
    unsigned char ucMiniScreenRatioInMultiMode;
    int a_hSO_CurrentMainPlayers[4];
    short hGLDDevice;
    short a_hGLDViewport[5];
    struct GLD_tdstViewportAttributes_ a_stViewportAttr[5];
    int a_p_stGameViewportCamera[5];
    short a_hGLDFixViewport[5];
    struct GLD_tdstViewportAttributes_ a_stFixViewportAttr[5];
    struct GLI_tdstSpecificAttributesFor3D_ a_stFixAttributes3D[5];
    int a_p_stFixCamera[5];
    struct GLI_tdstSpecificAttributesFor3D_ a_stGameAttributes3D[5];
    struct tdstViewportManagement_* a_hViewportArray;
    struct LST2_tdstAnchorTotdxHandleToNodeCameraDyn hCameraList;
    int hDrawSem;
    struct LST2_tdstAnchorTotdxHandleToFamilyListDyn hFamilyList;
    struct LST2_tdstAnchorTotdxHandleToAlwaysActiveCharacterNodeDyn hAlwaysActiveCharactersList;
    struct LST2_tdstAnchorToMC_tdxHandleToMainCharacterNodeDyn hMainCharacterList;
    struct HIE_tdstSuperObject_* h_StdCamCaracter;
    struct HIE_tdstSuperObject_* h_DbgCamCharacter;
    struct tdstLanguageStructure_* p_stLanguageTable;
    struct FIL_tdstFileNameList_* hLevelNameList;
    unsigned char _unknown_01[4];
    struct MAT_tdstTransformation_ stMainCharacterPosition;
    struct MAT_tdstTransformation_ stMainCameraPosition;
    int lSubMapNumber;
    unsigned char bEngineIsInPaused;
    unsigned char bEngineHasInPaused;
    unsigned char bEngineIsInSaveGamePart;
    char a_szLevelName[150][30];
    char a_szDemoName[30][12];
    char a_szDemoLevelName[30][12];
    unsigned char ucNumberOfDemos;
    unsigned char ucNumberOfLevels;
    unsigned char ucCurrentLevel;
    unsigned char ucPreviousLevel;
    unsigned char ucExitIdToQuitPrevLevel;
    unsigned char ucLevelGlobalCounter;
    unsigned char xDemoMode;
    unsigned char ucCurrentLanguage;
    unsigned char ucNbLanguages;
    unsigned char bEngineFrozen;
    unsigned char bResurection;
    char cCameraMode;
    unsigned char ucCurrentImportance;
    unsigned int ulNumberOfSOLAllocated;
    unsigned int ulNumberOfSOLLoaded;
    unsigned int ulNumberOfNonPersitentLinksPerSOL;
    struct tdstSuperObjectLinks_** p_hSOL;
    struct tdstGraphChainedListNode_* p_GraphChainedList;
    struct CINE_Manager_* stCineManager;
};

extern struct tdstEngineStructure_ g_stEngineStructure;

unsigned char GAM_MultiVP_fn_ucGetMaxNumberOfPlayers(void);
unsigned char GAM_MultiVP_fn_ucGetNumberOfColumns(void);
void GAM_MultiVP_fn_vAdjustViewPortSizeAndPosition(unsigned char _ucNumberOfPlayers, unsigned char _ucNumberOfColumns);
void GAM_MultiVP_fn_vAutoAssociateMainPlayersForViewPorts(void);
void GAM_MultiVP_fn_vChangeOneVPSizeAndPositionPercent(unsigned char ucVpNum, unsigned int* a2_ulSize, unsigned int* a2_ulPos);
unsigned char GAM_MultiVP_fn_vGetViewPortFromPlayer(struct HIE_tdstSuperObject_* hCameraTargetSO);
void GAM_MultiVP_fn_vInitMultiPlayerMode(void);
void GAM_MultiVP_fn_vInvertOneVP(unsigned char _ucWhat, unsigned char _ucIndex1, unsigned char _ucIndex2);
void GAM_MultiVP_fn_vInvertViewPorts(unsigned char _ucVPIndex1, unsigned char _ucVPIndex2);
void GAM_MultiVP_fn_vSetAspectRatio(unsigned char _ucRatio);
void GAM_MultiVP_fn_vSetNumberOfPlayers(unsigned char _ucNumberOfPlayers, unsigned char _ucNumberOfColumns);
void GAM_MultiVP_fn_vSetPlayerForViewPort(unsigned char _ucViewPortIndex, struct HIE_tdstSuperObject_* hCameraTargetSO);
void GAM_fn_vActualizeAllGameViewportSize(void);
void GAM_fn_vCreateGameDeviceAndViewPorts(void);
void GAM_fn_vDestroyGameDeviceAndViewPorts(void);
int GLD_bCreateViewport();
int GLD_bDeleteViewport(short hDev, short hVP);
int GLD_bGetViewportAttributes(short hDev, short hVP, struct GLD_tdstViewportAttributes_* p_stAttrib);
int GLD_bGiveSpecificAttributesToViewport(short hDev, short hVP, struct GLI_tdstSpecificAttributesFor3D_* p_stAttrib);
void GLD_bSetViewportPosition(short hDev, short hVP, struct GLD_tdstViewportAttributes_* p_stAttrib);
void GLI_xAdjustCameraToViewport(short hDev, short hVP, struct GLI_tdstCamera_* p_stCamera);
void GLI_xGetCameraMatrix(struct GLI_tdstCamera_* pCam, struct MAT_tdstTransformation_* pMat);
int GLI_xGetViewportCamera(short hDev, short hVP, struct GLI_tdstCamera_** p_stCamera);
void GLI_xSetCameraNearFar(struct GLI_tdstCamera_* p_stCam, float fNear, float fFar);
void GLI_xSetCameraRatio(struct GLI_tdstCamera_* p_stCamera, float fRatio);
int fn_s32RetObjectCoordinateNull(void);
void fn_vChangeViewPortPercent(unsigned char _ucVPIndex, unsigned int _ulMode, unsigned int _ulWhat, unsigned int _ulWidth, unsigned int _ulHeight, unsigned int _ulClipTop, unsigned int _ulClipLeft, unsigned int _ulClipBottom, unsigned int _ulClipRight, int _iPosX, int _iPosY);
void fn_vChangeViewportRatio(unsigned char _ucVPIndex, unsigned int ulMode, float xRatio);
void fn_vCreateGameViewPort(unsigned char _ucIndex);
void fn_vCreateViewPort(unsigned char _ucIndex);
void fn_vInitCameraMatrix(struct GLI_tdstCamera_* _p_tdstCamera);
void fn_vReputGameViewportCamera(void);

#endif
