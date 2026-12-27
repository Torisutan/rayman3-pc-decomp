#include <stddef.h>
#include "AI.h"
#include "MTH.h"
#include "GAM.h"
#include "MAT.h"
#include "COL.h"
#include "ERM.h"
#include "FIL.h"
#include "GEO.h"
#include "TMR.h"
#include "GLI.h"
#include "GMT.h"
#include "IPT.h"
#include "MEC.h"
#include "MOR.h"
#include "PO.h"
#include "SCT.h"
#include "SPO.h"
#include "PLD.h"

#define GAM_PC_M_bReleaseDrawSemaphore(hSemaphore) ReleaseSemaphore((hSemaphore), 1, 0)
#define GAM_PC_M_ulWaitDrawSemaphore(hSemaphore)   WaitForSingleObject((hSemaphore), 0xFFFFFFFF)

void GAM_MultiVP_fn_vAdjustViewPortSizeAndPosition(unsigned char _ucNumberOfPlayers, unsigned char _ucNumberOfColumns);
void GAM_MultiVP_fn_vInvertOneVP(unsigned char _ucWhat, unsigned char _ucIndex1, unsigned char _ucIndex2);
void fn_vCreateViewPort(unsigned char _ucIndex);
void fn_vCreateGameViewPort(unsigned char _ucIndex);
void FUN_0044f430(unsigned char _ucIndex);
void fn_vInitCameraMatrix(struct GLI_tdstCamera_* _p_tdstCamera);
void FUN_0044f580(void);
void fn_vChangeViewPortPercent(unsigned char _ucVPIndex, unsigned long _ulMode, unsigned long _ulWhat, unsigned long _ulWidth, unsigned long _ulHeight, unsigned long _ulClipTop, unsigned long _ulClipLeft, unsigned long _ulClipBottom, unsigned long _ulClipRight, long _lPosX, long _lPosY);

long FUN_0044ea30(void)
{
    unsigned char ucIndex;

    for (ucIndex = 0; ucIndex < 4; ucIndex++)
    {
        g_stEngineStructure.a_p_stFixCamera[ucIndex] = NULL;
        fn_vCreateViewPort(ucIndex);
    }
    g_stEngineStructure.a_p_stFixCamera[4] = NULL;
    fn_vCreateViewPort(4);
    return 1;
}

unsigned char GAM_MultiVP_fn_ucGetMaxNumberOfPlayers(void)
{
    return 4;
}

unsigned char GAM_MultiVP_fn_ucGetNumberOfColumns(void)
{
    return g_stEngineStructure.ucNumberOfColumnsInMultiMode;
}

void GAM_MultiVP_fn_vSetNumberOfPlayers(unsigned char _ucNumberOfPlayers, unsigned char _ucNumberOfColumns)
{
    _ucNumberOfPlayers = (_ucNumberOfPlayers < 1) ? 1 : _ucNumberOfPlayers;
    _ucNumberOfColumns = (_ucNumberOfColumns < 1) ? 1 : _ucNumberOfColumns;
    g_stEngineStructure.ucNumberOfPlayersInMultiMode = (_ucNumberOfPlayers > 4) ? 4 : _ucNumberOfPlayers;
    g_stEngineStructure.ucNumberOfColumnsInMultiMode = _ucNumberOfColumns;
    GAM_MultiVP_fn_vAdjustViewPortSizeAndPosition(g_stEngineStructure.ucNumberOfPlayersInMultiMode, g_stEngineStructure.ucNumberOfColumnsInMultiMode);
}

void GAM_MultiVP_fn_vSetPlayerForViewPort(unsigned char _ucViewPortIndex, struct HIE_tdstSuperObject_* hCameraTargetSO)
{
    struct HIE_tdstSuperObject_* hSprObjCamera;

    if (_ucViewPortIndex > g_stEngineStructure.ucNumberOfPlayersInMultiMode)
        return;

    hSprObjCamera = CAM_fn_hGetActiveCamera(_ucViewPortIndex);
    if (hSprObjCamera)
        CAM_fn_vCineInfoSetSuperObjectTargeted(hSprObjCamera->hLinkedObject.p_stCharacter->h_Cineinfo->hCurrent, hCameraTargetSO);

    g_stEngineStructure.a_hSO_CurrentMainPlayers[_ucViewPortIndex] = (int)hCameraTargetSO;
}

