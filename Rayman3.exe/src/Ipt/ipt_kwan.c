
#define __ERROR_STRINGS__
#include "ERM.h"
#include "IPT.h"
#include "IPT/ErrIPT.h"
#include <stddef.h>

#include "INO.h"

#include "SND.h"
#include "MTH.h"

#define min(a,b)            (((a) < (b)) ? (a) : (b))

#define IPT_PC_M_bMouseCounterInRange(uwAction)                                      \
    (IPT_g_hInputStructure.a_stDevice[IPT_E_MouseDeviceEvent].ucPadAndJoyCounter[uwAction] >= IPT_g_hNextParameter->ucMinCounterInput \
     && IPT_g_hInputStructure.a_stDevice[IPT_E_MouseDeviceEvent].ucPadAndJoyCounter[uwAction] <= IPT_g_hNextParameter->ucMaxCounterInput)
#define IPT_PC_M_bMouseJustReleased(hDev, ulBit) \
    (!(IPT_PC_M_ulMouseButtons(hDev) & (ulBit)) && (IPT_PC_M_ulMousePrevButtons(hDev) & (ulBit)))
#define IPT_PC_M_ulMouseButtons(hDev)  (((struct INO_PC_tdstMouseState_ *)(hDev)->m_p_stState)->ulButtons)
#define IPT_PC_M_ulMousePrevButtons(hDev)                                              \
    (((struct INO_PC_tdstMouseRecord_ *)(hDev)->m_pvHistoric)                                    \
        [((hDev)->m_wHistoricHead + (hDev)->m_wHistoricSize - 1) % (hDev)->m_wHistoricSize].ulButtons)

#define IPT_PC_M_ucKbKeyBefore(hDev)  IPT_PC_M_ucKbKey(hDev, 1 - IPT_PC_M_wKbTab(hDev))
#define IPT_PC_M_ucKbKey(hDev, wTab)  \
    (IPT_PC_M_pKbState(hDev)->a_ucTabKey[wTab][IPT_g_hNextParameter->u_ElementUnion.swKey])
#define IPT_PC_M_pKbState(hDev)       ((struct INO_tdstKeyboardState_ *)(hDev)->m_p_stState)
#define IPT_PC_M_wKbTab(hDev)         (IPT_PC_M_pKbState(hDev)->wCurrentTab)
#define IPT_PC_M_ucKbKeyNow(hDev)     IPT_PC_M_ucKbKey(hDev, IPT_PC_M_wKbTab(hDev))
#define IPT_PC_M_bButtonOff(ulButtons)  (((ulButtons) & IPT_PC_M_ulButtonFlag()) != IPT_PC_M_ulButtonFlag())
#define IPT_PC_M_ulButtonFlag()         (IPT_g_ulPadAndJoyButtonFlag[IPT_PC_M_swAction() - IPT_E_PadFirstButton])
#define IPT_PC_M_swAction()             (IPT_g_hNextParameter->u_ElementUnion.swPadAction)
#define IPT_PC_M_bButtonOn(ulButtons)   (((ulButtons) & IPT_PC_M_ulButtonFlag()) == IPT_PC_M_ulButtonFlag())
#define IPT_PC_M_bIsButtonAction()      \
    (IPT_PC_M_swAction() >= IPT_E_PadFirstButton && IPT_PC_M_swAction() <= IPT_E_PadLastButton)
#define IPT_PC_M_ulPadButtons(pState)   ((pState)->ulButtons)
#define IPT_PC_M_uwPadDirs(pState)      ((pState)->uwDirection)
#define IPT_PC_pfnPadReadButtons(pDev, n) \
    INO_PC_ulGetHistoricRecordFirstDword((pDev), (short)(n))
#define IPT_PC_pfnPadReadDirs(pDev, n) \
    INO_PC_uwGetHistoricRecordSecondWord((pDev), (short)(n))
#define IPT_PC_M_bIsJoyButtonAction()     \
    (IPT_g_hNextParameter->u_ElementUnion.swJoyAction >= IPT_E_JoyFirstButton \
     && IPT_g_hNextParameter->u_ElementUnion.swJoyAction <= IPT_E_JoyLastButton)
#define IPT_PC_M_bJoyButtonOff(ulButtons) (((ulButtons) & IPT_PC_M_ulJoyButtonFlag()) != IPT_PC_M_ulJoyButtonFlag())
#define IPT_PC_M_ulJoyButtonFlag()        (IPT_g_ulPadAndJoyButtonFlag[IPT_g_hNextParameter->u_ElementUnion.swPadAction - IPT_E_JoyFirstButton])
#define IPT_PC_M_bJoyButtonOn(ulButtons)  (((ulButtons) & IPT_PC_M_ulJoyButtonFlag()) == IPT_PC_M_ulJoyButtonFlag())
#define IPT_PC_M_bPadCounterInRange(ulPad)                                   \
    (IPT_PC_M_ucPadCounter(ulPad) >= IPT_g_hNextParameter->ucMinCounterInput  \
     && IPT_PC_M_ucPadCounter(ulPad) <= IPT_g_hNextParameter->ucMaxCounterInput)
#define IPT_PC_M_ucPadCounter(ulPad)    \
    (IPT_g_hInputStructure.a_stDevice[ulPad].ucPadAndJoyCounter[IPT_PC_M_swAction()])
#define IPT_M_JoyOrPadActive(n) \
    (IPT_g_hInputStructure.a_stDevice[IPT_E_Pad00DeviceEvent+(n)].ucValideAndActiveDevice == IPT_C_ActivateDevice)
#define IPT_PC_M_ulDevButtons(hDev)  IPT_PC_M_ulPadButtons((struct INO_PC_tdstJoyState_ *)(hDev)->m_p_stState)
#define IPT_PC_M_uwDevDirs(hDev)     IPT_PC_M_uwPadDirs((struct INO_PC_tdstJoyState_ *)(hDev)->m_p_stState)

extern int IPT_PC_g_bMouseEnabled;

#define IPT_KW_xJoyAxisScale  (100.0f)

typedef unsigned char (IPT_tdfn_bIsKeyWordValid)(struct IPT_tdstKeyWordElement_ *);

long DAT_005c67c8 = 2;
long DAT_005c67cc = 5;
float IPT_g_fNormCorrectionTable[46] =
{
    1.0f, 1.000247f, 1.000987f, 1.00222f, 1.003943f, 1.006154f, 1.00885f, 1.012026f, 1.01568f, 1.019804f,
    1.024394f, 1.029443f, 1.034945f, 1.040892f, 1.047277f, 1.054093f, 1.061329f, 1.068979f, 1.077033f,
    1.085482f, 1.094318f, 1.10353f, 1.113109f, 1.123047f, 1.133333f, 1.143959f, 1.154914f, 1.16619f, 1.177778f,
    1.189667f, 1.20185f, 1.214318f, 1.227061f, 1.240072f, 1.253341f, 1.266862f, 1.280625f, 1.294623f,
    1.308849f, 1.323296f, 1.337955f, 1.352821f, 1.367886f, 1.383144f, 1.398588f, 1.414214f
};
unsigned int IPT_g_ulSequenceAnalyseNumber;
struct IPT_tdstKeyWordElement_* IPT_g_hNextParameter;
struct IPT_tdstEntryElement_* g_h_ActualEntryInput;
struct IPT_tdstInput_ IPT_g_hInputStructure;

unsigned char __cdecl IPT_fn_bIsEntryActionValid(struct IPT_tdstEntryElement_ *_hEntryElement)
{
    unsigned char ucIsValid = IPT_C_FALSE;

    g_h_ActualEntryInput = _hEntryElement;
    _hEntryElement->xAnalogicValue = 0.0f;


    IPT_g_hNextParameter = _hEntryElement->d_stKeyWordElementArray;

    if (IPT_g_hNextParameter != NULL)
        ucIsValid = IPT_fn_bIsKeyWordValid(IPT_g_hNextParameter);
    return ucIsValid;
}

unsigned char __cdecl IPT_fn_bIsKeyWordValid(struct IPT_tdstKeyWordElement_ *_hKeyWordElement)
{
    unsigned char ucReturn = IPT_C_FALSE;
    IPT_tdfn_bIsKeyWordValid *p_fn_bFunction;

    if ((p_fn_bFunction = IPT_p_fn_bIsKeyWordValid[(_hKeyWordElement->u_ElementUnion.swKeyWord) & 0x00ff]) != NULL)
        ucReturn = p_fn_bFunction(_hKeyWordElement);
    else
    {
#line 70 "IPT_Kwan.c"
        M_IPTFatalError(E_uwIPT_UnknownActionAnalysis);
    }
    return ucReturn;
}

unsigned char __cdecl IPT_fn_bIsKeyWordValid_And(struct IPT_tdstKeyWordElement_ *_hKeyWordElement)
{
    unsigned char ucReturn;

    IPT_g_hNextParameter = _hKeyWordElement + 1;
    ucReturn = ((IPT_fn_bIsKeyWordValid(IPT_g_hNextParameter) == IPT_C_TRUE)
              & (IPT_fn_bIsKeyWordValid(IPT_g_hNextParameter) == IPT_C_TRUE))
             ? IPT_C_TRUE : IPT_C_FALSE;

    return (ucReturn);
}

