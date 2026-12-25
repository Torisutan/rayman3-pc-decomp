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

void Toby_Destroy(unsigned int IDNumber);

void FUN_004a7fd0(void)
{
    unsigned int i;

    Toby_g_Container = (struct _TobyContainer_ *)HMU_fn_p_vMalloc(sizeof(struct _TobyContainer_), 1);
    for (i = 0; i < 5; i++)
    {
        Toby_g_Container->pTobies[i].NbAllocatedSegments = 0;
        Toby_g_Container->pTobies[i].NbActualSegments = 0;
        Toby_g_Container->pTobies[i].fTransparency = 0;
        Toby_g_Container->pTobies[i].pSegments = NULL;
    }
    bIsInitAllDone = 1;
}

void Toby_DestroyAll(void)
{
    unsigned int i;

    if (Toby_g_Container)
    {
        for (i = 0; i < 5; i++)
            Toby_Destroy(i);
        HMU_fn_vFree((void **)&Toby_g_Container, 1);
    }
    Toby_g_Container = NULL;
    AGO_g_TobyMaterial = 0;
    bIsInitAllDone = 0;
}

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

void Toby_Allocate(unsigned int IDNumber, unsigned int NumberOfSegments)
{
    if (!bIsInitAllDone)
        FUN_004a7fd0();
    if (Toby_g_Container->pTobies[IDNumber].pSegments)
        Toby_Destroy(IDNumber);
    Toby_g_Container->pTobies[IDNumber].pSegments = (struct _Toby_Part_ *)HMU_fn_p_vMalloc(NumberOfSegments * sizeof(struct _Toby_Part_), 1);
    Toby_g_Container->pTobies[IDNumber].NbAllocatedSegments = NumberOfSegments;
    Toby_g_Container->pTobies[IDNumber].NbActualSegments = 0;
    Toby_g_Container->pTobies[IDNumber].fTransparency = 1.0f;
}

void Toby_AddSegment(unsigned int IDNumber, struct MTH3D_tdstVector_ *pPos1, struct MTH3D_tdstVector_ *pPos2)
{
    struct _Toby_Part_ *p;

    if (Toby_g_Container->pTobies[IDNumber].NbActualSegments < Toby_g_Container->pTobies[IDNumber].NbAllocatedSegments)
    {
        p = &Toby_g_Container->pTobies[IDNumber].pSegments[Toby_g_Container->pTobies[IDNumber].NbActualSegments++];
        p->pStart[0] = pPos1->xX;
        p->pStart[1] = pPos1->xY;
        p->pStart[2] = pPos1->xZ;
        p->pStart[3] = 1.0f;
        p->pEnd[0] = pPos2->xX;
        p->pEnd[1] = pPos2->xY;
        p->pEnd[2] = pPos2->xZ;
        p->pEnd[3] = 1.0f;
    }
}
