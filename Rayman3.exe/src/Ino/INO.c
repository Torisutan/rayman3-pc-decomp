#include "INO.h"
#include "IPT.h"
#include <stddef.h>

#define DI8DEVTYPE_JOYSTICK         0x14
#define DI8DEVTYPE_KEYBOARD         0x13
#define DI8DEVTYPE_MOUSE            0x12
void * __cdecl FUN_00584000(unsigned long ulSize);
void __cdecl FUN_00584060(void *p_vMem);
short INO_PC_g_wDeviceCount = 0;
short __cdecl INO_PC_wAssignDeviceSlot(struct stDevice *pDevice);
void INO_fn_vUpdateLastError(unsigned short uwErrorCode);
struct INO_tdstKeyboardCaps_ {
    unsigned char  m_ucNbButtons;
    unsigned long  m_ulCapsFlags;
    unsigned char  m_ucForceFeedBack;
    unsigned short wIsAzerty;
};
short __cdecl INO_PC_wReleaseDeviceSlot(struct stDevice *pDevice);
#define INO_PC_C_cNbMaxEffect            3
struct stDevCaps
{
    unsigned char  m_ucNbButtons;
    unsigned long  m_ulCapsFlags;
    unsigned char  m_ucForceFeedBack;

};

short __cdecl INO_PC_bIsInited(void);
short __cdecl INO_fn_wReleaseDevice(struct stDevice* hDevice);

typedef short (*INO_fn_wMethod)(struct stDevice);
struct stDevice
{
    unsigned short    m_uwType;
    unsigned short    m_uwSubType;
    struct stDevCaps  *m_p_stCaps;
    struct stDevState *m_p_stState;
    unsigned long     m_ulLastTimeCount;

    short             m_wHistoricSize;
  	short		      m_wHistoricHead;
	short             m_wRecordNumber;
    void             *m_pvHistoric;

    INO_fn_wMethod    m_pfnRead;

};
struct stDevState
{
    unsigned char   m_ucStatus;
};
struct INO_PC_tdstMouseRecord_ {
    unsigned long   ulButtons;
    unsigned long   ulTimeCount;
};
struct INO_PC_tdstMouseState_
{
    unsigned char   m_ucStatus;
    unsigned char   aucPad1[3];
    unsigned long   ulButtons;
    long            lRawX;
    long            lRawY;
    long            lRawZ;
    long            a5_lUnknown_14[5];
    short           hGLDDevice;
    unsigned char   aucPad3[2];
    float           fScale;
    float           fPosX;
    float           fPosY;
    short (__cdecl *p_fnInitMouseState)(struct stDevice *pDevice, short hDev);
    float           fAxis;
};
struct INO_PC_tdstJoyRecord_ {
    unsigned long   ulButtons;
    unsigned short  uwDirection;
    unsigned char   aucPad6[2];
    unsigned long   ulTimeCount;
};
#define INO_PC_M_pKeyboardState(hDev)  ((struct INO_tdstKeyboardState_ *)(hDev)->m_p_stState)
#define INO_C_wStringMaxLength  32
struct INO_tdstKeyboardState_ {
    unsigned char  m_ucStatus;
    unsigned char  a_ucTabKey[2][256];
    short          wCurrentTab;
    unsigned short wLastKey;
    unsigned short wLastASCII;
    unsigned short wStateHasChanged;
    char           szCurrentString[INO_C_wStringMaxLength];
    short          wCurrentStringLength;
};
#define INO_C_wMaxKeyDown        8
short __cdecl INO_PC_wTranslateScanCodeToAscii(short sScan, struct stDevice *pDevice);
struct INO_tdstKeyboardRecord_ {
    unsigned short wNbKeyDown;
    unsigned short a_wKeyDown[INO_C_wMaxKeyDown];
    unsigned int   ulDate;
};
struct INO_PC_tdstJoyState_ {
    unsigned char   m_ucStatus;
    unsigned char   aucPad1[3];
    unsigned long   ulButtons;
    unsigned short  uwDirection;
    unsigned char   aucPadA[2];
    long            a_lAxis[INO_C_wNbMaxAxis];
};
struct stAxisCaps
{
    long m_lCenter;
    long m_lRange;
    long m_lThreshold;

};
struct INO_PC_tdstAxisDeviceCaps_ {
    unsigned char    m_ucNbButtons;
    unsigned long    m_ulCapsFlags;
    unsigned char    m_ucForceFeedBack;
    unsigned char    ucNbAxes;
    unsigned char    ucNbPOVs;
    struct stAxisCaps a_stAxis[INO_C_wNbMaxAxis];
};

short __cdecl INO_PC_bIsInited(void);

#define INO_PC_M_vReleaseInput()                   INO_PC_fn_vReleaseDirectInput()
struct stDevice* INO_PC_g_a_hDevices[INO_C_wNbMaxDevice];
short INO_PC_g_bInited;
#define INO_PC_C_wMaxActiveKey    0x80
unsigned short INO_PC_g_uwActiveKeyCount;
unsigned short INO_g_a_wActiveKey[INO_PC_C_wMaxActiveKey];

short __cdecl INO_PC_bIsInited(void)
{
    if (INO_PC_g_bInited == 0)
    {
        INO_fn_vUpdateLastError(E_uwINO_NotInitialized);
        return 0;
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

void __cdecl INO_fn_vStopAllFFBEffectForDevice(unsigned long ulCurrentTime, struct stDevice* hDev)
{
    signed char i;

    if (hDev == NULL || !hDev->m_p_stCaps->m_ucForceFeedBack)
        return;
    for (i = 0; i < INO_PC_C_cNbMaxEffect; i++)
        INO_fn_vStopFFBEffect(ulCurrentTime, hDev, i);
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