unsigned char __cdecl IPT_fn_bIsKeyWordValid_Or(struct IPT_tdstKeyWordElement_ *_hKeyWordElement)
{
    unsigned char ucReturn;

    IPT_g_hNextParameter = _hKeyWordElement + 1;
    ucReturn = ((IPT_fn_bIsKeyWordValid(IPT_g_hNextParameter) == IPT_C_TRUE)
              | (IPT_fn_bIsKeyWordValid(IPT_g_hNextParameter) == IPT_C_TRUE))
             ? IPT_C_TRUE : IPT_C_FALSE;

    return (ucReturn);
}

unsigned char __cdecl IPT_fn_bIsKeyWordValid_Not(struct IPT_tdstKeyWordElement_ *_hKeyWordElement)
{
    unsigned char ucReturn;

    IPT_g_hNextParameter = _hKeyWordElement + 1;
    ucReturn = (IPT_fn_bIsKeyWordValid(IPT_g_hNextParameter) == IPT_C_FALSE) ? IPT_C_TRUE : IPT_C_FALSE;

    return (ucReturn);
}

unsigned char __cdecl IPT_fn_bIsKeyWordValid_KeyJustPressed(struct IPT_tdstKeyWordElement_ *_hKeyWordElement)
{
    struct stDevice *hDev = (struct stDevice *)IPT_g_hInputStructure.a_stDevice[IPT_E_KeyboardDeviceEvent].hDeviceHandle;
    unsigned char   ucReturn;

    IPT_g_hNextParameter = _hKeyWordElement + 1;
    if (IPT_PC_M_ucKbKeyNow(hDev) && !IPT_PC_M_ucKbKeyBefore(hDev))
        ucReturn = IPT_C_TRUE;
    else
        ucReturn = IPT_C_FALSE;

    IPT_g_hNextParameter++;
    return (ucReturn);
}

unsigned char __cdecl IPT_fn_bIsKeyWordValid_KeyJustReleased(struct IPT_tdstKeyWordElement_ *_hKeyWordElement)
{
    struct stDevice *hDev = (struct stDevice *)IPT_g_hInputStructure.a_stDevice[IPT_E_KeyboardDeviceEvent].hDeviceHandle;
    unsigned char   ucReturn;

    IPT_g_hNextParameter = _hKeyWordElement + 1;
    if (!IPT_PC_M_ucKbKeyNow(hDev) && IPT_PC_M_ucKbKeyBefore(hDev))
        ucReturn = IPT_C_TRUE;
    else
        ucReturn = IPT_C_FALSE;

    IPT_g_hNextParameter++;
    return (ucReturn);
}

unsigned char __cdecl IPT_fn_bIsKeyWordValid_KeyPressed(struct IPT_tdstKeyWordElement_ *_hKeyWordElement)
{
    struct stDevice *hDev = (struct stDevice *)IPT_g_hInputStructure.a_stDevice[IPT_E_KeyboardDeviceEvent].hDeviceHandle;
    unsigned char   ucReturn;
    unsigned char   ucCounter;

    IPT_g_hNextParameter = _hKeyWordElement + 1;
    if (IPT_PC_M_ucKbKeyNow(hDev)
        && (ucCounter = IPT_g_hInputStructure.p_ucKeyboardCounter[IPT_g_hNextParameter->u_ElementUnion.swKey])
           >= IPT_g_hNextParameter->ucMinCounterInput
        && ucCounter <= IPT_g_hNextParameter->ucMaxCounterInput)
        ucReturn = IPT_C_TRUE;
    else
        ucReturn = IPT_C_FALSE;

    IPT_g_hNextParameter++;
    return (ucReturn);
}

unsigned char __cdecl IPT_fn_bIsKeyWordValid_KeyReleased(struct IPT_tdstKeyWordElement_ *_hKeyWordElement)
{
    struct stDevice *hDev = (struct stDevice *)IPT_g_hInputStructure.a_stDevice[IPT_E_KeyboardDeviceEvent].hDeviceHandle;
    unsigned char   ucReturn;
    unsigned char   ucCounter;

    IPT_g_hNextParameter = _hKeyWordElement + 1;
    if (!IPT_PC_M_ucKbKeyNow(hDev)
        && (ucCounter = IPT_g_hInputStructure.p_ucKeyboardCounter[IPT_g_hNextParameter->u_ElementUnion.swKey])
           >= IPT_g_hNextParameter->ucMinCounterInput
        && ucCounter <= IPT_g_hNextParameter->ucMaxCounterInput)
        ucReturn = IPT_C_TRUE;
    else
        ucReturn = IPT_C_FALSE;

    IPT_g_hNextParameter++;
    return (ucReturn);
}

unsigned char __cdecl IPT_fn_bIsKeyWordValid_PadJustPressed(struct IPT_tdstKeyWordElement_ *_hKeyWordElement)
{
    unsigned char  ucReturn = IPT_C_FALSE;
    unsigned long  ulPadNumber;
    struct stDevice *hDev;
    struct INO_PC_tdstJoyState_ *pState;
    unsigned short uwDirs;

    IPT_g_hNextParameter = _hKeyWordElement + 1;
    ulPadNumber = IPT_g_hNextParameter->u_ElementUnion.swPadNumber;
    hDev = IPT_g_hInputStructure.a_stDevice[IPT_E_Pad00DeviceEvent+ulPadNumber].hDeviceHandle;
    IPT_g_hNextParameter++;
    if (IPT_g_hInputStructure.a_stDevice[IPT_E_Pad00DeviceEvent+ulPadNumber].ucValideAndActiveDevice == IPT_C_ActivateDevice)
    {
        pState = (struct INO_PC_tdstJoyState_ *)hDev->m_p_stState;
        uwDirs = ~IPT_PC_pfnPadReadDirs(hDev, 1) & IPT_PC_M_uwPadDirs(pState);
        switch (IPT_PC_M_swAction())
        {
            case IPT_E_PadUp:    ucReturn = (uwDirs >> 2) & 1; break;
            case IPT_E_PadDown:  ucReturn = (uwDirs >> 3) & 1; break;
            case IPT_E_PadLeft:  ucReturn = uwDirs & 1; break;
            case IPT_E_PadRight: ucReturn = (uwDirs >> 1) & 1; break;
            default:
                if (IPT_PC_M_bIsButtonAction())
                    ucReturn = (IPT_PC_M_bButtonOn(IPT_PC_M_ulPadButtons(pState))
                                && IPT_PC_M_bButtonOff(IPT_PC_pfnPadReadButtons(hDev, 1)))
                               ? IPT_C_TRUE : IPT_C_FALSE;
        }
    }
    IPT_g_hNextParameter++;
    return (ucReturn);
}

unsigned char __cdecl IPT_fn_bIsKeyWordValid_PadJustReleased(struct IPT_tdstKeyWordElement_ *_hKeyWordElement)
{
    unsigned char  ucReturn = IPT_C_FALSE;
    unsigned long  ulPadNumber;
    struct stDevice *hDev;
    struct INO_PC_tdstJoyState_ *pState;
    unsigned short uwDirs;

    IPT_g_hNextParameter = _hKeyWordElement + 1;
    ulPadNumber = IPT_g_hNextParameter->u_ElementUnion.swPadNumber;
    hDev = IPT_g_hInputStructure.a_stDevice[IPT_E_Pad00DeviceEvent+ulPadNumber].hDeviceHandle;
    IPT_g_hNextParameter++;
    if (IPT_g_hInputStructure.a_stDevice[IPT_E_Pad00DeviceEvent+ulPadNumber].ucValideAndActiveDevice == IPT_C_ActivateDevice)
    {
        pState = (struct INO_PC_tdstJoyState_ *)hDev->m_p_stState;
        uwDirs = IPT_PC_pfnPadReadDirs(hDev, 1) & ~IPT_PC_M_uwPadDirs(pState);
        switch (IPT_PC_M_swAction())
        {
            case IPT_E_PadUp:    ucReturn = (uwDirs >> 2) & 1; break;
            case IPT_E_PadDown:  ucReturn = (uwDirs >> 3) & 1; break;
            case IPT_E_PadLeft:  ucReturn = uwDirs & 1; break;
            case IPT_E_PadRight: ucReturn = (uwDirs >> 1) & 1; break;
            default:
                if (IPT_PC_M_bIsButtonAction())
                    ucReturn = (IPT_PC_M_bButtonOff(IPT_PC_M_ulPadButtons(pState))
                                && IPT_PC_M_bButtonOn(IPT_PC_pfnPadReadButtons(hDev, 1)))
                               ? IPT_C_TRUE : IPT_C_FALSE;
        }
    }
    IPT_g_hNextParameter++;
    return (ucReturn);
}

