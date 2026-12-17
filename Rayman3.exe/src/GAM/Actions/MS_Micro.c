#include <stddef.h>
#include <string.h>
#include "AI.h"
#include "MTH.h"
#include "GAM.h"
#include "MAT.h"
#include "ERM.h"
#include "GEO.h"
#include "TMR.h"
#include "GMT.h"
#include "HMU.h"
#include "IPT.h"
#include "MEC.h"
#include "SCT.h"
#include "PLD.h"
#include "SPO.h"
#include "LDR/Specif/u_memory.h"

struct tdstIndexMicros_ {
    struct tdstIndexMicros_* hNextBrotherDyn;
    struct tdstIndexMicros_* hPrevBrotherDyn;
    struct LST2_tdstAnchorToMIC_tdxHandleToMicroDyn* hFatherDyn;
    int lIndex;
    struct tdstEngineObject_* hMicroObj;
};

struct _tdstAllRetMicroSound {
    int (*X)(int);
    int (*Y)(int);
    int (*Z)(int);
    int (*VX)(int);
    int (*VY)(int);
    int (*VZ)(int);
    int (*DNX)(int);
    int (*DNY)(int);
    int (*DNZ)(int);
    int (*DTX)(int);
    int (*DTY)(int);
    int (*DTZ)(int);
    int (*Filtre)(int);
    int (*pfnPosition)(int, struct _stVector*);
    int (*pfnVelocity)(int, struct _stVector*);
    int (*pfnNormal)(int, struct _stVector*);
    int (*pfnTangent)(int, struct _stVector*);
};

struct LST2_tdstAnchorToMIC_tdxHandleToMicroDyn {
    struct tdstIndexMicros_* hFirstElementDyn;
    struct tdstIndexMicros_* hLastElementDyn;
    int lNumberOfElementsDyn;
};

struct tdstIndexMicrosList_ {
    struct LST2_tdstAnchorToMIC_tdxHandleToMicroDyn hMicrosList;
};

struct tdstIndexMicrosList_ g_stIndexMicrosList;

__inline int fn_bGetMicroPosition(int s32_ObjectId, struct _stVector* pst_Vector);

__inline int fn_bGetMicroPosition(int s32_ObjectId, struct _stVector* pst_Vector);

static __inline struct MTH3D_tdstVector_ fn_stClampVector(struct MTH3D_tdstVector_* p_stVector)
{
    struct MTH3D_tdstVector_ stResult;
    stResult.xX = 0.0f;
    if (p_stVector != NULL)
    {
        stResult.xX = fn_rClampValue(p_stVector->xX);
        stResult.xY = fn_rClampValue(p_stVector->xY);
        stResult.xZ = fn_rClampValue(p_stVector->xZ);
    }
    return stResult;
}

static __inline int fn_bGetMicroPosition(int s32_ObjectId, struct _stVector* pst_Vector)
{
    MSMicroVector st_Vertex;
    struct HIE_tdstSuperObject_* h_SuperObj;
    int b_Answer;
    struct tdstEngineObject_* h_Micro;

    b_Answer = 0;
    if (pst_Vector != NULL)
    {
        h_Micro = fn_hReturnHandleMicroFromIndex(s32_ObjectId);
        if (h_Micro != NULL)
        {
            h_SuperObj = fn_h_StandardGameGetSuperObject(h_Micro->h_StandardGame);
            if (h_SuperObj != NULL)
            {
                st_Vertex.i[0] = ((int*)&h_SuperObj->hGlobalMatrix->stTransformMatrix.stCol_3)[0]; st_Vertex.i[1] = ((int*)&h_SuperObj->hGlobalMatrix->stTransformMatrix.stCol_3)[1]; st_Vertex.i[2] = ((int*)&h_SuperObj->hGlobalMatrix->stTransformMatrix.stCol_3)[2];
                pst_Vector->f32x = st_Vertex.v.xX;
                pst_Vector->f32y = st_Vertex.v.xY;
                pst_Vector->f32z = st_Vertex.v.xZ;
                b_Answer = 1;
            }
        }
    }
    return b_Answer;
}

