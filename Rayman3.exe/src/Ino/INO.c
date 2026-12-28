
#define __ERROR_STRINGS__
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "ERM.h"
#define __DeclareGlobalVariableErrINO_h__
#include "INO.h"
#include "IPT.h"
#include "INO/Specif/dinput.h"
#include "MMG.h"
#include "SPO.h"
#include "GAM.h"
#include "RM3.h"
#include "SND.h"

int INO_PC_g_lStoredValue = 0;


#define INO_PC_C_cNbMaxEffect            3
#define INO_PC_C_cNbMaxPrecreatedEffect  20

typedef struct INO_stForceFeedBack_ {
    unsigned long        m_ulInUseUntil;
    DICONSTANTFORCE      m_stConstantForce;
    DIEFFECT             m_stEffect;
    DIENVELOPE           m_stEnvelope;
    LPDIRECTINPUTEFFECT  m_lpDIEffect;
} INO_stForceFeedBack;


typedef struct INO_PC_tdstDeviceSlot_ {
    DIDEVICEINSTANCEA     stInstance;
    LPDIRECTINPUTDEVICE8A lpDIDevice;
    INO_stForceFeedBack   m_stForceFeedBack[INO_PC_C_cNbMaxEffect];
    INO_stForceFeedBack   m_stForceFeedBackPrecreated[INO_PC_C_cNbMaxPrecreatedEffect];
    struct stDevice      *p_stDevice;
} INO_PC_tdstDeviceSlot;

INO_PC_tdstDeviceSlot INO_PC_g_aSlotTable[INO_C_wNbMaxDevice];

#define INO_PC_SLOT_SUBTYPE(i)    GET_DIDEVICE_TYPE(INO_PC_g_aSlotTable[i].stInstance.dwDevType)
#define INO_PC_SLOT_DIDEV(i)      (INO_PC_g_aSlotTable[i].lpDIDevice)
#define INO_PC_SLOT_RECORD(i)     (INO_PC_g_aSlotTable[i].p_stDevice)

HWND            INO_PC_g_hWnd;
HINSTANCE       INO_PC_g_hInstance;
LPDIRECTINPUT8A INO_PC_g_pDirectInput = NULL;
static short    INO_PC_g_bErmInited;
static short    INO_PC_g_bMmgInited;
int             INO_PC_g_bInputProduced = 0;

HKL             INO_PC_g_hKeyboardLayout;
unsigned char g_ucINOModuleId = C_ucModuleNotInitialized;
DWORD           INO_PC_g_a2_dwEffectAxes[2] = { DIJOFS_X, DIJOFS_Y };
LONG            INO_PC_g_a2_lEffectDirection[2] = { 0, 0 };
int IPT_PC_g_bMouseEnabled = 0;

short INO_PC_g_wDeviceCount = 0;
#define INO_PC_M_vReleaseInput()                   INO_PC_fn_vReleaseDirectInput()
struct stDevice* INO_PC_g_a_hDevices[INO_C_wNbMaxDevice];
short INO_PC_g_bInited;
#define INO_PC_C_wMaxActiveKey    0x80
unsigned short INO_PC_g_uwActiveKeyCount;
unsigned short INO_g_a_wActiveKey[INO_PC_C_wMaxActiveKey];

int INO_PC_g_lDInputVersion;
short INO_PC_g_wEnumDeviceCount = 0;
typedef struct DIDEVCAPS_DX3 DIDEVCAPS_DX3;
struct DIDEVCAPS_DX3 INO_PC_stDevCapsDX3;
typedef struct DIDEVCAPS DIDEVCAPS;
struct DIDEVCAPS     INO_PC_stDevCapsDX5;
#define INO_PC_M_xClampFFBValue(xValue) max(0.0, min(1.0, INO_PC_M_xFFBValue(xValue)))
#define INO_PC_M_xFFBValue(xValue)      (((xValue) >= 2.0f) ? (xValue) - 2.0 : (xValue))
#define min(a,b)            (((a) < (b)) ? (a) : (b))
#define INO_PC_M_vDemoInput(lInput, lMin, lMax)                                             \
    ucDraw = (unsigned char)INO_PC_M_xRangedRandom(0, 130);                                 \
    if (ucDraw > 125)                                                                       \
        (lInput) = (long)INO_PC_M_xRangedRandom(lMin, lMax);                                \
    else if (ucDraw > 122)                                                                  \
        (lInput) = 0;
#define INO_PC_M_xRangedRandom(lMin, lMax)                                                  \
    ((lMin) + ((float)rand() / (float)RAND_MAX) * ((lMax) - (lMin)))
#define INO_PC_M_lClampMouseAxis(pDevice, lAxis) \
    max(-0xff, min(0xff, (long)(INO_PC_xGetMouseAxis(pDevice) * (lAxis))))
unsigned char INO_PC_aucScanToVK[0x100];
unsigned char INO_PC_aucToAsciiKeyState[0x100];
unsigned char INO_PC_ucAltDown;
unsigned char INO_PC_ucCapsOn;
unsigned char INO_PC_ucCtrlDown;
unsigned char INO_PC_ucShiftDown;
unsigned char INO_PC_aucKeyboardLayoutName[0x20];

unsigned short Erm_fn_uwCheckError(unsigned char ucModuleId, unsigned long ulChannelId);

BOOL GLD_bIsDeviceHandleValid( GLD_tdhDevice ); extern void GLD_vInvalidateDeviceHandle( GLD_tdhDevice * );
#define INO_PC_M_wReadMouse(pDevice)               INO_PC_wReadMouseDI(pDevice)
#define INO_PC_M_wReadJoystick(pDevice)            INO_PC_wReadJoystickDI(pDevice)

short __cdecl INO_PC_bInitDirectInput(HINSTANCE hInstance, HWND hWindow);
short __cdecl INO_PC_wAssignDeviceSlot(struct stDevice *pDevice);
short __cdecl INO_PC_wReleaseDeviceSlot(struct stDevice *pDevice);
void __cdecl INO_PC_fn_vReleaseDirectInput(void);
short __cdecl INO_PC_wRefreshDeviceCaps(struct stDevice *pDevice);
void __cdecl FUN_00584c60(INO_stForceFeedBack *_p_stFFB);
short __cdecl INO_PC_wSetupMouseDI(struct stDevice *pDevice);
short __cdecl INO_PC_ReadMouse(struct stDevice *pDevice);
short __cdecl INO_PC_wReadMouseDemo(struct stDevice *pDevice);
short __cdecl INO_PC_wReadMouseDI(struct stDevice *hDevice);
void __cdecl INO_PC_fn_vAccumulateMouseAxes(struct stDevice *pDevice);
void __cdecl INO_PC_fn_vPushSampleRecord(struct stDevice *pDevice);
float __cdecl INO_PC_xGetMouseAxis(struct stDevice *pDevice);
short __cdecl INO_PC_wSetupKeyboardDI(struct stDevice *pDevice);
short __cdecl INO_PC_ReadKeyboard(struct stDevice *pDevice);
short __cdecl INO_PC_wFlipBufferIndex(struct stDevice *pDevice);
short __cdecl INO_fn_wReadKeyboard(struct stDevice *hDevice);
short __cdecl INO_PC_fn_wReadKeyboardFrame(struct stDevice *pDevice);
short INO_PC_wSetupJoystickDI(struct stDevice *pDevice);
short __cdecl INO_PC_ReadJoystick(struct stDevice *pDevice);
short __cdecl INO_PC_wReadJoystickDemo(struct stDevice *pDevice);
short __cdecl INO_PC_wReadJoystickDI(struct stDevice *pDevice);
void __cdecl INO_PC_fn_vUpdateAxisFlags(struct stDevice *pDevice);
void __cdecl INO_PC_fn_vPushTripleRecord(struct stDevice *pDevice);

void __cdecl INO_PC_vSetStoredValue(int lValue)
{
    INO_PC_g_lStoredValue = lValue;
}

int __cdecl INO_PC_lGetStoredValue(void)
{
    return INO_PC_g_lStoredValue;
}

void INO_fn_vUpdateLastError(unsigned short uwErrorCode)
{
#line 132 ".\\InoMain.c"
    Erm_M_UpdateLastError(INO, C_ucErmDefaultChannel, uwErrorCode, C_lErmNoDebugData, C_ucErmOpenInfoWindow, C_ucAllowStopForDebug, NULL);
}

void * __cdecl FUN_00584000(unsigned long ulSize)
{
    void *p_vMem;

    Mmg_M_SetModeAlloc4Ch(INO, E_ucDynamic, 0);
    p_vMem = Mmg_fn_p_vAlloc4Ch(ulSize, 0);
    if (Erm_M_uwCheckError(Mmg, C_ucErmDefaultChannel))
    {
#line 147 ".\\InoMain.c"
        Erm_M_ClearLastError(C_ucErmDefaultChannel);
        INO_fn_vUpdateLastError(E_uwINO_FatalFailedAllocationMem);
        return NULL;
    }
    return p_vMem;
}

void __cdecl FUN_00584060(void *p_vMem)
{
    Mmg_M_SetModeAlloc4Ch(INO, E_ucDynamic, 0);
    Mmg_fn_vFree4Ch(p_vMem, 0);
    if (Erm_M_uwCheckError(Mmg, C_ucErmDefaultChannel))
    {
#line 157 ".\\InoMain.c"
        Erm_M_ClearLastError(C_ucErmDefaultChannel);
    }
}

short __cdecl INO_PC_bIsInited(void)
{
    if (INO_PC_g_bInited == 0)
    {
        INO_fn_vUpdateLastError(E_uwINO_NotInitialized);
        return 0;
    }

    return 1;
}

short __cdecl INO_fn_wInit(HINSTANCE hInstance, HWND hWindow)
{
    int i;

    if (INO_PC_g_bInited == 0)
    {
        if (!INO_PC_g_bErmInited)
        {
#line 194 ".\\InoMain.c"
            Erm_M_InitErrMsg(INO)
            INO_PC_g_bErmInited = 1;
        }
        if (!INO_PC_g_bMmgInited)
        {
            Mmg_fn_v_InitMmg(g_ucINOModuleId, 4, C_ulDefaultMaxNbDynamicMalloc);
            INO_PC_g_bMmgInited = 1;
        }
        for (i = 0; i < INO_C_wNbMaxDevice; i++)
            INO_PC_g_a_hDevices[i] = (struct stDevice*)0;
        if (INO_PC_bInitDirectInput(hInstance, hWindow) == 0)
            return 0;
        INO_PC_g_bInited = 1;
        srand((unsigned int)time(NULL));
        INO_PC_g_bInputProduced = 0;
    }
    return 1;
}

void __cdecl INO_fn_vRelease(void)
{
    int i;

    if (INO_PC_g_bInited != 0) {
        for (i = 0; i < INO_C_wNbMaxDevice; i++) {
            if (INO_PC_g_a_hDevices[i] != (struct stDevice*)0) {
                INO_fn_wReleaseDevice(INO_PC_g_a_hDevices[i]);
            }
        }
        INO_PC_M_vReleaseInput();
    }
    INO_PC_g_bInited = 0;
}

struct stDevice* __cdecl INO_fn_hCreateDevice(unsigned short uwType, short wHistoricSize)
{
    struct stDevice *pDevice;
    unsigned int    uCapsSize, uStateSize;
    int             iHistStride;
    long            lSlot;