unsigned char __cdecl IPT_fn_bIsKeyWordValid_PadPressed(struct IPT_tdstKeyWordElement_ *_hKeyWordElement)
{
    unsigned char  ucReturn = IPT_C_FALSE;
    unsigned long  ulPadNumber;
    struct stDevice *hDev;
    struct INO_PC_tdstJoyState_ *pState;
    unsigned short uwDirs;

    IPT_g_hNextParameter = _hKeyWordElement + 1;
    ulPadNumber = IPT_g_hNextParameter->u_ElementUnion.swPadNumber;
    hDev = IPT_g_hInputStructure.a_stDevice[IPT_E_Pad00DeviceEvent+ulPadNumber].hDeviceHandle;
    IPT_g_hNextParameter++;
    if (IPT_g_hInputStructure.a_stDevice[IPT_E_Pad00DeviceEvent+ulPadNumber].ucValideAndActiveDevice == IPT_C_ActivateDevice
        || IPT_g_hInputStructure.a_stDevice[IPT_E_Pad00DeviceEvent+ulPadNumber].ucValideAndActiveDevice == IPT_C_ActivateDevice)
    {
        pState = (struct INO_PC_tdstJoyState_ *)hDev->m_p_stState;
        uwDirs = IPT_PC_M_uwPadDirs(pState);
        switch (IPT_g_hNextParameter->u_ElementUnion.swPadAction)
        {
            case IPT_E_PadUp:
                ucReturn = ((uwDirs & 4)
                  &&(IPT_g_hInputStructure.a_stDevice[ulPadNumber].ucPadAndJoyCounter[IPT_g_hNextParameter->u_ElementUnion.swPadAction]>=IPT_g_hNextParameter->ucMinCounterInput)
                  &&(IPT_g_hInputStructure.a_stDevice[ulPadNumber].ucPadAndJoyCounter[IPT_g_hNextParameter->u_ElementUnion.swPadAction]<=IPT_g_hNextParameter->ucMaxCounterInput)
                 )?IPT_C_TRUE:IPT_C_FALSE;
                break;
            case IPT_E_PadDown:
                ucReturn = ((uwDirs & 8)
                  &&(IPT_g_hInputStructure.a_stDevice[ulPadNumber].ucPadAndJoyCounter[IPT_g_hNextParameter->u_ElementUnion.swPadAction]>=IPT_g_hNextParameter->ucMinCounterInput)
                  &&(IPT_g_hInputStructure.a_stDevice[ulPadNumber].ucPadAndJoyCounter[IPT_g_hNextParameter->u_ElementUnion.swPadAction]<=IPT_g_hNextParameter->ucMaxCounterInput)
                 )?IPT_C_TRUE:IPT_C_FALSE;
                break;
            case IPT_E_PadLeft:
                ucReturn = ((uwDirs & 1)
                  &&(IPT_g_hInputStructure.a_stDevice[ulPadNumber].ucPadAndJoyCounter[IPT_g_hNextParameter->u_ElementUnion.swPadAction]>=IPT_g_hNextParameter->ucMinCounterInput)
                  &&(IPT_g_hInputStructure.a_stDevice[ulPadNumber].ucPadAndJoyCounter[IPT_g_hNextParameter->u_ElementUnion.swPadAction]<=IPT_g_hNextParameter->ucMaxCounterInput)
                 )?IPT_C_TRUE:IPT_C_FALSE;
                break;
            case IPT_E_PadRight:
                ucReturn = ((uwDirs & 2)
                  &&(IPT_g_hInputStructure.a_stDevice[ulPadNumber].ucPadAndJoyCounter[IPT_g_hNextParameter->u_ElementUnion.swPadAction]>=IPT_g_hNextParameter->ucMinCounterInput)
                  &&(IPT_g_hInputStructure.a_stDevice[ulPadNumber].ucPadAndJoyCounter[IPT_g_hNextParameter->u_ElementUnion.swPadAction]<=IPT_g_hNextParameter->ucMaxCounterInput)
                 )?IPT_C_TRUE:IPT_C_FALSE;
                break;
            default:
                if (IPT_g_hNextParameter->u_ElementUnion.swPadAction>=IPT_E_PadFirstButton&&IPT_g_hNextParameter->u_ElementUnion.swPadAction<=IPT_E_PadLastButton)
                    ucReturn = (IPT_PC_M_bButtonOn(IPT_PC_M_ulPadButtons(pState))
                                &&(IPT_g_hInputStructure.a_stDevice[ulPadNumber].ucPadAndJoyCounter[IPT_g_hNextParameter->u_ElementUnion.swPadAction]>=IPT_g_hNextParameter->ucMinCounterInput)
                                &&(IPT_g_hInputStructure.a_stDevice[ulPadNumber].ucPadAndJoyCounter[IPT_g_hNextParameter->u_ElementUnion.swPadAction]<=IPT_g_hNextParameter->ucMaxCounterInput))
                               ? IPT_C_TRUE : IPT_C_FALSE;
        }
    }
    IPT_g_hNextParameter++;
    return (ucReturn);
}

unsigned char __cdecl IPT_fn_bIsKeyWordValid_PadReleased(struct IPT_tdstKeyWordElement_ *_hKeyWordElement)
{
    unsigned char  ucReturn = IPT_C_FALSE;
    unsigned long  ulPadNumber;
    struct stDevice *hDev;
    struct INO_PC_tdstJoyState_ *pState;
    unsigned short uwDirs;

    IPT_g_hNextParameter = _hKeyWordElement + 1;
    ulPadNumber = IPT_g_hNextParameter->u_ElementUnion.swPadNumber;
    hDev = IPT_g_hInputStructure.a_stDevice[IPT_E_Pad00DeviceEvent+ulPadNumber].hDeviceHandle;
    IPT_g_hNextParameter++;
    if (IPT_g_hInputStructure.a_stDevice[IPT_E_Pad00DeviceEvent+ulPadNumber].ucValideAndActiveDevice == IPT_C_ActivateDevice
        || IPT_g_hInputStructure.a_stDevice[IPT_E_Pad00DeviceEvent+ulPadNumber].ucValideAndActiveDevice == IPT_C_ActivateDevice)
    {
        pState = (struct INO_PC_tdstJoyState_ *)hDev->m_p_stState;
        uwDirs = ~IPT_PC_M_uwPadDirs(pState);
        switch (IPT_PC_M_swAction())
        {
            case IPT_E_PadUp:
                ucReturn = ((uwDirs & 4) && IPT_PC_M_bPadCounterInRange(ulPadNumber)) ? IPT_C_TRUE : IPT_C_FALSE;
                break;
            case IPT_E_PadDown:
                ucReturn = ((uwDirs & 8) && IPT_PC_M_bPadCounterInRange(ulPadNumber)) ? IPT_C_TRUE : IPT_C_FALSE;
                break;
            case IPT_E_PadLeft:
                ucReturn = ((uwDirs & 1) && IPT_PC_M_bPadCounterInRange(ulPadNumber)) ? IPT_C_TRUE : IPT_C_FALSE;
                break;
            case IPT_E_PadRight:
                ucReturn = ((uwDirs & 2) && IPT_PC_M_bPadCounterInRange(ulPadNumber)) ? IPT_C_TRUE : IPT_C_FALSE;
                break;
            default:
                if (IPT_PC_M_bIsButtonAction())
                    ucReturn = (IPT_PC_M_bButtonOff(IPT_PC_M_ulPadButtons(pState))
                                && IPT_PC_M_bPadCounterInRange(ulPadNumber))
                               ? IPT_C_TRUE : IPT_C_FALSE;
        }
    }
    IPT_g_hNextParameter++;
    return (ucReturn);
}

unsigned char __cdecl IPT_fn_bIsKeyWordValid_JoystickAxeValue(struct IPT_tdstKeyWordElement_ *_hKeyWordElement)
{
    unsigned char  ucReturn = IPT_C_FALSE;
    long           ulJoyNumber;
    unsigned long  ulActionNumber;
    long           lMinValue, lMaxValue;
    float          dfPosition = 0.0f, dfTest;
    long           lValue;
    struct stDevice *hDev;

    IPT_g_hNextParameter = _hKeyWordElement + 1;
    ulJoyNumber = IPT_g_hNextParameter->u_ElementUnion.swJoyNumber;
    hDev = IPT_g_hInputStructure.a_stDevice[IPT_E_Pad00DeviceEvent+ulJoyNumber].hDeviceHandle;
    IPT_g_hNextParameter++;
    ulActionNumber = IPT_g_hNextParameter->u_ElementUnion.swJoyAction;
    IPT_g_hNextParameter++;
    lMinValue = IPT_g_hNextParameter->u_ElementUnion.swJoyValueMin;
    IPT_g_hNextParameter++;
    lMaxValue = IPT_g_hNextParameter->u_ElementUnion.swJoyValueMax;

    if (IPT_g_hInputStructure.a_stDevice[IPT_E_Pad00DeviceEvent+ulJoyNumber].ucValideAndActiveDevice == IPT_C_ActivateDevice)
    {
        switch (ulActionNumber)
        {
            case IPT_E_JoyXValue:
                dfPosition = FUN_005864a0(hDev, 0);
                break;
            case IPT_E_JoyYValue:
                dfPosition = FUN_005864a0(hDev, 1);
                break;
            case IPT_E_JoyZValue:
                dfPosition = (DAT_005c67c8 != -1) ? FUN_005864a0(hDev, DAT_005c67c8) : 0.0f;
                break;
            case IPT_E_JoyRValue:
                dfPosition = FUN_005864a0(hDev, 3);
                break;
            case IPT_E_JoyUValue:
                dfPosition = FUN_005864a0(hDev, 4);
                break;
            case IPT_E_JoyVValue:
                dfPosition = (DAT_005c67cc != -1) ? FUN_005864a0(hDev, DAT_005c67cc) : 0.0f;
                break;
            case IPT_E_JoyS0Value:
                dfPosition = FUN_005864a0(hDev, 6);
                break;
            case IPT_E_JoyS1Value:
                dfPosition = FUN_005864a0(hDev, 7);
                break;
        }

        dfTest = dfPosition * IPT_KW_xJoyAxisScale;
        lValue = (long)dfTest;
        ucReturn = (lValue >= lMinValue && lValue <= lMaxValue) ? IPT_C_TRUE : IPT_C_FALSE;
        if (ucReturn == IPT_C_TRUE)
        {
            g_h_ActualEntryInput->xAnalogicValue = dfTest;
            if (g_h_ActualEntryInput->xAnalogicValue > 0.0f)
            {
                if (g_h_ActualEntryInput->xAnalogicValue < 35.0f)
                    g_h_ActualEntryInput->xAnalogicValue = 0.0f;
                else
                    g_h_ActualEntryInput->xAnalogicValue = (g_h_ActualEntryInput->xAnalogicValue - 35.0f) * 1.54f;
            }
            else
            {
                if (g_h_ActualEntryInput->xAnalogicValue > -35.0f)
                    g_h_ActualEntryInput->xAnalogicValue = 0.0f;
                else
                    g_h_ActualEntryInput->xAnalogicValue = (g_h_ActualEntryInput->xAnalogicValue + 35.0f) * 1.54f;
            }
        }
    }

    IPT_g_hNextParameter++;
    return (ucReturn);
}

