#include "GLI.h"
#include "acp_base.h"
#include "GLD.h"
#include <stddef.h>
#include "GAM.h"
#include "ERM.h"
#include "MMG.h"
#include "TMR.h"
#include "RM3.h"
#include "GLI/Specif/PC_Device.h"
#include "GLI/Specif/PC_DrawList.h"
#include "GLI/Specif/PC_DrawMat.h"

typedef int     BOOL;

#define MMG_PC_M_ulGetCurrentThreadId() GetCurrentThreadId()
unsigned char Mmg_fn_ucGiveChannelId(unsigned long ulThreadId, unsigned char ucGroupId);


static unsigned long GLD_PC_s_bSmoothWaitArmed = 0;
static unsigned long GLD_PC_s_ulSmoothWaitFrames = 0;
static float         GLD_g_fTimerRatio = 0;
unsigned char g_ucGLDModuleId = C_ucModuleNotInitialized;
static unsigned short GLD_gs_wTimerForSmoothSyncro = 0xBEEFu;
short __stdcall TMR_fn_wGetTimerFrequency( short wTimerHandle , unsigned long *p_ulFrequency );

static unsigned long g_bGLDBlockSwaping = 0;
unsigned long DAT_005e6afc = 0;
int GLI_gs_lBackGroundColor = 0;
static unsigned long g_bGLDSwapInProgress = 0;

#define C_NB_MAX_DEVICES            16

#define M_GLD_ParentDeviceHandle( hViewport ) (GLD_tdhDevice)((hViewport) / C_NB_MAX_VPT_IN_DEV);
#define C_NB_MAX_VPT_IN_DEV         16
typedef unsigned long    DWORD;

#define M_GLD_NewViewportHandleFromOld( hDevice, hViewport ) (GLD_tdhViewport)( ((hDevice) * C_NB_MAX_VPT_IN_DEV) + (hViewport) );
#define M_GLD_OldViewportHandle( hViewport ) (GLD_tdhViewport)( (hViewport) % C_NB_MAX_VPT_IN_DEV );
struct GLD_stViewport
{
    struct GLD_tdstViewportAttributes_ stViewAttrib;
    BOOL                                bIsLocked;
};

#define _szPersonalMsg_ "V5.9.0 - August 11th 1997"

struct GLD_stDevice
{
    struct GLD_tdstDeviceAttributes_ stDevAttrib;
    struct GLD_stViewport           *pstViewports[ C_NB_MAX_VPT_IN_DEV ];
    int                              lWriteInProgress;
    DWORD                            a7_dwPCReserved[7];
};

struct GLD_stDevice* g_pstGLDDevices[ C_NB_MAX_DEVICES ];


long GLI_DRV_bEndScene(void);

BOOL GLD_bClearDeviceWithChoice(GLD_tdhDevice hDev, short sChoice);
long __cdecl GLD_PC_lFindFreeDeviceHandle(short *p_hDev);
static BOOL fn_bGetVPHandle( GLD_tdhDevice hDev, GLD_tdhViewport *phVP );
void __cdecl GLD_PC_fn_vRestartFrameTimer(void);
BOOL FUN_0046f690(GLD_tdhDevice hDev, GLD_tdhViewport hVP);

void __cdecl GLD_vCloseErr(void)
{
    FUN_0046f690(0, 0);
    exit(-4);
}

long __cdecl GLD_fn_bInitGLD(void)
{
    int           iSlot;
    struct GLD_stDevice* *ppDeviceTable;


    Erm_fn_vSetCallBackForExit(GLD_vCloseErr);


    if (g_ucGLDModuleId == C_ucModuleNotInitialized) {
        g_ucGLDModuleId = Erm_fn_ucInitErrMsg();
    }

    Mmg_fn_v_InitMmg(g_ucGLDModuleId, 4, C_ulDefaultMaxNbDynamicMalloc);
    Mmg_fn_v_SetModeAlloc(g_ucGLDModuleId, E_ucDynamic, 0);


    ppDeviceTable = g_pstGLDDevices;
    for (iSlot = 0; iSlot < C_NB_MAX_DEVICES; iSlot++) {
        ppDeviceTable[iSlot] = NULL;
    }


    if ((short)TMR_fn_wInitLibrary() == C_wTimerError) {
        Erm_M_UpdateLastError(GLD, C_ucErmDefaultChannel, E_uwGLD_CD_InitTimerLibFailed, C_lErmNoDebugData, C_ucErmOpenInfoWindow, C_ucAllowStopForDebug, _szPersonalMsg_);
        return 0;
    }

    GLD_PC_fn_vRestartFrameTimer();
    return 1;
}