void fn_vMicroFree(struct tdstEngineObject_* p_stObject)
{
    if (!p_stObject) {
        Erm_fn_ClearLastError(0); Erm_fn_v_UpdateLastError(48, g_ucGameModuleId, 0, 14, -1, 255, 255, NULL);
    }
    if (!p_stObject->h_Micro) {
        Erm_fn_ClearLastError(0); Erm_fn_v_UpdateLastError(48, g_ucGameModuleId, 0, 15, -1, 255, 255, NULL);
    }
}

void fn_vMicroDesinit(struct tdstEngineObject_* p_stObject)
{
    if (!p_stObject) {
        Erm_fn_ClearLastError(0); Erm_fn_v_UpdateLastError(48, g_ucGameModuleId, 0, 14, -1, 255, 255, NULL);
    }
    if (!p_stObject->h_Micro) {
        Erm_fn_ClearLastError(0); Erm_fn_v_UpdateLastError(48, g_ucGameModuleId, 0, 15, -1, 255, 255, NULL);
    }
}

void fn_vMicroSetActivationFlag(struct tdstEngineObject_* hEngObj, struct tdstMicro_* h_MS_Micro, unsigned char _bActive)
{
    if (_bActive)
    {
        if (!h_MS_Micro->bIsActive)
        {
            fn_vAddMicro(hEngObj);
        }
    }
    else
    {
        if (h_MS_Micro->bIsActive)
        {
            fn_vDeleteMicro(hEngObj);
        }
    }

    h_MS_Micro->bIsActive = _bActive;
}

struct tdstEngineObject_* fn_hReturnHandleMicroFromIndex(int lIndex)
{
    struct tdstIndexMicros_* hMicro;

    for (hMicro = g_stIndexMicrosList.hMicrosList.hFirstElementDyn; hMicro != NULL; hMicro = hMicro->hNextBrotherDyn)
        if (hMicro->lIndex == lIndex)
            return hMicro->hMicroObj;
    return NULL;
}

int fn_rGetMicroVelocityX(int s32_ObjectId)
{
    struct _stVector st_Vector;
    int r_Answer;
    r_Answer = 0;
    if (fn_bGetMicroVelocity(s32_ObjectId, &st_Vector)) {
        r_Answer = (int)(st_Vector.f32x * 65536.0f);
    }
    return r_Answer;
}

int fn_rGetMicroVelocityY(int s32_ObjectId)
{
    struct _stVector st_Vector;
    int r_Answer;
    r_Answer = 0;
    if (fn_bGetMicroVelocity(s32_ObjectId, &st_Vector)) {
        r_Answer = (int)(st_Vector.f32y * 65536.0f);
    }
    return r_Answer;
}

int fn_rGetMicroVelocityZ(int s32_ObjectId)
{
    struct _stVector st_Vector;
    int r_Answer;
    r_Answer = 0;
    if (fn_bGetMicroVelocity(s32_ObjectId, &st_Vector)) {
        r_Answer = (int)(st_Vector.f32z * 65536.0f);
    }
    return r_Answer;
}

int fn_rGetMicroNormalX(int s32_ObjectId)
{
    struct _stVector st_Vector;
    int r_Answer;
    r_Answer = 0;
    if (fn_bGetMicroNormal(s32_ObjectId, &st_Vector)) {
        r_Answer = (int)(st_Vector.f32x * 65536.0f);
    }
    return r_Answer;
}

int fn_rGetMicroNormalY(int s32_ObjectId)
{
    struct _stVector st_Vector;
    int r_Answer;
    r_Answer = 0;
    if (fn_bGetMicroNormal(s32_ObjectId, &st_Vector)) {
        r_Answer = (int)(st_Vector.f32y * 65536.0f);
    }
    return r_Answer;
}