unsigned char __cdecl IPT_fn_bIsKeyWordValid_JoystickAngularValue(struct IPT_tdstKeyWordElement_ *_hKeyWordElement)
{
    unsigned char   ucReturn = IPT_C_FALSE;
    unsigned long   ulJoyNumber;
    unsigned long   ulActionNumberX;
    unsigned long   ulActionNumberY;
    long            lMinValue, lMaxValue;
    float           fAxisA = 0.0f;
    float           fAxisB = 0.0f;
    float           fAngle;
    long            lAngle;
    struct stDevice *hDev;

    IPT_g_hNextParameter = _hKeyWordElement + 1;
    ulJoyNumber = IPT_g_hNextParameter->u_ElementUnion.swJoyNumber;
    IPT_g_hNextParameter++;
    hDev = IPT_g_hInputStructure.a_stDevice[IPT_E_Pad00DeviceEvent+ulJoyNumber].hDeviceHandle;
    ulActionNumberX = IPT_g_hNextParameter->u_ElementUnion.swJoyAction;
    IPT_g_hNextParameter++;
    ulActionNumberY = IPT_g_hNextParameter->u_ElementUnion.swJoyAction;
    IPT_g_hNextParameter++;
    lMinValue = IPT_g_hNextParameter->u_ElementUnion.swJoyValueMin;
    IPT_g_hNextParameter++;
    lMaxValue = IPT_g_hNextParameter->u_ElementUnion.swJoyValueMax;

    if (IPT_g_hInputStructure.a_stDevice[IPT_E_Pad00DeviceEvent+ulJoyNumber].ucValideAndActiveDevice == IPT_C_ActivateDevice)
    {
        switch (ulActionNumberX)
        {
            case IPT_E_JoyXValue:
                fAxisA = FUN_005864a0(hDev, 0);
                break;
            case IPT_E_JoyYValue:
                fAxisA = FUN_005864a0(hDev, 1);
                break;
            case IPT_E_JoyZValue:
                fAxisA = (DAT_005c67c8 != -1) ? FUN_005864a0(hDev, DAT_005c67c8) : 0.0f;
                break;
            case IPT_E_JoyRValue:
                fAxisA = FUN_005864a0(hDev, 3);
                break;
            case IPT_E_JoyUValue:
                fAxisA = FUN_005864a0(hDev, 4);
                break;
            case IPT_E_JoyVValue:
                fAxisA = (DAT_005c67cc != -1) ? FUN_005864a0(hDev, DAT_005c67cc) : 0.0f;
                break;
            case IPT_E_JoyS0Value:
                fAxisA = FUN_005864a0(hDev, 6);
                break;
            case IPT_E_JoyS1Value:
                fAxisA = FUN_005864a0(hDev, 7);
                break;
        }
        switch (ulActionNumberY)
        {
            case IPT_E_JoyXValue:
                fAxisB = FUN_005864a0(hDev, 0);
                break;
            case IPT_E_JoyYValue:
                fAxisB = FUN_005864a0(hDev, 1);
                break;
            case IPT_E_JoyZValue:
                fAxisB = (DAT_005c67c8 != -1) ? FUN_005864a0(hDev, DAT_005c67c8) : 0.0f;
                break;
            case IPT_E_JoyRValue:
                fAxisB = FUN_005864a0(hDev, 3);
                break;
            case IPT_E_JoyUValue:
                fAxisB = FUN_005864a0(hDev, 4);
                break;
            case IPT_E_JoyVValue:
                fAxisB = (DAT_005c67cc != -1) ? FUN_005864a0(hDev, DAT_005c67cc) : 0.0f;
                break;
            case IPT_E_JoyS0Value:
                fAxisB = FUN_005864a0(hDev, 6);
                break;
            case IPT_E_JoyS1Value:
                fAxisB = FUN_005864a0(hDev, 7);
                break;
        }

        if (fAxisB > -0.001f && fAxisB < 0.001f && fAxisA > -0.001f && fAxisA < 0.001f)
            fAngle = MTH_C_ZERO;
        else
        {
            fAngle = atan2(fAxisB, fAxisA);
            fAngle *= MTH_C_180ByPi;
        }

        lAngle = (long)fAngle;
        ucReturn = (lAngle >= lMinValue && lAngle <= lMaxValue) ? IPT_C_TRUE : IPT_C_FALSE;
        if (ucReturn == IPT_C_TRUE)
            g_h_ActualEntryInput->xAnalogicValue = fAngle;
    }

    IPT_g_hNextParameter++;
    return ucReturn;
}

unsigned char __cdecl IPT_fn_bIsKeyWordValid_JoystickTrueNormValue(struct IPT_tdstKeyWordElement_ *_hKeyWordElement)
{
    unsigned char   ucReturn = IPT_C_FALSE;
    unsigned long   ulJoyNumber;
    unsigned long   ulActionNumberX;
    unsigned long   ulActionNumberY;
    long            lMinValue, lMaxValue;
    MTH_tdxReal     xAxisA = 0.0f;
    MTH_tdxReal     xAxisB = 0.0f;
    float           dNorm;
    long            lNorm;
    struct stDevice *hDev;

    IPT_g_hNextParameter = _hKeyWordElement + 1;
    ulJoyNumber = IPT_g_hNextParameter->u_ElementUnion.swJoyNumber;
    IPT_g_hNextParameter++;
    hDev = IPT_g_hInputStructure.a_stDevice[IPT_E_Pad00DeviceEvent+ulJoyNumber].hDeviceHandle;
    ulActionNumberX = IPT_g_hNextParameter->u_ElementUnion.swJoyAction;
    IPT_g_hNextParameter++;
    ulActionNumberY = IPT_g_hNextParameter->u_ElementUnion.swJoyAction;
    IPT_g_hNextParameter++;
    lMinValue = IPT_g_hNextParameter->u_ElementUnion.swJoyValueMin;
    IPT_g_hNextParameter++;
    lMaxValue = IPT_g_hNextParameter->u_ElementUnion.swJoyValueMax;

    if (IPT_g_hInputStructure.a_stDevice[IPT_E_Pad00DeviceEvent+ulJoyNumber].ucValideAndActiveDevice == IPT_C_ActivateDevice)
    {
        switch (ulActionNumberX)
        {
            case IPT_E_JoyXValue:
                xAxisA = FUN_005864a0(hDev, 0);
                break;
            case IPT_E_JoyYValue:
                xAxisA = FUN_005864a0(hDev, 1);
                break;
            case IPT_E_JoyZValue:
                xAxisA = (DAT_005c67c8 != -1) ? FUN_005864a0(hDev, DAT_005c67c8) : 0.0f;
                break;
            case IPT_E_JoyRValue:
                xAxisA = FUN_005864a0(hDev, 3);
                break;
            case IPT_E_JoyUValue:
                xAxisA = FUN_005864a0(hDev, 4);
                break;
            case IPT_E_JoyVValue:
                xAxisA = (DAT_005c67cc != -1) ? FUN_005864a0(hDev, DAT_005c67cc) : 0.0f;
                break;
            case IPT_E_JoyS0Value:
                xAxisA = FUN_005864a0(hDev, 6);
                break;
            case IPT_E_JoyS1Value:
                xAxisA = FUN_005864a0(hDev, 7);
                break;
        }
        switch (ulActionNumberY)
        {
            case IPT_E_JoyXValue:
                xAxisB = FUN_005864a0(hDev, 0);
                break;
            case IPT_E_JoyYValue:
                xAxisB = FUN_005864a0(hDev, 1);
                break;
            case IPT_E_JoyZValue:
                xAxisB = (DAT_005c67c8 != -1) ? FUN_005864a0(hDev, DAT_005c67c8) : 0.0f;
                break;
            case IPT_E_JoyRValue:
                xAxisB = FUN_005864a0(hDev, 3);
                break;
            case IPT_E_JoyUValue:
                xAxisB = FUN_005864a0(hDev, 4);
                break;
            case IPT_E_JoyVValue:
                xAxisB = (DAT_005c67cc != -1) ? FUN_005864a0(hDev, DAT_005c67cc) : 0.0f;
                break;
            case IPT_E_JoyS0Value:
                xAxisB = FUN_005864a0(hDev, 6);
                break;
            case IPT_E_JoyS1Value:
                xAxisB = FUN_005864a0(hDev, 7);
                break;
        }

        dNorm = sqrt(xAxisA * xAxisA + xAxisB * xAxisB) * 100.0;
        lNorm = (long)dNorm;
        ucReturn = (lNorm >= lMinValue && lNorm <= lMaxValue) ? IPT_C_TRUE : IPT_C_FALSE;
        if (ucReturn == IPT_C_TRUE)
            g_h_ActualEntryInput->xAnalogicValue = (float)dNorm;
    }

    IPT_g_hNextParameter++;
    return ucReturn;
}

