#include <stddef.h>
#include <string.h>
#include "MTH.h"
#include "AI.h"
#include "acp_base.h"
#include "HDL.h"
#include "GEO.h"
#include "MAT.h"
#include "GLD.h"
#include "GLI.h"
#include "HMU.h"
#include "LDR/Specif/u_memory.h"

ACP_tdxBool GEO_bIsLookAt(struct GEO_tdstGeometricObject_* p_stObj)
{
    return p_stObj->ulType;
}
