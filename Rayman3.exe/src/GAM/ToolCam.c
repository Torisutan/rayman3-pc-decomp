#include <stddef.h>
#include "AI.h"
#include "MTH.h"
#include "GAM.h"
#include "MAT.h"
#include "COL.h"
#include "FIL.h"
#include "GEO.h"
#include "TMR.h"
#include "GLI.h"
#include "GMT.h"
#include "HMU.h"
#include "IPT.h"
#include "MEC.h"
#include "MOR.h"
#include "PO.h"
#include "SCT.h"
#include "SPO.h"
#include "PLD.h"
#include "VID.h"

unsigned char CAM_fn_bSuperObjectIsACamera(struct HIE_tdstSuperObject_* _h_SprObj)
{
    struct tdstCineinfo_* h_Cineinfo;

    if (_h_SprObj->ulTypeOfLinkedObject != HIE_C_ulActor)
        return 0;
    else
    {
        h_Cineinfo = _h_SprObj->hLinkedObject.p_stCharacter->h_Cineinfo;
        if (h_Cineinfo == NULL)
            return 0;
        else
            return 1;
    }
}
