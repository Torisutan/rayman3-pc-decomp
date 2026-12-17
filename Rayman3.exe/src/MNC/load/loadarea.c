#include <stddef.h>
#include <string.h>
#include <stdio.h>
#include "AI.h"
#include "FMN.h"
#include "GAM.h"
#include "HMU.h"
#include "IPT.h"
#include "MNC.h"
#include "ago.h"
#include "LDR/Specif/u_string.h"

struct anon_0 {
    unsigned int u32AreaId;
    unsigned int u32Offset;
};

struct _tdstLink {
    unsigned int u32AreaOffset;
    unsigned int u32AreaId;
    unsigned int u32CMBOffset;
    unsigned int u32CMBAreaId;
};

struct anon_1 {
    int pPtrAddress;
    int pPtrOldValue;
};

static unsigned int g_ulAreaChecksum;

struct {
    struct anon_1* pstOldLinks;
    unsigned int u32NbLinks;
} g_a_stOldLinkPointers[250];

void (*g_MNC_fn_vDefaultDeallocator)(void*);

__inline unsigned int MNC_fn_ulComputeChecksum(char* _pcBuffer, unsigned int _u32Size)
{
    unsigned int u32Checksum;
    unsigned int* pu32Buffer;
    unsigned int i;

    u32Checksum = 0;
    pu32Buffer = (unsigned int*)_pcBuffer;
    for (i = 0; i < (_u32Size >> 2); i++)
        u32Checksum += *pu32Buffer++;
    for (i = 0; i < (_u32Size & 3); i++)
        u32Checksum += ((unsigned char*)pu32Buffer)[i];
    return u32Checksum;
}

void* MNC_fn_pvDefaultAllocator(unsigned int u32Size)
{
    return HMU_fn_p_vMalloc(u32Size, 0);
}

void MNC_fn_vDefaultDeallocator(void* pvPointer)
{
    HMU_fn_vFree(&pvPointer, 0);
}

void MNC_fn_vUnLoadAreaWithDeallocator(unsigned int _u32AreaId, void (*_fn_vDeallocator)(void*))
{
    struct anon_1* pstOldLinkPointers;
    unsigned int u32NbLinks;
    unsigned int i;

    pstOldLinkPointers = g_a_stOldLinkPointers[_u32AreaId].pstOldLinks;
    u32NbLinks = g_a_stOldLinkPointers[_u32AreaId].u32NbLinks;

    if (_u32AreaId == 4 || _u32AreaId == 0 || !fn_bLevelHasTransitionMemory())
    {
        for (i = 0; i < u32NbLinks; i++)
        {
            *(int*)pstOldLinkPointers->pPtrAddress = pstOldLinkPointers->pPtrOldValue;
            pstOldLinkPointers++;
        }
    }
    else
    {
        for (i = 0; i < u32NbLinks; i++)
        {
            if (*(char**)pstOldLinkPointers->pPtrAddress >= g_a_pcAreaBasePointers[_u32AreaId] && *(char**)pstOldLinkPointers->pPtrAddress <= g_a_pcEndOfArea[_u32AreaId])
                *(int*)pstOldLinkPointers->pPtrAddress = pstOldLinkPointers->pPtrOldValue;
            pstOldLinkPointers++;
        }
    }

    _fn_vDeallocator(g_a_pcAreaBasePointers[_u32AreaId]);
    if (g_a_stOldLinkPointers[_u32AreaId].pstOldLinks != NULL)
        _fn_vDeallocator(g_a_stOldLinkPointers[_u32AreaId].pstOldLinks);
    g_a_pcAreaBasePointers[_u32AreaId] = NULL;
    g_a_stOldLinkPointers[_u32AreaId].pstOldLinks = NULL;
}

char* MNC_fn_pcLoadArea(char* _szAreaName, unsigned int _u32AreaId)
{

    HMU_fn_vSetMemoriesInBinaryMode();

    return MNC_fn_pcLoadAreaWithAllocator(_szAreaName, _u32AreaId, MNC_fn_pvDefaultAllocator);
}

void MNC_fn_pcUnLoadArea(unsigned int _u32AreaId)
{
    HMU_fn_vSetMemoriesInBinaryMode();
    MNC_fn_vUnLoadAreaWithDeallocator(_u32AreaId, MNC_fn_vDefaultDeallocator);
}
