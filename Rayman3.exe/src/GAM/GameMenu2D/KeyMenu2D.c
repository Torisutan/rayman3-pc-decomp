#include <string.h>
#include "AI.h"
#include "MTH.h"
#include "GAM.h"
#include "MAT.h"
#include "COL.h"
#include "FIL.h"
#include "GEO.h"
#include "TMR.h"
#include "IPT.h"
#include "MOR.h"
#include "PO.h"
#include "SCT.h"
#include "SPO.h"
#include "MEC.h"
#include "PLD.h"

int fn_iAppendKey(unsigned char* _LastKey, int _LastKeyLength, unsigned char* _NewValues, int _NewValuesLength)
{
    unsigned char OldKey[256];
    int NewLength;
    int OffsetInInt;
    int Val;

    memcpy(OldKey, _LastKey, _LastKeyLength);
    NewLength = _LastKeyLength + ((_NewValuesLength + 4) / 5);
    Val = 0;
    OffsetInInt = 0;
    while (_NewValuesLength > 8)
    {
        Val |= (*_NewValues) << OffsetInInt;
        OffsetInInt += 8;
        _NewValues++;
        _NewValuesLength -= 8;
        while (OffsetInInt >= 5)
        {
            *_LastKey++ = Val & 0x1F;
            Val >>= 5;
            OffsetInInt -= 5;
        }
    }
    Val |= (*_NewValues) << OffsetInInt;
    OffsetInInt += _NewValuesLength + 4;
    while (OffsetInInt >= 5)
    {
        *_LastKey++ = Val & 0x1F;
        Val >>= 5;
        OffsetInInt -= 5;
    }
    memcpy(_LastKey, OldKey, _LastKeyLength);
    return NewLength;
}