int fn_rGetMicroNormalZ(int s32_ObjectId)
{
    struct _stVector st_Vector;
    int r_Answer;
    r_Answer = 0;
    if (fn_bGetMicroNormal(s32_ObjectId, &st_Vector)) {
        r_Answer = (int)(st_Vector.f32z * 65536.0f);
    }
    return r_Answer;
}

int fn_rGetMicroTangentX(int s32_ObjectId)
{
    struct _stVector st_Vector;
    int r_Answer;
    r_Answer = 0;
    if (fn_bGetMicroTangent(s32_ObjectId, &st_Vector)) {
        r_Answer = (int)(st_Vector.f32x * 65536.0f);
    }
    return r_Answer;
}

int fn_rGetMicroTangentY(int s32_ObjectId)
{
    struct _stVector st_Vector;
    int r_Answer;

    r_Answer = 0;
    if (fn_bGetMicroTangent(s32_ObjectId, &st_Vector)) {
        r_Answer = st_Vector.f32y * 65536.0f;
    }
    return r_Answer;
}

int fn_rGetMicroTangentZ(int s32_ObjectId)
{
    struct _stVector st_Vector;
    int r_Answer;

    r_Answer = 0;
    if (fn_bGetMicroTangent(s32_ObjectId, &st_Vector)) {
        r_Answer = (int)(st_Vector.f32z * 65536.0f);
    }
    return r_Answer;
}

int RetMicroSonoreFILTRE(void)
{
    return 0;
}

void fn_vAddMicro(struct tdstEngineObject_* hEngObj)
{
    struct tdstIndexMicros_* hMicro;

    hMicro = (struct tdstIndexMicros_*)HMU_fn_p_vMalloc(sizeof(struct tdstIndexMicros_), 0);
    hMicro->hNextBrotherDyn = NULL; hMicro->hPrevBrotherDyn = NULL; hMicro->hFatherDyn = NULL;
    hMicro->lIndex = SND_fn_lCreateMicroSound();
    hMicro->hMicroObj = hEngObj;
    if (hMicro->hNextBrotherDyn != NULL) { hMicro->hNextBrotherDyn->hPrevBrotherDyn = hMicro->hPrevBrotherDyn; } if (hMicro->hPrevBrotherDyn != NULL) { hMicro->hPrevBrotherDyn->hNextBrotherDyn = hMicro->hNextBrotherDyn; } if (hMicro->hFatherDyn != NULL) { hMicro->hFatherDyn->lNumberOfElementsDyn--; if (hMicro->hFatherDyn->hFirstElementDyn == hMicro) { hMicro->hFatherDyn->hFirstElementDyn = hMicro->hNextBrotherDyn; } { struct tdstIndexMicros_** ppLast = &hMicro->hFatherDyn->hLastElementDyn; if (hMicro->hFatherDyn->hLastElementDyn == hMicro) { *ppLast = hMicro->hPrevBrotherDyn; } } } hMicro->hNextBrotherDyn = NULL; hMicro->hPrevBrotherDyn = NULL; hMicro->hFatherDyn = NULL; hMicro->hNextBrotherDyn = NULL; hMicro->hPrevBrotherDyn = g_stIndexMicrosList.hMicrosList.hLastElementDyn; hMicro->hFatherDyn = &g_stIndexMicrosList.hMicrosList; if (g_stIndexMicrosList.hMicrosList.hFirstElementDyn == NULL) { g_stIndexMicrosList.hMicrosList.hFirstElementDyn = hMicro; } else { g_stIndexMicrosList.hMicrosList.hLastElementDyn->hNextBrotherDyn = hMicro; } g_stIndexMicrosList.hMicrosList.hLastElementDyn = hMicro; g_stIndexMicrosList.hMicrosList.lNumberOfElementsDyn++;
    hEngObj->h_Micro->bIsActive = 1;
}

