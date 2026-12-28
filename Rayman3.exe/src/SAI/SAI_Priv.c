#include <stddef.h>
#include <string.h>
#include "AI.h"
#include "ERM.h"
#include "GAM.h"
#include "HMU.h"
#include "IPT.h"
#include "MMG.h"
#include "SAI.h"
#include "LDR/Specif/u_memory.h"
#include "SAI/ErmSai.h"
#include "SAI/Sai_str.h"
#include "SAI/SAI_Priv.h"

void __cdecl SAI_fn_vIsolateAllListEntryByMemoryLevel( struct SAI_tdstInternalStructure_ *p_stInternalStructure, unsigned char ucMemoryLevel);
unsigned char __cdecl SAI_fn_ucComputeBitPosition(unsigned char _ucMask);

unsigned char g_ucSAIModuleId = C_ucModuleNotInitialized;

void SAI_fn_vFirstInit(void)
{
    if (g_ucSAIModuleId == 255)
        g_ucSAIModuleId = Erm_fn_ucInitErrMsg();
    SAI_g_stInternalStructure.p_stFirstEntry = NULL;
    SAI_g_stInternalStructure.p_stLastEntry = NULL;
}

void FUN_0058eeb0(void)
{
    SAI_fn_vIsolateAllListEntryByMemoryLevel(&SAI_g_stInternalStructure, HMU_fn_ucGetLevelNormalMemoryBlock());
}

struct SAI_tdstListEntry_ * __cdecl SAI_fn_hCreateAListEntry(void)
{
    struct SAI_tdstListEntry_ * hListEntry;

    hListEntry = (struct SAI_tdstListEntry_ *)HMU_fn_p_vMalloc(sizeof(struct SAI_tdstListEntry_), 1);
    if (hListEntry==NULL)
        M_SAIFatalError(E_uwSAI_CreateAListEntry);
    memset(hListEntry,0,sizeof(struct SAI_tdstListEntry_));

    hListEntry->ucMemoryLevel = HMU_fn_ucGetActualNormalMemoryBlockUsed();

    return(hListEntry);
}

void __cdecl SAI_fn_vIsolateAllListEntryByMemoryLevel(
    struct SAI_tdstInternalStructure_ *p_stInternalStructure, unsigned char ucMemoryLevel)
{
    struct SAI_tdstListEntry_ *p_stPreviousListEntry = NULL;
    struct SAI_tdstListEntry_ *p_stListEntry         = p_stInternalStructure->p_stFirstEntry;

    while (p_stListEntry)
    {
        if (p_stListEntry->ucMemoryLevel == ucMemoryLevel)
        {

            if (p_stPreviousListEntry)
                p_stPreviousListEntry->p_stNextEntry = p_stListEntry->p_stNextEntry;
            else
                p_stInternalStructure->p_stFirstEntry = p_stListEntry->p_stNextEntry;

            if (p_stListEntry->p_stNextEntry == NULL)
                p_stInternalStructure->p_stLastEntry = p_stPreviousListEntry;
        }
        else
            p_stPreviousListEntry = p_stListEntry;

        p_stListEntry = p_stListEntry->p_stNextEntry;
    }
}

struct SAI_tdstListEntry_* fn_hSearchAnElementInList(struct SAI_tdstInternalStructure_* p_stInternalStructure, void* p_vData, unsigned short eUserFlags)
{
    struct SAI_tdstListEntry_* hListEntry;

    hListEntry = p_stInternalStructure->p_stFirstEntry; while (hListEntry != NULL)
    {
        if (hListEntry->p_vDataPointer == p_vData && (hListEntry->eFlags & 0x3ff) == eUserFlags)
            return hListEntry;

        hListEntry = hListEntry->p_stNextEntry;
    }

    return NULL;
}

