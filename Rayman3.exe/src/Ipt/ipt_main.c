#include <stddef.h>
#include <string.h>
#include "AI.h"
#include "MTH.h"
#include "GAM.h"
#include "HMU.h"
#include "INO.h"
#include "IPT.h"
#include "LDR/Specif/u_memory.h"
#include "cdapfn.h"

CDAPFN_DECLARE_GLOBAL(IPT_fn_vResetInputEntry);

struct anon_0 {
    unsigned char m_ucStatus;
};

struct IPT_tdstDeviceState_ {
    unsigned char aKeyState[0x202];
    short sCurrentRow;
    unsigned short usReserved;
    signed char cLastKeyPressed;
};

struct stDevice {
    unsigned short m_uwType;
    short m_wPort;
    int m_p_stCaps;
    struct IPT_tdstDeviceState_* m_p_stState;
    struct anon_0* m_p_stLastState;
    short (*m_pfnRead)(struct stDevice*);
};

struct IPT_tdstLineCommand_ {
    char szAction[78];
    char szAllParameters[78];
    char szParameters[10][78];
    unsigned char ucNumberOfParameters;
};

struct IPT_tdstLineCommand_ IPT_g_hLineCommand;

extern struct stDevice INO_g_a_stDIDevice[];

void IPT_fn_vDesinitInput(void)
{
    int i;
    INO_fn_vDeleteAllPreCreatedConstantFFBEffectForAllDevices();
    for (i = 0; i < IPT_E_NumberOfDeviceEvent; i++)
        INO_fn_wInvalidateHandle(&IPT_g_hInputStructure.a_stDevice[i].hDeviceHandle);
    INO_fn_vRelease();
}

void FUN_005052e0(struct IPT_tdstPadReadingOutput_* p_stPadReadingOutput)
{
    p_stPadReadingOutput->wHorizontalAxis = 0;
    p_stPadReadingOutput->wVerticalAxis = 0;
    p_stPadReadingOutput->xAnalogForce = 0.0f;
    p_stPadReadingOutput->xRotationAngle = 0.0f;
    p_stPadReadingOutput->xTrueAnalogForce = 0.0f;
    p_stPadReadingOutput->lSector = 0;
}

void CDAPFN0506_X_IPT_fn_vResetInputEntry(void)
{
    CDAPFN_ENDMARK_X(IPT_fn_vResetInputEntry);
}

void IPT_fn_vResetInputEntry(void)
{
    unsigned int i;

    for (i = 0; i < IPT_g_hInputStructure.ulNumberOfEntryElement; i++)
    {
        IPT_g_hInputStructure.d_stEntryElementArray[i].lState = -2;
        IPT_g_hInputStructure.d_stEntryElementArray[i].xAnalogicValue = 0.0f;
    }
    for (i = 0; i < IPT_E_NumberOfDeviceEvent; i++)
        FUN_005052e0(&IPT_g_hInputStructure.a_stDevice[i].stPadReadingOutput);
    CDAPFN_ENDMARK(IPT_fn_vResetInputEntry);
}

void IPT_fn_vEnableInput(unsigned char bEnable)
{
    if (bEnable != IPT_g_bInputEnabled)
    {
        if (!bEnable)
            IPT_fn_vResetInputEntry();
        IPT_g_bInputEnabled = bEnable;
    }
}

unsigned char IPT_fn_bIsEnabled(void)
{
    return IPT_g_bInputEnabled;
}

struct IPT_tdstEntryElement_ *__cdecl IPT_fn_hGetEntryActionHandleForOptions(char *szName)
{
    struct IPT_tdstEntryElement_ *hFound;
    unsigned long         ulI;

    hFound = NULL;
    for (ulI = 0; ulI < IPT_g_hInputStructure.ulNumberOfEntryElement; ulI++)
    {
        if (IPT_g_hInputStructure.d_stEntryElementArray[ulI].p_szEntryName != NULL
            && _stricmp(IPT_g_hInputStructure.d_stEntryElementArray[ulI].p_szEntryName, szName) == 0)
        {
            hFound = &IPT_g_hInputStructure.d_stEntryElementArray[ulI];
        }
    }
    return hFound;
}

unsigned char IPT_fn_bIsAValidEntryActionHandle(struct IPT_tdstEntryElement_* hKeyActionHandle)
{
    unsigned char bReturn = IPT_C_FALSE;
    unsigned long i;

    if (hKeyActionHandle != NULL)
        for (i = 0; i < IPT_g_hInputStructure.ulNumberOfEntryElement; i++)
            if (hKeyActionHandle == &IPT_g_hInputStructure.d_stEntryElementArray[i])
                bReturn = IPT_C_TRUE;
    return bReturn;
}

