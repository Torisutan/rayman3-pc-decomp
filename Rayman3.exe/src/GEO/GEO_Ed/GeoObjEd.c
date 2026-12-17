#include <stddef.h>
#include <string.h>
#include "AI.h"
#include "MTH.h"
#include "MAT.h"
#include "GAM.h"
#include "GEO.h"
#include "HMU.h"
#include "IPT.h"
#include "LDR/Specif/u_memory.h"

unsigned char GEO_bIsLookAt(struct GEO_tdstGeometricObject_* p_stObj)
{
    return p_stObj->ulType;
}
