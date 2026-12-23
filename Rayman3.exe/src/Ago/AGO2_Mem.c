#include <stdio.h>
#include "AI.h"
#include "MAT.h"
#include "MTH.h"
#include "GAM.h"
#include "IPT.h"
#include "ago.h"

void FUN_004b8960(unsigned long *p_ulDest, unsigned long *p_ulSource, unsigned int uiSize);

static unsigned int g_AGO2_MEM_NbOfAllocatedBlocs;

static unsigned int g_AGO2_MEM_CurrentHandle;

static unsigned int g_AGO2_MEM_NumberOfFreeZones;

static struct AGO2_MEM_HandleDescriptors_ g_AGO2_MEM_HandleDescriptors[5000];

static char g_AGO2_Main_Memory[1048576];

static struct AGO2_MEM_FreeZone_ g_AGO2_MEM_FreeZones[1000];

void FUN_004b8960(unsigned long *p_ulDest, unsigned long *p_ulSource, unsigned int uiSize)
{
    unsigned int i;

    for (i = 0; i < uiSize / 4; i++)
        *p_ulDest++ = *p_ulSource++;
}

char* AGO2_MEM_GetPointerFromHandle(unsigned int Handle)
{
    unsigned int i;

    for (i = 0; i < g_AGO2_MEM_NbOfAllocatedBlocs; i++) {
        if (g_AGO2_MEM_HandleDescriptors[i].Handle == Handle) {
            break;
        }
    }
    if (i == g_AGO2_MEM_NbOfAllocatedBlocs) {
        return 0;
    }
    return (char*)(g_AGO2_MEM_HandleDescriptors[i].Pointer + 16);
}

void AGO2_MEM_Init(void)
{
    g_AGO2_MEM_NbOfAllocatedBlocs = 0;
    g_AGO2_MEM_CurrentHandle = 1;
    g_AGO2_MEM_NumberOfFreeZones = 1;
    g_AGO2_MEM_FreeZones[0].pStart = (int)g_AGO2_Main_Memory;
    g_AGO2_MEM_FreeZones[0].pEnd = (int)(g_AGO2_Main_Memory + sizeof(g_AGO2_Main_Memory));
    g_AGO2_MEM_FreeZones[0].Size = sizeof(g_AGO2_Main_Memory);
}

void AGO2_MEM_Shrink(void)
{
    char *pCurrentPosition;
    char *pSmallest;
    unsigned int i;
    unsigned int SmallestIndex;
    int Found;

    g_AGO2_MEM_NumberOfFreeZones = 1;
    pCurrentPosition = g_AGO2_Main_Memory;
    g_AGO2_MEM_FreeZones[0].pStart = (long)g_AGO2_Main_Memory;
    g_AGO2_MEM_FreeZones[0].pEnd = (long)(g_AGO2_Main_Memory + sizeof(g_AGO2_Main_Memory));
    g_AGO2_MEM_FreeZones[0].Size = sizeof(g_AGO2_Main_Memory);
    for (i = 0; i < g_AGO2_MEM_NbOfAllocatedBlocs; i++)
        g_AGO2_MEM_HandleDescriptors[i].Shrinked = 0;
    do
    {
        SmallestIndex = 0;
        pSmallest = g_AGO2_Main_Memory + sizeof(g_AGO2_Main_Memory) + 1;
        Found = 0;
        for (i = 0; i < g_AGO2_MEM_NbOfAllocatedBlocs; i++)
        {
            if (!g_AGO2_MEM_HandleDescriptors[i].Shrinked && (char *)g_AGO2_MEM_HandleDescriptors[i].Pointer < pSmallest)
            {
                Found = 1;
                pSmallest = (char *)g_AGO2_MEM_HandleDescriptors[i].Pointer;
                SmallestIndex = i;
            }
        }
        if (Found)
        {
            if (pCurrentPosition != pSmallest)
                FUN_004b8960((unsigned long *)pCurrentPosition, (unsigned long *)pSmallest, g_AGO2_MEM_HandleDescriptors[SmallestIndex].Size);
            g_AGO2_MEM_HandleDescriptors[SmallestIndex].Shrinked = 1;
            g_AGO2_MEM_HandleDescriptors[SmallestIndex].Pointer = (long)pCurrentPosition;
            pCurrentPosition += g_AGO2_MEM_HandleDescriptors[SmallestIndex].Size;
            g_AGO2_MEM_FreeZones[0].pStart += g_AGO2_MEM_HandleDescriptors[SmallestIndex].Size;
        }
    } while (Found);
    g_AGO2_MEM_FreeZones[0].Size = g_AGO2_MEM_FreeZones[0].pEnd - g_AGO2_MEM_FreeZones[0].pStart;
    if (g_AGO2_MEM_FreeZones[0].Size == 0)
        g_AGO2_MEM_NumberOfFreeZones = 0;
}