unsigned char __cdecl IPT_fn_bIsKeyWordValid_JoystickCorrectedNormValue(struct IPT_tdstKeyWordElement_ *_hKeyWordElement)
{
    unsigned char   ucReturn = IPT_C_FALSE;
    unsigned long   ulJoyNumber;
    unsigned long   ulActionNumberX;
    unsigned long   ulActionNumberY;
    long            lMinValue, lMaxValue;
    MTH_tdxReal     xAxisA = 0.0f;
    MTH_tdxReal     xAxisB = 0.0f;
    double          dAngle;
    MTH_tdxReal     xNorm;
    MTH_tdxReal     xAngle;
    long            lIndex;
    MTH_tdxReal     xValue;
    long            lValue;
    struct stDevice *hDev;

    IPT_g_hNextParameter = _hKeyWordElement + 1;
    ulJoyNumber = IPT_g_hNextParameter->u_ElementUnion.swJoyNumber;
    IPT_g_hNextParameter++;
    hDev = IPT_g_hInputStructure.a_stDevice[IPT_E_Pad00DeviceEvent+ulJoyNumber].hDeviceHandle;
    ulActionNumberX = IPT_g_hNextParameter->u_ElementUnion.swJoyAction;
    IPT_g_hNextParameter++;
    ulActionNumberY = IPT_g_hNextParameter->u_ElementUnion.swJoyAction;
    IPT_g_hNextParameter++;
    lMinValue = IPT_g_hNextParameter->u_ElementUnion.swJoyValueMin;
    IPT_g_hNextParameter++;
    lMaxValue = IPT_g_hNextParameter->u_ElementUnion.swJoyValueMax;

    if (IPT_g_hInputStructure.a_stDevice[IPT_E_Pad00DeviceEvent+ulJoyNumber].ucValideAndActiveDevice == IPT_C_ActivateDevice)
    {
        switch (ulActionNumberX)
        {
            case IPT_E_JoyXValue:
                xAxisA = FUN_005864a0(hDev, 0);
                break;
            case IPT_E_JoyYValue:
                xAxisA = FUN_005864a0(hDev, 1);
                break;
            case IPT_E_JoyZValue:
                xAxisA = (DAT_005c67c8 != -1) ? FUN_005864a0(hDev, DAT_005c67c8) : 0.0f;
                break;
            case IPT_E_JoyRValue:
                xAxisA = FUN_005864a0(hDev, 3);
                break;
            case IPT_E_JoyUValue:
                xAxisA = FUN_005864a0(hDev, 4);
                break;
            case IPT_E_JoyVValue:
                xAxisA = (DAT_005c67cc != -1) ? FUN_005864a0(hDev, DAT_005c67cc) : 0.0f;
                break;
            case IPT_E_JoyS0Value:
                xAxisA = FUN_005864a0(hDev, 6);
                break;
            case IPT_E_JoyS1Value:
                xAxisA = FUN_005864a0(hDev, 7);
                break;
        }
        switch (ulActionNumberY)
        {
            case IPT_E_JoyXValue:
                xAxisB = FUN_005864a0(hDev, 0);
                break;
            case IPT_E_JoyYValue:
                xAxisB = FUN_005864a0(hDev, 1);
                break;
            case IPT_E_JoyZValue:
                xAxisB = (DAT_005c67c8 != -1) ? FUN_005864a0(hDev, DAT_005c67c8) : 0.0f;
                break;
            case IPT_E_JoyRValue:
                xAxisB = FUN_005864a0(hDev, 3);
                break;
            case IPT_E_JoyUValue:
                xAxisB = FUN_005864a0(hDev, 4);
                break;
            case IPT_E_JoyVValue:
                xAxisB = (DAT_005c67cc != -1) ? FUN_005864a0(hDev, DAT_005c67cc) : 0.0f;
                break;
            case IPT_E_JoyS0Value:
                xAxisB = FUN_005864a0(hDev, 6);
                break;
            case IPT_E_JoyS1Value:
                xAxisB = FUN_005864a0(hDev, 7);
                break;
        }


        dAngle = atan2(fabs(xAxisB), fabs(xAxisA));
        xNorm = sqrt(xAxisA * xAxisA + xAxisB * xAxisB) * 100.0;

        xAngle = 7.853981633974482E-1 - fabs(dAngle - 7.853981633974482E-1);
        lIndex = (long)(xAngle * -MTH_C_180ByPi);
        xValue = xNorm / IPT_g_fNormCorrectionTable[-lIndex];

        xValue = min(100.0f, max(MTH_C_ZERO, xValue));

        lValue = (long)xValue;
        ucReturn = (lValue >= lMinValue && lValue <= lMaxValue) ? IPT_C_TRUE : IPT_C_FALSE;
        if (ucReturn == IPT_C_TRUE)
            g_h_ActualEntryInput->xAnalogicValue = xValue;
    }

    IPT_g_hNextParameter++;
    return ucReturn;
}

unsigned char __cdecl IPT_fn_bIsKeyWordValid_JoystickJustPressed(struct IPT_tdstKeyWordElement_ *_hKeyWordElement)
{
    unsigned char  ucReturn = IPT_C_FALSE;
    unsigned long  ulJoyNumber;
    struct stDevice *hDev;

    IPT_g_hNextParameter = _hKeyWordElement + 1;
    ulJoyNumber = IPT_g_hNextParameter->u_ElementUnion.swJoyNumber;
    hDev = IPT_g_hInputStructure.a_stDevice[IPT_E_Pad00DeviceEvent+ulJoyNumber].hDeviceHandle;
    IPT_g_hNextParameter++;
    if (IPT_g_hInputStructure.a_stDevice[IPT_E_Pad00DeviceEvent+ulJoyNumber].ucValideAndActiveDevice == IPT_C_ActivateDevice)
    {
        if (IPT_PC_M_bIsJoyButtonAction())
            ucReturn = (IPT_PC_M_bJoyButtonOn(IPT_PC_M_ulPadButtons((struct INO_PC_tdstJoyState_ *)hDev->m_p_stState))
                        && IPT_PC_M_bJoyButtonOff(IPT_PC_pfnPadReadButtons(hDev, 1)))
                       ? IPT_C_TRUE : IPT_C_FALSE;
    }
    IPT_g_hNextParameter++;
    return (ucReturn);
}

unsigned char __cdecl IPT_fn_bIsKeyWordValid_JoystickJustReleased(struct IPT_tdstKeyWordElement_ *_hKeyWordElement)
{
    unsigned char  ucReturn = IPT_C_FALSE;
    unsigned long  ulJoyNumber;
    struct stDevice *hDev;

    IPT_g_hNextParameter = _hKeyWordElement + 1;
    ulJoyNumber = IPT_g_hNextParameter->u_ElementUnion.swJoyNumber;
    hDev = IPT_g_hInputStructure.a_stDevice[IPT_E_Pad00DeviceEvent+ulJoyNumber].hDeviceHandle;
    IPT_g_hNextParameter++;
    if (IPT_g_hInputStructure.a_stDevice[IPT_E_Pad00DeviceEvent+ulJoyNumber].ucValideAndActiveDevice == IPT_C_ActivateDevice)
    {
        if (IPT_PC_M_bIsJoyButtonAction())
            ucReturn = (IPT_PC_M_bJoyButtonOff(IPT_PC_M_ulPadButtons((struct INO_PC_tdstJoyState_ *)hDev->m_p_stState))
                        && IPT_PC_M_bJoyButtonOn(IPT_PC_pfnPadReadButtons(hDev, 1)))
                       ? IPT_C_TRUE : IPT_C_FALSE;
    }
    IPT_g_hNextParameter++;
    return (ucReturn);
}

unsigned char __cdecl IPT_fn_bIsKeyWordValid_JoystickPressed(struct IPT_tdstKeyWordElement_ *_hKeyWordElement)
{
    unsigned char  ucReturn = IPT_C_FALSE;
    unsigned long  ulJoyNumber;
    struct stDevice *hDev;

    IPT_g_hNextParameter = _hKeyWordElement + 1;
    ulJoyNumber = IPT_g_hNextParameter->u_ElementUnion.swJoyNumber;
    hDev = IPT_g_hInputStructure.a_stDevice[IPT_E_Pad00DeviceEvent+ulJoyNumber].hDeviceHandle;
    IPT_g_hNextParameter++;
    if (IPT_g_hInputStructure.a_stDevice[IPT_E_Pad00DeviceEvent+ulJoyNumber].ucValideAndActiveDevice == IPT_C_ActivateDevice)
    {
        if (IPT_PC_M_bIsJoyButtonAction())
            ucReturn = (IPT_PC_M_bJoyButtonOn(IPT_PC_M_ulPadButtons((struct INO_PC_tdstJoyState_ *)hDev->m_p_stState))
                        && IPT_PC_M_bPadCounterInRange(ulJoyNumber))
                       ? IPT_C_TRUE : IPT_C_FALSE;
    }
    IPT_g_hNextParameter++;
    return (ucReturn);
}