BOOL GLD_bIsDeviceHandleValid(GLD_tdhDevice hDev)
{
    if (hDev >= 0 && hDev < C_NB_MAX_DEVICES) {
        return g_pstGLDDevices[hDev] != 0;
    }
    return FALSE;
}

struct GLD_stViewport * __cdecl GLD_pGetViewport(GLD_tdhDevice hDev, GLD_tdhViewport hOldVP)
{
    struct GLD_stDevice* p_stDevice = g_pstGLDDevices[hDev];
    return p_stDevice->pstViewports[hOldVP];
}

struct GLD_stDevice * __cdecl GLD_pGetDevice(GLD_tdhDevice hDev)
{
    return g_pstGLDDevices[hDev];
}

BOOL GLD_bClearDevice(short hDev)
{
    return GLD_bClearDeviceWithChoice(*(unsigned long *)&hDev, 3);
}

BOOL GLD_bClearDeviceWithChoice(GLD_tdhDevice hDev, short sChoice)
{
    g_bGLDBlockSwaping = 1;
    while (g_bGLDSwapInProgress);
    FUN_0046fe20(sChoice & 2, sChoice & 1, 0);
    g_bGLDBlockSwaping = 0;
    return TRUE;
}

BOOL GLD_bClearViewportWithChoice(GLD_tdhDevice hDev_unused, GLD_tdhViewport hViewport_unused, short choice)
{
    FUN_0046fe20(choice & 2, choice & 1, GLI_gs_lBackGroundColor);
    return 1;
}

BOOL GLD_bCreateDevice(struct GLD_tdstDeviceAttributes_ *pstDevAttrib, short *p_hDev)
{
    short          sScan;
    struct GLD_stDevice *pDevice;
    static  BOOL   bFirstTime = TRUE;

    if (pstDevAttrib->hNormalModeWnd == 0) { pstDevAttrib->hNormalModeWnd = pstDevAttrib->hFullScreenModeWnd; }
    if (pstDevAttrib->hFullScreenModeWnd == 0) { pstDevAttrib->hFullScreenModeWnd = pstDevAttrib->hNormalModeWnd; }

    if ( bFirstTime )
    {
        if ( !GLD_fn_bInitGLD() )
            return FALSE;
        bFirstTime = FALSE;
    }

    if (pstDevAttrib->bFullScreen != 0) {
        for (sScan = 0; sScan < C_NB_MAX_DEVICES; sScan++) {
            struct GLD_stDevice *p_stExistingDev = g_pstGLDDevices[sScan];
            if (p_stExistingDev != NULL &&
                p_stExistingDev->stDevAttrib.bFullScreen != 0) {
                pstDevAttrib->bFullScreen = 0;
                break;
            }
        }
    }

    Mmg_fn_v_SetModeAlloc(g_ucGLDModuleId, E_ucDynamic, Mmg_fn_ucGiveChannelId(MMG_PC_M_ulGetCurrentThreadId(), 0));
    pDevice = (struct GLD_stDevice *)fn_p_vGenAlloc(sizeof(struct GLD_stDevice), Mmg_fn_ucGiveChannelId(MMG_PC_M_ulGetCurrentThreadId(), 0));

    memset(pDevice, 0, sizeof(struct GLD_stDevice));

    pstDevAttrib->dwWidth  = pstDevAttrib->dwFullScreenModeX;
    pstDevAttrib->dwHeight = pstDevAttrib->dwFullScreenModeY;

    GLD_PC_lFindFreeDeviceHandle(p_hDev);

    g_pstGLDDevices[*p_hDev] = pDevice;

    pstDevAttrib->xPixelDimensionX = 0.0003125f;
    pstDevAttrib->xPixelDimensionY = 0.0003125f;
    pstDevAttrib->p_cVirtualScreen    = NULL;
    pstDevAttrib->lPitch              = -1;

    memcpy(&pDevice->stDevAttrib, pstDevAttrib, sizeof(struct GLD_tdstDeviceAttributes_));

    pDevice->lWriteInProgress   = 0;
    pDevice->a7_dwPCReserved[6] = 0;

    return 1;
}

