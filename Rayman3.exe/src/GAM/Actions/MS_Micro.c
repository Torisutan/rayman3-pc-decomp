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
#include "LST.h"
#include "MEC.h"
#include "SCT.h"
#include "PLD.h"
#include "SPO.h"
#include "LDR/Specif/u_memory.h"
#include "SND.h"
#include "POS.h"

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

struct tdstMicro_* fn_h_MicroRealAlloc();
unsigned char fn_bMicroGetActivationFlag(struct tdstMicro_* h_MS_Micro);
void fn_vAddMicro(struct tdstEngineObject_* hEngObj);
void fn_vDeleteMicro(struct tdstEngineObject_* _hEngObj);
int fn_bGetMicroPosition(int s32_ObjectId, struct _stVector* pst_Vector);
int fn_rGetMicroCoordinateX(int s32_ObjectId);
int fn_rGetMicroCoordinateY(int s32_ObjectId);
int fn_rGetMicroCoordinateZ(int s32_ObjectId);
int fn_bGetMicroVelocity(int s32_ObjectId, struct _stVector *pst_Vector);
int fn_rGetMicroVelocityX(int s32_ObjectId);
int fn_rGetMicroVelocityY(int s32_ObjectId);
int fn_rGetMicroVelocityZ(int s32_ObjectId);
int fn_bGetMicroNormal(int s32_ObjectId, struct _stVector* pst_Vector);
int fn_rGetMicroNormalX(int s32_ObjectId);
int fn_rGetMicroNormalY(int s32_ObjectId);
int fn_rGetMicroNormalZ(int s32_ObjectId);
int fn_bGetMicroTangent(int s32_ObjectId, struct _stVector* pst_Vector);
int fn_rGetMicroTangentX(int s32_ObjectId);
int fn_rGetMicroTangentY(int s32_ObjectId);
int fn_rGetMicroTangentZ(int s32_ObjectId);
int RetMicroSonoreFILTRE(void);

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

void fn_vMicroFree(struct tdstEngineObject_* p_stObject)
{
    if (!p_stObject) {
        Erm_fn_ClearLastError(0); Erm_fn_v_UpdateLastError(48, g_ucGameModuleId, 0, 14, -1, 255, 255, NULL);
    }
    if (!p_stObject->h_Micro) {
        Erm_fn_ClearLastError(0); Erm_fn_v_UpdateLastError(48, g_ucGameModuleId, 0, 15, -1, 255, 255, NULL);
    }
}

void fn_vMicroAlloc(struct tdstEngineObject_ *p_stObject)
{
	struct MTH3D_tdstVector_ stI, stJ, stK;

	if (p_stObject==NULL)
		M_GameFatalError(E_uwGameMiniStructObjectNull);

	if (p_stObject->h_Micro!=NULL)
		M_GameFatalError(E_uwGameMiniStructAllocAlreadyAlloc);

	p_stObject->h_Micro = fn_h_MicroRealAlloc();



	MTH3D_M_vSetVectorElements(&stJ, MTH_C_MinusONE, MTH_C_ZERO, MTH_C_ZERO);
	MTH3D_M_vSetBaseKVector(&stK);
	if (p_stObject -> h_Cineinfo != NULL)
	{

		MTH3D_M_vSetVectorElements(&stI, MTH_C_ZERO, MTH_C_MinusONE, MTH_C_ZERO);
	}
	else
	{

		MTH3D_M_vSetVectorElements(&stI, MTH_C_ZERO, MTH_C_ONE, MTH_C_ZERO);
	}
	POS_fn_vSetRotationMatrix(p_stObject->h_Micro->hMicroMatrix, &stI, &stJ, &stK);

}

struct tdstMicro_* fn_h_MicroRealAlloc()
{
   struct tdstMicro_* h_MS_Micro;

   h_MS_Micro = (struct tdstMicro_*)M_p_GameMallocInHLM(fn_ulMicroSizeOf());
   h_MS_Micro->hMicroMatrix = GEO_fn_hCreateMatrix();
   return(h_MS_Micro);
}

