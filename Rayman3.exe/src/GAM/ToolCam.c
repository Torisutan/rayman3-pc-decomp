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

void __cdecl CAM_fn_vAssignCameraToAViewport(long _lViewportNumber, void *_hCamera)
{
	struct tdstViewportManagement_*	hViewport;

	hViewport = CAM_fn_p_stGetViewPortManagement(_lViewportNumber);
	hViewport->hCamera = _hCamera;
	hViewport->bValid = TRUE;
}

ACP_tdxBool CAM_fn_bSuperObjectIsACamera(struct HIE_tdstSuperObject_* _h_SprObj)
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

struct HIE_tdstSuperObject_* fn_hGetDebugCamera(int index)
{
    struct tdstNodeCamera_* p_stNodeCamera;
    struct tdstCineinfo_* hCineinfo;
    int j;

    j = 0;
    for (p_stNodeCamera = g_stEngineStructure.hCameraList.hFirstElementDyn; p_stNodeCamera; p_stNodeCamera = p_stNodeCamera->hNextBrotherDyn)
    {
        hCineinfo = p_stNodeCamera->p_stSuperObjectCamera->hLinkedObject.p_stCharacter->h_Cineinfo;
        if (CAM_fn_bCineInfoGetIsDebugCamera(hCineinfo->hCurrent))
            j++;
        if (j == index)
            return p_stNodeCamera->p_stSuperObjectCamera;
    }

    return NULL;
}