long __cdecl GLD_PC_lFindFreeDeviceHandle(short *p_hDev)
{
    short sSlot;

    for (sSlot = 0; sSlot < C_NB_MAX_DEVICES; sSlot++) {
        if (g_pstGLDDevices[sSlot] == NULL) {
            *p_hDev = sSlot;
            return 1;
        }
    }
    *p_hDev = -1;
    return 0;
}

void fn_vUpdateViewportSizesInPixels( struct GLD_stDevice *p_stDev, struct GLD_stViewport *p_stVP )
{
    int    iLeft, iTop, iRight, iBottom, iClipLeft, iClipRight, iClipTop, iClipBottom, iWidth, iHeight;
    iWidth = 1 + (p_stVP->stViewAttrib.dwWidthInPercent * (p_stDev->stDevAttrib.dwWidth-1)) / 100;
    iHeight = 1 + (p_stVP->stViewAttrib.dwHeightInPercent * (p_stDev->stDevAttrib.dwHeight-1)) / 100;

    p_stVP->stViewAttrib.dwWidth  = iWidth;
    p_stVP->stViewAttrib.dwHeight = iHeight;

    p_stVP->stViewAttrib.dwTopInPixForClip = 0;
    p_stVP->stViewAttrib.dwLeftInPixForClip = 0;
    p_stVP->stViewAttrib.dwBottomInPixForClip = iHeight - 1;
    p_stVP->stViewAttrib.dwRightInPixForClip = iWidth - 1;

    iLeft = p_stVP->stViewAttrib.dwLeftInPixForClip + p_stVP->stViewAttrib.iOffsetPosX;
    iRight = p_stVP->stViewAttrib.dwRightInPixForClip + p_stVP->stViewAttrib.iOffsetPosX;
    iTop = p_stVP->stViewAttrib.dwTopInPixForClip + p_stVP->stViewAttrib.iOffsetPosY;
    iBottom = p_stVP->stViewAttrib.dwBottomInPixForClip + p_stVP->stViewAttrib.iOffsetPosY;

    if((iRight < 0) || (iLeft > (int) (p_stDev->stDevAttrib.dwWidth - 1)))
        p_stVP->stViewAttrib.dwLeftInPixForClip = p_stVP->stViewAttrib.dwRightInPixForClip = 0;
    else if((iBottom < 0) || (iTop > (int) (p_stDev->stDevAttrib.dwHeight-1)))
        p_stVP->stViewAttrib.dwTopInPixForClip = p_stVP->stViewAttrib.dwBottomInPixForClip = 0;
    else
    {
        if(iLeft < 0)
        {
            p_stVP->stViewAttrib.dwLeftInPixForClip = 0;
            p_stVP->stViewAttrib.dwRightInPixForClip = iRight;
        }
        else if(iRight > (int) (p_stDev->stDevAttrib.dwWidth - 1))
        {
            p_stVP->stViewAttrib.dwLeftInPixForClip = iLeft;
            p_stVP->stViewAttrib.dwRightInPixForClip = p_stDev->stDevAttrib.dwWidth - 1;
        }
        else
        {
            p_stVP->stViewAttrib.dwLeftInPixForClip = iLeft;
            p_stVP->stViewAttrib.dwRightInPixForClip = iRight;
        }
        if(iTop < 0)
        {
            p_stVP->stViewAttrib.dwTopInPixForClip = 0;
            p_stVP->stViewAttrib.dwBottomInPixForClip = iBottom;
        }
        else if(iBottom > (int) (p_stDev->stDevAttrib.dwHeight - 1))
        {
            p_stVP->stViewAttrib.dwTopInPixForClip = iTop;
            p_stVP->stViewAttrib.dwBottomInPixForClip = p_stDev->stDevAttrib.dwHeight - 1;
        }
        else
        {
            p_stVP->stViewAttrib.dwTopInPixForClip = iTop;
            p_stVP->stViewAttrib.dwBottomInPixForClip = iBottom;
        }
    }

    iClipTop = (iHeight * p_stVP->stViewAttrib.dwClipTopInPerMille) / 1000;
    iClipBottom = (iHeight * p_stVP->stViewAttrib.dwClipBottomInPerMille) / 1000;
    iClipLeft = (iWidth * p_stVP->stViewAttrib.dwClipLeftInPerMille) / 1000;
    iClipRight = (iWidth * p_stVP->stViewAttrib.dwClipRightInPerMille) / 1000;
    iClipTop += iTop;
    iClipBottom += iTop;
    iClipLeft += iLeft;
    iClipRight += iLeft;

    if(iClipLeft < 0)
        iClipLeft = 0;
    if(iClipTop < 0)
        iClipTop = 0;

    if(iClipRight > (int) (p_stDev->stDevAttrib.dwWidth))
        iClipRight = (p_stDev->stDevAttrib.dwWidth);
    if(iClipBottom > (int) (p_stDev->stDevAttrib.dwHeight))
        iClipBottom = (p_stDev->stDevAttrib.dwHeight);

    p_stVP->stViewAttrib.dwClipTopInPix = iClipTop;
    p_stVP->stViewAttrib.dwClipBottomInPix = iClipBottom;
    p_stVP->stViewAttrib.dwClipLeftInPix = iClipLeft;
    p_stVP->stViewAttrib.dwClipRightInPix = iClipRight;

    p_stVP->bIsLocked = 0;

    p_stVP->stViewAttrib.dwLeftInPix   = p_stVP->stViewAttrib.dwTopInPix = 0;
    p_stVP->stViewAttrib.dwRightInPix  = p_stVP->stViewAttrib.dwWidth;
    p_stVP->stViewAttrib.dwBottomInPix = p_stVP->stViewAttrib.dwHeight;
}