    if (INO_PC_bIsInited())
    {
        if (INO_PC_g_wDeviceCount == INO_C_wNbMaxDevice)
        {
            INO_fn_vUpdateLastError(E_uwINO_TooManyDevice);
            return (struct stDevice*)0;
        }
        pDevice = (struct stDevice *)FUN_00584000(sizeof(struct stDevice));
        if (pDevice == (struct stDevice *)0)
        {
            INO_fn_vUpdateLastError(E_uwINO_FatalFailedAllocationMem);
            return (struct stDevice*)0;
        }
        pDevice->m_uwType = uwType;
        switch (uwType)
        {
        case INO_C_uwMouse:
            uCapsSize = sizeof(struct INO_PC_tdstAxisDeviceCaps_); uStateSize = sizeof(struct INO_PC_tdstMouseState_); iHistStride = sizeof(struct INO_PC_tdstMouseRecord_);
            break;
        case INO_C_uwKeyboard:
            uCapsSize = sizeof(struct INO_tdstKeyboardCaps_); uStateSize = sizeof(struct INO_tdstKeyboardState_); iHistStride = sizeof(struct INO_tdstKeyboardRecord_);
            break;
        case INO_C_uwJoystick:
            uCapsSize = sizeof(struct INO_PC_tdstAxisDeviceCaps_); uStateSize = sizeof(struct INO_PC_tdstJoyState_); iHistStride = sizeof(struct INO_PC_tdstJoyRecord_);
            break;
        default:
            return (struct stDevice*)0;
        }

        pDevice->m_p_stCaps = (struct stDevCaps *)FUN_00584000(uCapsSize);
        if (pDevice->m_p_stCaps == (struct stDevCaps *)0)
        {
            INO_fn_vUpdateLastError(E_uwINO_FatalFailedAllocationMem);
            FUN_00584060(pDevice);
            return (struct stDevice*)0;
        }
        memset(pDevice->m_p_stCaps, 0, uCapsSize);

        pDevice->m_p_stState = (struct stDevState *)FUN_00584000(uStateSize);
        if (pDevice->m_p_stState == (struct stDevState *)0)
        {
            INO_fn_vUpdateLastError(E_uwINO_FatalFailedAllocationMem);
            FUN_00584060(pDevice->m_p_stCaps);
            FUN_00584060(pDevice);
            return (struct stDevice*)0;
        }
        memset(pDevice->m_p_stState, 0, uStateSize);

        pDevice->m_pvHistoric = FUN_00584000(iHistStride * wHistoricSize);
        if (pDevice->m_pvHistoric == (void *)0)
        {
            INO_fn_vUpdateLastError(E_uwINO_FatalFailedAllocationMem);
            FUN_00584060(pDevice->m_p_stState);
            FUN_00584060(pDevice->m_p_stCaps);
            FUN_00584060(pDevice);
            return (struct stDevice*)0;
        }
        pDevice->m_wHistoricSize = wHistoricSize;
        pDevice->m_wHistoricHead = 0;
        pDevice->m_wRecordNumber = 0;
        memset(pDevice->m_pvHistoric, 0, iHistStride * wHistoricSize);
        pDevice->m_ulLastTimeCount = 0;

        lSlot = INO_PC_wAssignDeviceSlot(pDevice);
        if (lSlot != -1)
        {
            INO_PC_g_a_hDevices[lSlot] = pDevice;
            INO_PC_g_wDeviceCount++;
            if (uwType & (INO_C_uwMouse | INO_C_uwKeyboard))
                INO_fn_wActivateDevice(pDevice);
            return pDevice;
        }
        FUN_00584060(pDevice->m_p_stState);
        FUN_00584060(pDevice->m_p_stCaps);
        FUN_00584060(pDevice);
    }
    return (struct stDevice*)0;
}

short __cdecl INO_fn_wReleaseDevice(struct stDevice* hDevice)
{
    int i;

    if (!INO_PC_bIsInited())
        return 0;

    for (i = 0; i < INO_C_wNbMaxDevice; i++)
    {
        if (INO_PC_g_a_hDevices[i] == hDevice)
        {
            INO_PC_g_a_hDevices[i] = (struct stDevice*)0;
            break;
        }
    }

    if (i == INO_C_wNbMaxDevice)
    {
        INO_fn_vUpdateLastError(E_uwINO_WarningInvalidDevice);
        return 0;
    }
    INO_PC_wReleaseDeviceSlot(hDevice);
    INO_PC_g_a_hDevices[i] = (struct stDevice*)0;
    FUN_00584060(hDevice->m_p_stState);
    FUN_00584060(hDevice->m_p_stCaps);
    FUN_00584060(hDevice->m_pvHistoric);
    FUN_00584060(hDevice);
    INO_PC_g_wDeviceCount--;
    return 1;
}

short __cdecl INO_fn_wIsHandleValid(struct stDevice* hDev)
{
    int i;

    if (INO_PC_bIsInited() && hDev != (struct stDevice*)0) {
        for (i = 0; i < INO_C_wNbMaxDevice; i++) {
            if (INO_PC_g_a_hDevices[i] == hDev) {
                return 1;
            }
        }
    }
    return 0;
}

short __cdecl INO_fn_wInvalidateHandle(struct stDevice* *hDev)
{
    if (!INO_PC_bIsInited())
        return 0;
    *hDev = (struct stDevice*)0;
    return 1;
}

short __cdecl INO_fn_wReadAllDevices(unsigned short uwType, short wMode)
{
    short sResult;
    int   i;

    sResult = 1;
    if (!INO_PC_bIsInited())
        return 0;

    for (i = 0; i < INO_C_wNbMaxDevice; i++)
    {
        if (INO_PC_g_a_hDevices[i] != (struct stDevice*)0 && INO_PC_g_a_hDevices[i]->m_uwType == uwType &&
            (INO_PC_g_a_hDevices[i]->m_p_stState->m_ucStatus & INO_C_ucActivated) != 0)
        {
            switch (wMode)
            {
            case INO_C_wAllDevices:
                INO_PC_wRefreshDeviceCaps(INO_PC_g_a_hDevices[i]);
                break;
            }
            if ((INO_PC_g_a_hDevices[i]->m_p_stState->m_ucStatus & INO_C_ucConnected) != 0)
                sResult &= INO_M_wReadDevice(INO_PC_g_a_hDevices[i]);
#line 501 ".\\InoMain.c"
            if (Erm_M_uwCheckError(INO, C_ucErmDefaultChannel)) Erm_M_ClearLastError(C_ucErmDefaultChannel);
        }
    }
    return sResult;
}

short __cdecl INO_fn_wActivateDevice(struct stDevice* hDev)
{
    if (INO_PC_bIsInited() && INO_fn_wIsHandleValid(hDev)) {
        hDev->m_p_stState->m_ucStatus |= INO_C_ucActivated;
        return 1;
    }
    return 0;
}

short __cdecl INO_fn_wDeactivateDevice(struct stDevice* hDev)
{
    if (INO_PC_bIsInited() && INO_fn_wIsHandleValid(hDev)) {
        hDev->m_p_stState->m_ucStatus &= (unsigned char)~INO_C_ucActivated;
        return 1;
    }
    return 0;
}

BOOL __stdcall INO_PC_bEnumDeviceCallback(LPCDIDEVICEINSTANCEA lpddi, LPVOID pvRef)
{
    LPDIRECTINPUTDEVICE8A pDev;
    LPCDIDATAFORMAT       pFmt;
    DWORD                 dwFlags;

    if (IDirectInput8_CreateDevice(INO_PC_g_pDirectInput, &lpddi->guidInstance, &pDev, NULL) != DI_OK)
        return DIENUM_STOP;
    switch (GET_DIDEVICE_TYPE(lpddi->dwDevType))
    {
    case DI8DEVTYPE_MOUSE:
        pFmt = &c_dfDIMouse;
        dwFlags = DISCL_NONEXCLUSIVE | DISCL_FOREGROUND;
        break;
    case DI8DEVTYPE_KEYBOARD:
        pFmt = &c_dfDIKeyboard;
        dwFlags = DISCL_NONEXCLUSIVE | DISCL_FOREGROUND;
        break;
    case DI8DEVTYPE_JOYSTICK:
    case DI8DEVTYPE_GAMEPAD:
    case DI8DEVTYPE_DRIVING:
    case DI8DEVTYPE_FLIGHT:
        pFmt = &c_dfDIJoystick;
        dwFlags = DISCL_EXCLUSIVE | DISCL_FOREGROUND;
        break;
    default:
        return DIENUM_STOP;
    }
    IDirectInputDevice8_Unacquire(pDev);
    if (IDirectInputDevice8_SetDataFormat(pDev, pFmt) != DI_OK)
    {
        IDirectInputDevice8_Release(pDev);
        return DIENUM_STOP;
    }
    if (IDirectInputDevice8_SetCooperativeLevel(pDev, INO_PC_g_hWnd, dwFlags) != DI_OK)
    {
        IDirectInputDevice8_Release(pDev);
        return DIENUM_STOP;
    }
    INO_PC_g_aSlotTable[INO_PC_g_wEnumDeviceCount].stInstance = *lpddi;
    INO_PC_SLOT_DIDEV(INO_PC_g_wEnumDeviceCount) = pDev;
    INO_PC_g_wEnumDeviceCount++;
    return DIENUM_CONTINUE;
}

short __cdecl INO_PC_bInitDirectInput(HINSTANCE hInstance, HWND hWindow)
{
    long hr;

    if (INO_PC_g_pDirectInput != NULL)
        return 1;
    INO_PC_g_wEnumDeviceCount = 0;
    hr = DirectInput8Create(hInstance, DIRECTINPUT_VERSION, &IID_IDirectInput8A, (LPVOID *)&INO_PC_g_pDirectInput, NULL);
    INO_PC_g_lDInputVersion = DIRECTINPUT_VERSION;
    if (hr != DI_OK)
    {
        INO_PC_g_pDirectInput = NULL;
        INO_PC_g_lDInputVersion = 0;
        INO_fn_vUpdateLastError(E_uwINO_FatalDirectInpuNotFound);
        return 0;
    }
    INO_PC_g_hWnd = hWindow;
    memset(INO_PC_g_aSlotTable, 0, sizeof(INO_PC_g_aSlotTable));
    INO_PC_g_hInstance = hInstance;
    hr = IDirectInput8_EnumDevices(INO_PC_g_pDirectInput, DI8DEVCLASS_ALL, INO_PC_bEnumDeviceCallback, NULL, DIEDFL_ALLDEVICES);
    return (short)(hr == DI_OK);
}

short __cdecl INO_PC_wAssignDeviceSlot(struct stDevice *pDevice)
{
    short         sSlot;
    short         sSetup;
    unsigned long ulType;

    for (sSlot = 0; sSlot < INO_C_wNbMaxDevice; sSlot++)
    {
        if (INO_PC_SLOT_RECORD(sSlot) == (struct stDevice *)0)
        {
            ulType = INO_PC_SLOT_SUBTYPE(sSlot);
            if ((pDevice->m_uwType == INO_C_uwJoystick && (ulType == DI8DEVTYPE_JOYSTICK || ulType == DI8DEVTYPE_GAMEPAD || ulType == DI8DEVTYPE_FLIGHT || ulType == DI8DEVTYPE_DRIVING)) ||
                (pDevice->m_uwType != INO_C_uwJoystick && ulType == pDevice->m_uwType))
            {
                INO_PC_SLOT_RECORD(sSlot) = pDevice;
                sSetup = 0;
                switch (pDevice->m_uwType)
                {
                case INO_C_uwMouse:
                    pDevice->m_pfnRead = INO_PC_ReadMouse;
                    sSetup = INO_PC_wSetupMouseDI(pDevice);
                    break;
                case INO_C_uwKeyboard:
                    pDevice->m_pfnRead = INO_PC_ReadKeyboard;
                    sSetup = INO_PC_wSetupKeyboardDI(pDevice);
                    break;
                case INO_C_uwJoystick:
                    pDevice->m_pfnRead = INO_PC_ReadJoystick;
                    sSetup = INO_PC_wSetupJoystickDI(pDevice);
                    break;
                }
                if (sSetup == 0)
                {
                    INO_fn_vUpdateLastError(E_uwINO_DeviceInitFailed);
                    return -1;
                }
                switch (IDirectInputDevice8_Acquire(INO_PC_SLOT_DIDEV(sSlot)))
                {
                case DIERR_INPUTLOST:
                    pDevice->m_p_stState->m_ucStatus &= (unsigned char)~INO_C_ucAcquired;
                    return sSlot;
                case DIERR_INVALIDPARAM:
                    pDevice->m_p_stState->m_ucStatus &= (unsigned char)~INO_C_ucAcquired;
                    INO_fn_vUpdateLastError(E_uwINO_DirectInputError);
                    return -1;
                case DI_OK:
                case DI_NOEFFECT:
                    pDevice->m_p_stState->m_ucStatus |= INO_C_ucAcquired;
                    break;
                }
                return sSlot;
            }
        }
    }
    return -1;
}

