#include <stddef.h>
#include <math.h>
#include "AI.h"
#include "MAT.h"
#include "COL.h"
#include "MTH.h"
#include "GAM.h"
#include "GEO.h"
#include "GMT.h"
#include "LST.h"
#include "GLI/Specif/light_st.h"
#include "SCT.h"
#include "GLD.h"
#include "GLI.h"
#include "TMR.h"
#include "PLD.h"
#include "SHW.h"
#include "SPO.h"
#include "ago.h"

static int bNotCreateDefaultMaterial;

#define SECT_M_vSendDynamicLightsOfASector(_p_stVpt, _hSectorObject) \
    { struct SECT_tdstListOfDNMLights_* hPrevDNMLightsElement = NULL; struct SECT_tdstListOfDNMLights_* hDNMLightsElement; for (hDNMLightsElement = (_hSectorObject)->stListOfDNMLights.hFirstElementDyn; hDNMLightsElement; hDNMLightsElement = hDNMLightsElement->hNextBrotherDyn) { if (hDNMLightsElement == hPrevDNMLightsElement) break; GLI_vAddLightToViewport(_p_stVpt, hDNMLightsElement->hDNMLights); hPrevDNMLightsElement = hDNMLightsElement; } }

__inline float SCT_M_xAbs(float x)
{
    float r = x;
    r = (float)fabs((double)(r));
    return r;
}

#define SCT_M_lInOutMin(d) (((d) < 0.0f) ? 1 : -1)

#define SCT_M_lInOutMax(d) (((d) < 0.0f) ? -1 : 1)

void SECT_fn_vAddSectorInList(struct HIE_tdstSuperObject_* _hSectorSO)
{
    struct SECT_tdstSector_* hSector = _hSectorSO->hLinkedObject.p_stSector;

    if (!hSector->ucInList)
    {

        if (SECT_g_hActiveSectorList_Tail)
        {

            SECT_g_hActiveSectorList_Tail->hLinkedObject.p_stSector->h_NextSectorInList = _hSectorSO;
            hSector->h_PreviousSectorInList = SECT_g_hActiveSectorList_Tail;

            SECT_g_hActiveSectorList_Tail = _hSectorSO;
        }
        else
        {
            SECT_g_hActiveSectorList_Head = SECT_g_hActiveSectorList_Tail = _hSectorSO;
            hSector->h_PreviousSectorInList = NULL;
        }

        hSector->h_NextSectorInList = NULL;
        hSector->ucInList = 1;
        SECT_g_uwActiveSectorList_NumberOfElements++;
    }
}
