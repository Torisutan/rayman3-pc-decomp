#include <stddef.h>
#include "AI.h"
#include "ERM.h"
#include "INO/Specif/dinput.h"
#include "IPT.h"
#include "acp_base.h"

#include "INO.h"

#define IPT_PC_wPollDevice(hDevice) INO_M_wReadDevice((struct stDevice *)(hDevice))
extern int IPT_PC_g_bMouseEnabled;
#define LONG_MAX      2147483647L
#define LONG_MIN    (-2147483647L - 1)

unsigned char IPT_fn_bIsValidated(struct IPT_tdstEntryElement_* _hEntryElement);
unsigned char IPT_fn_bIsInvalidated(struct IPT_tdstEntryElement_* _hEntryElement);

__inline unsigned char IPT_fn_bIsKeyWordValid(struct IPT_tdstKeyWordElement_* _hKeyWordElement)
{
    unsigned char ucReturn = 0;
    unsigned char (*p_fn_bFunction)(struct IPT_tdstKeyWordElement_*);

    if ((p_fn_bFunction = (unsigned char (*)(struct IPT_tdstKeyWordElement_*))IPT_p_fn_bIsKeyWordValid[(_hKeyWordElement->u_ElementUnion.swKeyWord) & 0x00ff]) != NULL)
        ucReturn = p_fn_bFunction(_hKeyWordElement);
    else
    {
        Erm_fn_ClearLastError(0);
        Erm_fn_v_UpdateLastError(14, g_ucIPTModuleId, 0, 12, -1, 255, 255, NULL);
    }

    return ucReturn;
}

void __cdecl IPT_fn_vReadInput(unsigned int ulCurrentTime)
{
    unsigned long          i;
    struct IPT_tdstEntryElement_  *hEntryElement;
    unsigned char          ucIsActionValid;
    unsigned char          ucAnyDeviceHasInput = IPT_C_FALSE;
    long                   lState;

    if (IPT_g_hInputStructure.ucOnePadActivate == IPT_C_ActivateDevice)
    {
        if ((short)INO_fn_wReadAllDevices(INO_C_uwJoystick, INO_C_wConnectedDevices) != 0)
            ucAnyDeviceHasInput = IPT_C_TRUE;
    }

    if (IPT_g_hInputStructure.a_stDevice[IPT_E_KeyboardDeviceEvent].ucValideAndActiveDevice == IPT_C_ActivateDevice)
    {
        if (IPT_PC_wPollDevice(IPT_g_hInputStructure.a_stDevice[IPT_E_KeyboardDeviceEvent].hDeviceHandle) != 0)
            ucAnyDeviceHasInput = IPT_C_TRUE;
    }

    if (IPT_PC_g_bMouseEnabled != 0 &&
        IPT_g_hInputStructure.a_stDevice[IPT_E_MouseDeviceEvent].ucValideAndActiveDevice == IPT_C_ActivateDevice)
    {
        if (IPT_PC_wPollDevice(IPT_g_hInputStructure.a_stDevice[IPT_E_MouseDeviceEvent].hDeviceHandle) != 0)
            ucAnyDeviceHasInput = IPT_C_TRUE;
    }

    if (IPT_fn_bIsEnabled())
    {
        if (ucAnyDeviceHasInput == IPT_C_TRUE)
        {

            IPT_fn_vActualizeHistoric();
            IPT_g_hInputStructure.bAtLeastOneActionIsValidated = 0;

            for (i = 0; i < IPT_g_hInputStructure.ulNumberOfEntryElement; i++)
            {
                hEntryElement = &IPT_g_hInputStructure.d_stEntryElementArray[i];
                if (hEntryElement->bIsActivate == IPT_C_TRUE)
                {
                    ucIsActionValid = IPT_fn_bIsEntryActionValid(hEntryElement);
                    IPT_g_hInputStructure.bAtLeastOneActionIsValidated |= ucIsActionValid;

                    if (ucIsActionValid == IPT_C_TRUE && (unsigned char)IPT_fn_bIsValidated(hEntryElement))
                    {
                        lState = hEntryElement->lState + 1;
                        if (lState > LONG_MAX)
                            lState = LONG_MAX;
                        hEntryElement->lState = lState;
                    }
                    else if (ucIsActionValid == IPT_C_FALSE && (unsigned char)IPT_fn_bIsInvalidated(hEntryElement))
                    {
                        lState = hEntryElement->lState - 1;
                        if (lState < LONG_MIN)
                            lState = LONG_MIN;
                        hEntryElement->lState = lState;
                    }
                    else if (ucIsActionValid == IPT_C_FALSE && (unsigned char)IPT_fn_bIsValidated(hEntryElement))
                        hEntryElement->lState = -1;
                    else if (ucIsActionValid == IPT_C_TRUE && (unsigned char)IPT_fn_bIsInvalidated(hEntryElement))
                        hEntryElement->lState = 1;
                }
            }
        }
        IPT_fn_vForceFeedBackRunTime(ulCurrentTime);
    }
}