void fn_vDeleteMicro(struct tdstEngineObject_* _hEngObj)
{
    struct tdstIndexMicros_* hCurrentMicro;
    struct tdstIndexMicros_* hMicro;

    hMicro = NULL;
    for (hCurrentMicro = g_stIndexMicrosList.hMicrosList.hFirstElementDyn; hCurrentMicro != NULL; hCurrentMicro = hCurrentMicro->hNextBrotherDyn)
    {
        if (hCurrentMicro->hMicroObj == _hEngObj)
            hMicro = hCurrentMicro;
    }
    if (hMicro != NULL)
    {
        SND_fn_vDestroyMicroSound(hMicro->lIndex);
        if (hMicro->hNextBrotherDyn != NULL) { hMicro->hNextBrotherDyn->hPrevBrotherDyn = hMicro->hPrevBrotherDyn; } if (hMicro->hPrevBrotherDyn != NULL) { hMicro->hPrevBrotherDyn->hNextBrotherDyn = hMicro->hNextBrotherDyn; } if (hMicro->hFatherDyn != NULL) { hMicro->hFatherDyn->lNumberOfElementsDyn--; if (hMicro->hFatherDyn->hFirstElementDyn == hMicro) { hMicro->hFatherDyn->hFirstElementDyn = hMicro->hNextBrotherDyn; } { struct tdstIndexMicros_** ppLast = &hMicro->hFatherDyn->hLastElementDyn; if (hMicro->hFatherDyn->hLastElementDyn == hMicro) { *ppLast = hMicro->hPrevBrotherDyn; } } } hMicro->hNextBrotherDyn = NULL; hMicro->hPrevBrotherDyn = NULL; hMicro->hFatherDyn = NULL;
        _hEngObj->h_Micro->bIsActive = 0;
    }
}

void fn_vInitMicrosFunction(void)
{
    struct _tdstAllRetMicroSound st_pfnRetMicroSound;

    memset(&st_pfnRetMicroSound, 0, sizeof(st_pfnRetMicroSound));
    st_pfnRetMicroSound.X = fn_rGetMicroCoordinateX;
    st_pfnRetMicroSound.Y = fn_rGetMicroCoordinateY;
    st_pfnRetMicroSound.Z = fn_rGetMicroCoordinateZ;
    st_pfnRetMicroSound.VX = fn_rGetMicroVelocityX;
    st_pfnRetMicroSound.VY = fn_rGetMicroVelocityY;
    st_pfnRetMicroSound.VZ = fn_rGetMicroVelocityZ;
    st_pfnRetMicroSound.DNX = fn_rGetMicroNormalX;
    st_pfnRetMicroSound.DNY = fn_rGetMicroNormalY;
    st_pfnRetMicroSound.DNZ = fn_rGetMicroNormalZ;
    st_pfnRetMicroSound.DTX = fn_rGetMicroTangentX;
    st_pfnRetMicroSound.DTY = fn_rGetMicroTangentY;
    st_pfnRetMicroSound.DTZ = fn_rGetMicroTangentZ;
    st_pfnRetMicroSound.Filtre = (int (*)(int))RetMicroSonoreFILTRE;
    st_pfnRetMicroSound.pfnPosition = fn_bGetMicroPosition;
    st_pfnRetMicroSound.pfnVelocity = fn_bGetMicroVelocity;
    st_pfnRetMicroSound.pfnNormal = fn_bGetMicroNormal;
    st_pfnRetMicroSound.pfnTangent = fn_bGetMicroTangent;

    SND_fn_vSetRetMicroSound(&st_pfnRetMicroSound);
    g_stIndexMicrosList.hMicrosList.hFirstElementDyn = NULL; g_stIndexMicrosList.hMicrosList.hLastElementDyn = NULL; g_stIndexMicrosList.hMicrosList.lNumberOfElementsDyn = 0;
}

void GAM_fn_vChangeCharacterForMicro(struct HIE_tdstSuperObject_* _hCharacter)
{
    g_stIndexMicrosList.hMicrosList.hFirstElementDyn->hMicroObj = _hCharacter->hLinkedObject.p_stCharacter;
}

unsigned int fn_ulMSWaySizeOf(void)
{
    return(sizeof(struct tdstMSWay_));
}
