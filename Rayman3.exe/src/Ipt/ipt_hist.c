#include "IPT.h"

unsigned char IPT_fn_bIsEmptyHistoricElement(unsigned long _ulElement)
{
    return IPT_g_hInputStructure.hEventHistoric[_ulElement].bf6DeviceType == 0;
}