short __cdecl INO_PC_wReleaseDeviceSlot(struct stDevice *pDevice)
{
    int iSlot;

    for (iSlot = 0; iSlot < INO_C_wNbMaxDevice; iSlot++)
    {
        if (INO_PC_SLOT_RECORD(iSlot) == pDevice)
        {
            IDirectInputDevice8_Unacquire(INO_PC_SLOT_DIDEV(iSlot));
            memset(&INO_PC_g_aSlotTable[iSlot], 0, sizeof(INO_PC_tdstDeviceSlot));
            return 1;
        }
    }
    return 0;
}

void __cdecl INO_PC_fn_vReleaseDirectInput(void)
{
    int i;

    if (INO_PC_g_pDirectInput != NULL)
    {
        for (i = 0; i < INO_C_wNbMaxDevice; i++)
        {
            if (INO_PC_SLOT_RECORD(i) != 0)
            {
                IDirectInputDevice8_Release(INO_PC_SLOT_DIDEV(i));
                INO_PC_wReleaseDeviceSlot(INO_PC_SLOT_RECORD(i));
            }
        }
        IDirectInput8_Release(INO_PC_g_pDirectInput);
        INO_PC_g_pDirectInput = NULL;
    }
}

short __cdecl INO_fn_wGetNbDevices(unsigned short uwType)
{
    int            iCount;
    int            i;
    INO_PC_tdstDeviceSlot *p_stSlot;
    unsigned long  ulType;

    iCount = 0;
    if (INO_PC_g_pDirectInput == NULL)
        return 0;
    for (i = 0, p_stSlot = INO_PC_g_aSlotTable; i < INO_C_wNbMaxDevice; i++, p_stSlot++)
    {
        if (uwType == INO_C_uwJoystick)
        {
            ulType = GET_DIDEVICE_TYPE(p_stSlot->stInstance.dwDevType);
            if (ulType == DI8DEVTYPE_GAMEPAD || ulType == DI8DEVTYPE_JOYSTICK || ulType == DI8DEVTYPE_FLIGHT || ulType == DI8DEVTYPE_DRIVING)
                iCount++;
        }
        else if (GET_DIDEVICE_TYPE(p_stSlot->stInstance.dwDevType) == uwType)
            iCount++;
    }
    return (short)iCount;
}

BOOL __stdcall FUN_005849d0(LPCDIEFFECTINFOA _p_stEffectInfo, LPVOID _p_vRef)
{
    *(BOOL *)_p_vRef = TRUE;
    return DIENUM_STOP;
}

long __cdecl INO_PC_wAcquireDeviceAndGetCaps(struct stDevice *pDevice)
{
    short                      wSlot;
    short                      i;
    struct INO_PC_tdstAxisDeviceCaps_ *pCaps;
    long                       hr;
    BOOL                       bForceFeedBack;

    pCaps = (struct INO_PC_tdstAxisDeviceCaps_ *)pDevice->m_p_stCaps;

    for (wSlot = 0; wSlot < INO_C_wNbMaxDevice; wSlot++)
        if (INO_PC_SLOT_RECORD(wSlot) == pDevice)
            break;
    if (wSlot != INO_C_wNbMaxDevice)
    {
        IDirectInputDevice8_Acquire(INO_PC_SLOT_DIDEV(wSlot));

        if (INO_PC_g_lDInputVersion == 0x0300)
        {
            memset(&INO_PC_stDevCapsDX3, 0, sizeof(INO_PC_stDevCapsDX3));
            INO_PC_stDevCapsDX3.dwSize = sizeof(struct DIDEVCAPS_DX3);
            hr = IDirectInputDevice8_GetCapabilities(INO_PC_SLOT_DIDEV(wSlot), (struct DIDEVCAPS*)&INO_PC_stDevCapsDX3);
        }
        else
        {
            memset(&INO_PC_stDevCapsDX5, 0, sizeof(INO_PC_stDevCapsDX5));
            INO_PC_stDevCapsDX5.dwSize = sizeof(struct DIDEVCAPS);
            hr = IDirectInputDevice8_GetCapabilities(INO_PC_SLOT_DIDEV(wSlot), &INO_PC_stDevCapsDX5);
        }

        if (hr == DI_OK)
        {
            if (INO_PC_g_lDInputVersion == 0x0300)
            {
                if (INO_PC_stDevCapsDX3.dwFlags & DIDC_ATTACHED)
                    pDevice->m_p_stState->m_ucStatus |= INO_C_ucConnected;
                pCaps->m_ucNbButtons = (unsigned char)INO_PC_stDevCapsDX3.dwButtons;
                switch (pDevice->m_uwType)
                {
                case INO_C_uwJoystick:
                    pCaps->ucNbPOVs = (unsigned char)INO_PC_stDevCapsDX3.dwPOVs;
                case INO_C_uwMouse:
                    pCaps->ucNbAxes = (unsigned char)INO_PC_stDevCapsDX3.dwAxes;
                    break;
                }
                return INO_PC_stDevCapsDX3.dwDevType;
            }
            if (INO_PC_stDevCapsDX5.dwFlags & DIDC_ATTACHED)
                pDevice->m_p_stState->m_ucStatus |= INO_C_ucConnected;
            pCaps->m_ucNbButtons = (unsigned char)INO_PC_stDevCapsDX5.dwButtons;
            pCaps->m_ucForceFeedBack = 0;
            if (INO_PC_stDevCapsDX5.dwFlags & DIDC_FORCEFEEDBACK)
            {
                bForceFeedBack = FALSE;
                if (IDirectInputDevice8_EnumEffects(INO_PC_SLOT_DIDEV(wSlot), FUN_005849d0, &bForceFeedBack, DIEFT_CONSTANTFORCE) >= 0)
                {
                    pCaps->m_ucForceFeedBack = (unsigned char)bForceFeedBack;
                    for (i = 0; i < INO_PC_C_cNbMaxEffect; i++)
                        FUN_00584c60(&INO_PC_g_aSlotTable[wSlot].m_stForceFeedBack[i]);
                    for (i = 0; i < INO_PC_C_cNbMaxPrecreatedEffect; i++)
                        FUN_00584c60(&INO_PC_g_aSlotTable[wSlot].m_stForceFeedBackPrecreated[i]);
                }
            }
            if (pDevice->m_uwType == INO_C_uwJoystick)
            {
                pCaps->ucNbAxes = (unsigned char)INO_PC_stDevCapsDX5.dwAxes;
                pCaps->ucNbPOVs = (unsigned char)INO_PC_stDevCapsDX5.dwPOVs;
            }
            return INO_PC_stDevCapsDX5.dwDevType;
        }
        pDevice->m_p_stState->m_ucStatus &= (unsigned char)~INO_C_ucConnected;
        pDevice->m_p_stState->m_ucStatus &= (unsigned char)~INO_C_ucAcquired;
        INO_fn_vUpdateLastError(E_uwINO_DeviceInitFailed);
    }
    return 0;
}

short __cdecl INO_PC_wRefreshDeviceCaps(struct stDevice *pDevice)
{
    short wSlot;

    for (wSlot = 0; wSlot < INO_C_wNbMaxDevice; wSlot++)
        if (INO_PC_SLOT_RECORD(wSlot) == pDevice)
            break;
    if (wSlot == INO_C_wNbMaxDevice)
        return 0;

    memset(&INO_PC_stDevCapsDX3, 0, sizeof(INO_PC_stDevCapsDX3));
    INO_PC_stDevCapsDX3.dwSize = sizeof(struct DIDEVCAPS_DX3);
    if (IDirectInputDevice8_GetCapabilities(INO_PC_SLOT_DIDEV(wSlot), (struct DIDEVCAPS*)&INO_PC_stDevCapsDX3) == DI_OK)
    {
        if (INO_PC_stDevCapsDX3.dwFlags & DIDC_ATTACHED)
        {
            pDevice->m_p_stState->m_ucStatus |= INO_C_ucConnected;
            return 1;
        }
        pDevice->m_p_stState->m_ucStatus &= (unsigned char)~INO_C_ucConnected;
    }
    return 0;
}

void __cdecl FUN_00584c60(INO_stForceFeedBack *_p_stFFB)
{
    _p_stFFB->m_ulInUseUntil = 0;
    _p_stFFB->m_stEnvelope.dwSize = sizeof(DIENVELOPE);
    _p_stFFB->m_stEffect.dwSize = sizeof(struct DIEFFECT);
    _p_stFFB->m_stEffect.dwFlags = DIEFF_POLAR | DIEFF_OBJECTOFFSETS;
    _p_stFFB->m_stEffect.dwSamplePeriod = 0;
    _p_stFFB->m_stEffect.dwGain = DI_FFNOMINALMAX;
    _p_stFFB->m_stEffect.dwTriggerButton = DIEB_NOTRIGGER;
    _p_stFFB->m_stEffect.dwTriggerRepeatInterval = 0;
    _p_stFFB->m_stEffect.cAxes = 2;
    _p_stFFB->m_stEffect.rgdwAxes = INO_PC_g_a2_dwEffectAxes;
    _p_stFFB->m_stEffect.rglDirection = INO_PC_g_a2_lEffectDirection;
    _p_stFFB->m_stEffect.cbTypeSpecificParams = sizeof(DICONSTANTFORCE);
    _p_stFFB->m_stEffect.lpvTypeSpecificParams = &_p_stFFB->m_stConstantForce;
    _p_stFFB->m_stEffect.dwStartDelay = 0;
}

signed char __cdecl INO_fn_cPreCreateConstantFFBEffect(struct stDevice* hDev, float xFadeInStartValue, float xFadeInTime,
    float xConstantValue, float xConstantTime, float xFadeOutStopValue, float xFadeOutTime)
{
    short                i;
    short                wEffectNumber;
    short                wDev;
    INO_stForceFeedBack *p_stUsedForceFeedBack;

    wEffectNumber = -1;
    if (hDev == NULL || !hDev->m_p_stCaps->m_ucForceFeedBack)
        return -1;
    for (i = 0; i < INO_C_wNbMaxDevice; i++)
        if (INO_PC_SLOT_RECORD(i) == hDev)
            break;
    if (i == INO_C_wNbMaxDevice)
        return -1;
    wDev = i;

    for (i = 0; (i < INO_PC_C_cNbMaxPrecreatedEffect) && (wEffectNumber == -1); i++)
        if (INO_PC_g_aSlotTable[wDev].m_stForceFeedBackPrecreated[i].m_ulInUseUntil == 0)
            wEffectNumber = i;
    if (wEffectNumber == -1)
        return -1;

    p_stUsedForceFeedBack = &INO_PC_g_aSlotTable[wDev].m_stForceFeedBackPrecreated[wEffectNumber];
    p_stUsedForceFeedBack->m_ulInUseUntil = 0xFFFFFFFF;

    xFadeInStartValue = INO_PC_M_xClampFFBValue(xFadeInStartValue);
    xFadeInTime = max(0.0f, xFadeInTime);
    xConstantValue = INO_PC_M_xClampFFBValue(xConstantValue);
    xFadeOutStopValue = INO_PC_M_xClampFFBValue(xFadeOutStopValue);
    xFadeOutTime = max(0.0f, xFadeOutTime);

    if (p_stUsedForceFeedBack->m_lpDIEffect)
    {
        IDirectInputEffect_Unload(p_stUsedForceFeedBack->m_lpDIEffect);
        p_stUsedForceFeedBack->m_lpDIEffect = NULL;
    }
    p_stUsedForceFeedBack->m_stConstantForce.lMagnitude = (long)(xConstantValue * (float)DI_FFNOMINALMAX);
    if (xFadeInTime != 0.0f || xFadeOutTime != 0.0f)
    {
        p_stUsedForceFeedBack->m_stEnvelope.dwAttackLevel = (unsigned long)(xFadeInStartValue * (float)DI_FFNOMINALMAX);
        p_stUsedForceFeedBack->m_stEnvelope.dwAttackTime = (unsigned long)(xFadeInTime * (float)DI_SECONDS);
        if (xConstantTime < 0.0f)
        {
            p_stUsedForceFeedBack->m_stEnvelope.dwFadeLevel = 0;
            p_stUsedForceFeedBack->m_stEnvelope.dwFadeTime = 0;
        }
        else
        {
            p_stUsedForceFeedBack->m_stEnvelope.dwFadeLevel = (unsigned long)(xFadeOutStopValue * (float)DI_FFNOMINALMAX);
            p_stUsedForceFeedBack->m_stEnvelope.dwFadeTime = (unsigned long)(xFadeOutTime * (float)DI_SECONDS);
        }
    }
    if (xConstantTime < 0.0f)
        p_stUsedForceFeedBack->m_stEffect.dwDuration = INFINITE;
    else
        p_stUsedForceFeedBack->m_stEffect.dwDuration = (unsigned long)((xFadeInTime + xConstantTime + xFadeOutTime) * (float)DI_SECONDS);
    if (xFadeInTime == 0.0f && xFadeOutTime == 0.0f)
        p_stUsedForceFeedBack->m_stEffect.lpEnvelope = NULL;
    else
        p_stUsedForceFeedBack->m_stEffect.lpEnvelope = &p_stUsedForceFeedBack->m_stEnvelope;

    if (IDirectInputDevice8_CreateEffect(INO_PC_SLOT_DIDEV(wDev), &GUID_ConstantForce, &p_stUsedForceFeedBack->m_stEffect, &p_stUsedForceFeedBack->m_lpDIEffect, NULL) < 0)
    {
        p_stUsedForceFeedBack->m_ulInUseUntil = 0;
        return -1;
    }
    return (signed char)wEffectNumber;
}