unsigned char GAM_MultiVP_fn_vGetViewPortFromPlayer(struct HIE_tdstSuperObject_* hCameraTargetSO)
{
    int i;
    int Found;

    i = 0;
    Found = 0;
    do
    {
        if (g_stEngineStructure.a_hSO_CurrentMainPlayers[i] == (int)hCameraTargetSO)
            Found = 1;
        else
            i++;
    } while (i < g_stEngineStructure.ucNumberOfPlayersInMultiMode && !Found);

    if (Found)
        return i + 1;
    return 0;
}

void GAM_MultiVP_fn_vSetAspectRatio(unsigned char _ucRatio)
{
    if (_ucRatio != g_stEngineStructure.ucMiniScreenRatioInMultiMode) {
        g_stEngineStructure.ucMiniScreenRatioInMultiMode = _ucRatio;
        GAM_MultiVP_fn_vAdjustViewPortSizeAndPosition(g_stEngineStructure.ucNumberOfPlayersInMultiMode, g_stEngineStructure.ucNumberOfColumnsInMultiMode);
    }
}

void GAM_MultiVP_fn_vInvertViewPorts(unsigned char _ucVPIndex1, unsigned char _ucVPIndex2)
{
    if ((_ucVPIndex1 >= g_stEngineStructure.ucNumberOfPlayersInMultiMode) || (_ucVPIndex2 >= g_stEngineStructure.ucNumberOfPlayersInMultiMode) || (_ucVPIndex1 == _ucVPIndex2))

        return;

    GAM_MultiVP_fn_vInvertOneVP(0, _ucVPIndex1, _ucVPIndex2);
    GAM_MultiVP_fn_vInvertOneVP(1, _ucVPIndex1, _ucVPIndex2);
}

void GAM_MultiVP_fn_vAutoAssociateMainPlayersForViewPorts(void)
{
    struct tdstNodeMainCharacter_* hMCN;
    unsigned char uc_ViewPortIndex;

    hMCN = MC_fn_hGetFirstMainCharNode();
    for (uc_ViewPortIndex = 0; uc_ViewPortIndex < g_stEngineStructure.ucNumberOfPlayersInMultiMode; uc_ViewPortIndex++)
    {
        if (hMCN == NULL)
            break;
        GAM_MultiVP_fn_vSetPlayerForViewPort(uc_ViewPortIndex, MC_fn_hGetCharacterInMainCharacterNode(hMCN));
        if (g_stEngineStructure.h_DbgCamCharacter == NULL)
            hMCN = MC_fn_hGetNextMainCharNode(hMCN);
    }
}

void GAM_MultiVP_fn_vInitMultiPlayerMode(void)
{
    memset(g_stEngineStructure.a_hSO_CurrentMainPlayers, 0, sizeof(g_stEngineStructure.a_hSO_CurrentMainPlayers));
    if (g_stEngineStructure.h_DbgCamCharacter == NULL)
        GAM_MultiVP_fn_vSetNumberOfPlayers(g_stEngineStructure.ucNumberOfPlayersInMultiMode, g_stEngineStructure.ucNumberOfColumnsInMultiMode);
    else
        GAM_MultiVP_fn_vSetNumberOfPlayers(2, 1);
    GAM_MultiVP_fn_vAutoAssociateMainPlayersForViewPorts();
}

