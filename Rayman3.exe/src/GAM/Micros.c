#include <stddef.h>
#include <string.h>
#include <stdio.h>
#include <math.h>
#include "AI.h"
#include "GAM.h"
#include "MTH.h"
#include "MAT.h"
#include "COL.h"
#include "GEO.h"
#include "GMT.h"
#include "IPT.h"
#include "MEC.h"
#include "SCT.h"
#include "SVG.h"
#include "GMT/GmtMacro.h"
#include "LDR/Specif/u_memory.h"
#include "LDR/Specif/u_string.h"

struct _tdstAllRetObjectSound {
    int (*X)(int);
    int (*Y)(int);
    int (*Z)(int);
    int (*VX)(int);
    int (*VY)(int);
    int (*VZ)(int);
    unsigned char (*REVERB)(int);
    void (*ExtraCoef)(int, union _SND_tduRefEvt, int*, int*, int*);
    int (*Switch)(int, int);
    int (*MicroLink)(int, int);
    int (*pfnPosition)(int, int, struct _stVector*);
    int (*pfnVelocity)(int, int, struct _stVector*);
    int (*pfnMicroLink)(int, int, int);
    int (*pfnRollOff)(int, int, struct _RollOffParam*);
    int (*pfnInfo)(int, int, char*, int);
};

__inline struct HIE_tdstSuperObject_* fn_hGetActorInline(int s32_ObjectId)
{
    struct HIE_tdstSuperObject_* h_Object;
    struct HIE_tdstSuperObject_* h_Answer;

    h_Answer = NULL;
    if (s32_ObjectId != 0 && s32_ObjectId != -1)
    {
        for (h_Object = (struct HIE_tdstSuperObject_*)s32_ObjectId; h_Object != NULL; h_Object = h_Object->hFatherDyn)
        {
            if (h_Object->ulTypeOfLinkedObject == 2)
            {
                h_Answer = h_Object;
                break;
            }
        }
    }
    return h_Answer;
}

unsigned char fn_u8RetObjectReverbNull(int s32_ObjectId)
{
    return 0;
}

void fn_vRetObjectExtraCoefNull(int s32_Unused, union _SND_tduRefEvt u_Unused, int* pr_Pitch, int* pr_Pan, int* pr_Vol)
{
    if (pr_Pitch != NULL)
        *pr_Pitch = 0x10000;
    if (pr_Pan != NULL)
        *pr_Pan = 0x400000;
    if (pr_Vol != NULL)
        *pr_Vol = 0x400000;
}

int fn_bRetObjectLinkNull(int s32_ObjectId, int s32_MicroId)
{
    return 1;
}

int fn_bRetObjectLinkBisNull(int s32_ObjectId, int s32_MicroId, int s32_InfoId)
{
    return 1;
}

struct HIE_tdstSuperObject_* fn_hGetSuperObjectActorHandle(int s32_ObjectId)
{
    struct HIE_tdstSuperObject_* h_Object;
    struct HIE_tdstSuperObject_* h_Answer;

    h_Answer = NULL;
    if (s32_ObjectId != 0 && s32_ObjectId != -1)
    {
        for (h_Object = (struct HIE_tdstSuperObject_*)s32_ObjectId; h_Object != NULL; h_Object = h_Object->hFatherDyn)
        {
            if (h_Object->ulTypeOfLinkedObject == 2)
            {
                h_Answer = h_Object;
                break;
            }
        }
    }
    return h_Answer;
}

void GAM_fn_vSaveBlockEventSlotMemory(struct _SND_tdstBlockEvent* pst_BlockEvent, int s32_Index)
{
    ga_pstBlockEventSlotMemory[s32_Index] = (int)pst_BlockEvent;
}

struct _SND_tdstBlockEvent* GAM_p_stGetBlockEventSlotMemory(int s32_Index)
{
    return (struct _SND_tdstBlockEvent*)ga_pstBlockEventSlotMemory[s32_Index];
}