void __cdecl INO_fn_vDeletePreCreatedConstantFFBEffect(struct stDevice* hDev, signed char cEffectNumber)
{
    short                i;
    INO_stForceFeedBack *p_stFFB;

    if (hDev == NULL || !hDev->m_p_stCaps->m_ucForceFeedBack)
        return;
    if (cEffectNumber == -1 || cEffectNumber >= INO_PC_C_cNbMaxPrecreatedEffect)
        return;
    for (i = 0; i < INO_C_wNbMaxDevice; i++)
        if (INO_PC_SLOT_RECORD(i) == hDev)
            break;
    if (i == INO_C_wNbMaxDevice)
        return;
    p_stFFB = &INO_PC_g_aSlotTable[i].m_stForceFeedBackPrecreated[cEffectNumber];
    if (p_stFFB->m_lpDIEffect)
        IDirectInputEffect_Unload(p_stFFB->m_lpDIEffect);
    p_stFFB->m_lpDIEffect = NULL;
    FUN_00584c60(p_stFFB);
}

void __cdecl INO_fn_vDeleteAllPreCreatedConstantFFBEffectForDevice(struct stDevice* hDev)
{
    short                i;
    short                wDev;
    INO_stForceFeedBack *p_stFFB;

    if (hDev == NULL || !hDev->m_p_stCaps->m_ucForceFeedBack)
        return;
    for (i = 0; i < INO_C_wNbMaxDevice; i++)
        if (INO_PC_SLOT_RECORD(i) == hDev)
            break;
    if (i == INO_C_wNbMaxDevice)
        return;
    wDev = i;
    for (i = 0; i < INO_PC_C_cNbMaxPrecreatedEffect; i++)
    {
        p_stFFB = &INO_PC_g_aSlotTable[wDev].m_stForceFeedBackPrecreated[i];
        if (p_stFFB->m_lpDIEffect)
            IDirectInputEffect_Unload(p_stFFB->m_lpDIEffect);
        p_stFFB->m_lpDIEffect = NULL;
        FUN_00584c60(p_stFFB);
    }
}

void __cdecl INO_fn_vDeleteAllPreCreatedConstantFFBEffectForAllDevices(void)
{
    short                i;
    short                j;
    INO_stForceFeedBack *p_stFFB;

    for (i = 0; i < INO_C_wNbMaxDevice; i++)
    {
        for (j = 0; j < INO_PC_C_cNbMaxPrecreatedEffect; j++)
        {
            p_stFFB = &INO_PC_g_aSlotTable[i].m_stForceFeedBackPrecreated[j];
            if (p_stFFB->m_lpDIEffect)
                IDirectInputEffect_Unload(p_stFFB->m_lpDIEffect);
            p_stFFB->m_lpDIEffect = NULL;
            FUN_00584c60(p_stFFB);
        }
    }
}

void __cdecl INO_fn_vStartPreCreatedFFBEffect(unsigned long ulCurrentTime, struct stDevice* hDev, signed char cEffectNumber)
{
    short                i;
    INO_stForceFeedBack *p_stFFB;

    if (hDev == NULL || !hDev->m_p_stCaps->m_ucForceFeedBack)
        return;
    if (cEffectNumber == -1 || cEffectNumber >= INO_PC_C_cNbMaxPrecreatedEffect)
        return;
    for (i = 0; i < INO_C_wNbMaxDevice; i++)
        if (INO_PC_SLOT_RECORD(i) == hDev)
            break;
    if (i == INO_C_wNbMaxDevice)
        return;
    p_stFFB = &INO_PC_g_aSlotTable[i].m_stForceFeedBackPrecreated[cEffectNumber];
    if (p_stFFB->m_lpDIEffect)
        IDirectInputEffect_Start(p_stFFB->m_lpDIEffect, 1, DIES_SOLO);
}

void __cdecl INO_fn_vStopPreCreatedFFBEffect(unsigned long ulCurrentTime, struct stDevice* hDev, signed char cEffectNumber)
{
    short                i;
    INO_stForceFeedBack *p_stFFB;

    if (hDev == NULL || !hDev->m_p_stCaps->m_ucForceFeedBack)
        return;
    if (cEffectNumber == -1 || cEffectNumber >= INO_PC_C_cNbMaxPrecreatedEffect)
        return;
    for (i = 0; i < INO_C_wNbMaxDevice; i++)
        if (INO_PC_SLOT_RECORD(i) == hDev)
            break;
    if (i == INO_C_wNbMaxDevice)
        return;
    p_stFFB = &INO_PC_g_aSlotTable[i].m_stForceFeedBackPrecreated[cEffectNumber];
    if (p_stFFB->m_lpDIEffect)
        IDirectInputEffect_Stop(p_stFFB->m_lpDIEffect);
}

signed char __cdecl INO_fn_cCreateAndLaunchConstantFFBEffect(unsigned long ulCurrentTime, struct stDevice* hDev,
    float xFadeInStartValue, float xFadeInTime, float xConstantValue, float xConstantTime,
    float xFadeOutStopValue, float xFadeOutTime)
{
    short                i;
    short                wEffectNumber;
    short                wDev;
    INO_stForceFeedBack *p_stUsedForceFeedBack;
    HRESULT              hr;

    wEffectNumber = -1;
    if (hDev == NULL || !hDev->m_p_stCaps->m_ucForceFeedBack)
        return -1;
    for (i = 0; i < INO_C_wNbMaxDevice; i++)
        if (INO_PC_SLOT_RECORD(i) == hDev)
            break;
    if (i == INO_C_wNbMaxDevice)
        return -1;
    wDev = i;

    for (i = 0; (i < INO_PC_C_cNbMaxEffect) && (wEffectNumber == -1); i++)
        if (INO_PC_g_aSlotTable[wDev].m_stForceFeedBack[i].m_ulInUseUntil < ulCurrentTime)
            wEffectNumber = i;
    if (wEffectNumber == -1)
        return -1;

    p_stUsedForceFeedBack = &INO_PC_g_aSlotTable[wDev].m_stForceFeedBack[wEffectNumber];

    xFadeInStartValue = INO_PC_M_xClampFFBValue(xFadeInStartValue);
    xFadeInTime = max(0.0f, xFadeInTime);
    xConstantValue = INO_PC_M_xClampFFBValue(xConstantValue);
    xFadeOutStopValue = INO_PC_M_xClampFFBValue(xFadeOutStopValue);
    xFadeOutTime = max(0.0f, xFadeOutTime);

    if (xConstantTime < 0.0f)
        p_stUsedForceFeedBack->m_ulInUseUntil = 0xFFFFFFFF;
    else
        p_stUsedForceFeedBack->m_ulInUseUntil = (unsigned long)(ulCurrentTime + (xFadeInTime + xConstantTime + xFadeOutTime) * 1000.0f);

    if (p_stUsedForceFeedBack->m_lpDIEffect)
    {
        IDirectInputEffect_Unload(p_stUsedForceFeedBack->m_lpDIEffect);
        p_stUsedForceFeedBack->m_lpDIEffect = NULL;
    }
    p_stUsedForceFeedBack->m_stConstantForce.lMagnitude = (long)(xConstantValue * (float)DI_FFNOMINALMAX);
    if (xFadeInTime != 0.0f || xFadeOutTime != 0.0f)
    {
        p_stUsedForceFeedBack->m_stEnvelope.dwAttackLevel = (unsigned long)(xFadeInStartValue * (float)DI_FFNOMINALMAX);
        p_stUsedForceFeedBack->m_stEnvelope.dwAttackTime = (unsigned long)(xFadeInTime * (float)DI_SECONDS);
        if (xConstantTime < 0.0f)
        {
            p_stUsedForceFeedBack->m_stEnvelope.dwFadeLevel = 0;
            p_stUsedForceFeedBack->m_stEnvelope.dwFadeTime = 0;
        }
        else
        {
            p_stUsedForceFeedBack->m_stEnvelope.dwFadeLevel = (unsigned long)(xFadeOutStopValue * (float)DI_FFNOMINALMAX);
            p_stUsedForceFeedBack->m_stEnvelope.dwFadeTime = (unsigned long)(xFadeOutTime * (float)DI_SECONDS);
        }
    }
    if (xConstantTime < 0.0f)
        p_stUsedForceFeedBack->m_stEffect.dwDuration = INFINITE;
    else
        p_stUsedForceFeedBack->m_stEffect.dwDuration = (unsigned long)((xFadeInTime + xConstantTime + xFadeOutTime) * (float)DI_SECONDS);
    if (xFadeInTime == 0.0f && xFadeOutTime == 0.0f)
        p_stUsedForceFeedBack->m_stEffect.lpEnvelope = NULL;
    else
        p_stUsedForceFeedBack->m_stEffect.lpEnvelope = &p_stUsedForceFeedBack->m_stEnvelope;

    hr = IDirectInputDevice8_CreateEffect(INO_PC_SLOT_DIDEV(wDev), &GUID_ConstantForce, &p_stUsedForceFeedBack->m_stEffect, &p_stUsedForceFeedBack->m_lpDIEffect, NULL);
    if (hr >= 0)
        hr = IDirectInputEffect_Start(p_stUsedForceFeedBack->m_lpDIEffect, 1, DIES_SOLO);
    if (hr < 0)
    {
        p_stUsedForceFeedBack->m_ulInUseUntil = 0;
        return -1;
    }
    return (signed char)wEffectNumber;
}

