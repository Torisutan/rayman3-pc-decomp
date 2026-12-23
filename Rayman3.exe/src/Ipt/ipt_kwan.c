#include "IPT.h"

extern struct IPT_tdstEntryElement_   *IPT_g_h_ActualEntryInput;
#include <stddef.h>

unsigned char __cdecl IPT_fn_bIsEntryActionValid(struct IPT_tdstEntryElement_ *_hEntryElement)
{
    unsigned char ucIsValid = IPT_C_FALSE;

    IPT_g_h_ActualEntryInput = _hEntryElement;
    _hEntryElement->xAnalogicValue = 0.0f;

    IPT_g_hNextParameter = _hEntryElement->d_stKeyWordElementArray;

    if (IPT_g_hNextParameter != NULL)
        ucIsValid = IPT_fn_bIsKeyWordValid(IPT_g_hNextParameter);
    return ucIsValid;
}