void GAM_MultiVP_fn_vAdjustViewPortSizeAndPosition(unsigned char _ucNumberOfPlayers, unsigned char _ucNumberOfColumns)
{
    unsigned char ucIndex;
    unsigned short uwLinePercent;
    unsigned short uwColumnPercent;
    unsigned short uwLinePercentInit = 0;
    unsigned short uwColumnPercentInit = 0;
    unsigned short uwColumnSizePercentage;
    unsigned short uwLineSizePercentage;
    unsigned char ucNumberOfLines;

    ucNumberOfLines = _ucNumberOfPlayers / _ucNumberOfColumns;
    if (_ucNumberOfPlayers % _ucNumberOfColumns)
        ucNumberOfLines++;

    if (g_stEngineStructure.ucMiniScreenRatioInMultiMode == 1)
    {
        uwColumnSizePercentage = (unsigned short)(100.0f / _ucNumberOfColumns);
        uwLineSizePercentage = (unsigned short)(100.0f / ucNumberOfLines);
    }
    else if (ucNumberOfLines > _ucNumberOfColumns)
    {
        uwLineSizePercentage = (unsigned short)(100.0f / ucNumberOfLines);
        uwColumnSizePercentage = uwLineSizePercentage;
        uwColumnPercentInit = (100 - uwLineSizePercentage * _ucNumberOfColumns) / 2;
    }
    else
    {
        uwColumnSizePercentage = (unsigned short)(100.0f / _ucNumberOfColumns);
        uwLineSizePercentage = uwColumnSizePercentage;
        uwLinePercentInit = (100 - uwColumnSizePercentage * ucNumberOfLines) / 2;
    }

    uwLinePercent = uwLinePercentInit;
    uwColumnPercent = uwColumnPercentInit;
    for (ucIndex = 0; ucIndex < _ucNumberOfPlayers; ucIndex++)
    {
        fn_vChangeViewPortPercent(ucIndex, 1, 1, uwColumnSizePercentage, uwLineSizePercentage, 0, 0, 0, 0, 0, 0);
        fn_vChangeViewPortPercent(ucIndex, 1, 5, 0, 0, 0, 0, 0, 0, uwColumnPercent, uwLinePercent);

        fn_vChangeViewPortPercent(ucIndex, 0, 1, uwColumnSizePercentage, uwLineSizePercentage, 0, 0, 0, 0, 0, 0);
        fn_vChangeViewPortPercent(ucIndex, 0, 5, 0, 0, 0, 0, 0, 0, uwColumnPercent, uwLinePercent);

        if ((ucIndex + 1) % _ucNumberOfColumns)
        {
            uwColumnPercent = uwColumnPercent + (short)uwColumnSizePercentage;
        }
        else
        {
            uwColumnPercent = uwColumnPercentInit;
            uwLinePercent = uwLinePercent + (short)uwLineSizePercentage;
        }
    }

    if (g_stEngineStructure.h_DbgCamCharacter)
    {
        fn_vChangeViewPortPercent(0, 1, 1, 100, 100, 0, 0, 0, 0, 0, 0);
        fn_vChangeViewPortPercent(0, 0, 1, 100, 100, 0, 0, 0, 0, 0, 0);
        fn_vChangeViewPortPercent(1, 1, 3, 0, 0, 0, 0, 0, 0, 0, 360);
        fn_vChangeViewPortPercent(1, 1, 1, 25, 25, 0, 0, 0, 0, 0, 0);
    }
}

void GAM_MultiVP_fn_vChangeOneVPSizeAndPositionPercent(unsigned char ucVpNum, unsigned int* a2_ulSize, unsigned int* a2_ulPos)
{
    int iGameOrFix;

    for (iGameOrFix = 0; iGameOrFix < 2; iGameOrFix++)
    {
        fn_vChangeViewPortPercent(ucVpNum, iGameOrFix, 1, a2_ulSize[0], a2_ulSize[1], 0, 0, 0, 0, 0, 0);
        fn_vChangeViewPortPercent(ucVpNum, iGameOrFix, 5, 0, 0, 0, 0, 0, 0, a2_ulPos[0], a2_ulPos[1]);
    }
}