unsigned char __cdecl IPT_fn_bIsKeyWordValid_JoystickReleased(struct IPT_tdstKeyWordElement_ *_hKeyWordElement)
{
    unsigned char  ucReturn = IPT_C_FALSE;
    unsigned long  ulJoyNumber;
    struct stDevice *hDev;

    IPT_g_hNextParameter = _hKeyWordElement + 1;
    ulJoyNumber = IPT_g_hNextParameter->u_ElementUnion.swJoyNumber;
    hDev = IPT_g_hInputStructure.a_stDevice[IPT_E_Pad00DeviceEvent+ulJoyNumber].hDeviceHandle;
    IPT_g_hNextParameter++;
    if (IPT_g_hInputStructure.a_stDevice[IPT_E_Pad00DeviceEvent+ulJoyNumber].ucValideAndActiveDevice == IPT_C_ActivateDevice)
    {
        if (IPT_PC_M_bIsJoyButtonAction())
            ucReturn = (IPT_PC_M_bJoyButtonOff(IPT_PC_M_ulPadButtons((struct INO_PC_tdstJoyState_ *)hDev->m_p_stState))
                        && IPT_PC_M_bPadCounterInRange(ulJoyNumber))
                       ? IPT_C_TRUE : IPT_C_FALSE;
    }
    IPT_g_hNextParameter++;
    return (ucReturn);
}

unsigned char __cdecl IPT_fn_bIsKeyWordValid_JoystickOrPadJustPressed(struct IPT_tdstKeyWordElement_ *_hKeyWordElement)
{
    unsigned char  ucReturn = IPT_C_FALSE;
    unsigned long  ulPadNumber;
    struct stDevice *hDev;
    struct INO_PC_tdstJoyState_ *pState;
    unsigned short uwDirs;

    IPT_g_hNextParameter = _hKeyWordElement + 1;
    ulPadNumber = IPT_g_hNextParameter->u_ElementUnion.swPadNumber;
    hDev = IPT_g_hInputStructure.a_stDevice[IPT_E_Pad00DeviceEvent+ulPadNumber].hDeviceHandle;
    IPT_g_hNextParameter++;
    if (IPT_M_JoyOrPadActive(ulPadNumber))
    {
        pState = (struct INO_PC_tdstJoyState_ *)hDev->m_p_stState;
        uwDirs = ~IPT_PC_pfnPadReadDirs(hDev, 1) & IPT_PC_M_uwPadDirs(pState);
        switch (IPT_PC_M_swAction())
        {
            case IPT_E_PadUp:    ucReturn = (uwDirs >> 2) & 1; break;
            case IPT_E_PadDown:  ucReturn = (uwDirs >> 3) & 1; break;
            case IPT_E_PadLeft:  ucReturn = uwDirs & 1; break;
            case IPT_E_PadRight: ucReturn = (uwDirs >> 1) & 1; break;
            default:
                if (IPT_PC_M_bIsButtonAction())
                    ucReturn = (IPT_PC_M_bButtonOn(IPT_PC_M_ulPadButtons(pState))
                                && IPT_PC_M_bButtonOff(IPT_PC_pfnPadReadButtons(hDev, 1)))
                               ? IPT_C_TRUE : IPT_C_FALSE;
        }
    }
    IPT_g_hNextParameter++;
    return (ucReturn);
}

unsigned char __cdecl IPT_fn_bIsKeyWordValid_JoystickOrPadJustReleased(struct IPT_tdstKeyWordElement_ *_hKeyWordElement)
{
    unsigned char  ucReturn = IPT_C_FALSE;
    unsigned long  ulPadNumber;
    struct stDevice *hDev;
    struct INO_PC_tdstJoyState_ *pState;
    unsigned short uwDirs;

    IPT_g_hNextParameter = _hKeyWordElement + 1;
    ulPadNumber = IPT_g_hNextParameter->u_ElementUnion.swPadNumber;
    hDev = IPT_g_hInputStructure.a_stDevice[IPT_E_Pad00DeviceEvent+ulPadNumber].hDeviceHandle;
    IPT_g_hNextParameter++;
    if (  IPT_g_hInputStructure.a_stDevice[IPT_E_Pad00DeviceEvent+ulPadNumber].ucValideAndActiveDevice==IPT_C_ActivateDevice
        ||IPT_g_hInputStructure.a_stDevice[IPT_E_Pad00DeviceEvent+ulPadNumber].ucValideAndActiveDevice==IPT_C_ActivateDevice)
    {
        pState = (struct INO_PC_tdstJoyState_ *)hDev->m_p_stState;
        uwDirs = IPT_PC_pfnPadReadDirs(hDev, 1) & ~IPT_PC_M_uwPadDirs(pState);
        switch (IPT_g_hNextParameter->u_ElementUnion.swPadAction)
        {
            case IPT_E_PadUp:    ucReturn = (uwDirs >> 2) & 1; break;
            case IPT_E_PadDown:  ucReturn = (uwDirs >> 3) & 1; break;
            case IPT_E_PadLeft:  ucReturn = uwDirs & 1; break;
            case IPT_E_PadRight: ucReturn = (uwDirs >> 1) & 1; break;
            default:
                if (IPT_PC_M_bIsButtonAction())
                    ucReturn = (IPT_PC_M_bButtonOff(IPT_PC_M_ulPadButtons(pState))
                                && IPT_PC_M_bButtonOn(IPT_PC_pfnPadReadButtons(hDev, 1)))
                               ? IPT_C_TRUE : IPT_C_FALSE;
        }
    }
    IPT_g_hNextParameter++;
    return (ucReturn);
}

unsigned char __cdecl IPT_fn_bIsKeyWordValid_JoystickOrPadPressed(struct IPT_tdstKeyWordElement_ *_hKeyWordElement)
{
    unsigned char  ucReturn = IPT_C_FALSE;
    unsigned long  ulPadNumber;
    struct stDevice *hDev;

    IPT_g_hNextParameter = _hKeyWordElement + 1;
    ulPadNumber = IPT_g_hNextParameter->u_ElementUnion.swPadNumber;
    hDev = IPT_g_hInputStructure.a_stDevice[IPT_E_Pad00DeviceEvent+ulPadNumber].hDeviceHandle;
    IPT_g_hNextParameter++;
    if (IPT_M_JoyOrPadActive(ulPadNumber))
    {
        switch (IPT_PC_M_swAction())
        {
            case IPT_E_PadUp:
                ucReturn = ((IPT_PC_M_uwDevDirs(hDev) & 4) && IPT_PC_M_bPadCounterInRange(ulPadNumber)) ? IPT_C_TRUE : IPT_C_FALSE;
                break;
            case IPT_E_PadDown:
                ucReturn = ((IPT_PC_M_uwDevDirs(hDev) & 8) && IPT_PC_M_bPadCounterInRange(ulPadNumber)) ? IPT_C_TRUE : IPT_C_FALSE;
                break;
            case IPT_E_PadLeft:
                ucReturn = ((IPT_PC_M_uwDevDirs(hDev) & 1) && IPT_PC_M_bPadCounterInRange(ulPadNumber)) ? IPT_C_TRUE : IPT_C_FALSE;
                break;
            case IPT_E_PadRight:
                ucReturn = ((IPT_PC_M_uwDevDirs(hDev) & 2) && IPT_PC_M_bPadCounterInRange(ulPadNumber)) ? IPT_C_TRUE : IPT_C_FALSE;
                break;
            default:
                if (IPT_PC_M_bIsButtonAction())
                    ucReturn = (IPT_PC_M_bButtonOn(IPT_PC_M_ulDevButtons(hDev))
                                && IPT_PC_M_bPadCounterInRange(ulPadNumber))
                               ? IPT_C_TRUE : IPT_C_FALSE;
        }
    }
    IPT_g_hNextParameter++;
    return (ucReturn);
}

unsigned char __cdecl IPT_fn_bIsKeyWordValid_JoystickOrPadReleased(struct IPT_tdstKeyWordElement_ *_hKeyWordElement)
{
    unsigned char  ucReturn = IPT_C_FALSE;
    unsigned long  ulPadNumber;
    struct stDevice *hDev;

    IPT_g_hNextParameter = _hKeyWordElement + 1;
    ulPadNumber = IPT_g_hNextParameter->u_ElementUnion.swPadNumber;
    hDev = IPT_g_hInputStructure.a_stDevice[IPT_E_Pad00DeviceEvent+ulPadNumber].hDeviceHandle;
    IPT_g_hNextParameter++;
    if (IPT_M_JoyOrPadActive(ulPadNumber))
    {
        switch (IPT_PC_M_swAction())
        {
            case IPT_E_PadUp:
                ucReturn = (!(IPT_PC_M_uwDevDirs(hDev) & 4) && IPT_PC_M_bPadCounterInRange(ulPadNumber)) ? IPT_C_TRUE : IPT_C_FALSE;
                break;
            case IPT_E_PadDown:
                ucReturn = (!(IPT_PC_M_uwDevDirs(hDev) & 8) && IPT_PC_M_bPadCounterInRange(ulPadNumber)) ? IPT_C_TRUE : IPT_C_FALSE;
                break;
            case IPT_E_PadLeft:
                ucReturn = (!(IPT_PC_M_uwDevDirs(hDev) & 1) && IPT_PC_M_bPadCounterInRange(ulPadNumber)) ? IPT_C_TRUE : IPT_C_FALSE;
                break;
            case IPT_E_PadRight:
                ucReturn = (!(IPT_PC_M_uwDevDirs(hDev) & 2) && IPT_PC_M_bPadCounterInRange(ulPadNumber)) ? IPT_C_TRUE : IPT_C_FALSE;
                break;
            default:
                if (IPT_PC_M_bIsButtonAction())
                    ucReturn = (IPT_PC_M_bButtonOff(IPT_PC_M_ulDevButtons(hDev))
                                && IPT_PC_M_bPadCounterInRange(ulPadNumber))
                               ? IPT_C_TRUE : IPT_C_FALSE;
        }
    }
    IPT_g_hNextParameter++;
    return (ucReturn);
}