void __cdecl INO_fn_vStopFFBEffect(unsigned long ulCurrentTime, struct stDevice* hDev, signed char cEffectNumber)
{
    short                i;
    INO_stForceFeedBack *p_stFFB;

    if (hDev == NULL || !hDev->m_p_stCaps->m_ucForceFeedBack)
        return;
    if (cEffectNumber == -1 || cEffectNumber >= INO_PC_C_cNbMaxEffect)
        return;
    for (i = 0; i < INO_C_wNbMaxDevice; i++)
        if (INO_PC_SLOT_RECORD(i) == hDev)
            break;
    if (i == INO_C_wNbMaxDevice)
        return;
    p_stFFB = &INO_PC_g_aSlotTable[i].m_stForceFeedBack[cEffectNumber];
    p_stFFB->m_ulInUseUntil = 0;
    if (p_stFFB->m_lpDIEffect)
    {
        if (IDirectInputEffect_Stop(p_stFFB->m_lpDIEffect) >= 0)
        {
            if (IDirectInputEffect_Unload(p_stFFB->m_lpDIEffect) >= 0)
                p_stFFB->m_lpDIEffect = NULL;
        }
    }
}

void __cdecl INO_fn_vStopAllFFBEffectForDevice(unsigned long ulCurrentTime, struct stDevice* hDev)
{
    signed char i;

    if (hDev == NULL || !hDev->m_p_stCaps->m_ucForceFeedBack)
        return;
    for (i = 0; i < INO_PC_C_cNbMaxEffect; i++)
        INO_fn_vStopFFBEffect(ulCurrentTime, hDev, i);
}

void __cdecl INO_fn_vStopAllFFBEffectForAllDevice(unsigned long ulCurrentTime)
{
    signed char i;

    for (i = 0; i < INO_C_wNbMaxDevice; i++)
        if (INO_PC_SLOT_RECORD(i) != NULL && INO_PC_SLOT_RECORD(i)->m_p_stCaps->m_ucForceFeedBack)
            INO_fn_vStopAllFFBEffectForDevice(ulCurrentTime, INO_PC_SLOT_RECORD(i));
}

signed char __cdecl INO_fn_cStopFFBEffectWithFade(unsigned long ulCurrentTime, struct stDevice* hDev, signed char cEffectNumber,
    float xFadeOutStopValue, float xFadeOutTime)
{
    short       i;
    float       xConstantValue;
    signed char cNewEffectNumber;

    if (hDev == NULL || !hDev->m_p_stCaps->m_ucForceFeedBack)
        return -1;
    if (cEffectNumber == -1 || cEffectNumber >= INO_PC_C_cNbMaxEffect)
        return -1;
    for (i = 0; i < INO_C_wNbMaxDevice; i++)
        if (INO_PC_SLOT_RECORD(i) == hDev)
            break;
    if (i == INO_C_wNbMaxDevice)
        return -1;
    xConstantValue = INO_PC_g_aSlotTable[i].m_stForceFeedBack[cEffectNumber].m_stConstantForce.lMagnitude / (float)DI_FFNOMINALMAX;
    cNewEffectNumber = INO_fn_cCreateAndLaunchConstantFFBEffect(ulCurrentTime, hDev, xConstantValue, 0.0f,
                                                                xConstantValue, 0.0f, xFadeOutStopValue, xFadeOutTime);
    INO_fn_vStopFFBEffect(ulCurrentTime, hDev, cEffectNumber);
    return cNewEffectNumber;
}

void __cdecl INO_fn_vPauseAllFFBEffectForAllDevice(unsigned long ulCurrentTime)
{
    signed char i;
    HRESULT     hr;

    hr = DI_OK;
    for (i = 0; (i < INO_C_wNbMaxDevice) && (hr == DI_OK); i++)
        if (INO_PC_SLOT_RECORD(i) != NULL && INO_PC_SLOT_RECORD(i)->m_p_stCaps->m_ucForceFeedBack)
            hr = IDirectInputDevice8_SendForceFeedbackCommand(INO_PC_SLOT_DIDEV(i), DISFFC_PAUSE);
    if (hr != DI_OK)
        INO_fn_vStopAllFFBEffectForAllDevice(ulCurrentTime);
}

void __cdecl INO_fn_vResumeAllFFBEffectForAllDevice(void)
{
    signed char i;
    HRESULT     hr;

    hr = DI_OK;
    for (i = 0; (i < INO_C_wNbMaxDevice) && (hr == DI_OK); i++)
        if (INO_PC_SLOT_RECORD(i) != NULL && INO_PC_SLOT_RECORD(i)->m_p_stCaps->m_ucForceFeedBack)
            hr = IDirectInputDevice8_SendForceFeedbackCommand(INO_PC_SLOT_DIDEV(i), DISFFC_CONTINUE);
}

void __cdecl INO_fn_vForceFeedBackRunTime(unsigned long ulCurrentTime, struct stDevice* hDev)
{
    short                i;
    short                wDev;
    INO_stForceFeedBack *p_stFFB;

    if (hDev == NULL || !hDev->m_p_stCaps->m_ucForceFeedBack)
        return;
    for (i = 0; i < INO_C_wNbMaxDevice; i++)
        if (INO_PC_SLOT_RECORD(i) == hDev)
            break;
    if (i == INO_C_wNbMaxDevice)
        return;
    wDev = i;
    for (i = 0; i < INO_PC_C_cNbMaxEffect; i++)
    {
        p_stFFB = &INO_PC_g_aSlotTable[wDev].m_stForceFeedBack[i];
        if (p_stFFB->m_ulInUseUntil < ulCurrentTime && p_stFFB->m_lpDIEffect)
        {
            IDirectInputEffect_Unload(p_stFFB->m_lpDIEffect);
            p_stFFB->m_lpDIEffect = NULL;
        }
    }
}

struct stDevice* __cdecl INO_PC_hCreateMouseDevice(unsigned short uwHistoricSize)
{
    if (IPT_PC_g_bMouseEnabled != 0)
        return INO_fn_hCreateDevice(0x12, (short)uwHistoricSize);
    return (struct stDevice*)0;
}

short __cdecl INO_PC_wInitMouseState(struct stDevice *pDevice, short hDev)
{
    struct INO_PC_tdstMouseState_   *pstMouse;
    struct GLD_tdstDeviceAttributes_ stDevAttrib;

    pstMouse = (struct INO_PC_tdstMouseState_ *)pDevice->m_p_stState;
    if (!GLD_bIsDeviceHandleValid(hDev))
    {
        INO_fn_vUpdateLastError(E_uwINO_Mouse_InvalidGLDDeviceHandle);
        return 0;
    }
    if (GLD_bGetDeviceAttributes(hDev, &stDevAttrib))
    {
        pDevice->m_p_stState->m_ucStatus |= INO_C_ucGLDLink;
        pstMouse->hGLDDevice = hDev;
        pstMouse->fScale = 1.0f;
        pstMouse->fAxis = 1.0f;
        pstMouse->fPosX = 0.0f;
        pstMouse->fPosY = 0.0f;
        SetCursorPos(0, 0);
        return 1;
    }
#line 119 ".\\P5\\MouseDI.c"
    if (Erm_M_uwCheckError(GLD, C_ucErmDefaultChannel)) Erm_M_ClearLastError(C_ucErmDefaultChannel);
    INO_fn_vUpdateLastError(E_uwINO_Mouse_FailedGettingDeviceAttributes);
    return 0;
}

short __cdecl INO_PC_wSetupMouseDI(struct stDevice *pDevice)
{
    short                      wSlot;
    long                       lType;
    short                      i;
    unsigned long              aulObj[INO_C_wNbMaxAxis] = { DIMOFS_X, DIMOFS_Y, DIMOFS_Z };
    struct INO_PC_tdstAxisDeviceCaps_ *pCaps;
    struct DIPROPRANGE                stRange;

    pCaps = (struct INO_PC_tdstAxisDeviceCaps_ *)pDevice->m_p_stCaps;

    for (i = 0; i < INO_C_wNbMaxDevice; i++)
        if (INO_PC_SLOT_RECORD(i) == pDevice)
            break;
    if (i == INO_C_wNbMaxDevice)
        return 0;
    wSlot = i;

    lType = INO_PC_wAcquireDeviceAndGetCaps(pDevice);
    if (lType == 0)
        return 0;
    switch (GET_DIDEVICE_SUBTYPE(lType))
    {
    case 2:
        pDevice->m_uwSubType = 0x0400;
        break;
    case 4:
        pDevice->m_uwSubType = 0x0700;
        break;
    case 5:
        pDevice->m_uwSubType = 0x0500;
        break;
    case 3:
        pDevice->m_uwSubType = 0x0600;
        break;
    default:
        pDevice->m_uwSubType = 0;
        break;
    }

    for (i = 0; i < 3; i++)
    {
        stRange.diph.dwSize       = sizeof(struct DIPROPRANGE);
        stRange.diph.dwHeaderSize = sizeof(struct DIPROPHEADER);
        stRange.diph.dwObj        = aulObj[i];
        stRange.diph.dwHow        = DIPH_BYOFFSET;
        switch (IDirectInputDevice8_GetProperty(INO_PC_SLOT_DIDEV(wSlot), DIPROP_RANGE, &stRange.diph))
        {
        case DIERR_OBJECTNOTFOUND:
            break;
        case DI_OK:
            pCaps->a_stAxis[i].m_lCenter = (stRange.lMin + stRange.lMax) >> 1;
            pCaps->a_stAxis[i].m_lRange  = stRange.lMax - pCaps->a_stAxis[i].m_lCenter;
            pCaps->m_ulCapsFlags |= 1 << i;
            break;
        default:
            INO_fn_vUpdateLastError(E_uwINO_DirectInputError);
            return 0;
        }
    }
    pDevice->m_p_stState->m_ucStatus &= (unsigned char)~INO_C_ucGLDLink;
    return 1;
}

short __cdecl INO_PC_ReadMouse(struct stDevice *pDevice)
{
    short sRead;

    if (INO_PC_lGetStoredValue() != 0 && INO_PC_lGetStoredValue() != 1) {
        INO_PC_M_wReadMouse(pDevice);
        if (((struct INO_PC_tdstMouseState_ *)pDevice->m_p_stState)->ulButtons != 0UL) {
            INO_PC_vSetStoredValue(1);
        }
    }

    if ((INO_PC_lGetStoredValue() & 0x3) == 0x3) {
        sRead = INO_PC_wReadMouseDemo(pDevice);
    } else {
        sRead = INO_PC_M_wReadMouse(pDevice);
    }
    if (sRead != 0) {
        INO_PC_fn_vAccumulateMouseAxes(pDevice);
        INO_PC_fn_vPushSampleRecord(pDevice);
    }
    return sRead;
}

short __cdecl INO_PC_wReadMouseDemo(struct stDevice *pDevice)
{
    struct INO_PC_tdstMouseState_ *pstMouse;
    unsigned char          ucDraw;

    pstMouse = (struct INO_PC_tdstMouseState_ *)pDevice->m_p_stState;
    pstMouse->m_ucStatus = (unsigned char)((pstMouse->m_ucStatus & (unsigned char)~INO_C_ucAccessError) | INO_C_ucAcquired);

    INO_PC_M_vDemoInput(pstMouse->lRawX, -63, 63)
    INO_PC_M_vDemoInput(pstMouse->lRawY, -63, 63)
    INO_PC_M_vDemoInput(pstMouse->lRawZ, -63, 63)
    INO_PC_M_vDemoInput(pstMouse->ulButtons, 0, 255)

    return 1;
}

