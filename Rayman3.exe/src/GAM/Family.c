#include <stddef.h>
#include "AI.h"
#include "COL.h"
#include "GAM.h"
#include "IPT.h"

struct COL_tdstBoundingSphere_* fn_vGetBoundingVolumeOfFamily(struct tdstFamilyList_* h_Family)
{
    return h_Family->hBoundingSphere;
}