void GAM_MultiVP_fn_vInvertOneVP(unsigned char _ucWhat, unsigned char _ucIndex1, unsigned char _ucIndex2)
{
    struct GLD_tdstViewportAttributes_ stViewAttrib1;
    struct GLD_tdstViewportAttributes_ stViewAttrib2;
    struct GLI_tdstCamera_ *p_stCam1;
    struct GLI_tdstCamera_ *p_stCam2;

    GAM_PC_M_ulWaitDrawSemaphore(g_stEngineStructure.hDrawSem);
    if (_ucWhat == 1)
    {
        GLI_xGetViewportCamera(g_stEngineStructure.hGLDDevice, g_stEngineStructure.a_hGLDViewport[_ucIndex1], &p_stCam1);
        GLI_xGetViewportCamera(g_stEngineStructure.hGLDDevice, g_stEngineStructure.a_hGLDViewport[_ucIndex2], &p_stCam2);
    }
    else
    {
        GLI_xGetViewportCamera(g_stEngineStructure.hGLDDevice, g_stEngineStructure.a_hGLDFixViewport[_ucIndex1], &p_stCam1);
        GLI_xGetViewportCamera(g_stEngineStructure.hGLDDevice, g_stEngineStructure.a_hGLDFixViewport[_ucIndex2], &p_stCam2);
    }
    if (p_stCam1 && p_stCam2)
    {
        if (_ucWhat == 1)
        {
            GLD_bGetViewportAttributes(g_stEngineStructure.hGLDDevice, g_stEngineStructure.a_hGLDViewport[_ucIndex1], &stViewAttrib1);
            GLD_bGetViewportAttributes(g_stEngineStructure.hGLDDevice, g_stEngineStructure.a_hGLDViewport[_ucIndex2], &stViewAttrib2);
            GLD_bSetViewportPosition(g_stEngineStructure.hGLDDevice, g_stEngineStructure.a_hGLDViewport[_ucIndex1], &stViewAttrib2);
            GLI_xAdjustCameraToViewport(g_stEngineStructure.hGLDDevice, g_stEngineStructure.a_hGLDViewport[_ucIndex1], p_stCam1);
            GLD_bSetViewportPosition(g_stEngineStructure.hGLDDevice, g_stEngineStructure.a_hGLDViewport[_ucIndex2], &stViewAttrib1);
            GLI_xAdjustCameraToViewport(g_stEngineStructure.hGLDDevice, g_stEngineStructure.a_hGLDViewport[_ucIndex2], p_stCam2);
        }
        else
        {
            GLD_bGetViewportAttributes(g_stEngineStructure.hGLDDevice, g_stEngineStructure.a_hGLDFixViewport[_ucIndex1], &stViewAttrib1);
            GLD_bGetViewportAttributes(g_stEngineStructure.hGLDDevice, g_stEngineStructure.a_hGLDFixViewport[_ucIndex2], &stViewAttrib2);
            GLD_bSetViewportPosition(g_stEngineStructure.hGLDDevice, g_stEngineStructure.a_hGLDFixViewport[_ucIndex1], &stViewAttrib2);
            GLI_xAdjustCameraToViewport(g_stEngineStructure.hGLDDevice, g_stEngineStructure.a_hGLDFixViewport[_ucIndex1], p_stCam1);
            GLD_bSetViewportPosition(g_stEngineStructure.hGLDDevice, g_stEngineStructure.a_hGLDFixViewport[_ucIndex2], &stViewAttrib1);
            GLI_xAdjustCameraToViewport(g_stEngineStructure.hGLDDevice, g_stEngineStructure.a_hGLDFixViewport[_ucIndex2], p_stCam2);
        }
    }
    GAM_PC_M_bReleaseDrawSemaphore(g_stEngineStructure.hDrawSem);
}

void GAM_fn_vCreateGameDeviceAndViewPorts(void)
{
    FUN_0044ea30();
}

void fn_vCreateViewPort(unsigned char _ucIndex)
{
    g_stEngineStructure.a_stFixViewportAttr[_ucIndex].dwWidthInPercent = 100;
    g_stEngineStructure.a_stFixViewportAttr[_ucIndex].dwHeightInPercent = 100;
    g_stEngineStructure.a_stFixViewportAttr[_ucIndex].dwClipTopInPerMille = 0;
    g_stEngineStructure.a_stFixViewportAttr[_ucIndex].dwClipBottomInPerMille = 1000;
    g_stEngineStructure.a_stFixViewportAttr[_ucIndex].dwClipLeftInPerMille = 0;
    g_stEngineStructure.a_stFixViewportAttr[_ucIndex].dwClipRightInPerMille = 1000;
    g_stEngineStructure.a_stFixViewportAttr[_ucIndex].iOffsetPosX = 0;
    g_stEngineStructure.a_stFixViewportAttr[_ucIndex].iOffsetPosY = 0;
    if (!GLD_bCreateViewport(g_stEngineStructure.hGLDDevice, &g_stEngineStructure.a_stFixViewportAttr[_ucIndex], &g_stEngineStructure.a_hGLDFixViewport[_ucIndex]))
        M_GameFatalError(E_uwGameCantCreateFixViewPort);
    if (!GLD_bGiveSpecificAttributesToViewport(g_stEngineStructure.hGLDDevice, g_stEngineStructure.a_hGLDFixViewport[_ucIndex], &g_stEngineStructure.a_stFixAttributes3D[_ucIndex]))
        M_GameFatalError(E_uwGameCantCreateFixViewPort);
    GLD_bGetViewportAttributes(g_stEngineStructure.hGLDDevice, g_stEngineStructure.a_hGLDFixViewport[_ucIndex], &g_stEngineStructure.a_stFixViewportAttr[_ucIndex]);
    if (g_stEngineStructure.a_p_stFixCamera[_ucIndex] == NULL)
        FUN_0044f430(_ucIndex);
    GLI_xAdjustCameraToViewport(g_stEngineStructure.hGLDDevice, g_stEngineStructure.a_hGLDFixViewport[_ucIndex], g_stEngineStructure.a_p_stFixCamera[_ucIndex]);
    GLI_xSetViewportCamera(g_stEngineStructure.hGLDDevice, g_stEngineStructure.a_hGLDFixViewport[_ucIndex], g_stEngineStructure.a_p_stFixCamera[_ucIndex]);
    GLI_fn_vSetCameraMirrorMode(g_stEngineStructure.a_p_stFixCamera[_ucIndex], 0);
    fn_vCreateGameViewPort(_ucIndex);
}

