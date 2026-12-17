#include <stddef.h>
#include "AI.h"
#include "IPT.h"
#include "SAI.h"
#include "SCT.h"

unsigned char SAI_fn_bInsertBoolInTable(void* _p_vValue, unsigned char ucMask, unsigned short _eFlags)
{
    return SAI_fn_bInsertAnElementInList(&SAI_g_stInternalStructure, _p_vValue, ucMask, 0x8000, _eFlags);
}
