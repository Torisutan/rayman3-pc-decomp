#include <stddef.h>
#include "AI.h"
#include "GEO.h"
#include "HMU.h"
#include "MOR.h"
#include "PO.h"
#include "GLI/Specif/VisuS_st.h"

void MOR_fn_vDeletePhysicalObject(struct PO_tdstPhysicalObject_* _pPhysicalObject)
{
    short i;

    for (i = 0; i < _pPhysicalObject->_hVisualSet->xNbLodDefinitions; i++)
        MOR_fn_vDeleteGeometricObject((struct GEO_tdstGeometricObject_**)&_pPhysicalObject->_hVisualSet->d_p_stLodDefinitions[i]);
    HMU_fn_vFree((void**)&_pPhysicalObject->_hVisualSet->d_xThresholdsTable, 1);
    HMU_fn_vFree((void**)&_pPhysicalObject->_hVisualSet->d_p_stLodDefinitions, 1);
    HMU_fn_vFree((void**)&_pPhysicalObject->_hVisualSet, 1);
    HMU_fn_vFree((void**)&_pPhysicalObject, 1);
}