short __cdecl INO_PC_wReadMouseDI(struct stDevice *hDevice)
{
    struct INO_PC_tdstMouseState_ *pstMouse;
    short                  sSlot;
    struct _DIMOUSESTATE           stState;
    short                  i;

    pstMouse = (struct INO_PC_tdstMouseState_ *)hDevice->m_p_stState;
    if ((hDevice->m_p_stState->m_ucStatus & INO_C_ucConnected) == 0)
        return 0;

    for (sSlot = 0; sSlot < INO_C_wNbMaxDevice; sSlot++)
        if (INO_PC_SLOT_RECORD(sSlot) == hDevice)
            break;
    if (sSlot == INO_C_wNbMaxDevice)
    {
        INO_fn_vUpdateLastError(E_uwINO_WarningInvalidDevice);
        return 0;
    }

    if (((pstMouse->m_ucStatus & INO_C_ucAcquired) == 0) || ((pstMouse->m_ucStatus & INO_C_ucAccessError) != 0))
    {
        switch (IDirectInputDevice8_Acquire(INO_PC_SLOT_DIDEV(sSlot)))
        {
        case DI_OK:
        case DI_NOEFFECT:
            pstMouse->m_ucStatus = (unsigned char)((pstMouse->m_ucStatus & (unsigned char)~INO_C_ucAccessError) | INO_C_ucAcquired);
            break;
        case DIERR_NOTACQUIRED:
        case DIERR_OTHERAPPHASPRIO:
        case DIERR_INPUTLOST:
            return 0;
        default:
            pstMouse->m_ucStatus = (unsigned char)((pstMouse->m_ucStatus & (unsigned char)~INO_C_ucAcquired) | INO_C_ucAccessError);
            INO_fn_vUpdateLastError(E_uwINO_DirectInputError);
            return 0;
        }
    }

    switch (IDirectInputDevice8_GetDeviceState(INO_PC_SLOT_DIDEV(sSlot), sizeof(struct _DIMOUSESTATE), &stState))
    {
    case DI_OK:
    case E_PENDING:
        break;
    case DIERR_NOTACQUIRED:
    case DIERR_INPUTLOST:
        pstMouse->m_ucStatus &= (unsigned char)~INO_C_ucAcquired;
        return 0;
    default:
        pstMouse->m_ucStatus = (unsigned char)((pstMouse->m_ucStatus & (unsigned char)~INO_C_ucAcquired) | INO_C_ucAccessError);
        INO_fn_vUpdateLastError(E_uwINO_DirectInputError);
        return 0;
    }

    pstMouse->lRawX = INO_PC_M_lClampMouseAxis(hDevice, stState.lX);
    pstMouse->lRawY = INO_PC_M_lClampMouseAxis(hDevice, stState.lY);
    pstMouse->lRawZ = INO_PC_M_lClampMouseAxis(hDevice, stState.lZ);

    pstMouse->ulButtons = 0;
    for (i = 0; i < hDevice->m_p_stCaps->m_ucNbButtons; i++)
        if (stState.rgbButtons[i] & INO_C_ucButtonDown)
            pstMouse->ulButtons |= 1 << i;
    return 1;
}

void __cdecl INO_PC_fn_vAccumulateMouseAxes(struct stDevice *pDevice)
{
    struct INO_PC_tdstMouseState_   *pstMouse;
    struct GLD_tdstDeviceAttributes_ stDevAttrib;
    RECT                     stClip;
    POINT                    stCursor;

    pstMouse = (struct INO_PC_tdstMouseState_ *)pDevice->m_p_stState;
    if ((pstMouse->m_ucStatus & INO_C_ucGLDLink) != 0)
    {
        if (GLD_bGetDeviceAttributes(pstMouse->hGLDDevice, &stDevAttrib) && GetClipCursor(&stClip) && GetCursorPos(&stCursor))
        {
            pstMouse->fPosX = (float)(stCursor.x - stClip.left) / (float)(stDevAttrib.dwWidth - 1);
            if (pstMouse->fPosX < 0.0f)
                pstMouse->fPosX = 0.0f;
            if (pstMouse->fPosX > 1.0f)
                pstMouse->fPosX = 1.0f;
            pstMouse->fPosY = (float)(stCursor.y - stClip.top) / (float)(stDevAttrib.dwHeight - 1);
            if (pstMouse->fPosY < 0.0f)
                pstMouse->fPosY = 0.0f;
            if (pstMouse->fPosY > 1.0f)
                pstMouse->fPosY = 1.0f;
        }
        else
        {
#line 539 ".\\P5\\MouseDI.c"
            if (Erm_M_uwCheckError(GLD, C_ucErmDefaultChannel)) Erm_M_ClearLastError(C_ucErmDefaultChannel);
            INO_fn_vUpdateLastError(E_uwINO_Mouse_FailedGettingDeviceAttributes);
        }
    }
}

void __cdecl INO_PC_fn_vPushSampleRecord(struct stDevice *pDevice)
{
    short                   wState;
    struct INO_PC_tdstMouseRecord_ *p_stDest;
    struct INO_PC_tdstMouseState_  *pstMouse;

    wState = pDevice->m_wRecordNumber;
    pstMouse = (struct INO_PC_tdstMouseState_ *)pDevice->m_p_stState;
    p_stDest = (struct INO_PC_tdstMouseRecord_ *)pDevice->m_pvHistoric;
    if (wState == 0)
    {
        p_stDest[0].ulTimeCount = pDevice->m_ulLastTimeCount;
        p_stDest[0].ulButtons = pstMouse->ulButtons;
        pDevice->m_wRecordNumber = 1;
        return;
    }
    pDevice->m_wHistoricHead = (short)(pDevice->m_wHistoricHead + 1);
    if (pDevice->m_wHistoricHead == pDevice->m_wHistoricSize)
        pDevice->m_wHistoricHead = 0;
    if (wState != pDevice->m_wHistoricSize)
        pDevice->m_wRecordNumber = (short)(wState + 1);
    p_stDest[pDevice->m_wHistoricHead].ulTimeCount = pDevice->m_ulLastTimeCount;
    p_stDest[pDevice->m_wHistoricHead].ulButtons = pstMouse->ulButtons;
}

float __cdecl INO_PC_xGetMouseAxis(struct stDevice *pDevice)
{
    return ((struct INO_PC_tdstMouseState_ *)pDevice->m_p_stState)->fAxis;
}

unsigned short __cdecl INO_PC_uwGetHistoricRecordSecondWord(struct stDevice *pDevice, short wHistoryNum)
{
    return ((struct INO_PC_tdstJoyRecord_ *)pDevice->m_pvHistoric)
        [((pDevice->m_wHistoricHead - wHistoryNum) + pDevice->m_wHistoricSize) % pDevice->m_wHistoricSize].uwDirection;
}

unsigned long __cdecl INO_PC_ulGetHistoricRecordFirstDword(struct stDevice *pDevice, short wHistoryNum)
{
    return ((struct INO_PC_tdstJoyRecord_ *)pDevice->m_pvHistoric)
        [((pDevice->m_wHistoricHead - wHistoryNum) + pDevice->m_wHistoricSize) % pDevice->m_wHistoricSize].ulButtons;
}

float FUN_005864a0(struct stDevice *_pDevice, long _lAxis)
{
    float xRange;

    xRange = (float)((struct INO_PC_tdstAxisDeviceCaps_ *)_pDevice->m_p_stCaps)->a_stAxis[_lAxis].m_lRange;
    if (xRange > 0.0f)
        return (float)INO_PC_M_pJoyState(_pDevice)->a_lAxis[_lAxis] / xRange;
    return 0.0f;
}

short __cdecl INO_PC_wTranslateScanCodeToAscii(short sScan, struct stDevice *pDevice)
{
    unsigned int    uVirtKey;
    WORD            wChar;
    int             iResult;

    if ((((sScan <= DIK_NUMPAD7 - 1) || (sScan >= DIK_DECIMAL + 1)) && (sScan != DIK_DIVIDE)) ||
        !(GetKeyState(VK_NUMLOCK) & 1)) {
        uVirtKey = MapVirtualKeyExA(sScan, 1, INO_PC_g_hKeyboardLayout);
    } else {
        uVirtKey = INO_PC_aucScanToVK[sScan];
    }

    if (uVirtKey != 0 && uVirtKey != VK_CAPITAL && uVirtKey != VK_SCROLL && uVirtKey != VK_NUMLOCK &&
        uVirtKey != VK_SHIFT && uVirtKey != VK_CONTROL && uVirtKey != VK_MENU &&
        (uVirtKey < VK_F1 || uVirtKey > VK_F24)) {

        INO_PC_ucShiftDown = (unsigned char)((INO_PC_M_pKeyboardState(pDevice)->a_ucTabKey[INO_PC_M_pKeyboardState(pDevice)->wCurrentTab][DIK_LSHIFT]
                                            | INO_PC_M_pKeyboardState(pDevice)->a_ucTabKey[INO_PC_M_pKeyboardState(pDevice)->wCurrentTab][DIK_RSHIFT]) & INO_C_ucKeyDown);
        INO_PC_ucCtrlDown  = (unsigned char)((INO_PC_M_pKeyboardState(pDevice)->a_ucTabKey[INO_PC_M_pKeyboardState(pDevice)->wCurrentTab][DIK_RCONTROL]
                                            | INO_PC_M_pKeyboardState(pDevice)->a_ucTabKey[INO_PC_M_pKeyboardState(pDevice)->wCurrentTab][DIK_LCONTROL]) & INO_C_ucKeyDown);
        INO_PC_ucAltDown   = (unsigned char)((INO_PC_M_pKeyboardState(pDevice)->a_ucTabKey[INO_PC_M_pKeyboardState(pDevice)->wCurrentTab][DIK_RMENU]
                                            | INO_PC_M_pKeyboardState(pDevice)->a_ucTabKey[INO_PC_M_pKeyboardState(pDevice)->wCurrentTab][DIK_LMENU]) & INO_C_ucKeyDown);
        INO_PC_ucCapsOn    = (unsigned char)(GetKeyState(VK_CAPITAL) & 1);

        iResult = ToAsciiEx(uVirtKey, sScan, INO_PC_aucToAsciiKeyState, &wChar, 0, INO_PC_g_hKeyboardLayout);
        switch (iResult) {
        case 0:
            return 0;
        case 1:
            return wChar & 0xFF;
        case 2:
            return 0;
        default:
            return iResult;
        }
    }
    return 0;
}

short __cdecl INO_fn_wAddActiveKey(short wKey)
{
    int uCount;
    short i;

    if (INO_PC_g_uwActiveKeyCount <= (INO_PC_C_wMaxActiveKey - 1)) {
        uCount = (int)INO_PC_g_uwActiveKeyCount;
        for (i = 0; i < uCount; i++) {
            if ((unsigned int)INO_g_a_wActiveKey[i] == (unsigned int)(int)wKey) {
                return 0;
            }
        }
        INO_PC_g_uwActiveKeyCount = (unsigned short)(INO_PC_g_uwActiveKeyCount + 1);
        INO_g_a_wActiveKey[uCount] = (unsigned short)wKey;
    }
    return 0;
}

