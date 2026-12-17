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

void Toby_SetMaterial(void* unused, struct GLI_tdstMaterial_* hVisualMaterial)
{
    AGO_g_TobyMaterial = (int)hVisualMaterial;
}

void Toby_SetTransparency(unsigned int IDNumber, float fAlphaValue)
{
    char* pc;
    int iIndex;

    if (fAlphaValue < 0.0f)
        fAlphaValue = 0.0f;
    if (fAlphaValue > 1.0f)
        fAlphaValue = 1.0f;
    pc = (char*)&((struct _Toby_*)Toby_g_Container)->fTransparency;
    *(float*)(pc + (iIndex = IDNumber * sizeof(struct _Toby_))) = fAlphaValue;
}