void fn_vCreateGameViewPort(unsigned char _ucIndex)
{
    g_stEngineStructure.a_stViewportAttr[_ucIndex].dwWidthInPercent = 100;
    g_stEngineStructure.a_stViewportAttr[_ucIndex].dwHeightInPercent = 100;
    g_stEngineStructure.a_stViewportAttr[_ucIndex].dwClipTopInPerMille = 0;
    g_stEngineStructure.a_stViewportAttr[_ucIndex].dwClipBottomInPerMille = 1000;
    g_stEngineStructure.a_stViewportAttr[_ucIndex].dwClipLeftInPerMille = 0;
    g_stEngineStructure.a_stViewportAttr[_ucIndex].dwClipRightInPerMille = 1000;
    g_stEngineStructure.a_stViewportAttr[_ucIndex].iOffsetPosX = 0;
    g_stEngineStructure.a_stViewportAttr[_ucIndex].iOffsetPosY = 0;
    if (!GLD_bCreateViewport(g_stEngineStructure.hGLDDevice, &g_stEngineStructure.a_stViewportAttr[_ucIndex], &g_stEngineStructure.a_hGLDViewport[_ucIndex]))
        M_GameFatalError(E_uwGameCantCreateFixViewPort);
    g_stEngineStructure.a_stGameAttributes3D[_ucIndex].p_stCam = NULL;
    g_stEngineStructure.a_stGameAttributes3D[_ucIndex].xNear = 0;
    if (!GLD_bGiveSpecificAttributesToViewport(g_stEngineStructure.hGLDDevice, g_stEngineStructure.a_hGLDViewport[_ucIndex], &g_stEngineStructure.a_stGameAttributes3D[_ucIndex]))
        M_GameFatalError(E_uwGameCantCreateFixViewPort);
    GLD_bGetViewportAttributes(g_stEngineStructure.hGLDDevice, g_stEngineStructure.a_hGLDViewport[_ucIndex], &g_stEngineStructure.a_stViewportAttr[_ucIndex]);
}

void FUN_0044f430(unsigned char _ucIndex)
{
    struct GLI_tdstCamera_ *p_stCam;

    GLI_xCreateCamera(&p_stCam, 0x67);
    g_stEngineStructure.a_p_stFixCamera[_ucIndex] = p_stCam;
    GLI_xSetCameraAspectAndRatio(p_stCam, 1.5f, 0.75f);
    GLI_xSetCameraNearFar(p_stCam, 0.1f, 1000.0f);
    fn_vInitCameraMatrix(p_stCam);
    ((struct GLI_tdstSpecificAttributesFor3D_ *)g_stEngineStructure.a_stFixViewportAttr[_ucIndex].p_vSpecificToXD)->p_stCam = p_stCam;
}