short __cdecl INO_PC_wSetupKeyboardDI(struct stDevice *pDevice)
{
    short           wSlot;
    unsigned int    uiIndex;
    short           wKey;
    long            lType;
    short           wProbe;

    for (wSlot = 0; wSlot < INO_C_wNbMaxDevice; wSlot++) {
        if (INO_PC_SLOT_RECORD(wSlot) == pDevice) {
            break;
        }
    }
    if (wSlot == INO_C_wNbMaxDevice) {
        return 0;
    }
    lType = INO_PC_wAcquireDeviceAndGetCaps(pDevice);
    if (lType == 0) {
        return 0;
    }

    for (uiIndex = 0; uiIndex < INO_PC_C_wMaxActiveKey; uiIndex++) {
        INO_g_a_wActiveKey[uiIndex] = 0;
    }
    INO_PC_g_uwActiveKeyCount = 0;
    GetKeyboardLayoutNameA((LPSTR)INO_PC_aucKeyboardLayoutName);
    INO_PC_g_hKeyboardLayout = LoadKeyboardLayoutA((LPCSTR)INO_PC_aucKeyboardLayoutName, 1);

    for (wKey = 1; wKey < DIK_F12; wKey++) {
        INO_fn_wAddActiveKey(wKey);
    }
    INO_fn_wAddActiveKey(0x69);
    INO_fn_wAddActiveKey(DIK_NUMPADENTER);
    INO_fn_wAddActiveKey(DIK_RCONTROL);
    INO_fn_wAddActiveKey(DIK_DIVIDE);
    INO_fn_wAddActiveKey(DIK_SYSRQ);
    INO_fn_wAddActiveKey(DIK_RMENU);
    INO_fn_wAddActiveKey(DIK_HOME);
    INO_fn_wAddActiveKey(0xC5);
    INO_fn_wAddActiveKey(DIK_UP);
    INO_fn_wAddActiveKey(DIK_PRIOR);
    INO_fn_wAddActiveKey(DIK_LEFT);
    INO_fn_wAddActiveKey(DIK_RIGHT);
    INO_fn_wAddActiveKey(DIK_END);
    INO_fn_wAddActiveKey(DIK_DOWN);
    INO_fn_wAddActiveKey(DIK_NEXT);
    INO_fn_wAddActiveKey(DIK_INSERT);
    INO_fn_wAddActiveKey(DIK_DELETE);
    INO_fn_wAddActiveKey(DIK_LWIN);
    INO_fn_wAddActiveKey(DIK_RWIN);
    INO_fn_wAddActiveKey(DIK_APPS);

    INO_PC_aucScanToVK[DIK_NUMPAD0]  = VK_NUMPAD0;
    INO_PC_aucScanToVK[DIK_NUMPAD1]  = VK_NUMPAD1;
    INO_PC_aucScanToVK[DIK_NUMPAD2]  = VK_NUMPAD2;
    INO_PC_aucScanToVK[DIK_NUMPAD3]  = VK_NUMPAD3;
    INO_PC_aucScanToVK[DIK_NUMPAD4]  = VK_NUMPAD4;
    INO_PC_aucScanToVK[DIK_NUMPAD5]  = VK_NUMPAD5;
    INO_PC_aucScanToVK[DIK_NUMPAD6]  = VK_NUMPAD6;
    INO_PC_aucScanToVK[DIK_NUMPAD7]  = VK_NUMPAD7;
    INO_PC_aucScanToVK[DIK_NUMPAD8]  = VK_NUMPAD8;
    INO_PC_aucScanToVK[DIK_NUMPAD9]  = VK_NUMPAD9;
    INO_PC_aucScanToVK[DIK_DIVIDE]   = VK_DIVIDE;
    INO_PC_aucScanToVK[DIK_MULTIPLY] = VK_MULTIPLY;
    INO_PC_aucScanToVK[DIK_SUBTRACT] = VK_SUBTRACT;
    INO_PC_aucScanToVK[DIK_ADD]      = VK_ADD;
    INO_PC_aucScanToVK[DIK_DECIMAL]  = VK_DECIMAL;

    wProbe = INO_PC_wTranslateScanCodeToAscii(DIK_Q, pDevice) & 0xFF;
    if (wProbe == 'a' || wProbe == 'A') {
        INO_PC_M_pKeyboardCaps(pDevice)->wIsAzerty = 1;
    } else {
        INO_PC_M_pKeyboardCaps(pDevice)->wIsAzerty = 0;
    }
    return 1;
}

short __cdecl INO_PC_ReadKeyboard(struct stDevice *pDevice)
{
    short sRead;

    if ((INO_PC_lGetStoredValue() & 0x9) == 0x9)
        sRead = INO_PC_wFlipBufferIndex(pDevice);
    else
        sRead = INO_fn_wReadKeyboard(pDevice);
    if (sRead != 0)
        INO_PC_fn_wReadKeyboardFrame(pDevice);
    return sRead;
}

short __cdecl INO_PC_wFlipBufferIndex(struct stDevice *pDevice)
{
    struct INO_tdstKeyboardState_ *pstKbd;

    pstKbd = INO_PC_M_pKeyboardState(pDevice);
    pDevice->m_p_stState->m_ucStatus |= INO_C_ucAcquired;
    pDevice->m_p_stState->m_ucStatus &= ~INO_C_ucAccessError;
    pDevice->m_ulLastTimeCount++;
    pstKbd->wCurrentTab = 1 - pstKbd->wCurrentTab;
    return 1;
}

short __cdecl INO_fn_wReadKeyboard(struct stDevice *hDevice)
{
    struct INO_tdstKeyboardState_ *pState;
    short                  sSlot;
    short                  sTab;
    unsigned char         *pBuf;
    HRESULT                hr;

    pState = INO_PC_M_pKeyboardState(hDevice);
    if ((pState->m_ucStatus & INO_C_ucConnected) == 0) {
        return 0;
    }

    for (sSlot = 0; sSlot < INO_C_wNbMaxDevice; sSlot++) {
        if (INO_PC_SLOT_RECORD(sSlot) == hDevice) {
            break;
        }
    }
    if (sSlot == INO_C_wNbMaxDevice) {
        INO_fn_vUpdateLastError(E_uwINO_WarningInvalidDevice);
        return 0;
    }

    hDevice->m_ulLastTimeCount++;
    sTab = 1 - pState->wCurrentTab;
    pState->wCurrentTab = sTab;
    pBuf = pState->a_ucTabKey[sTab];

    if (((pState->m_ucStatus & INO_C_ucAcquired) == 0) ||
        ((pState->m_ucStatus & INO_C_ucAccessError) != 0)) {
        hr = IDirectInputDevice8_Acquire(INO_PC_SLOT_DIDEV(sSlot));
        switch (hr) {
        case DI_OK:
        case DI_NOEFFECT:
            hDevice->m_p_stState->m_ucStatus |= INO_C_ucAcquired;
            hDevice->m_p_stState->m_ucStatus &= ~INO_C_ucAccessError;
            break;
        case DIERR_NOTACQUIRED:
        case DIERR_OTHERAPPHASPRIO:
        case DIERR_INPUTLOST:
            return 0;
        default:
            hDevice->m_p_stState->m_ucStatus &= ~INO_C_ucAcquired;
            hDevice->m_p_stState->m_ucStatus |= INO_C_ucAccessError;
            INO_fn_vUpdateLastError(E_uwINO_DirectInputError);
            return 0;
        }
    }

    hr = IDirectInputDevice8_GetDeviceState(INO_PC_SLOT_DIDEV(sSlot), sizeof(pState->a_ucTabKey[0]), pBuf);
    switch (hr) {
    case DI_OK:
    case E_PENDING:
        return 1;
    case DIERR_NOTACQUIRED:
    case DIERR_INPUTLOST:
        hDevice->m_p_stState->m_ucStatus &= ~INO_C_ucAcquired;
        return 0;
    default:
        INO_fn_vUpdateLastError(E_uwINO_DirectInputError);
        hDevice->m_p_stState->m_ucStatus |= INO_C_ucAccessError;
        hDevice->m_p_stState->m_ucStatus &= ~INO_C_ucAcquired;
        return 0;
    }
}

short __cdecl INO_PC_fn_wReadKeyboardFrame(struct stDevice *pDevice)
{
    struct INO_tdstKeyboardState_  *pState;
    struct INO_tdstKeyboardRecord_ *pRec;
    unsigned char          *pbCur;
    unsigned char          *pbOther;
    unsigned short          auPressed[INO_C_wMaxKeyDown];
    unsigned short          uwKey;
    unsigned short          uwIndex;
    short                   sChanged;
    short                   sPressed;
    short                   sCount;
    short                   sRecord;

    pState = INO_PC_M_pKeyboardState(pDevice);
    pRec = (struct INO_tdstKeyboardRecord_ *)pDevice->m_pvHistoric;
    pbCur = pState->a_ucTabKey[pState->wCurrentTab];
    pbOther = pState->a_ucTabKey[1 - pState->wCurrentTab];

    sChanged = 0;
    sPressed = 0;
    sCount = 0;
    for (uwIndex = 0; uwIndex < INO_PC_g_uwActiveKeyCount; uwIndex++) {
        uwKey = INO_g_a_wActiveKey[uwIndex];
        if (pbCur[uwKey] != pbOther[uwKey]) {
            sChanged = 1;
            if (pbCur[uwKey] != 0) {
                sPressed = 1;
                pState->wLastKey = uwKey;
            }
        }
        if (sCount < INO_C_wMaxKeyDown && pbCur[uwKey] != 0) {
            auPressed[sCount++] = uwKey;
        }
    }

    if (sPressed) {
        pState->wLastASCII = INO_PC_wTranslateScanCodeToAscii(pState->wLastKey, pDevice);
        if (pState->wLastASCII != 0) {
            if (pState->wCurrentStringLength == INO_C_wStringMaxLength) {
                for (uwIndex = 0; uwIndex < INO_C_wStringMaxLength - 1; uwIndex++) {
                    pState->szCurrentString[uwIndex] = pState->szCurrentString[uwIndex + 1];
                }
                pState->szCurrentString[INO_C_wStringMaxLength - 1] = (char)pState->wLastASCII;
            } else {
                pState->szCurrentString[pState->wCurrentStringLength] = (char)pState->wLastASCII;
                pState->wCurrentStringLength++;
            }
        }
    } else {
        pState->wLastASCII = 0;
    }

    sRecord = pDevice->m_wRecordNumber;
    if (sRecord == 0) {
        pRec[0].ulDate = pDevice->m_ulLastTimeCount;
        pRec[0].wNbKeyDown = 0;
        pDevice->m_wRecordNumber = 1;
        sChanged = 0;
    } else if (sChanged) {
        pDevice->m_wHistoricHead++;
        if (pDevice->m_wHistoricHead == pDevice->m_wHistoricSize) {
            pDevice->m_wHistoricHead = 0;
        }
        if (sRecord != pDevice->m_wHistoricSize) {
            pDevice->m_wRecordNumber = sRecord + 1;
        }
        pRec[pDevice->m_wHistoricHead].ulDate = pDevice->m_ulLastTimeCount;
        pRec[pDevice->m_wHistoricHead].wNbKeyDown = 0;
        for (uwIndex = 0; uwIndex < sCount; uwIndex++) {
            pRec[pDevice->m_wHistoricHead].a_wKeyDown[uwIndex] = auPressed[uwIndex];
        }
        pRec[pDevice->m_wHistoricHead].wNbKeyDown = sCount;
    }
    pState->wStateHasChanged = sChanged;
    return 1;
}

