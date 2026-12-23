#include "COL.h"

#include "GEO.h"

ACP_tdxBool __cdecl COL_fn_bGetSurfaceInGeometricObject(struct COL_tdstCollideObject_ *_hGeometricObject)
{
    ACP_tdxIndex xElementIndex;

    for (xElementIndex = 0; xElementIndex < _hGeometricObject->xNbElements; xElementIndex++)
    {
        switch (_hGeometricObject->d_xListOfElementsTypes[xElementIndex])
        {
            case GEO_C_xElementIndexedTriangles:
            case GEO_C_xElementSpheres:
            case GEO_C_xElementAlignedBoxes:
                return TRUE;
        }
    }

    return FALSE;
}