void fn_vInitCameraMatrix(struct GLI_tdstCamera_* _p_tdstCamera)
{
    struct MAT_tdstTransformation_ stCameraMatrix;
    struct MAT_tdstTransformation_ stTransformMatrix;
    struct MTH3D_tdstVector_ stTranslationVector;

    GLI_xGetCameraMatrix(_p_tdstCamera, &stCameraMatrix);
    stTranslationVector.xX = 0.0f;
    stTranslationVector.xY = 0.0f;
    stTranslationVector.xZ = 5.0f;
    MAT_fn_vSetIdentity(&stCameraMatrix);
    MAT_M_vSetTranslation(&stCameraMatrix, &stTranslationVector);
    MAT_fn_vSetXRotation(&stCameraMatrix, 1.5707964f);
    MAT_fn_vSetIdentity(&stTransformMatrix);
    MAT_fn_vSetZRotation(&stTransformMatrix, 3.1415927f);
    MAT_fn_vCompose(&stCameraMatrix, &stTransformMatrix, &stCameraMatrix);
    MAT_fn_vNormalize(&stCameraMatrix);
    GLI_xSetCameraMatrix(_p_tdstCamera, &stCameraMatrix);
}

void FUN_0044f580(void);
void GAM_fn_vDestroyGameDeviceAndViewPorts(void)
{
    FUN_0044f580();
}

void FUN_0044f580(void)
{
    unsigned char uc_ViewPortIndex;

    for (uc_ViewPortIndex = 0; uc_ViewPortIndex < 4; uc_ViewPortIndex++)
        GLD_bDeleteViewport(g_stEngineStructure.hGLDDevice, g_stEngineStructure.a_hGLDFixViewport[uc_ViewPortIndex]);
}

void fn_vReputGameViewportCamera(void)
{
    unsigned char uc_ViewPortIndex;

    for (uc_ViewPortIndex = 0; uc_ViewPortIndex < g_stEngineStructure.ucNumberOfPlayersInMultiMode; uc_ViewPortIndex++) GLI_xSetViewportCamera(g_stEngineStructure.hGLDDevice, g_stEngineStructure.a_hGLDViewport[uc_ViewPortIndex], g_stEngineStructure.a_p_stGameViewportCamera[uc_ViewPortIndex]);
}

void fn_vChangeViewPortPercent(unsigned char _ucVPIndex, unsigned long _ulMode, unsigned long _ulWhat, unsigned long _ulWidth, unsigned long _ulHeight, unsigned long _ulClipTop, unsigned long _ulClipLeft, unsigned long _ulClipBottom, unsigned long _ulClipRight, long _lPosX, long _lPosY)
{
    struct GLD_tdstViewportAttributes_ stViewAttrib;
    struct GLI_tdstCamera_ *p_stCam;
    struct GLD_tdstDeviceAttributes_ stDeviceAttr;

    GAM_PC_M_ulWaitDrawSemaphore(g_stEngineStructure.hDrawSem);
    if (_ulMode == 1)
        GLI_xGetViewportCamera(g_stEngineStructure.hGLDDevice, g_stEngineStructure.a_hGLDViewport[_ucVPIndex], &p_stCam);
    else
        GLI_xGetViewportCamera(g_stEngineStructure.hGLDDevice, g_stEngineStructure.a_hGLDFixViewport[_ucVPIndex], &p_stCam);
    if (p_stCam)
    {
        if (_ulMode == 1)
            GLD_bGetViewportAttributes(g_stEngineStructure.hGLDDevice, g_stEngineStructure.a_hGLDViewport[_ucVPIndex], &stViewAttrib);
        else
            GLD_bGetViewportAttributes(g_stEngineStructure.hGLDDevice, g_stEngineStructure.a_hGLDFixViewport[_ucVPIndex], &stViewAttrib);
        if (_ulWhat == 1)
        {
            stViewAttrib.dwWidthInPercent = _ulWidth;
            stViewAttrib.dwHeightInPercent = _ulHeight;
        }
        else if (_ulWhat == 2)
        {
            stViewAttrib.dwClipTopInPerMille = _ulClipTop;
            stViewAttrib.dwClipLeftInPerMille = _ulClipLeft;
            stViewAttrib.dwClipBottomInPerMille = _ulClipBottom;
            stViewAttrib.dwClipRightInPerMille = _ulClipRight;
        }
        else if (_ulWhat == 3)
        {
            stViewAttrib.iOffsetPosX = _lPosX;
            stViewAttrib.iOffsetPosY = _lPosY;
        }
        else if (_ulWhat == 4)
        {
            stViewAttrib.iOffsetPosX = _lPosX * (long)stViewAttrib.dwWidth / 1000;
            stViewAttrib.iOffsetPosY = _lPosY * (long)stViewAttrib.dwHeight / 1000;
        }
        else if (_ulWhat == 5)
        {
            GLD_bGetDeviceAttributes(g_stEngineStructure.hGLDDevice, &stDeviceAttr);
            stViewAttrib.iOffsetPosX = _lPosX * (long)stDeviceAttr.dwWidth / 100;
            stViewAttrib.iOffsetPosY = _lPosY * (long)stDeviceAttr.dwHeight / 100;
        }
        if (_ulMode == 1)
        {
            GLD_bSetViewportPosition(g_stEngineStructure.hGLDDevice, g_stEngineStructure.a_hGLDViewport[_ucVPIndex], &stViewAttrib);
            GLI_xAdjustCameraToViewport(g_stEngineStructure.hGLDDevice, g_stEngineStructure.a_hGLDViewport[_ucVPIndex], p_stCam);
        }
        else
        {
            GLD_bSetViewportPosition(g_stEngineStructure.hGLDDevice, g_stEngineStructure.a_hGLDFixViewport[_ucVPIndex], &stViewAttrib);
            GLI_xAdjustCameraToViewport(g_stEngineStructure.hGLDDevice, g_stEngineStructure.a_hGLDFixViewport[_ucVPIndex], p_stCam);
        }
    }
    GAM_PC_M_bReleaseDrawSemaphore(g_stEngineStructure.hDrawSem);
}