BOOL GLD_bGetDeviceAttributes(GLD_tdhDevice hDev, struct GLD_tdstDeviceAttributes_* pstDevAttrib)
{
    struct GLD_stDevice* p_stDev;

    g_bGLDBlockSwaping = 1;
    while (g_bGLDSwapInProgress);
    p_stDev = GLD_pGetDevice(hDev);
    if (p_stDev == NULL) {
        return 0;
    }
    memcpy(pstDevAttrib, &p_stDev->stDevAttrib, sizeof(struct GLD_tdstDeviceAttributes_));
    g_bGLDBlockSwaping = 0;
    return 1;
}

BOOL GLD_bCreateViewport(GLD_tdhDevice  hDev,
                                  struct GLD_tdstViewportAttributes_ *pstViewAttrib,
                                  GLD_tdhViewport *p_hVP)
{
    struct GLD_stDevice *p_stDev;
    struct GLD_stViewport *pstView;
    GLD_tdhViewport  hOldVP;

    p_stDev = GLD_pGetDevice((short)hDev);
    if (!fn_bGetVPHandle(hDev, &hOldVP)) {
        *p_hVP = -1;
        memset(pstViewAttrib, 0xCC, sizeof(struct GLD_tdstViewportAttributes_));
        Erm_M_UpdateLastError(GLD, C_ucErmDefaultChannel, E_uwGLD_CRV_MaxNumberReached, C_lErmNoDebugData, C_ucErmOpenInfoWindow, C_ucAllowStopForDebug, _szPersonalMsg_);
        return 0;
    }

    Mmg_fn_v_SetModeAlloc(g_ucGLDModuleId, E_ucDynamic,Mmg_fn_ucGiveChannelId(MMG_PC_M_ulGetCurrentThreadId(), 0));
    pstView = (struct GLD_stViewport *)fn_p_vGenAlloc(
                  sizeof(struct GLD_stViewport), Mmg_fn_ucGiveChannelId(MMG_PC_M_ulGetCurrentThreadId(), 0));
    if (!pstView) {
        *p_hVP = -1;
        memset(pstViewAttrib, 0xCC, sizeof(struct GLD_tdstViewportAttributes_));
        return 0;
    }

    memset(pstView, 0, sizeof(struct GLD_stViewport));
    memcpy(&pstView->stViewAttrib, pstViewAttrib, sizeof(struct GLD_tdstViewportAttributes_));

    fn_vUpdateViewportSizesInPixels(p_stDev, pstView);

    pstView->stViewAttrib.dwInitialHeight = pstView->stViewAttrib.dwHeight;
    pstView->stViewAttrib.dwInitialWidth = pstView->stViewAttrib.dwWidth;

    pstView->stViewAttrib.p_vSpecificToXD = NULL;
    pstView->stViewAttrib.p_cVirtualScreen = NULL;
    pstView->stViewAttrib.lPitch = -1;
    pstView->bIsLocked = 0;
    memcpy(pstViewAttrib, &pstView->stViewAttrib, sizeof(struct GLD_tdstViewportAttributes_));

    g_pstGLDDevices[hDev]->pstViewports[hOldVP] = pstView;

    *p_hVP = M_GLD_NewViewportHandleFromOld(hDev, hOldVP);
    return 1;
}