void IPT_fn_vActivateAllEntryElements(void)
{
    struct IPT_tdstEntryElement_* hEntryElement;
    unsigned int ulI;

    for (ulI = 0, hEntryElement = IPT_g_hInputStructure.d_stEntryElementArray;
         ulI < IPT_g_hInputStructure.ulNumberOfEntryElement;
         ulI++, hEntryElement++)
        IPT_fn_vActivateEntryElement(hEntryElement);
}

void IPT_fn_vActivateEntryElement(struct IPT_tdstEntryElement_* _hEntryElement)
{
    if (_hEntryElement != NULL)
    {
        _hEntryElement->bIsActivate = 1;
        _hEntryElement->lState = -2;
    }
}

void IPT_fn_vDesactivateEntryElement(struct IPT_tdstEntryElement_* _hEntryElement)
{
    if (_hEntryElement != NULL)
    {
        _hEntryElement->bIsActivate = 0;
        _hEntryElement->lState = -2;
    }
}

struct IPT_tdstCommandElement_ *IPT_fn_hGetCommandHandle(char *_szCommandName)
{
    struct IPT_tdstCommandElement_ *hCommand = NULL;
    unsigned long i;

    for (i = 0; i < IPT_g_hInputStructure.ulNumberOfCommandElement; i++)
        if (_stricmp(IPT_g_hInputStructure.d_stCommandElementArray[i].p_szCommandName, _szCommandName) == 0)
            hCommand = &IPT_g_hInputStructure.d_stCommandElementArray[i];
    return hCommand;
}

void IPT_fn_vDesactiveJoystickAndPadControl(void)
{
    unsigned int i;
    for (i = 2; i <= 17; i++) {
        if (IPT_g_hInputStructure.a_stDevice[i].ucValideAndActiveDevice == 2) {
            IPT_g_hInputStructure.a_stDevice[i].ucValideAndActiveDevice = 1;
            INO_fn_wDeactivateDevice(IPT_g_hInputStructure.a_stDevice[i].hDeviceHandle);
        }
    }
}

void IPT_fn_vActiveJoystickControl(void)
{
    unsigned int i;

    for (i = 2; i <= 17; i++) {
        if (IPT_g_hInputStructure.a_stDevice[i].ucValideAndActiveDevice == 1) {
            IPT_g_hInputStructure.a_stDevice[i].ucValideAndActiveDevice = 2;
            INO_fn_wActivateDevice(IPT_g_hInputStructure.a_stDevice[i].hDeviceHandle);
        }
    }
}

struct IPT_tdstEntryElement_* IPT_fn_hSearchElementInOptionWithKeyWord(short _swEntryType, short swPadNumber, short _swKeyValue)
{
    unsigned int i;
    struct IPT_tdstEntryElement_* hEntryElement;
    struct IPT_tdstEntryElement_* hAction = NULL;
    struct IPT_tdstKeyWordElement_* hNextElement;

    for (i = 0; i < IPT_g_hInputStructure.ulNumberOfEntryElement; i++)
    {
        hEntryElement = &IPT_g_hInputStructure.d_stEntryElementArray[i];
        if (hEntryElement->p_szEntryName != NULL)
        {
            if (_swEntryType == IPT_E_KeyWord_KeyPressed)
            {
                hNextElement = &(hEntryElement->d_stKeyWordElementArray)[0];
                if (hNextElement->u_ElementUnion.swKeyWord == IPT_E_KeyWord_KeyPressed)
                {
                    hNextElement = &(hEntryElement->d_stKeyWordElementArray)[1];
                    if (hNextElement->u_ElementUnion.swKey == _swKeyValue)
                        hAction = hEntryElement;
                }
            }
            else if (_swEntryType == IPT_E_KeyWord_JoystickOrPadPressed)
            {
                hNextElement = &(hEntryElement->d_stKeyWordElementArray)[0];
                if (hNextElement->u_ElementUnion.swKeyWord == IPT_E_KeyWord_JoystickOrPadPressed)
                {
                    hNextElement = &(hEntryElement->d_stKeyWordElementArray)[1];
                    if (hNextElement->u_ElementUnion.swPadNumber == swPadNumber)
                    {
                        hNextElement = &(hEntryElement->d_stKeyWordElementArray)[2];
                        if (hNextElement->u_ElementUnion.swKey == _swKeyValue)
                            hAction = hEntryElement;
                    }
                }
            }
        }
    }
    return hAction;
}