void fn_vChangeViewportRatio(unsigned char _ucVPIndex, unsigned long ulMode, float xRatio)
{
    struct GLI_tdstCamera_ *p_stCam;

    GAM_PC_M_ulWaitDrawSemaphore(g_stEngineStructure.hDrawSem);
    if (ulMode == 1)
    {
        GLI_xGetViewportCamera(g_stEngineStructure.hGLDDevice, g_stEngineStructure.a_hGLDViewport[_ucVPIndex], &p_stCam);
        if (p_stCam)
        {
            GLI_xSetCameraRatio(p_stCam, xRatio);
            GLI_xAdjustCameraToViewport(g_stEngineStructure.hGLDDevice, g_stEngineStructure.a_hGLDViewport[_ucVPIndex], p_stCam);
        }
    }
    else
    {
        GLI_xGetViewportCamera(g_stEngineStructure.hGLDDevice, g_stEngineStructure.a_hGLDFixViewport[_ucVPIndex], &p_stCam);
        if (p_stCam)
        {
            GLI_xSetCameraRatio(p_stCam, xRatio);
            GLI_xAdjustCameraToViewport(g_stEngineStructure.hGLDDevice, g_stEngineStructure.a_hGLDFixViewport[_ucVPIndex], p_stCam);
        }
    }
    GAM_PC_M_bReleaseDrawSemaphore(g_stEngineStructure.hDrawSem);
}

void GAM_fn_vActualizeAllGameViewportSize(void)
{
    unsigned char uc_ViewPortIndex;
    struct GLI_tdstCamera_* p_stCam;

    for (uc_ViewPortIndex = 0; uc_ViewPortIndex < g_stEngineStructure.ucNumberOfPlayersInMultiMode; uc_ViewPortIndex++) { GLI_xGetViewportCamera(g_stEngineStructure.hGLDDevice, g_stEngineStructure.a_hGLDViewport[uc_ViewPortIndex], &p_stCam); if (p_stCam) { GLI_xAdjustCameraToViewport(g_stEngineStructure.hGLDDevice, g_stEngineStructure.a_hGLDViewport[uc_ViewPortIndex], p_stCam); } GLI_xGetViewportCamera(g_stEngineStructure.hGLDDevice, g_stEngineStructure.a_hGLDFixViewport[uc_ViewPortIndex], &p_stCam); if (p_stCam) { GLI_xAdjustCameraToViewport(g_stEngineStructure.hGLDDevice, g_stEngineStructure.a_hGLDFixViewport[uc_ViewPortIndex], p_stCam); } }
}