static BOOL fn_bGetVPHandle( GLD_tdhDevice hDev, GLD_tdhViewport *phVP )
{
    GLD_tdhViewport   hVP;
    struct GLD_stDevice *pstDevice;

    pstDevice = GLD_pGetDevice(hDev);

    for ( hVP=0; hVP < C_NB_MAX_VPT_IN_DEV; hVP++ )
    {
        if ( !(pstDevice->pstViewports)[ hVP ] )
        {
            *phVP = hVP;
            return 1;
        }
    }

    *phVP = -1;
    return 0;
}

BOOL GLD_bGetViewportAttributes(GLD_tdhDevice hNotUsed, GLD_tdhViewport hVP, struct GLD_tdstViewportAttributes_ *pstViewAttrib)
{
    GLD_tdhDevice hDev;
    GLD_tdhViewport hOldVP;
    struct GLD_stViewport *pstView;

    g_bGLDBlockSwaping = 1;
    while (g_bGLDSwapInProgress);
    hDev = M_GLD_ParentDeviceHandle(hVP);
    hOldVP = M_GLD_OldViewportHandle(hVP);
    pstView = GLD_pGetViewport(hDev, hOldVP);
    pstView->stViewAttrib.lPitch = -1;
    pstView->stViewAttrib.p_cVirtualScreen = NULL;
    memcpy(pstViewAttrib, &pstView->stViewAttrib, sizeof(struct GLD_tdstViewportAttributes_));
    g_bGLDBlockSwaping = 0;
    return 1;
}

BOOL GLD_bBeginWriteToDevice(void)
{
    return GLI_DRV_bBeginScene();
}

BOOL GLD_bEndWriteToDevice(void)
{
    return GLI_DRV_bEndScene();
}

