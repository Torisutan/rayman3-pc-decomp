#include "IPT.h"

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
