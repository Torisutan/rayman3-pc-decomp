#include "PCS.h"

#include "GAM.h"
#include <stddef.h>

struct COL_tdstCollideObject_ * PCS_fn_hGetGeoObjOfPhysicalCollSet(unsigned char ucZoneType,struct tdstPhysicalCollSet_* _hPhyCollSet)
{
   switch( ucZoneType )
   {
   case C_ucTypeZdd:
     return( PCS_M_hGetZddGeoObjOfPhysicalCollSet(_hPhyCollSet) );
     break;
   case C_ucTypeZdm:
     return( PCS_M_hGetZdmGeoObjOfPhysicalCollSet(_hPhyCollSet) );
     break;
   case C_ucTypeZdr:
     return( PCS_M_hGetZdrGeoObjOfPhysicalCollSet(_hPhyCollSet) );
     break;
   case C_ucTypeZde:
     return( PCS_M_hGetZdeGeoObjOfPhysicalCollSet(_hPhyCollSet) );
     break;
   default:
       return NULL;
       break;
   }
}
