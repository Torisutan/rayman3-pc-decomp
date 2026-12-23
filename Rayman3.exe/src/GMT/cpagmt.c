#include "GMT.h"

ACP_tdxBool __cdecl GMT_fn_xTestCollideMaterialTypeOfIdentifier(struct GMT_tdstCollideMaterial_* _hCollideMat,
                                                                unsigned short _uwType)
{
    unsigned short uwMask;
    unsigned short uwIdentifier;

    uwMask = 0x0001;
    uwMask = (unsigned short)(uwMask << _uwType);

    uwIdentifier = (unsigned short)GMT_fn_hGetCollideMaterialIdentifier(_hCollideMat);
    uwMask = (unsigned short)(uwMask & uwIdentifier);

    if (uwMask == 0)
        return FALSE;
    else
        return TRUE;
}