BOOL GLD_bRequestWriteToViewport(GLD_tdhDevice hNotUsed,
                                          GLD_tdhViewport hVP,
                                          struct GLD_tdstViewportAttributes_ *pstViewAttrib,
                                          BOOL *pbCanWrite)
{
    GLD_tdhDevice       hDev;
    GLD_tdhViewport     hOldVP;
    struct GLD_stDevice *p_stDev;
    struct GLD_stViewport *pstView;

    g_bGLDBlockSwaping = 1;
    while (g_bGLDSwapInProgress);

    hDev = M_GLD_ParentDeviceHandle( hVP );
    p_stDev = GLD_pGetDevice(hDev);
    hOldVP = M_GLD_OldViewportHandle( hVP );
    pstView = GLD_pGetViewport(hDev, hOldVP);

    *pbCanWrite = TRUE;
    memcpy(pstViewAttrib, &pstView->stViewAttrib, sizeof(struct GLD_tdstViewportAttributes_));

    p_stDev->lWriteInProgress = 1;
    g_bGLDBlockSwaping = 0;
    GLI_vSetScissors(pstViewAttrib);
    FUN_00492740(((struct GLI_tdstSpecificAttributesFor3D_ *)pstViewAttrib->p_vSpecificToXD)->p_stCam);

    return TRUE;
}

BOOL GLD_bWriteToViewportFinished(GLD_tdhDevice hNotUsed, GLD_tdhViewport hVP)
{
    GLD_tdhDevice   hDev;
    struct GLD_stDevice* p_stDev;

    hDev = M_GLD_ParentDeviceHandle( hVP );
    p_stDev = GLD_pGetDevice(hDev);
    p_stDev->lWriteInProgress = 0;
    return TRUE;
}

void __cdecl GLD_PC_fn_vRestartFrameTimer(void)
{
    if (GLD_gs_wTimerForSmoothSyncro == 0xBEEFu) {
        unsigned long ulFrequency;

        GLD_gs_wTimerForSmoothSyncro = TMR_fn_wCreateTimer(1);
        TMR_fn_wGetTimerFrequency(GLD_gs_wTimerForSmoothSyncro, &ulFrequency);

        GLD_g_fTimerRatio = 1000.0f / (float)ulFrequency;
    }

    GLD_PC_s_ulSmoothWaitFrames = 0;
    GLD_PC_s_bSmoothWaitArmed = 0;
    TMR_fn_wResetTimer((short)GLD_gs_wTimerForSmoothSyncro);
    TMR_fn_wStartTimer((short)GLD_gs_wTimerForSmoothSyncro);
}

BOOL GLD_bFlipDeviceWithSynchro(GLD_tdhDevice hDev, enum Synchro eSynchro)
{
    DAT_005e6afc++;
    g_bGLDBlockSwaping = 1;
    if (g_bGLDSwapInProgress != 0)
        for (;;) ;
    FUN_0046fed0();
    g_bGLDBlockSwaping = 0;
    TMR_fn_wResetTimer((short)GLD_gs_wTimerForSmoothSyncro);
    TMR_fn_wStartTimer((short)GLD_gs_wTimerForSmoothSyncro);
    return 1;
}

BOOL GLD_bSetViewportPosition(GLD_tdhDevice hNotUsed, GLD_tdhViewport hVP, struct GLD_tdstViewportAttributes_ *pstViewAttrib)
{
    GLD_tdhDevice     hDev;
    GLD_tdhViewport   hOldVP;
    struct GLD_stDevice *p_stDev;
    struct GLD_stViewport *pstView;

    g_bGLDBlockSwaping = 1;
    while (g_bGLDSwapInProgress);
    hDev = M_GLD_ParentDeviceHandle( hVP );
    p_stDev = GLD_pGetDevice(hDev);
    hOldVP = M_GLD_OldViewportHandle( hVP );
    pstView = GLD_pGetViewport(hDev, hOldVP);
    memset(pstView, 0, sizeof(struct GLD_stViewport));
    memcpy(&pstView->stViewAttrib, pstViewAttrib, sizeof(struct GLD_tdstViewportAttributes_));
    fn_vUpdateViewportSizesInPixels(p_stDev, pstView);
    pstView->stViewAttrib.p_cVirtualScreen = NULL;
    pstView->stViewAttrib.lPitch = -1;
    memcpy(pstViewAttrib, &pstView->stViewAttrib, sizeof(struct GLD_tdstViewportAttributes_));
    g_bGLDBlockSwaping = 0;
    return 1;
}