unsigned char __cdecl IPT_fn_bIsKeyWordValid_ActionJustValidated(struct IPT_tdstKeyWordElement_ *_hKeyWordElement)
{
    unsigned char ucReturn;

    IPT_g_hNextParameter = _hKeyWordElement + 1;
    ucReturn = (IPT_fn_bIsJustValidated(
                    IPT_g_hNextParameter->u_ElementUnion.hEntryElement)
                == IPT_C_TRUE) ? IPT_C_TRUE : IPT_C_FALSE;
    IPT_g_hNextParameter++;

    return (ucReturn);
}

unsigned char __cdecl IPT_fn_bIsKeyWordValid_ActionValidated(struct IPT_tdstKeyWordElement_ *_hKeyWordElement)
{
    unsigned char ucReturn;

    IPT_g_hNextParameter = _hKeyWordElement + 1;
    ucReturn = (IPT_fn_bIsValidated(
                    IPT_g_hNextParameter->u_ElementUnion.hEntryElement)
                == IPT_C_TRUE) ? IPT_C_TRUE : IPT_C_FALSE;
    IPT_g_hNextParameter++;

    return (ucReturn);
}

unsigned char __cdecl IPT_fn_bIsKeyWordValid_ActionJustInvalidated(struct IPT_tdstKeyWordElement_ *_hKeyWordElement)
{
    unsigned char ucReturn;

    IPT_g_hNextParameter = _hKeyWordElement + 1;
    ucReturn = (IPT_fn_bIsJustInvalidated(
                    IPT_g_hNextParameter->u_ElementUnion.hEntryElement)
                == IPT_C_TRUE) ? IPT_C_TRUE : IPT_C_FALSE;
    IPT_g_hNextParameter++;

    return (ucReturn);
}

unsigned char __cdecl IPT_fn_bIsKeyWordValid_ActionInvalidated(struct IPT_tdstKeyWordElement_ *_hKeyWordElement)
{
    unsigned char ucReturn;

    IPT_g_hNextParameter = _hKeyWordElement + 1;
    ucReturn = (IPT_fn_bIsInvalidated(
                    IPT_g_hNextParameter->u_ElementUnion.hEntryElement)
                == IPT_C_TRUE) ? IPT_C_TRUE : IPT_C_FALSE;
    IPT_g_hNextParameter++;

    return (ucReturn);
}

unsigned char __cdecl IPT_fn_bIsKeyWordValid_Sequence(struct IPT_tdstKeyWordElement_ *_hKeyWordElement)
{
    unsigned char ucReturn = IPT_C_TRUE;
    unsigned long i;

    IPT_g_ulSequenceAnalyseNumber = 0;
    IPT_g_hNextParameter = _hKeyWordElement + 2;
    for (i = 0; ucReturn && i < _hKeyWordElement[1].u_ElementUnion.ulNumberOfSequence; i++)
        ucReturn = (unsigned char)(ucReturn &
                   ((IPT_fn_bIsKeyWordValid(IPT_g_hNextParameter) == IPT_C_TRUE) ? IPT_C_TRUE : IPT_C_FALSE));

    return (ucReturn);
}

unsigned char __cdecl IPT_fn_bIsKeyWordValid_SequenceKey(struct IPT_tdstKeyWordElement_ *_hKeyWordElement)
{
    unsigned char ucReturn = IPT_C_FALSE;

    IPT_g_hNextParameter = _hKeyWordElement + 1;

    ucReturn = (
                  (IPT_g_hInputStructure.hEventHistoric[IPT_g_ulSequenceAnalyseNumber].bf6DeviceType == IPT_E_KeyboardDeviceEvent)
                && (IPT_g_hInputStructure.hEventHistoric[IPT_g_ulSequenceAnalyseNumber].bf2State == IPT_E_Stopped)
                && (IPT_g_hInputStructure.hEventHistoric[IPT_g_ulSequenceAnalyseNumber].swDeviceValue == IPT_g_hNextParameter->u_ElementUnion.swKey)
                && (IPT_g_hInputStructure.hEventHistoric[IPT_g_ulSequenceAnalyseNumber].ucCounter >= IPT_g_hNextParameter->ucMinCounterInput)
                && (IPT_g_hInputStructure.hEventHistoric[IPT_g_ulSequenceAnalyseNumber].ucCounter <= IPT_g_hNextParameter->ucMaxCounterInput)
               ) ? IPT_C_TRUE : IPT_C_FALSE;

    IPT_g_hNextParameter++;
    IPT_g_ulSequenceAnalyseNumber++;

    return (ucReturn);
}

unsigned char __cdecl IPT_fn_bIsKeyWordValid_SequenceKeyEnd(struct IPT_tdstKeyWordElement_ *_hKeyWordElement)
{
    unsigned char ucReturn = IPT_C_FALSE;

    IPT_g_hNextParameter = _hKeyWordElement + 1;

    ucReturn = (
                  (IPT_g_hInputStructure.hEventHistoric[IPT_g_ulSequenceAnalyseNumber].bf6DeviceType == IPT_E_KeyboardDeviceEvent)
                && (IPT_g_hInputStructure.hEventHistoric[IPT_g_ulSequenceAnalyseNumber].bf2State == IPT_E_Stopping)
                && (IPT_g_hInputStructure.hEventHistoric[IPT_g_ulSequenceAnalyseNumber].swDeviceValue == IPT_g_hNextParameter->u_ElementUnion.swKey)
                && (IPT_g_hInputStructure.hEventHistoric[IPT_g_ulSequenceAnalyseNumber].ucCounter >= IPT_g_hNextParameter->ucMinCounterInput)
                && (IPT_g_hInputStructure.hEventHistoric[IPT_g_ulSequenceAnalyseNumber].ucCounter <= IPT_g_hNextParameter->ucMaxCounterInput)
               ) ? IPT_C_TRUE : IPT_C_FALSE;

    IPT_g_hNextParameter++;
    IPT_g_ulSequenceAnalyseNumber++;

    return (ucReturn);
}

unsigned char __cdecl IPT_fn_bIsKeyWordValid_SequencePad(struct IPT_tdstKeyWordElement_ *_hKeyWordElement)
{
    unsigned char ucReturn = IPT_C_FALSE;
    unsigned long ulPadNumber;

    IPT_g_hNextParameter = _hKeyWordElement + 1;
    ulPadNumber = IPT_g_hNextParameter->u_ElementUnion.swPadNumber;
    IPT_g_hNextParameter++;

    ucReturn = (
                  (IPT_g_hInputStructure.hEventHistoric[IPT_g_ulSequenceAnalyseNumber].bf6DeviceType == ulPadNumber + IPT_E_Pad00DeviceEvent)
                && (IPT_g_hInputStructure.hEventHistoric[IPT_g_ulSequenceAnalyseNumber].bf2State == IPT_E_Stopped)
                && (IPT_g_hInputStructure.hEventHistoric[IPT_g_ulSequenceAnalyseNumber].swDeviceValue == IPT_g_hNextParameter->u_ElementUnion.swPadAction)
                && (IPT_g_hInputStructure.hEventHistoric[IPT_g_ulSequenceAnalyseNumber].ucCounter >= IPT_g_hNextParameter->ucMinCounterInput)
                && (IPT_g_hInputStructure.hEventHistoric[IPT_g_ulSequenceAnalyseNumber].ucCounter <= IPT_g_hNextParameter->ucMaxCounterInput)
               ) ? IPT_C_TRUE : IPT_C_FALSE;

    IPT_g_hNextParameter++;
    IPT_g_ulSequenceAnalyseNumber++;

    return (ucReturn);
}