unsigned char IPT_fn_bIsJustValidated(struct IPT_tdstEntryElement_* _hEntryElement)
{
    return (_hEntryElement && (_hEntryElement->lState == 1)) ? (unsigned char)1 : (unsigned char)0;

}

unsigned char IPT_fn_bIsValidated(struct IPT_tdstEntryElement_* _hEntryElement)
{
    return ((_hEntryElement != NULL) && (_hEntryElement->lState > 0)) ?
        (unsigned char)1 : (unsigned char)0;
}

unsigned char IPT_fn_bIsJustInvalidated(struct IPT_tdstEntryElement_* _hEntryElement)
{
    return ((_hEntryElement != NULL) && (_hEntryElement->lState == -1)) ?
        (unsigned char)1 : (unsigned char)0;
}

unsigned char IPT_fn_bIsInvalidated(struct IPT_tdstEntryElement_* _hEntryElement)
{
    return ((_hEntryElement == NULL) || (_hEntryElement->lState < 0)) ?
        (unsigned char)1 : (unsigned char)0;
}

long IPT_fn_lHowManyFrame(struct IPT_tdstEntryElement_ *hEntryElement)
{
    return hEntryElement != NULL ? hEntryElement->lState : -2;
}

unsigned long IPT_fn_ulHowManyAbsoluteFrame(struct IPT_tdstEntryElement_ *hEntryElement)
{
    return hEntryElement != NULL ? (hEntryElement->lState >= 0 ? hEntryElement->lState : -hEntryElement->lState) : 0;
}

float IPT_fn_xGetAnalogicValue(struct IPT_tdstEntryElement_* _hEntryElement)
{
    if (_hEntryElement != NULL)
        return _hEntryElement->xAnalogicValue;
    return 0.0f;
}

ACP_tdxBool IPT_fn_bAKeyJustPressed(void)
{
    unsigned short uwKeyCode;
    struct IPT_tdstScriptValue_* p_hScriptKeyValue;
    struct IPT_tdstKeyAndPadDefine_* p_stKeyAndPadDefine;
    struct stDevice* hKeyboard;

    hKeyboard = IPT_g_hInputStructure.a_stDevice[1].hDeviceHandle;
    p_hScriptKeyValue = IPT_g_hScriptKeyValue;
    while (p_hScriptKeyValue->swKeyValue != -1)
    {
        uwKeyCode = p_hScriptKeyValue->swKeyValue;
        if (INO_PC_M_bKeyJustPressed(INO_PC_M_pKeyboardState(hKeyboard), p_hScriptKeyValue->swKeyValue))
        {
            p_stKeyAndPadDefine = IPT_gd_hKeyAndPadDefine;
            while (p_stKeyAndPadDefine->uwBasedKey != 0xFFFF)
            {
                if (uwKeyCode == p_stKeyAndPadDefine->uwBasedKey)
                    return 1;
                p_stKeyAndPadDefine++;
            }
        }
        p_hScriptKeyValue++;
    }
    return 0;
}

ACP_tdxBool IPT_fn_bAButtonPadJustPressed(void)
{
    int j;
    int i;
    struct stDevice* hPad;

    if (IPT_g_hInputStructure.ucOnePadActivate == 2)
    {
        for (i = 2; i < IPT_E_NumberOfDeviceEvent; i++)
        {
            j = 12;
            hPad = IPT_g_hInputStructure.a_stDevice[i].hDeviceHandle;
            do
            {
                if (((IPT_g_ulPadAndJoyButtonFlag[j - 12] & INO_PC_M_pJoyState(hPad)->ulButtons) == IPT_g_ulPadAndJoyButtonFlag[j - 12]) &&
                    !((IPT_g_ulPadAndJoyButtonFlag[j - 12] & INO_PC_ulGetHistoricRecordFirstDword(hPad, 1)) == IPT_g_ulPadAndJoyButtonFlag[j - 12]))
                {
                    return 1;
                }
                j++;
            } while (j <= IPT_E_PadLastButton);
        }
    }
    return 0;
}

unsigned char IPT_fn_bAtLeastOneActionIsValidated(void)
{
    return IPT_g_hInputStructure.bAtLeastOneActionIsValidated;
}