void AGO2_MEM_FreeFromHandle(unsigned int Handle)
{
    unsigned int HandleDescIndex;
    unsigned int j;
    struct AGO2_MEM_HandleDescriptors_* pCurrentDescriptor;
    void* pBlock;
    void* pEnd;
    unsigned int FreeZoneAfter;
    unsigned int FreeZoneBefore;
    unsigned int k;

    FreeZoneBefore = 1000;
    FreeZoneAfter = 1000;
    for (HandleDescIndex = 0; HandleDescIndex < g_AGO2_MEM_NbOfAllocatedBlocs; HandleDescIndex++) {
        if (g_AGO2_MEM_HandleDescriptors[HandleDescIndex].Handle == Handle) {
            break;
        }
    }
    if (HandleDescIndex == g_AGO2_MEM_NbOfAllocatedBlocs) {
        printf("HEHO !!! CA VA PAS LA TETE !!??\n\n");
        return;
    }

    pCurrentDescriptor = &g_AGO2_MEM_HandleDescriptors[HandleDescIndex];
    pBlock = (void*)pCurrentDescriptor->Pointer;
    pEnd = (void*)(pCurrentDescriptor->Pointer + pCurrentDescriptor->Size);

    for (k = 0; k < g_AGO2_MEM_NumberOfFreeZones; k++) {
        if (g_AGO2_MEM_FreeZones[k].pStart == (int)pEnd) {
            FreeZoneAfter = k;
        }
        else if (g_AGO2_MEM_FreeZones[k].pEnd == (int)pBlock) {
            FreeZoneBefore = k;
        }
    }

    if ((FreeZoneAfter != 1000) || (FreeZoneBefore != 1000)) {
        if ((FreeZoneAfter != 1000) && (FreeZoneBefore != 1000)) {
            g_AGO2_MEM_FreeZones[FreeZoneBefore].pEnd = g_AGO2_MEM_FreeZones[FreeZoneAfter].pEnd;
            g_AGO2_MEM_FreeZones[FreeZoneBefore].Size = g_AGO2_MEM_FreeZones[FreeZoneBefore].pEnd - g_AGO2_MEM_FreeZones[FreeZoneBefore].pStart;
            for (j = FreeZoneAfter + 1; j < g_AGO2_MEM_NumberOfFreeZones; j++) {
                g_AGO2_MEM_FreeZones[j-1].pStart = g_AGO2_MEM_FreeZones[j].pStart;
                g_AGO2_MEM_FreeZones[j-1].pEnd = g_AGO2_MEM_FreeZones[j].pEnd;
                g_AGO2_MEM_FreeZones[j-1].Size = g_AGO2_MEM_FreeZones[j].Size;
            }
            g_AGO2_MEM_NumberOfFreeZones--;
        }
        else if (FreeZoneAfter != 1000) {
            g_AGO2_MEM_FreeZones[FreeZoneAfter].pStart = (int)pBlock;
            g_AGO2_MEM_FreeZones[FreeZoneAfter].Size += pCurrentDescriptor->Size;
        }
        else if (FreeZoneBefore != 1000) {
            g_AGO2_MEM_FreeZones[FreeZoneBefore].pEnd = (int)pEnd;
            g_AGO2_MEM_FreeZones[FreeZoneBefore].Size += pCurrentDescriptor->Size;
        }
    }
    else {
        g_AGO2_MEM_FreeZones[g_AGO2_MEM_NumberOfFreeZones].pStart = (int)pBlock;
        g_AGO2_MEM_FreeZones[g_AGO2_MEM_NumberOfFreeZones].pEnd = (int)pEnd;
        g_AGO2_MEM_FreeZones[g_AGO2_MEM_NumberOfFreeZones].Size = pCurrentDescriptor->Size;
        g_AGO2_MEM_NumberOfFreeZones++;
        if (g_AGO2_MEM_NumberOfFreeZones == 1000) {
            AGO2_MEM_Shrink();
        }
    }

    for (j = HandleDescIndex + 1; j < g_AGO2_MEM_NbOfAllocatedBlocs; j++) {
        g_AGO2_MEM_HandleDescriptors[j-1].Handle = g_AGO2_MEM_HandleDescriptors[j].Handle;
        g_AGO2_MEM_HandleDescriptors[j-1].Size = g_AGO2_MEM_HandleDescriptors[j].Size;
        g_AGO2_MEM_HandleDescriptors[j-1].Pointer = g_AGO2_MEM_HandleDescriptors[j].Pointer;
    }
    g_AGO2_MEM_NbOfAllocatedBlocs--;
}

void AGO_GetMainCharacterPosition(struct MTH3D_tdstVector_* pPos)
{
    struct MTH4D_tdstMatrix_* pMat;
    struct HIE_tdstSuperObject_* hMainCharacterObjet;
    hMainCharacterObjet = MC_fn_hGetCharacterInMainCharacterNode(MC_fn_hGetFirstMainCharNode());
    pMat = &hMainCharacterObjet->hGlobalMatrix->stTransformMatrix;
    pPos->xX = pMat->stCol_3.xX;
    pPos->xY = pMat->stCol_3.xY;
    pPos->xZ = pMat->stCol_3.xZ;
}
