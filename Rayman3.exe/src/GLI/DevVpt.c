#include "GLI.h"
#include "acp_base.h"
#include "GLD.h"
#include <stddef.h>
#include "GAM.h"
#include "ERM.h"
#include "MMG.h"
#include "TMR.h"
#include "RM3.h"

extern int GLI_gs_lBackGroundColor;

static unsigned long GLD_PC_s_bSmoothWaitArmed = 0;
static unsigned long GLD_PC_s_ulSmoothWaitFrames = 0;
static float         GLD_g_fTimerRatio = 0;
static unsigned short GLD_gs_wTimerForSmoothSyncro = 0xBEEFu;
short __stdcall TMR_fn_wGetTimerFrequency( short wTimerHandle , unsigned long *p_ulFrequency );

static unsigned long g_bGLDBlockSwaping = 0;
static unsigned long g_bGLDSwapInProgress = 0;

typedef int     BOOL;
#define C_NB_MAX_DEVICES            16

#define M_GLD_ParentDeviceHandle( hViewport ) (GLD_tdhDevice)((hViewport) / C_NB_MAX_VPT_IN_DEV);
#define C_NB_MAX_VPT_IN_DEV         16
typedef unsigned long    DWORD;

#define M_GLD_OldViewportHandle( hViewport ) (GLD_tdhViewport)( (hViewport) % C_NB_MAX_VPT_IN_DEV );
struct GLD_stViewport
{
    struct GLD_tdstViewportAttributes_ stViewAttrib;
    BOOL                                bIsLocked;
};

#define _szPersonalMsg_ "V5.9.0 - August 11th 1997"
void __cdecl GLD_vCloseErr(void);

struct GLD_stDevice
{
    struct GLD_tdstDeviceAttributes_ stDevAttrib;
    struct GLD_stViewport           *pstViewports[ C_NB_MAX_VPT_IN_DEV ];
    int                              lWriteInProgress;
    DWORD                            a7_dwPCReserved[7];
};

struct GLD_stDevice* g_pstGLDDevices[ C_NB_MAX_DEVICES ];

void __cdecl GLD_PC_fn_vRestartFrameTimer(void);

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
