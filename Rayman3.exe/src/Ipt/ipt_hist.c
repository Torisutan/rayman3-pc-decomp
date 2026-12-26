#include <limits.h>
#include "INO/Specif/dinput.h"
#include "IPT.h"
#include "INO.h"

#define min(a,b)            (((a) < (b)) ? (a) : (b))

unsigned long IPT_fn_ulSizeOfHistoric(void)
{
    return IPT_g_hInputStructure.sEventHistoricSize;
}

unsigned char IPT_fn_bIsEmptyHistoricElement(unsigned long _ulElement)
{
    return IPT_g_hInputStructure.hEventHistoric[_ulElement].bf6DeviceType == 0;
}

unsigned char IPT_fn_bIsKeyboardHistoricElement(unsigned long _ulElement)
{
    return IPT_g_hInputStructure.hEventHistoric[_ulElement].bf6DeviceType == IPT_E_KeyboardDeviceEvent;
}

unsigned char IPT_fn_bIsPadHistoricElement(unsigned long _ulElement)
{
    return IPT_g_hInputStructure.hEventHistoric[_ulElement].bf6DeviceType >= IPT_E_Pad00DeviceEvent
        && IPT_g_hInputStructure.hEventHistoric[_ulElement].bf6DeviceType <= IPT_E_Pad15DeviceEvent;
}