short INO_PC_wSetupJoystickDI(struct stDevice *pDevice)
{
    short                      wSlot;
    long                       lType;
    unsigned long              ulSubType;
    short                      i;
    unsigned long              aulObj[INO_C_wNbMaxAxis];
    struct INO_PC_tdstAxisDeviceCaps_ *pCaps;
    struct DIPROPRANGE                stRange;
    struct DIPROPDWORD         stDeadZone;
    HRESULT                    hr;

    pCaps = (struct INO_PC_tdstAxisDeviceCaps_ *)pDevice->m_p_stCaps;
    aulObj[0] = DIJOFS_X;
    aulObj[1] = DIJOFS_Y;
    aulObj[2] = DIJOFS_Z;
    aulObj[3] = DIJOFS_RX;
    aulObj[4] = DIJOFS_RY;
    aulObj[5] = DIJOFS_RZ;
    aulObj[6] = DIJOFS_SLIDER(0);
    aulObj[7] = DIJOFS_SLIDER(1);

    for (i = 0; i < INO_C_wNbMaxDevice; i++)
        if (INO_PC_SLOT_RECORD(i) == pDevice)
            break;
    if (i == INO_C_wNbMaxDevice)
        return 0;
    wSlot = i;

    stDeadZone.diph.dwSize = sizeof(struct DIPROPDWORD);
    stDeadZone.diph.dwHeaderSize = sizeof(struct DIPROPHEADER);
    stDeadZone.diph.dwObj = 0;
    stDeadZone.diph.dwHow = DIPH_DEVICE;
    stDeadZone.dwData = 1000;
    IDirectInputDevice8_SetProperty(INO_PC_SLOT_DIDEV(wSlot), DIPROP_DEADZONE, &stDeadZone.diph);

    lType = INO_PC_wAcquireDeviceAndGetCaps(pDevice);
    if (lType == 0)
        return 0;

    ulSubType = GET_DIDEVICE_SUBTYPE(lType);
    switch (GET_DIDEVICE_TYPE(lType))
    {
    case DI8DEVTYPE_JOYSTICK:
        switch (ulSubType)
        {
        case DI8DEVTYPEJOYSTICK_LIMITED:
        case DI8DEVTYPEJOYSTICK_STANDARD:
            pDevice->m_uwSubType = 0x0200;
            break;
        default:
            pDevice->m_uwSubType = 0;
            break;
        }
        break;
    case DI8DEVTYPE_GAMEPAD:
        switch (ulSubType)
        {
        case DI8DEVTYPEGAMEPAD_LIMITED:
        case DI8DEVTYPEGAMEPAD_STANDARD:
            pDevice->m_uwSubType = 0x0200;
            break;
        default:
            pDevice->m_uwSubType = 0;
            break;
        }
        break;
    case DI8DEVTYPE_FLIGHT:
        switch (ulSubType)
        {
        case DI8DEVTYPEFLIGHT_LIMITED:
        case DI8DEVTYPEFLIGHT_STICK:
            pDevice->m_uwSubType = 0x0100;
            break;
        default:
            pDevice->m_uwSubType = 0;
            break;
        }
        break;
    case DI8DEVTYPE_DRIVING:
        switch (ulSubType)
        {
        case DI8DEVTYPEDRIVING_LIMITED:
        case DI8DEVTYPEDRIVING_COMBINEDPEDALS:
        case DI8DEVTYPEDRIVING_DUALPEDALS:
        case DI8DEVTYPEDRIVING_THREEPEDALS:
        case DI8DEVTYPEDRIVING_HANDHELD:
            pDevice->m_uwSubType = 0x0300;
            break;
        default:
            pDevice->m_uwSubType = 0;
            break;
        }
        break;
    default:
        pDevice->m_uwSubType = 0;
        break;
    }

    for (i = 0; i < INO_C_wNbMaxAxis; i++)
    {
        stRange.diph.dwSize = sizeof(struct DIPROPRANGE);
        stRange.diph.dwHeaderSize = sizeof(struct DIPROPHEADER);
        stRange.diph.dwObj = aulObj[i];
        stRange.diph.dwHow = DIPH_BYOFFSET;
        hr = IDirectInputDevice8_GetProperty(INO_PC_SLOT_DIDEV(wSlot), DIPROP_RANGE, &stRange.diph);
        switch (hr)
        {
        case DIERR_OBJECTNOTFOUND:
            break;
        case DI_OK:
            pCaps->a_stAxis[i].m_lCenter = (stRange.lMax + stRange.lMin) >> 1;
            pCaps->a_stAxis[i].m_lRange = (stRange.lMax - stRange.lMin) >> 1;
            pCaps->a_stAxis[i].m_lThreshold = pCaps->a_stAxis[i].m_lRange >> 1;
            pCaps->m_ulCapsFlags |= 1 << i;
            break;
        default:
            INO_fn_vUpdateLastError(E_uwINO_DirectInputError);
            return 0;
        }
    }
    return 1;
}

short __cdecl INO_PC_ReadJoystick(struct stDevice *pDevice)
{
    short sRead;

    if ((INO_PC_lGetStoredValue() & 0x5) == 0x5) {
        sRead = INO_PC_wReadJoystickDemo(pDevice);
    } else {
        sRead = INO_PC_M_wReadJoystick(pDevice);
    }
    if (sRead != 0) {
        INO_PC_fn_vUpdateAxisFlags(pDevice);
        INO_PC_fn_vPushTripleRecord(pDevice);
    }
    return sRead;
}

short __cdecl INO_PC_wReadJoystickDemo(struct stDevice *pDevice)
{
    struct INO_PC_tdstJoyState_ *pstJoy;
    struct stAxisCaps *pstAxis;
    unsigned char  ucDraw;

    pstJoy = (struct INO_PC_tdstJoyState_ *)pDevice->m_p_stState;
    pstAxis = ((struct INO_PC_tdstAxisDeviceCaps_ *)pDevice->m_p_stCaps)->a_stAxis;
    pstJoy->m_ucStatus = (unsigned char)((pstJoy->m_ucStatus & (unsigned char)~INO_C_ucAccessError) | INO_C_ucAcquired);

    INO_PC_M_vDemoInput(pstJoy->a_lAxis[0], -pstAxis->m_lRange, pstAxis->m_lRange)
    INO_PC_M_vDemoInput(pstJoy->a_lAxis[1], -pstAxis->m_lRange, pstAxis->m_lRange)
    INO_PC_M_vDemoInput(pstJoy->a_lAxis[2], -pstAxis->m_lRange, pstAxis->m_lRange)
    INO_PC_M_vDemoInput(pstJoy->a_lAxis[3], -pstAxis->m_lRange, pstAxis->m_lRange)
    INO_PC_M_vDemoInput(pstJoy->a_lAxis[4], -pstAxis->m_lRange, pstAxis->m_lRange)
    INO_PC_M_vDemoInput(pstJoy->a_lAxis[5], -pstAxis->m_lRange, pstAxis->m_lRange)
    INO_PC_M_vDemoInput(pstJoy->ulButtons, 0, 255)

    return 1;
}

short __cdecl INO_PC_wReadJoystickDI(struct stDevice *pDevice)
{
    struct INO_PC_tdstJoyState_ *pstJoy;
    struct stAxisCaps    *pstAxis;
    short                sSlot;
    short                sButton;
    HRESULT              hr;
    struct DIJOYSTATE           stState;

    pstJoy = (struct INO_PC_tdstJoyState_ *)pDevice->m_p_stState;
    pstAxis = ((struct INO_PC_tdstAxisDeviceCaps_ *)pDevice->m_p_stCaps)->a_stAxis;
    if (!INO_M_bIsConnected(pDevice)) {
        return 0;
    }

    for (sSlot = 0; sSlot < INO_C_wNbMaxDevice; sSlot++) {
        if (INO_PC_SLOT_RECORD(sSlot) == pDevice) {
            break;
        }
    }
    if (sSlot == INO_C_wNbMaxDevice) {
        INO_fn_vUpdateLastError(E_uwINO_WarningInvalidDevice);
        return 0;
    }

    if (((pstJoy->m_ucStatus & INO_C_ucAcquired) == 0) || ((pstJoy->m_ucStatus & INO_C_ucAccessError) != 0)) {
        hr = IDirectInputDevice8_Acquire(INO_PC_SLOT_DIDEV(sSlot));
        switch (hr) {
        case DI_OK:
        case DI_NOEFFECT:
            pstJoy->m_ucStatus = (unsigned char)((pstJoy->m_ucStatus & ~INO_C_ucAccessError) | INO_C_ucAcquired);
            break;
        case DIERR_NOTACQUIRED:
        case DIERR_OTHERAPPHASPRIO:
        case DIERR_INPUTLOST:
            return 0;
        default:
            pstJoy->m_ucStatus = (unsigned char)((pstJoy->m_ucStatus & ~INO_C_ucAcquired) | INO_C_ucAccessError);
            return 0;
        }
    }

    hr = IDirectInputDevice8_Poll(INO_PC_SLOT_DIDEV(sSlot));
    switch (hr) {
    case DI_OK:
    case DI_NOEFFECT:
        break;
    case DIERR_NOTACQUIRED:
    case DIERR_INPUTLOST:
        pstJoy->m_ucStatus &= ~INO_C_ucAcquired;
        return 0;
    default:
        pstJoy->m_ucStatus = (unsigned char)((pstJoy->m_ucStatus & ~INO_C_ucAcquired) | INO_C_ucAccessError);
        return 0;
    }

    hr = IDirectInputDevice8_GetDeviceState(INO_PC_SLOT_DIDEV(sSlot), sizeof(struct DIJOYSTATE), &stState);
    switch (hr) {
    case DI_OK:
    case E_PENDING:
        break;
    case DIERR_NOTACQUIRED:
    case DIERR_INPUTLOST:
        pstJoy->m_ucStatus &= ~INO_C_ucAcquired;
        return 0;
    default:
        pstJoy->m_ucStatus = (unsigned char)((pstJoy->m_ucStatus & ~INO_C_ucAcquired) | INO_C_ucAccessError);
        return 0;
    }

    pstJoy->a_lAxis[0] = stState.lX - pstAxis[0].m_lCenter;
    pstJoy->a_lAxis[1] = stState.lY - pstAxis[1].m_lCenter;
    pstJoy->a_lAxis[2] = stState.lZ - pstAxis[2].m_lCenter;
    pstJoy->a_lAxis[3] = stState.lRx - pstAxis[3].m_lCenter;
    pstJoy->a_lAxis[4] = stState.lRy - pstAxis[4].m_lCenter;
    pstJoy->a_lAxis[5] = stState.lRz - pstAxis[5].m_lCenter;
    pstJoy->a_lAxis[6] = stState.rglSlider[0] - pstAxis[6].m_lCenter;
    pstJoy->a_lAxis[7] = stState.rglSlider[1] - pstAxis[7].m_lCenter;

    pstJoy->ulButtons = 0;
    for (sButton = 0; sButton < INO_M_ucNbButtons(pDevice); sButton++) {
        if (stState.rgbButtons[sButton] & INO_C_ucButtonDown) {
            pstJoy->ulButtons |= 1 << sButton;
        }
    }
    return 1;
}

void __cdecl INO_PC_fn_vUpdateAxisFlags(struct stDevice *pDevice)
{
    struct stAxisCaps    *pstAxis;
    struct INO_PC_tdstJoyState_ *pstJoy;

    pstJoy = (struct INO_PC_tdstJoyState_ *)pDevice->m_p_stState;

    pstAxis = ((struct INO_PC_tdstAxisDeviceCaps_ *)pDevice->m_p_stCaps)->a_stAxis;
    pstJoy->uwDirection = 0;
    if (pstJoy->a_lAxis[0] < -pstAxis[0].m_lThreshold)
    {
        pstJoy->uwDirection = C_ulJoyLeft;
    }
    else if (pstJoy->a_lAxis[0] > pstAxis[0].m_lThreshold)
    {
        pstJoy->uwDirection = C_ulJoyRight;
    }

    if (pstJoy->a_lAxis[1] > pstAxis[1].m_lThreshold)
    {
        pstJoy->uwDirection |= C_ulJoyDown;
    }
    else if (pstJoy->a_lAxis[1] < -pstAxis[1].m_lThreshold)
    {
        pstJoy->uwDirection |= C_ulJoyUp;
    }
    if (pstJoy->a_lAxis[2] < -pstAxis[2].m_lThreshold)
    {
        pstJoy->uwDirection |= C_ulJoyZDown;
        return;
    }
    if (pstJoy->a_lAxis[2] > pstAxis[2].m_lThreshold)
    {
        pstJoy->uwDirection |= C_ulJoyZUp;
    }
}

void __cdecl INO_PC_fn_vPushTripleRecord(struct stDevice *pDevice)
{
    short                 wState;
    struct INO_PC_tdstJoyRecord_ *p_stDest;
    struct INO_PC_tdstJoyState_  *pstJoy;

    wState = pDevice->m_wRecordNumber;
    pstJoy = (struct INO_PC_tdstJoyState_ *)pDevice->m_p_stState;
    p_stDest = (struct INO_PC_tdstJoyRecord_ *)pDevice->m_pvHistoric;
    if (wState == 0)
    {
        p_stDest[0].ulTimeCount = pDevice->m_ulLastTimeCount;
        p_stDest[0].ulButtons = pstJoy->ulButtons;
        p_stDest[0].uwDirection = pstJoy->uwDirection;
        pDevice->m_wRecordNumber = 1;
        return;
    }
    pDevice->m_wHistoricHead = (short)(pDevice->m_wHistoricHead + 1);
    if (pDevice->m_wHistoricHead == pDevice->m_wHistoricSize)
        pDevice->m_wHistoricHead = 0;
    if (wState != pDevice->m_wHistoricSize)
        pDevice->m_wRecordNumber = (short)(wState + 1);
    p_stDest[pDevice->m_wHistoricHead].ulTimeCount = pDevice->m_ulLastTimeCount;
    p_stDest[pDevice->m_wHistoricHead].ulButtons = pstJoy->ulButtons;
    p_stDest[pDevice->m_wHistoricHead].uwDirection = pstJoy->uwDirection;
}
