#include "AI.h"
#include "MTH.h"
#include "GAM.h"
#include "HMU.h"
#include "IPT.h"
#include "ago.h"

struct _Toby_Part_ {
    float pStart[4];
    float pEnd[4];
};

struct _Toby_ {
    unsigned int NbAllocatedSegments;
    unsigned int NbActualSegments;
    float fTransparency;
    struct _Toby_Part_* pSegments;
};

struct _TobyContainer_ {
    struct _Toby_ pTobies[5];
};

void Toby_Destroy(unsigned int IDNumber)
{
    if (Toby_g_Container->pTobies[IDNumber].pSegments)
    {
        HMU_fn_vFree((void**)&Toby_g_Container->pTobies[IDNumber].pSegments, 1);
        Toby_g_Container->pTobies[IDNumber].NbAllocatedSegments = 0;
        Toby_g_Container->pTobies[IDNumber].NbActualSegments = 0;
        Toby_g_Container->pTobies[IDNumber].fTransparency = 0;
        Toby_g_Container->pTobies[IDNumber].pSegments = NULL;
    }
}

void Toby_SetMaterial(void* unused, struct GLI_tdstMaterial_* hVisualMaterial)
{
    AGO_g_TobyMaterial = (int)hVisualMaterial;
}

void Toby_SetTransparency(unsigned int IDNumber, float fAlphaValue)
{
    if (fAlphaValue < 0.0f)
        fAlphaValue = 0.0f;
    if (fAlphaValue > 1.0f)
        fAlphaValue = 1.0f;
    Toby_g_Container->pTobies[IDNumber].fTransparency = fAlphaValue;
}