unsigned char SAI_fn_bFreeAnElementFromList(struct SAI_tdstInternalStructure_* p_stInternalStructure, void* p_stData, unsigned short eUserFlags)
{
    struct SAI_tdstListEntry_* p_stPreviousListEntry = NULL;
    struct SAI_tdstListEntry_* p_stListEntry = p_stInternalStructure->p_stFirstEntry;
    unsigned char bFound = 0;

    eUserFlags = SAI_fn_eVerifyFlags(eUserFlags);

    while (p_stListEntry != NULL)
    {
        if (p_stListEntry->p_vDataPointer == p_stData && (p_stListEntry->eFlags & 0x3ff) == eUserFlags)
        {
            bFound = 1;
            break;
        }
        p_stPreviousListEntry = p_stListEntry;
        p_stListEntry = p_stListEntry->p_stNextEntry;
    }

    if (bFound)
    {
        if (p_stPreviousListEntry) p_stPreviousListEntry->p_stNextEntry = p_stListEntry->p_stNextEntry;
        else p_stInternalStructure->p_stFirstEntry = p_stListEntry->p_stNextEntry;

        if (p_stListEntry->p_stNextEntry == NULL)
            p_stInternalStructure->p_stLastEntry = p_stPreviousListEntry;
    }

    return bFound;
}

unsigned char __cdecl SAI_fn_bInsertAnElementInList(
    struct SAI_tdstInternalStructure_ *p_stInternalStructure,
    void *p_stData, unsigned int ulSizeOfData,
    SAI_tdeFlags eTypeOfData, SAI_tdeFlags eUserFlags)
{
    unsigned char bReturn = TRUE;
    struct SAI_tdstListEntry_ * hListEntry;
    unsigned short uwBlocId;
    void *p_vBeginBloc;

    eUserFlags = SAI_fn_eVerifyFlags(eUserFlags);
    if ((hListEntry = fn_hSearchAnElementInList(p_stInternalStructure, p_stData, eUserFlags)) == NULL)
    {
        hListEntry = SAI_fn_hCreateAListEntry();

        if (eTypeOfData == SAI_eType1)
        {
            hListEntry->p_stNextEntry = NULL;
            if (p_stInternalStructure->p_stLastEntry != NULL)
                p_stInternalStructure->p_stLastEntry->p_stNextEntry = hListEntry;
            else
                p_stInternalStructure->p_stFirstEntry = hListEntry;
            p_stInternalStructure->p_stLastEntry = hListEntry;
        }
        else
        {
            hListEntry->p_stNextEntry = p_stInternalStructure->p_stFirstEntry;
            p_stInternalStructure->p_stFirstEntry = hListEntry;
            if (p_stInternalStructure->p_stLastEntry == NULL)
                p_stInternalStructure->p_stLastEntry = hListEntry;
        }
    }

    hListEntry->p_vDataPointer = p_stData;

    switch (eTypeOfData)
    {
     case SAI_eType8:
        hListEntry->eFlags = (SAI_tdeFlags)(eUserFlags | SAI_eType8);
        hListEntry->uData.ucCharData = *(unsigned char *)p_stData;
        break;
     case SAI_eType16:
        hListEntry->eFlags = (SAI_tdeFlags)(eUserFlags | SAI_eType16);
        hListEntry->uData.uwShortData = *(unsigned short *)p_stData;
        break;
     case SAI_eType32:
        hListEntry->eFlags = (SAI_tdeFlags)(eUserFlags | SAI_eType32);
        hListEntry->uData.ulLongData = *(unsigned long *)p_stData;
        break;
     case SAI_eType64:
        hListEntry->eFlags = (SAI_tdeFlags)(eUserFlags | SAI_eType64);
        hListEntry->uData.i64Long64Data = *(tdLong64 *)p_stData;
        break;
     case SAI_eTypePointer:
        hListEntry->eFlags = (SAI_tdeFlags)(eUserFlags | SAI_eTypePointer);
        if (*(void **)p_stData != NULL)
        {
            Mmg_fn_vWhereIs(*(void **)p_stData, &uwBlocId, &p_vBeginBloc);
            hListEntry->uData.stPointerData.uwBlocAndModuleID = uwBlocId;
            if (uwBlocId == 0xffff)
                hListEntry->uData.stPointerData.p_vPointer = (void *)*(long *)p_stData;
            else
                hListEntry->uData.stPointerData.p_vPointer =
                    (void *)((*(long *)p_stData) - (long)p_vBeginBloc);
        }
        else
        {
            hListEntry->uData.stPointerData.uwBlocAndModuleID = 0xffff;
            hListEntry->uData.stPointerData.p_vPointer = NULL;
        }
        break;
     case SAI_eTypeXX:
        hListEntry->eFlags = (SAI_tdeFlags)(eUserFlags | SAI_eTypeXX);
        if (hListEntry->uData.stArrayData.p_ucPointer == NULL)
        {
            hListEntry->uData.stArrayData.p_ucPointer = (unsigned char *)HMU_fn_p_vMalloc((ulSizeOfData + 15) / 16 * 16, 1);
            if (hListEntry->uData.stArrayData.p_ucPointer == NULL)
            {
                M_SAIFatalError(E_uwSAI_CreateAListEntry);
            }
            hListEntry->uData.stArrayData.ulArraySize = ulSizeOfData;
        }
        if (hListEntry->uData.stArrayData.ulArraySize == ulSizeOfData)
            memcpy(hListEntry->uData.stArrayData.p_ucPointer, (char *)p_stData, ulSizeOfData);
        else
        {
            M_SAIFatalError(E_uwSAI_ArrayCantChangeSize);
        }
        break;
     case SAI_eType1:
        hListEntry->eFlags = (SAI_tdeFlags)(eUserFlags | SAI_eType1);
        hListEntry->uData.stBooleanData.ucBitPosition =
            SAI_fn_ucComputeBitPosition((unsigned char)ulSizeOfData);
        hListEntry->uData.stBooleanData.ucCharData =
            (unsigned char)((unsigned char)ulSizeOfData & *(unsigned char *)p_stData);
        break;
     default:
        bReturn = FALSE;
        break;
    }

    return bReturn;
}