void __cdecl IPT_fn_vActualizeHistoric(void)
{
    long            i,j;
    long            lPadNumber;
    long            lFound = 0;
    struct stDevice *hDevice;
    struct stDevice *hKeyboardDevice;
    unsigned short  uwJustReleased;
    unsigned short  uwJustPressed;
    struct IPT_tdstHistoricElement_ hHistoricElement;

    hHistoricElement.bf2State = IPT_E_InProgress;
    hKeyboardDevice = IPT_g_hInputStructure.a_stDevice[IPT_E_KeyboardDeviceEvent].hDeviceHandle;

    for (i=0;IPT_g_hScriptKeyValue[i].swKeyValue!=-1;i++)
    {
        if (INO_PC_M_bKeyJustPressed(INO_PC_M_pKeyboardState(hKeyboardDevice), IPT_g_hScriptKeyValue[i].swKeyValue))
        {
            lFound = 1;
            hHistoricElement.bf2State      = IPT_E_InProgress;
            hHistoricElement.bf6DeviceType = IPT_E_KeyboardDeviceEvent;
            if (IPT_g_hInputStructure.ucKeyboardType == IPT_C_AZERTYKeyBoardType)
                hHistoricElement.swDeviceValue = IPT_g_hScriptKeyValue[i].swKeyValue;
            else
                hHistoricElement.swDeviceValue = IPT_fn_swConvertAZERTYtoQWERTY(IPT_g_hScriptKeyValue[i].swKeyValue);
            hHistoricElement.ucCounter     = 0;
            IPT_g_hInputStructure.p_ucKeyboardCounter[IPT_g_hScriptKeyValue[i].swKeyValue] = 0;
        }
        else if (INO_PC_M_bKeyJustReleased(INO_PC_M_pKeyboardState(hKeyboardDevice), IPT_g_hScriptKeyValue[i].swKeyValue))
            IPT_g_hInputStructure.p_ucKeyboardCounter[IPT_g_hScriptKeyValue[i].swKeyValue] = 0;
        IPT_g_hInputStructure.p_ucKeyboardCounter[IPT_g_hScriptKeyValue[i].swKeyValue] =
            min(UCHAR_MAX, IPT_g_hInputStructure.p_ucKeyboardCounter[IPT_g_hScriptKeyValue[i].swKeyValue] + 1);
    }

    if (!lFound&&IPT_g_hInputStructure.ucOnePadActivate == IPT_C_ActivateDevice)
    {
        for (i=IPT_E_Pad00DeviceEvent;!lFound&&i<IPT_E_NumberOfDeviceEvent;i++)
        {
            lPadNumber = i-IPT_E_Pad00DeviceEvent;
            if (  IPT_g_hInputStructure.a_stDevice[i].ucValideAndActiveDevice==IPT_C_ActivateDevice)
            {
                hDevice = IPT_g_hInputStructure.a_stDevice[i].hDeviceHandle;
                if (hDevice->m_uwType == INO_C_uwJoystick)
                {
                    uwJustReleased = INO_PC_uwGetHistoricRecordSecondWord(hDevice, 1) & ~INO_PC_M_pJoyState(hDevice)->uwDirection;
                    uwJustPressed  = ~INO_PC_uwGetHistoricRecordSecondWord(hDevice, 1) & INO_PC_M_pJoyState(hDevice)->uwDirection;

                    if (uwJustPressed & C_ulJoyUp)
                    {
                        lFound = 1;
                        hHistoricElement.bf2State      = IPT_E_InProgress;
                        hHistoricElement.bf6DeviceType = (unsigned char)i;
                        hHistoricElement.swDeviceValue = IPT_E_PadUp;
                        hHistoricElement.ucCounter     = 0;
                        IPT_g_hInputStructure.a_stDevice[lPadNumber].ucPadAndJoyCounter[IPT_E_PadUp] = 0;
                    }
                    else if (uwJustReleased & C_ulJoyUp)
                        IPT_g_hInputStructure.a_stDevice[lPadNumber].ucPadAndJoyCounter[IPT_E_PadUp] = 0;
                    IPT_g_hInputStructure.a_stDevice[lPadNumber].ucPadAndJoyCounter[IPT_E_PadUp] =
                        min(UCHAR_MAX, IPT_g_hInputStructure.a_stDevice[lPadNumber].ucPadAndJoyCounter[IPT_E_PadUp] + 1);

                    if (uwJustPressed & C_ulJoyDown)
                    {
                        lFound = 1;
                        hHistoricElement.bf2State      = IPT_E_InProgress;
                        hHistoricElement.bf6DeviceType = (unsigned char)i;
                        hHistoricElement.swDeviceValue = IPT_E_PadDown;
                        hHistoricElement.ucCounter     = 0;
                        IPT_g_hInputStructure.a_stDevice[lPadNumber].ucPadAndJoyCounter[IPT_E_PadDown] = 0;
                    }
                    else if (uwJustReleased & C_ulJoyDown)
                        IPT_g_hInputStructure.a_stDevice[lPadNumber].ucPadAndJoyCounter[IPT_E_PadDown] = 0;
                    IPT_g_hInputStructure.a_stDevice[lPadNumber].ucPadAndJoyCounter[IPT_E_PadDown] =
                        min(UCHAR_MAX, IPT_g_hInputStructure.a_stDevice[lPadNumber].ucPadAndJoyCounter[IPT_E_PadDown] + 1);

                    if (uwJustPressed & C_ulJoyLeft)
                    {
                        lFound = 1;
                        hHistoricElement.bf2State      = IPT_E_InProgress;
                        hHistoricElement.bf6DeviceType = (unsigned char)i;
                        hHistoricElement.swDeviceValue = IPT_E_PadLeft;
                        hHistoricElement.ucCounter     = 0;
                        IPT_g_hInputStructure.a_stDevice[lPadNumber].ucPadAndJoyCounter[IPT_E_PadLeft] = 0;
                    }
                    else if (uwJustReleased & C_ulJoyLeft)
                        IPT_g_hInputStructure.a_stDevice[lPadNumber].ucPadAndJoyCounter[IPT_E_PadLeft] = 0;
                    IPT_g_hInputStructure.a_stDevice[lPadNumber].ucPadAndJoyCounter[IPT_E_PadLeft] =
                        min(UCHAR_MAX, IPT_g_hInputStructure.a_stDevice[lPadNumber].ucPadAndJoyCounter[IPT_E_PadLeft] + 1);

                    if (uwJustPressed & C_ulJoyRight)
                    {
                        lFound = 1;
                        hHistoricElement.bf2State      = IPT_E_InProgress;
                        hHistoricElement.bf6DeviceType = (unsigned char)i;
                        hHistoricElement.swDeviceValue = IPT_E_PadRight;
                        hHistoricElement.ucCounter     = 0;
                        IPT_g_hInputStructure.a_stDevice[lPadNumber].ucPadAndJoyCounter[IPT_E_PadRight] = 0;
                    }
                    else if (uwJustReleased & C_ulJoyRight)
                        IPT_g_hInputStructure.a_stDevice[lPadNumber].ucPadAndJoyCounter[IPT_E_PadRight] = 0;
                    IPT_g_hInputStructure.a_stDevice[lPadNumber].ucPadAndJoyCounter[IPT_E_PadRight] =
                        min(UCHAR_MAX, IPT_g_hInputStructure.a_stDevice[lPadNumber].ucPadAndJoyCounter[IPT_E_PadRight] + 1);

                    for (j=IPT_E_PadFirstButton;!lFound&&j<IPT_E_JoyLastButton;j++)
                    {
                        if (INO_PC_M_bJoystickButtonJustPressed(hDevice, IPT_g_ulPadAndJoyButtonFlag[j-IPT_E_PadFirstButton]))
                        {
                            lFound = 1;
                            hHistoricElement.bf2State      = IPT_E_InProgress;
                            hHistoricElement.bf6DeviceType = (unsigned char)i;
                            hHistoricElement.swDeviceValue = IPT_g_hScriptPadValue[j].swKeyValue;
                            hHistoricElement.ucCounter     = 0;
                            IPT_g_hInputStructure.a_stDevice[lPadNumber].ucPadAndJoyCounter[IPT_g_hScriptPadValue[j].swKeyValue] = 0;
                        }
                        else if (INO_PC_M_bJoystickButtonJustReleased(hDevice, IPT_g_ulPadAndJoyButtonFlag[j-IPT_E_PadFirstButton]))
                            IPT_g_hInputStructure.a_stDevice[lPadNumber].ucPadAndJoyCounter[IPT_g_hScriptPadValue[j].swKeyValue] = 0;
                        IPT_g_hInputStructure.a_stDevice[lPadNumber].ucPadAndJoyCounter[IPT_g_hScriptPadValue[j].swKeyValue] =
                            min(UCHAR_MAX, IPT_g_hInputStructure.a_stDevice[lPadNumber].ucPadAndJoyCounter[IPT_g_hScriptPadValue[j].swKeyValue] + 1);
                    }
                }
            }
        }
    }

    if (lFound)
    {
        for (i = IPT_g_hInputStructure.sEventHistoricSize - 1; i > 0; i--)
            IPT_g_hInputStructure.hEventHistoric[i] = IPT_g_hInputStructure.hEventHistoric[i - 1];
        IPT_g_hInputStructure.hEventHistoric[0] = hHistoricElement;
    }

    for (i = 0; i < IPT_g_hInputStructure.sEventHistoricSize; i++)
    {

        if (  IPT_g_hInputStructure.hEventHistoric[i].bf6DeviceType==IPT_E_KeyboardDeviceEvent
            &&IPT_g_hInputStructure.hEventHistoric[i].bf2State==IPT_E_InProgress
            &&INO_PC_M_pKeyboardState(hKeyboardDevice)->a_ucTabKey[INO_PC_M_pKeyboardState(hKeyboardDevice)->wCurrentTab][IPT_g_hInputStructure.hEventHistoric[i].swDeviceValue] != 0)
        {
            IPT_g_hInputStructure.hEventHistoric[i].ucCounter=min(UCHAR_MAX,IPT_g_hInputStructure.hEventHistoric[i].ucCounter+1);
        }
        else if (  IPT_g_hInputStructure.hEventHistoric[i].bf6DeviceType>=IPT_E_Pad00DeviceEvent
                 &&IPT_g_hInputStructure.hEventHistoric[i].bf6DeviceType<=IPT_E_Pad15DeviceEvent
                 &&IPT_g_hInputStructure.hEventHistoric[i].bf2State==IPT_E_InProgress)
        {
            hDevice = IPT_g_hInputStructure.a_stDevice[IPT_g_hInputStructure.hEventHistoric[i].bf6DeviceType].hDeviceHandle;
            if (  (  IPT_g_hInputStructure.hEventHistoric[i].swDeviceValue==IPT_E_PadUp
                   &&(INO_PC_M_pJoyState(hDevice)->uwDirection & C_ulJoyUp))
                ||(  IPT_g_hInputStructure.hEventHistoric[i].swDeviceValue==IPT_E_PadDown
                   &&(INO_PC_M_pJoyState(hDevice)->uwDirection & C_ulJoyDown))
                ||(  IPT_g_hInputStructure.hEventHistoric[i].swDeviceValue==IPT_E_PadLeft
                   &&(INO_PC_M_pJoyState(hDevice)->uwDirection & C_ulJoyLeft))
                ||(  IPT_g_hInputStructure.hEventHistoric[i].swDeviceValue==IPT_E_PadRight
                   &&(INO_PC_M_pJoyState(hDevice)->uwDirection & C_ulJoyRight))
                ||(  IPT_g_hInputStructure.hEventHistoric[i].swDeviceValue>=IPT_E_PadFirstButton
                   &&IPT_g_hInputStructure.hEventHistoric[i].swDeviceValue<=IPT_E_PadLastButton
                   &&(INO_PC_M_pJoyState(hDevice)->ulButtons & IPT_g_ulPadAndJoyButtonFlag[IPT_g_hInputStructure.hEventHistoric[i].swDeviceValue-IPT_E_PadFirstButton])
                     ==IPT_g_ulPadAndJoyButtonFlag[IPT_g_hInputStructure.hEventHistoric[i].swDeviceValue-IPT_E_PadFirstButton])
               )
            {
                IPT_g_hInputStructure.hEventHistoric[i].ucCounter=min(UCHAR_MAX,IPT_g_hInputStructure.hEventHistoric[i].ucCounter+1);
            }
            else
            {
                if (IPT_g_hInputStructure.hEventHistoric[i].bf2State==IPT_E_InProgress)
                    IPT_g_hInputStructure.hEventHistoric[i].bf2State = IPT_E_Stopping;
                else if (IPT_g_hInputStructure.hEventHistoric[i].bf2State==IPT_E_Stopping)
                    IPT_g_hInputStructure.hEventHistoric[i].bf2State = IPT_E_Stopped;
            }
        }
        else
        {
            if (IPT_g_hInputStructure.hEventHistoric[i].bf2State==IPT_E_InProgress)
                IPT_g_hInputStructure.hEventHistoric[i].bf2State = IPT_E_Stopping;
            else if (IPT_g_hInputStructure.hEventHistoric[i].bf2State==IPT_E_Stopping)
                IPT_g_hInputStructure.hEventHistoric[i].bf2State = IPT_E_Stopped;
        }
    }
}
