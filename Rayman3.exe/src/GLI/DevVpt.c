#include "GLI.h"

typedef int     BOOL;
#define C_NB_MAX_DEVICES            16
#include "acp_base.h"
#include "GLD.h"

#include <stddef.h>

#define M_GLD_ParentDeviceHandle( hViewport ) (GLD_tdhDevice)((hViewport) / C_NB_MAX_VPT_IN_DEV);
#define C_NB_MAX_VPT_IN_DEV         16
struct GLD_stDevice * __cdecl GLD_pGetDevice(GLD_tdhDevice hDev);
typedef unsigned long    DWORD;
#include "GAM.h"

#include "ERM.h"
#include "MMG.h"
#include "TMR.h"
#include "RM3.h"

#include "GAM.h"
#define M_GLD_OldViewportHandle( hViewport ) (GLD_tdhViewport)( (hViewport) % C_NB_MAX_VPT_IN_DEV );
struct GLD_stViewport * __cdecl GLD_pGetViewport(GLD_tdhDevice hDev, GLD_tdhViewport hOldVP);
struct GLD_stViewport
{
    struct GLD_tdstViewportAttributes_ stViewAttrib;
    BOOL                                bIsLocked;
};

#define _szPersonalMsg_ "V5.9.0 - August 11th 1997"
void __cdecl GLD_PC_fn_vRestartFrameTimer(void);
void __cdecl GLD_vCloseErr(void);

struct GLD_stDevice
{
    struct GLD_tdstDeviceAttributes_ stDevAttrib;
    struct GLD_stViewport           *pstViewports[ C_NB_MAX_VPT_IN_DEV ];
    int                              lWriteInProgress;
    DWORD                            a7_dwPCReserved[7];
};

struct GLD_stDevice* g_pstGLDDevices[ C_NB_MAX_DEVICES ];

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

BOOL GLD_bWriteToViewportFinished(GLD_tdhDevice hNotUsed, GLD_tdhViewport hVP)
{
    GLD_tdhDevice   hDev;
    struct GLD_stDevice* p_stDev;

    hDev = M_GLD_ParentDeviceHandle( hVP );
    p_stDev = GLD_pGetDevice(hDev);
    p_stDev->lWriteInProgress = 0;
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