unsigned char SAI_fn_bRestoreAnElementFromList(struct SAI_tdstListEntry_* hListEntry)
{
    unsigned char bReturn = TRUE;

    switch (hListEntry->eFlags & C_TypesFlags)
    {
    case SAI_eType8:
        *(char*)hListEntry->p_vDataPointer = hListEntry->uData.ucCharData;
        break;
    case SAI_eType16:
        *(short*)hListEntry->p_vDataPointer = hListEntry->uData.uwShortData;
        break;
    case SAI_eType32:
        *(long*)hListEntry->p_vDataPointer = hListEntry->uData.ulLongData;
        break;
    case SAI_eType64:
        *(tdLong64*)hListEntry->p_vDataPointer = hListEntry->uData.i64Long64Data;
        break;
    case SAI_eTypePointer:
        *(void**)hListEntry->p_vDataPointer = hListEntry->uData.stPointerData.p_vPointer;
        break;
    case SAI_eTypeXX:
        memcpy((char*)hListEntry->p_vDataPointer, hListEntry->uData.stArrayData.p_ucPointer, hListEntry->uData.stArrayData.ulArraySize);
        break;
    case SAI_eType1:
        *(char*)hListEntry->p_vDataPointer &= ~hListEntry->uData.stBooleanData.ucCharData;
        *(char*)hListEntry->p_vDataPointer |= hListEntry->uData.stBooleanData.ucCharData;
        break;
    default:
        bReturn = FALSE;
        break;
    }

    return bReturn;
}

unsigned char SAI_fn_bInitAllTableWhen(struct SAI_tdstInternalStructure_* p_stInternalStructure, unsigned short eUserFlags)
{
    struct SAI_tdstListEntry_* hListEntry;

    hListEntry = p_stInternalStructure->p_stFirstEntry;
    while (hListEntry)
    {
        if ((eUserFlags & hListEntry->eFlags) == eUserFlags)
            SAI_fn_bRestoreAnElementFromList(hListEntry);
        hListEntry = hListEntry->p_stNextEntry;
    }

    return 1;
}

unsigned char __cdecl SAI_fn_ucComputeBitPosition(unsigned char _ucMask)
{
    unsigned char ucPos = 0;

    for (ucPos = 0; ucPos < 8; ucPos++) {
        if (_ucMask & 1)
            return ucPos;
        _ucMask >>= 1;
    }

    return 10;
}
