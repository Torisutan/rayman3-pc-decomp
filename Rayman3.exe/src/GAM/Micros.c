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

int fn_s32ObjectTypeAnimationVX(int s32_ObjectId)
{
    struct _stVector st_Answer;
    int s32_Answer;

    st_Answer.f32x = 0.0f;
    fn_bObjectTypeAnimationVelocity(s32_ObjectId, -1, &st_Answer);
    s32_Answer = st_Answer.f32x * 65536.0f;
    return s32_Answer;
}

int fn_s32ObjectTypeAnimationVY(int s32_ObjectId)
{
    struct _stVector st_Answer;
    int s32_Answer;

    st_Answer.f32y = 0.0f;
    fn_bObjectTypeAnimationVelocity(s32_ObjectId, -1, &st_Answer);
    s32_Answer = st_Answer.f32y * 65536.0f;
    return s32_Answer;
}

int fn_s32ObjectTypeAnimationVZ(int s32_ObjectId)
{
    struct _stVector st_Answer;
    int s32_Answer;

    st_Answer.f32z = 0.0f;
    fn_bObjectTypeAnimationVelocity(s32_ObjectId, -1, &st_Answer);
    s32_Answer = st_Answer.f32z * 65536.0f;
    return s32_Answer;
}

int fn_bObjectTypeAnimationLinkBis(int s32_Unused, int s32_ObjectId, int s32_MicroId)
{
    return fn_bObjectTypeAnimationLink(s32_Unused, s32_MicroId);
}

int fn_bObjectTypeMusicInfo(int s32_ObjectId, int s32_Unused, char* pch_String, int s32_Size)
{
    sprintf(pch_String, "Object type music n\xb0 %d\n", s32_ObjectId);
    return 1;
}

int fn_bObjectTypeAmbianceInfo(int s32_ObjectId, int s32_Unused, char* pch_Buffer, int s32_Size)
{
    sprintf(pch_Buffer, "Object type ambiance n\xb0 %d\n", s32_ObjectId);
    return 1;
}

void GAM_fn_vSaveBlockEventSlotMemory(struct _SND_tdstBlockEvent* pst_BlockEvent, int s32_Index)
{
    ga_pstBlockEventSlotMemory[s32_Index] = (int)pst_BlockEvent;
}

struct _SND_tdstBlockEvent* GAM_p_stGetBlockEventSlotMemory(int s32_Index)
{
    return (struct _SND_tdstBlockEvent*)ga_pstBlockEventSlotMemory[s32_Index];
}