unsigned char IPT_fn_bModifyIPTAction(struct IPT_tdstEntryElement_* _hElementToChange, struct IPT_tdstEntryElement_* _hReplacingElement)
{
    int lI;

    for (lI = 0; lI < (int)_hElementToChange->ulNumberOfKeyWordElement; lI++) {
        if (_hElementToChange->d_stKeyWordElementArray[lI].u_ElementUnion.swKeyWord == IPT_E_KeyWord_ActionValidated) {
            _hElementToChange->d_stKeyWordElementArray[lI + 1].u_ElementUnion.hEntryElement = _hReplacingElement;
            return 1;
        }
    }
    return 0;
}

void IPT_fn_vResetIPTValueToDefault(struct IPT_tdstEntryElement_* _hElement)
{
    unsigned long i;

    for (i = 0; i < _hElement->ulNumberOfKeyWordElement; i++)
    {
        *(float *)&_hElement->d_stKeyWordElementArray[i].u_ElementUnion =
            *(float *)&_hElement->d_stKeyWordElementArray[i].u_ElementUnionDefault;
    }
}

char* IPT_fn_szGetStringOf(struct IPT_tdstEntryElement_* _hElement)
{
    struct IPT_tdstKeyWordElement_* hNextElement;

    hNextElement = &(_hElement->d_stKeyWordElementArray)[0];
    if (hNextElement->u_ElementUnion.swKeyWord == IPT_E_KeyWord_KeyPressed)
    {
        hNextElement++;
        if (IPT_g_hInputStructure.ucKeyboardType == 1)
            return IPT_fn_p_szGetNameOfKeyName(hNextElement->u_ElementUnion.swKey, 0);
        return IPT_fn_p_szGetNameOfKeyName(hNextElement->u_ElementUnion.swKey, 1);
    }
    if (hNextElement->u_ElementUnion.swKeyWord == IPT_E_KeyWord_JoystickOrPadPressed)
    {
        hNextElement = &(_hElement->d_stKeyWordElementArray)[2];
        return IPT_fn_p_szGetNameOfKeyName((unsigned short)(hNextElement->u_ElementUnion.swKey | 0x8000), 0);
    }
    return NULL;
}

struct IPT_tdstKeyWordElement_* IPT_fn_hAllocKeyWord(void)
{
    return (struct IPT_tdstKeyWordElement_*)HMU_fn_p_vMalloc(sizeof(struct IPT_tdstKeyWordElement_), 1);
}

unsigned int IPT_fn_ulGetNumberOfKeyAndPadDefine(void)
{
    unsigned int i;

    for (i = 0; IPT_gd_hKeyAndPadDefine[i].uwBasedKey != 0xffff; i++);

    return i;
}

char* IPT_fn_p_szGetNameOfKeyName(unsigned short uwKeyCode, unsigned char ucFrenchOrAmerican)
{
    int i;
    char* szReturn = NULL;

    for (i = 0; IPT_gd_hKeyAndPadDefine[i].uwBasedKey != 0xffff && uwKeyCode != IPT_gd_hKeyAndPadDefine[i].uwBasedKey; i++);

    if (IPT_gd_hKeyAndPadDefine[i].uwBasedKey != 0xffff)
    {
        if (ucFrenchOrAmerican == 0)
            szReturn = IPT_gd_hKeyAndPadDefine[i].p_szFrenchKey;
        else if (ucFrenchOrAmerican == 1)
            szReturn = IPT_gd_hKeyAndPadDefine[i].p_szAmericanKey;
    }

    return szReturn;
}

unsigned char IPT_fn_ucScanForAnASCIIKey(void)
{
    signed char cKey;

    cKey = IPT_g_hInputStructure.a_stDevice[1].hDeviceHandle->m_p_stState->cLastKeyPressed;
    if (cKey == 27 || cKey == 13 || cKey == 8)
        return (unsigned char)cKey;
    if (Strchr(IPT_g_p_szValidKey, cKey) == NULL)
        cKey = 0;
    return (unsigned char)cKey;
}

signed char IPT_fn_cPreCreateConstantFFBEffect(unsigned char ucPadNumber, float xFadeInStartValue, float xFadeInTime, float xConstantValue, float xConstantTime, float xFadeOutStopValue, float xFadeOutTime)
{
    return INO_fn_cPreCreateConstantFFBEffect(IPT_g_hInputStructure.a_stDevice[ucPadNumber + 2].hDeviceHandle, xFadeInStartValue, xFadeInTime, xConstantValue, xConstantTime, xFadeOutStopValue, xFadeOutTime);
}