void fn_vMicroInit(struct tdstEngineObject_* p_stObject, enum tdeObjectTreeInit_ eObjectInit)
{
    if (!p_stObject) {
        Erm_fn_ClearLastError(0); Erm_fn_v_UpdateLastError(48, g_ucGameModuleId, 0, 14, -1, 255, 255, NULL);
    }
    if (!p_stObject->h_Micro) {
        Erm_fn_ClearLastError(0); Erm_fn_v_UpdateLastError(48, g_ucGameModuleId, 0, 15, -1, 255, 255, NULL);
    }

    switch (eObjectInit)
    {
    case OTI_MapLoaded:
    case OTI_ReinitTheMap:
        if (fn_bMicroGetActivationFlag(p_stObject->h_Micro))
            fn_vAddMicro(p_stObject);
        break;
    case OTI_WhenGameStart:
    case OTI_LoadSavedGame:
    case OTI_PlayerDead:
    case OTI_AlwaysCreated:
        break;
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

void fn_vMicroCopyClone(struct tdstEngineObject_* _p_stObjectDest, struct tdstEngineObject_* _p_stObjectSrc)
{
    memcpy(_p_stObjectDest->h_Micro, _p_stObjectSrc->h_Micro, fn_ulMicroSizeOf());
}

unsigned char fn_bMicroGetActivationFlag(struct tdstMicro_* h_MS_Micro)
{
    return h_MS_Micro->bIsActive;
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

void fn_vAddMicro(struct tdstEngineObject_* hEngObj)
{
    struct tdstIndexMicros_* hMicro;

    hMicro = (struct tdstIndexMicros_*)HMU_fn_p_vMalloc(sizeof(struct tdstIndexMicros_), 0);
    LST2_M_DynamicInitElement(hMicro);
    hMicro->lIndex = SND_fn_lCreateMicroSound();
    hMicro->hMicroObj = hEngObj;
    LST2_M_DynamicAddTail(&g_stIndexMicrosList.hMicrosList, hMicro);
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
        LST2_M_DynamicIsolate(hMicro);
        _hEngObj->h_Micro->bIsActive = 0;
    }
}

void fn_vRemoveAllMicros()
{
   MIC_tdxHandleToMicro hMicro,hNextElement;
   long lI;

   LST2_M_DynamicForEachMovingElementOf( &g_stIndexMicrosList.hMicrosList,hMicro,hNextElement,lI )
   {
      SND_fn_vDestroyMicroSound( hMicro->lIndex );
      LST2_M_DynamicIsolate( hMicro );

   }
   LST2_M_DynamicInitAnchor( &g_stIndexMicrosList.hMicrosList );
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
    LST2_M_DynamicInitAnchor(&g_stIndexMicrosList.hMicrosList);
}

int fn_bGetMicroPosition(int s32_ObjectId, struct _stVector* pst_Vector)
{
    struct tdstEngineObject_* h_Micro;
    struct HIE_tdstSuperObject_* h_SuperObj;
    struct MTH3D_tdstVector_ st_Vertex;
    int b_Answer;

    b_Answer = 0;
    if (pst_Vector != NULL)
    {
        h_Micro = fn_hReturnHandleMicroFromIndex(s32_ObjectId);
        if (h_Micro != NULL)
        {
            h_SuperObj = fn_h_StandardGameGetSuperObject(h_Micro->h_StandardGame);
            if (h_SuperObj != NULL)
            {
                POS_fn_vGetTranslationVector(h_SuperObj->hGlobalMatrix, &st_Vertex);
                pst_Vector->f32x = st_Vertex.xX;
                pst_Vector->f32y = st_Vertex.xY;
                pst_Vector->f32z = st_Vertex.xZ;
                b_Answer = 1;
            }
        }
    }
    return b_Answer;
}

int fn_rGetMicroCoordinateX(int s32_ObjectId)
{
    struct _stVector st_Vector;
    int r_Answer;

    r_Answer = 0;
    if (fn_bGetMicroPosition(s32_ObjectId, &st_Vector))
        r_Answer = (int)(st_Vector.f32x * 65536.0f);
    return r_Answer;
}

int fn_rGetMicroCoordinateY(int s32_ObjectId)
{
    struct _stVector st_Vector;
    int r_Answer;

    r_Answer = 0;
    if (fn_bGetMicroPosition(s32_ObjectId, &st_Vector))
        r_Answer = (int)(st_Vector.f32y * 65536.0f);
    return r_Answer;
}

int fn_rGetMicroCoordinateZ(int s32_ObjectId)
{
    struct _stVector st_Vector;
    int r_Answer;

    r_Answer = 0;
    if (fn_bGetMicroPosition(s32_ObjectId, &st_Vector))
        r_Answer = (int)(st_Vector.f32z * 65536.0f);
    return r_Answer;
}

int fn_bGetMicroVelocity(int s32_ObjectId, struct _stVector *pst_Vector)
{
    float xInvDTInSecond;
    struct MTH3D_tdstVector_ *p_stSpeed;
    struct MTH3D_tdstVector_ st_Velocity;
    struct DNM_stDynamics *p_stDynamics;
    struct tdstDynam_* h_Dynam;
    struct tdstEngineObject_ *h_Micro;
    struct HIE_tdstSuperObject_ *h_SuperObj;
    int b_Answer;

    b_Answer = 0;
    if (pst_Vector != NULL)
    {
        h_Micro = fn_hReturnHandleMicroFromIndex(s32_ObjectId);
        if (h_Micro != NULL)
        {
            h_SuperObj = fn_h_StandardGameGetSuperObject(h_Micro->h_StandardGame);
            if (h_SuperObj != NULL)
            {
                h_Dynam = M_GetMSHandle(h_SuperObj, Dynam);
                if (h_Dynam != NULL)
                {
                    p_stDynamics = fn_p_stDynamGetDynamics(h_Dynam);
                    if (p_stDynamics != NULL)
                    {
                        if (DNM_M_lDynamicsGetObjectType(p_stDynamics) == 0)
                        {
                            p_stSpeed = DNM_M_p_stReportGetLastMove(p_stDynamics->m_tdstDynamicsBaseBlock.m_pstReport);
                            xInvDTInSecond = 1000.0f / (float)g_stEngineStructure.stEngineTimer.ulUsefulDeltaTime;
                            st_Velocity.xX = MTH_M_xMul(p_stSpeed->xX, xInvDTInSecond);
                            st_Velocity.xY = MTH_M_xMul(p_stSpeed->xY, xInvDTInSecond);
                            st_Velocity.xZ = MTH_M_xMul(p_stSpeed->xZ, xInvDTInSecond);
                        }
                        else
                        {
                            st_Velocity.xX = p_stDynamics->m_tdstDynamicsBaseBlock.m_stPreviousSpeed.xX;
                            st_Velocity.xY = p_stDynamics->m_tdstDynamicsBaseBlock.m_stPreviousSpeed.xY;
                            st_Velocity.xZ = p_stDynamics->m_tdstDynamicsBaseBlock.m_stPreviousSpeed.xZ;
                        }
                        pst_Vector->f32x = st_Velocity.xX;
                            pst_Vector->f32y = st_Velocity.xY;
                            pst_Vector->f32z = st_Velocity.xZ;
                        b_Answer = 1;
                    }
                }
            }
        }
    }
    return b_Answer;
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

int fn_bGetMicroNormal(int s32_ObjectId, struct _stVector* pst_Vector)
{
    struct MTH3D_tdstVector_ stV1;
    struct MTH3D_tdstVector_ stV2;
    struct MTH3D_tdstVector_ stV3;
    struct MTH3D_tdstVector_ stW1;
    struct MTH3D_tdstVector_ stW2;
    struct MTH3D_tdstVector_ stW3;
    struct MAT_tdstTransformation_* pMatrix2;
    struct tdstMicro_* h_MSMicro;
    struct HIE_tdstSuperObject_* h_SuperObj;
    int b_Answer;
    b_Answer = 0;
    if (pst_Vector != NULL)
    {

        h_SuperObj = (struct HIE_tdstSuperObject_*)fn_hReturnHandleMicroFromIndex(s32_ObjectId);
        if (h_SuperObj != NULL)
        {
            h_SuperObj = fn_h_StandardGameGetSuperObject(((struct tdstEngineObject_*)h_SuperObj)->h_StandardGame);
            if (h_SuperObj != NULL)
            {
                h_MSMicro = h_SuperObj->hLinkedObject.p_stCharacter->h_Micro;
                if (h_MSMicro != NULL)
                {
                    pMatrix2 = h_MSMicro->hMicroMatrix;
                    MAT_fn_vGetRotationVectors(h_SuperObj->hGlobalMatrix, &stV1, &stV2, &stV3);
                    MAT_fn_vGetRotationVectors(pMatrix2, &stW1, &stW2, &stW3);
                    {
                        struct MTH3D_tdstVector_ stTemp;

                        stTemp.xX = MTH_M_xAdd(MTH_M_xAdd(MTH_M_xMul(stV1.xX, stW1.xX), MTH_M_xMul(stV2.xX, stW1.xY)), MTH_M_xMul(stV3.xX, stW1.xZ));
                        stTemp.xY = MTH_M_xAdd(MTH_M_xAdd(MTH_M_xMul(stV1.xY, stW1.xX), MTH_M_xMul(stV2.xY, stW1.xY)), MTH_M_xMul(stV3.xY, stW1.xZ));
                        stTemp.xZ = MTH_M_xAdd(MTH_M_xAdd(MTH_M_xMul(stV1.xZ, stW1.xX), MTH_M_xMul(stV2.xZ, stW1.xY)), MTH_M_xMul(stV3.xZ, stW1.xZ));
                        pst_Vector->f32x = stTemp.xX;
                        pst_Vector->f32y = stTemp.xY;
                        pst_Vector->f32z = stTemp.xZ;
                    }
                    b_Answer = 1;
                }
            }
        }
    }
    return b_Answer;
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

int fn_bGetMicroTangent(int s32_ObjectId, struct _stVector* pst_Vector)
{
    struct MTH3D_tdstVector_ stV1;
    struct MTH3D_tdstVector_ stV2;
    struct MTH3D_tdstVector_ stV3;
    struct MTH3D_tdstVector_ stW1;
    struct MTH3D_tdstVector_ stW2;
    struct MTH3D_tdstVector_ stW3;
    struct MAT_tdstTransformation_* pMatrix2;
    struct tdstMicro_* h_MSMicro;
    struct HIE_tdstSuperObject_* h_SuperObj;
    int b_Answer;
    b_Answer = 0;
    if (pst_Vector != NULL)
    {

        h_SuperObj = (struct HIE_tdstSuperObject_*)fn_hReturnHandleMicroFromIndex(s32_ObjectId);
        if (h_SuperObj != NULL)
        {
            h_SuperObj = fn_h_StandardGameGetSuperObject(((struct tdstEngineObject_*)h_SuperObj)->h_StandardGame);
            if (h_SuperObj != NULL)
            {
                h_MSMicro = h_SuperObj->hLinkedObject.p_stCharacter->h_Micro;
                if (h_MSMicro != NULL)
                {
                    pMatrix2 = h_MSMicro->hMicroMatrix;
                    MAT_fn_vGetRotationVectors(h_SuperObj->hGlobalMatrix, &stV1, &stV2, &stV3);
                    MAT_fn_vGetRotationVectors(pMatrix2, &stW1, &stW2, &stW3);
                    {
                        struct MTH3D_tdstVector_ stTemp;

                        stTemp.xX = MTH_M_xAdd(MTH_M_xAdd(MTH_M_xMul(stV1.xX, stW2.xX), MTH_M_xMul(stV2.xX, stW2.xY)), MTH_M_xMul(stV3.xX, stW2.xZ));
                        stTemp.xY = MTH_M_xAdd(MTH_M_xAdd(MTH_M_xMul(stV1.xY, stW2.xX), MTH_M_xMul(stV2.xY, stW2.xY)), MTH_M_xMul(stV3.xY, stW2.xZ));
                        stTemp.xZ = MTH_M_xAdd(MTH_M_xAdd(MTH_M_xMul(stV1.xZ, stW2.xX), MTH_M_xMul(stV2.xZ, stW2.xY)), MTH_M_xMul(stV3.xZ, stW2.xZ));
                        pst_Vector->f32x = stTemp.xX;
                        pst_Vector->f32y = stTemp.xY;
                        pst_Vector->f32z = stTemp.xZ;
                    }
                    b_Answer = 1;
                }
            }
        }
    }
    return b_Answer;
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

void GAM_fn_vChangeCharacterForMicro(struct HIE_tdstSuperObject_* _hCharacter)
{
    g_stIndexMicrosList.hMicrosList.hFirstElementDyn->hMicroObj = _hCharacter->hLinkedObject.p_stCharacter;
}

unsigned int fn_ulMSWaySizeOf(void)
{
    return(sizeof(struct tdstMSWay_));
}