unsigned char __cdecl IPT_fn_bIsKeyWordValid_SequencePadEnd(struct IPT_tdstKeyWordElement_ *_hKeyWordElement)
{
    unsigned char ucReturn = IPT_C_FALSE;
    unsigned long ulPadNumber;

    IPT_g_hNextParameter = _hKeyWordElement + 1;
    ulPadNumber = IPT_g_hNextParameter->u_ElementUnion.swPadNumber;
    IPT_g_hNextParameter++;

    ucReturn = (
                  (IPT_g_hInputStructure.hEventHistoric[IPT_g_ulSequenceAnalyseNumber].bf6DeviceType == ulPadNumber + IPT_E_Pad00DeviceEvent)
                && (IPT_g_hInputStructure.hEventHistoric[IPT_g_ulSequenceAnalyseNumber].bf2State == IPT_E_Stopping)
                && (IPT_g_hInputStructure.hEventHistoric[IPT_g_ulSequenceAnalyseNumber].swDeviceValue == IPT_g_hNextParameter->u_ElementUnion.swPadAction)
                && (IPT_g_hInputStructure.hEventHistoric[IPT_g_ulSequenceAnalyseNumber].ucCounter >= IPT_g_hNextParameter->ucMinCounterInput)
                && (IPT_g_hInputStructure.hEventHistoric[IPT_g_ulSequenceAnalyseNumber].ucCounter <= IPT_g_hNextParameter->ucMaxCounterInput)
               ) ? IPT_C_TRUE : IPT_C_FALSE;

    IPT_g_hNextParameter++;
    IPT_g_ulSequenceAnalyseNumber++;

    return (ucReturn);
}

unsigned char __cdecl IPT_fn_bIsKeyWordValid_MouseAxeValue(struct IPT_tdstKeyWordElement_ *_hKeyWordElement)
{
    unsigned char ucReturn;
    struct stDevice *hDevice;
    long lAxis, lMinValue, lMaxValue;
    float dfPosition = MTH_C_ZERO, dfTest;
    long lTest;
    struct INO_PC_tdstMouseState_ *p_stMouse;

    if (IPT_PC_g_bMouseEnabled == 0)
    {
        IPT_g_hNextParameter = _hKeyWordElement + 4;
        return IPT_C_FALSE;
    }

    hDevice = IPT_g_hInputStructure.a_stDevice[IPT_E_MouseDeviceEvent].hDeviceHandle;

    IPT_g_hNextParameter = _hKeyWordElement + 1;
    lAxis = IPT_g_hNextParameter->u_ElementUnion.swJoyAction;

    IPT_g_hNextParameter++;
    lMinValue = IPT_g_hNextParameter->u_ElementUnion.swJoyValueMin;

    IPT_g_hNextParameter++;
    lMaxValue = IPT_g_hNextParameter->u_ElementUnion.swJoyValueMax;

    if (IPT_g_hInputStructure.a_stDevice[IPT_E_MouseDeviceEvent].ucValideAndActiveDevice == IPT_C_ActivateDevice)
    {
        switch (lAxis)
        {
            case 0:
                p_stMouse = (struct INO_PC_tdstMouseState_ *)hDevice->m_p_stState;
                dfPosition = (float)p_stMouse->lRawX * (1.0f / 255.0f);
                break;
            case 1:
                p_stMouse = (struct INO_PC_tdstMouseState_ *)hDevice->m_p_stState;
                dfPosition = (float)p_stMouse->lRawY * (1.0f / 255.0f);
                break;
            case 2:
                p_stMouse = (struct INO_PC_tdstMouseState_ *)hDevice->m_p_stState;
                dfPosition = (float)p_stMouse->lRawZ * (1.0f / 255.0f);
                break;
        }
    }

    lTest = (long)(dfPosition * IPT_KW_xJoyAxisScale);
    ucReturn = (lTest >= lMinValue && lTest <= lMaxValue) ? IPT_C_TRUE : IPT_C_FALSE;

    if (ucReturn == IPT_C_TRUE)
        g_h_ActualEntryInput->xAnalogicValue = dfPosition * 1000.0f;

    IPT_g_hNextParameter++;

    return ucReturn;
}

unsigned char __cdecl IPT_fn_bIsKeyWordValid_MouseAxePosition(struct IPT_tdstKeyWordElement_ *_hKeyWordElement)
{
    unsigned char ucReturn = IPT_C_FALSE;
    struct stDevice *hDevice;
    long lAxis;
    float dfPosition = MTH_C_ZERO;
    struct INO_PC_tdstMouseState_ *p_stMouse;

    if (IPT_PC_g_bMouseEnabled == 0)
    {
        IPT_g_hNextParameter = _hKeyWordElement + 4;
        return IPT_C_FALSE;
    }

    hDevice = IPT_g_hInputStructure.a_stDevice[IPT_E_MouseDeviceEvent].hDeviceHandle;

    IPT_g_hNextParameter = _hKeyWordElement + 1;
    lAxis = IPT_g_hNextParameter->u_ElementUnion.swJoyAction;

    IPT_g_hNextParameter++;
    IPT_g_hNextParameter++;

    if (IPT_g_hInputStructure.a_stDevice[IPT_E_MouseDeviceEvent].ucValideAndActiveDevice == IPT_C_ActivateDevice)
    {
        switch (lAxis)
        {
            case 0:
                p_stMouse = (struct INO_PC_tdstMouseState_ *)hDevice->m_p_stState;
                dfPosition = p_stMouse->fPosX;
                if ((float)p_stMouse->lRawX * (1.0f / 255.0f) != MTH_C_ZERO)
                    ucReturn = IPT_C_TRUE;
                break;
            case 1:
                p_stMouse = (struct INO_PC_tdstMouseState_ *)hDevice->m_p_stState;
                dfPosition = p_stMouse->fPosY;
                if ((float)p_stMouse->lRawY * (1.0f / 255.0f) != MTH_C_ZERO)
                    ucReturn = IPT_C_TRUE;
                break;
        }
    }

    g_h_ActualEntryInput->xAnalogicValue = dfPosition * IPT_KW_xJoyAxisScale;

    IPT_g_hNextParameter++;

    return ucReturn;
}

unsigned char __cdecl IPT_fn_bIsKeyWordValid_MouseJustPressed(struct IPT_tdstKeyWordElement_ *_hKeyWordElement)
{
    if (IPT_PC_g_bMouseEnabled == 0)
        IPT_g_hNextParameter = _hKeyWordElement + 2;
    return IPT_C_FALSE;
}

unsigned char __cdecl IPT_fn_bIsKeyWordValid_MouseJustReleased(struct IPT_tdstKeyWordElement_ *_hKeyWordElement)
{
    long            bReturn = IPT_C_FALSE;
    struct stDevice *hDev;
    unsigned short  uwAction;

    if (IPT_PC_g_bMouseEnabled == 0)
    {
        IPT_g_hNextParameter = _hKeyWordElement + 2;
        return IPT_C_FALSE;
    }
    hDev = IPT_g_hInputStructure.a_stDevice[IPT_E_MouseDeviceEvent].hDeviceHandle;
    IPT_g_hNextParameter = _hKeyWordElement + 1;
    if (IPT_g_hInputStructure.a_stDevice[IPT_E_MouseDeviceEvent].ucValideAndActiveDevice == IPT_C_ActivateDevice)
    {
        uwAction = IPT_g_hNextParameter->u_ElementUnion.swPadAction;
        switch (uwAction)
        {
            case 3: bReturn = IPT_PC_M_bMouseJustReleased(hDev, 1); break;
            case 4: bReturn = IPT_PC_M_bMouseJustReleased(hDev, 2); break;
            case 5: case 6: bReturn = IPT_C_FALSE; break;
            case 7: bReturn = IPT_PC_M_bMouseJustReleased(hDev, 1) || IPT_PC_M_bMouseJustReleased(hDev, 2); break;
            case 8: bReturn = IPT_PC_M_bMouseJustReleased(hDev, 1) && IPT_PC_M_bMouseJustReleased(hDev, 2); break;
        }
        bReturn = bReturn && IPT_PC_M_bMouseCounterInRange(uwAction);
    }
    IPT_g_hNextParameter++;
    return (unsigned char)(bReturn != 0);
}

unsigned char __cdecl IPT_fn_bIsKeyWordValid_MousePressed(struct IPT_tdstKeyWordElement_ *_hKeyWordElement)
{
    long            bReturn = IPT_C_FALSE;
    struct stDevice *hDev;
    unsigned short  uwAction;

    if (IPT_PC_g_bMouseEnabled == 0)
    {
        IPT_g_hNextParameter = _hKeyWordElement + 2;
        return IPT_C_FALSE;
    }
    hDev = IPT_g_hInputStructure.a_stDevice[IPT_E_MouseDeviceEvent].hDeviceHandle;
    IPT_g_hNextParameter = _hKeyWordElement + 1;
    if (IPT_g_hInputStructure.a_stDevice[IPT_E_MouseDeviceEvent].ucValideAndActiveDevice == IPT_C_ActivateDevice)
    {
        uwAction = IPT_g_hNextParameter->u_ElementUnion.swPadAction;
        switch (uwAction)
        {
            case 3: bReturn = IPT_PC_M_ulMouseButtons(hDev) & 1; break;
            case 4: bReturn = IPT_PC_M_ulMouseButtons(hDev) & 2; break;
            case 5: bReturn = IPT_C_FALSE; break;
            case 6: bReturn = IPT_PC_M_ulMouseButtons(hDev) & 4; break;
            case 7: bReturn = (IPT_PC_M_ulMouseButtons(hDev) & 1) || (IPT_PC_M_ulMouseButtons(hDev) & 2); break;
            case 8: bReturn = (IPT_PC_M_ulMouseButtons(hDev) & 1) && (IPT_PC_M_ulMouseButtons(hDev) & 2); break;
        }
        bReturn = bReturn && IPT_PC_M_bMouseCounterInRange(uwAction);
    }
    IPT_g_hNextParameter++;
    return (unsigned char)(bReturn == IPT_C_TRUE);
}