void IPT_fn_vDeletePreCreatedConstantFFBEffect(unsigned char ucPadNumber, signed char cEffectNumber)
{
    INO_fn_vDeletePreCreatedConstantFFBEffect(IPT_g_hInputStructure.a_stDevice[ucPadNumber + 2].hDeviceHandle, cEffectNumber);
}

void IPT_fn_vDeleteAllPreCreatedConstantFFBEffectForDevice(unsigned char ucPadNumber)
{
    INO_fn_vDeleteAllPreCreatedConstantFFBEffectForDevice(IPT_g_hInputStructure.a_stDevice[ucPadNumber + 2].hDeviceHandle);
}

void IPT_fn_vDeleteAllPreCreatedConstantFFBEffectForAllDevices(void)
{
    INO_fn_vDeleteAllPreCreatedConstantFFBEffectForAllDevices();
}

void IPT_fn_vStartPreCreatedFFBEffect(unsigned int ulCurrentTime, unsigned char ucPadNumber, signed char cEffectNumber)
{
    INO_fn_vStartPreCreatedFFBEffect(ulCurrentTime, IPT_g_hInputStructure.a_stDevice[ucPadNumber + 2].hDeviceHandle, cEffectNumber);
}

void IPT_fn_vStopPreCreatedFFBEffect(unsigned int ulCurrentTime, unsigned char ucPadNumber, signed char cEffectNumber)
{
    INO_fn_vStopPreCreatedFFBEffect(ulCurrentTime, IPT_g_hInputStructure.a_stDevice[ucPadNumber + 2].hDeviceHandle, cEffectNumber);
}

signed char IPT_fn_cCreateAndLaunchConstantFFBEffect(unsigned int ulCurrentTime, unsigned char ucPadNumber, float xFadeInStartValue, float xFadeInTime, float xConstantValue, float xConstantTime, float xFadeOutStopValue, float xFadeOutTime)
{
    return INO_fn_cCreateAndLaunchConstantFFBEffect(ulCurrentTime, IPT_g_hInputStructure.a_stDevice[ucPadNumber + 2].hDeviceHandle, xFadeInStartValue, xFadeInTime, xConstantValue, xConstantTime, xFadeOutStopValue, xFadeOutTime);
}

void IPT_fn_vStopFFBEffect(unsigned int ulCurrentTime, unsigned char ucPadNumber, signed char cEffectNumber)
{
    INO_fn_vStopFFBEffect(ulCurrentTime, IPT_g_hInputStructure.a_stDevice[ucPadNumber + 2].hDeviceHandle, cEffectNumber);
}

void IPT_fn_vStopAllConstantFFBEffectForDevice(unsigned int ulCurrentTime, unsigned char ucPadNumber)
{
    INO_fn_vStopAllFFBEffectForDevice(ulCurrentTime, IPT_g_hInputStructure.a_stDevice[ucPadNumber + 2].hDeviceHandle);
}

void IPT_fn_vStopAllConstantFFBEffectForAllDevices(unsigned int ulCurrentTime)
{
    INO_fn_vStopAllFFBEffectForAllDevice();
}

signed char IPT_fn_cStopFFBEffectWithFade(unsigned int ulCurrentTime, unsigned char ucPadNumber, signed char cEffectNumber, float xFadeOutStopValue, float xFadeOutTime)
{
    return INO_fn_cStopFFBEffectWithFade(ulCurrentTime, IPT_g_hInputStructure.a_stDevice[ucPadNumber + 2].hDeviceHandle, cEffectNumber, xFadeOutStopValue, xFadeOutTime);
}

void IPT_fn_vPauseAllConstantFFBEffectForAllDevices(unsigned int ulCurrentTime)
{
    INO_fn_vPauseAllFFBEffectForAllDevice();
}

void IPT_fn_vResumeAllConstantFFBEffectForAllDevices(unsigned int ulCurrentTime)
{
    INO_fn_vResumeAllFFBEffectForAllDevice();
}

void IPT_fn_vForceFeedBackRunTime(unsigned int ulCurrentTime)
{
    unsigned int i;
    if (ulCurrentTime != 0) {
        for (i = 1; i < IPT_E_NumberOfDeviceEvent; i++)
            INO_fn_vForceFeedBackRunTime(ulCurrentTime, IPT_g_hInputStructure.a_stDevice[i].hDeviceHandle);
    }
}