BOOL GLD_bDeleteViewport(GLD_tdhDevice hNotUsed, GLD_tdhViewport hVP)
{
    GLD_tdhDevice       hDev;
    GLD_tdhViewport     hOldVP;
    struct GLD_stDevice *p_stDev;
    struct GLD_stViewport *pstView;

    g_bGLDBlockSwaping = 1;
    while (g_bGLDSwapInProgress);

    hDev = M_GLD_ParentDeviceHandle( hVP );
    p_stDev = GLD_pGetDevice(hDev);
    hOldVP = M_GLD_OldViewportHandle( hVP );
    pstView = GLD_pGetViewport(hDev, hOldVP);

    memset(pstView, 0xCC, sizeof(struct GLD_stViewport));

    Mmg_fn_v_SetModeAlloc(g_ucGLDModuleId, E_ucDynamic, Mmg_fn_ucGiveChannelId(MMG_PC_M_ulGetCurrentThreadId(), 0));
    fn_vGenFree(pstView, Mmg_fn_ucGiveChannelId(MMG_PC_M_ulGetCurrentThreadId(), 0));

    p_stDev->pstViewports[hOldVP] = NULL;

    g_bGLDBlockSwaping = 0;
    return TRUE;
}

BOOL GLD_bDeleteDevice(GLD_tdhDevice hDev)
{
    struct GLD_stDevice *p_stDev;
    GLD_tdhViewport hVP;

    p_stDev = GLD_pGetDevice(hDev);

    if (!g_bGLDSwapInProgress)
    {
        for (hVP = 0; hVP < C_NB_MAX_VPT_IN_DEV; hVP++)
        {
            if (p_stDev->pstViewports[hVP])
            {
                memset(p_stDev->pstViewports[hVP], 0xCC, sizeof(struct GLD_stViewport));
                p_stDev->pstViewports[hVP] = NULL;
            }
        }
    }

    memset(p_stDev, 0xCC, sizeof(struct GLD_stDevice));

    Mmg_fn_v_SetModeAlloc(g_ucGLDModuleId, E_ucDynamic, Mmg_fn_ucGiveChannelId(MMG_PC_M_ulGetCurrentThreadId(), 0));
    fn_vGenFree(p_stDev, Mmg_fn_ucGiveChannelId(MMG_PC_M_ulGetCurrentThreadId(), 0));

    g_pstGLDDevices[hDev] = NULL;
    return TRUE;
}

BOOL GLD_bGiveSpecificAttributesToViewport(GLD_tdhDevice hNotUsed,
                                                    GLD_tdhViewport hVP,
                                                    void          *p_vSpecAttrib)
{
    GLD_tdhDevice   hDev;
    GLD_tdhViewport hOldVP;
    struct GLD_stViewport* pstView;

    hDev = M_GLD_ParentDeviceHandle(hVP);

    hOldVP = M_GLD_OldViewportHandle(hVP);
    pstView = (struct GLD_stViewport*)GLD_pGetViewport(hDev, hOldVP);
    pstView->stViewAttrib.p_vSpecificToXD = p_vSpecAttrib;

    return 1;
}

int GLD_bSetBackgroundColorForDevice(short hDevice, unsigned int crRGB)
{
    (void)hDevice;
    GLI_gs_lBackGroundColor = crRGB;
    return 1;
}

BOOL FUN_0046f690(GLD_tdhDevice hDev, GLD_tdhViewport hVP)
{
    GLD_bDeleteViewport(hDev, hVP);
    g_bGLDBlockSwaping = 1;
    while (g_bGLDSwapInProgress);
    GLD_bDeleteDevice(hDev);
    return TRUE;
}

void FUN_0046f6d0(struct GLD_tdstViewportAttributes_ *pstViewAttrib)
{
    GLI_vSetScissors(pstViewAttrib);
    FUN_00492740(((struct GLI_tdstSpecificAttributesFor3D_ *)pstViewAttrib->p_vSpecificToXD)->p_stCam);
}
