#include <math.h>
#include "AI.h"
#include "MTH.h"
#include "MAT.h"
#include "COL.h"
#include "GAM.h"
#include "TMR.h"
#include "GLD.h"
#include "GLI.h"
#include "GEO.h"
#include "GMT.h"
#include "MEC.h"
#include "MOR.h"
#include "PO.h"
#include "AI/AIBase/ActParam.h"
#include "AI/AIBase/Specif/ActTable.h"
#include "GLI/Specif/VisuS_st.h"
#include "SCT.h"
#include "PLD.h"

#define MTH3D_M_vSubVector(_d, _a, _b) { struct MTH3D_tdstVector_* _pd = (_d); struct MTH3D_tdstVector_* _pa = (_a); struct MTH3D_tdstVector_* _pb = (_b); MTH3D_M_vSubVector(_pd, _pa, _pb); }

#define MTH3D_M_vSubVectorOld(_d, _a, _b) { MTH3D_M_vSubVector((_d), (_a), (_b)); }

#define MTH3D_M_vAddVector(_d, _s) { (_d)->xX += (_s)->xX; (_d)->xY += (_s)->xY; (_d)->xZ += (_s)->xZ; }

#define MTH_VECTOR_NORM2_TO(_result, _vector) \
    do { \
        float _mthZ = (_vector).xZ; \
        float _mthX = (_vector).xX; \
        float _mthY = (_vector).xY; \
        float _mthSqr; \
        MTH_SQR3_TO(_mthSqr, _mthX, _mthY, _mthZ); \
        _result = _mthSqr; \
    } while (0)

#define MTH_VECTOR_NORM_SYNC_TO(_result, _vector) \
    do { \
        float _mthZ = (_vector).xZ; \
        float _mthX = (_vector).xX; \
        float _mthY = (_vector).xY; \
        float _mthSqr; \
        MTH_SQR3_TO(_mthSqr, _mthX, _mthY, _mthZ); \
        _result = (float)sqrt((double)(_mthSqr)); \
    } while (0)

unsigned char fn_ucCamCineMoveAToBTgtC(struct HIE_tdstSuperObject_* p_SuperObjPerso)
{
    UV3 stTempVector;
    UV3 stCurrentCameraPos;
    if (g_stEngineStructure.stEngineTimer.ulCurrentTimerCount >= (unsigned int)(fn_lGetActionParamlValue(5, p_SuperObjPerso) + fn_lGetActionParamlValue(3, p_SuperObjPerso)))
    {
        CAM_fn_vForceCameraPos(p_SuperObjPerso, fn_p_stGetActionParamp_stVertex(1, p_SuperObjPerso));
        stTempVector.v.xX = 0.0f;
        stTempVector.v.xY = 0.0f;
        stTempVector.v.xZ = 1.0f;
        CAM_fn_vForceCameraTgt(p_SuperObjPerso, fn_p_stGetActionParamp_stVertex(2, p_SuperObjPerso), &stTempVector.v);
        p_SuperObjPerso->hLinkedObject.p_stCharacter->h_StandardGame->ulCustomBits &= ~0x8000;
        return 4;
    }
    {
        int* pPos = (int*)&p_SuperObjPerso->hGlobalMatrix->stTransformMatrix.stCol_3;
        stCurrentCameraPos.i[0] = pPos[0];
        stCurrentCameraPos.i[1] = pPos[1];
        stCurrentCameraPos.i[2] = pPos[2];
    }
    stTempVector.i[0] = ((int*)fn_p_stGetActionParamp_stVertex(1, p_SuperObjPerso))[0];
    stTempVector.i[1] = ((int*)fn_p_stGetActionParamp_stVertex(1, p_SuperObjPerso))[1];
    stTempVector.i[2] = ((int*)fn_p_stGetActionParamp_stVertex(1, p_SuperObjPerso))[2];
    fnv_MoveAToB(p_SuperObjPerso, fn_p_stGetActionParamp_stVertex(0, p_SuperObjPerso), &stTempVector.v, &stCurrentCameraPos.v, fn_lGetActionParamlValue(3, p_SuperObjPerso), fn_lGetActionParamlValue(4, p_SuperObjPerso));
    CAM_fn_vForceCameraPos(p_SuperObjPerso, &stTempVector.v);
    stTempVector.v.xX = 0.0f;
    stTempVector.v.xY = 0.0f;
    stTempVector.v.xZ = 1.0f;
    CAM_fn_vForceCameraTgt(p_SuperObjPerso, fn_p_stGetActionParamp_stVertex(2, p_SuperObjPerso), &stTempVector.v);
    return 1;
}

unsigned char fn_ucCamCinePosATgtB(struct HIE_tdstSuperObject_* p_SuperObjPerso)
{
    if (g_stEngineStructure.stEngineTimer.ulCurrentTimerCount >= (unsigned int)(fn_lGetActionParamlValue(3, p_SuperObjPerso) + fn_lGetActionParamlValue(2, p_SuperObjPerso)))
    {
        p_SuperObjPerso->hLinkedObject.p_stCharacter->h_StandardGame->ulCustomBits &= ~0x8000;
        return 4;
    }
    return 1;
}

unsigned char fn_ucCamCinePosAMoveTgtBToC(struct HIE_tdstSuperObject_* p_SuperObjPerso)
{
    UV3 stCurrentTarget;
    struct MTH3D_tdstVector_ stTempVector1;
    UV3 stTempVector;
    if (g_stEngineStructure.stEngineTimer.ulCurrentTimerCount >= (unsigned int)(fn_lGetActionParamlValue(5, p_SuperObjPerso) + fn_lGetActionParamlValue(3, p_SuperObjPerso)))
    {
        stTempVector1.xX = 0.0f;
        stTempVector1.xY = 0.0f;
        stTempVector1.xZ = 1.0f;
        CAM_fn_vForceCameraTgt(p_SuperObjPerso, fn_p_stGetActionParamp_stVertex(2, p_SuperObjPerso), &stTempVector1);
        p_SuperObjPerso->hLinkedObject.p_stCharacter->h_StandardGame->ulCustomBits &= ~0x8000;
        return 4;
    }
    stTempVector.i[0] = ((int*)fn_p_stGetActionParamp_stVertex(0, p_SuperObjPerso))[0];
    stTempVector.i[1] = ((int*)fn_p_stGetActionParamp_stVertex(0, p_SuperObjPerso))[1];
    stTempVector.i[2] = ((int*)fn_p_stGetActionParamp_stVertex(0, p_SuperObjPerso))[2];
    stCurrentTarget.i[0] = ((int*)fn_p_stGetActionParamp_stVertex(2, p_SuperObjPerso))[0];
    stCurrentTarget.i[1] = ((int*)fn_p_stGetActionParamp_stVertex(2, p_SuperObjPerso))[1];
    stCurrentTarget.i[2] = ((int*)fn_p_stGetActionParamp_stVertex(2, p_SuperObjPerso))[2];
    fnv_MoveAToB(p_SuperObjPerso, fn_p_stGetActionParamp_stVertex(1, p_SuperObjPerso), &stCurrentTarget.v, &stTempVector.v, fn_lGetActionParamlValue(3, p_SuperObjPerso), fn_lGetActionParamlValue(4, p_SuperObjPerso));
    stTempVector1.xX = 0.0f;
    stTempVector1.xY = 0.0f;
    stTempVector1.xZ = 1.0f;
    CAM_fn_vForceCameraTgt(p_SuperObjPerso, &stCurrentTarget.v, &stTempVector1);
    fn_vSetActionParamp_stVertex(0, p_SuperObjPerso, &stCurrentTarget.v);
    return 1;
}

unsigned char fn_ucCamCinePosATgtBTurnPosH(struct HIE_tdstSuperObject_* p_SuperObjPerso)
{
    UV3 stTempVector;
    UV3 stCurrentCameraPos;
    struct MTH3D_tdstVector_ stAxis;
    if (g_stEngineStructure.stEngineTimer.ulCurrentTimerCount >= (unsigned int)(fn_lGetActionParamlValue(5, p_SuperObjPerso) + fn_lGetActionParamlValue(3, p_SuperObjPerso)))
    {
        p_SuperObjPerso->hLinkedObject.p_stCharacter->h_StandardGame->ulCustomBits &= ~0x8000;
        return 4;
    }
    {
        int* pPos = (int*)&p_SuperObjPerso->hGlobalMatrix->stTransformMatrix.stCol_3;
        stCurrentCameraPos.i[0] = pPos[0];
        stCurrentCameraPos.i[1] = pPos[1];
        stCurrentCameraPos.i[2] = pPos[2];
    }
    MAT_fn_vGetRotationVectors(p_SuperObjPerso->hGlobalMatrix, &stTempVector.v, &stTempVector.v, &stAxis);
    stTempVector.i[0] = ((int*)fn_p_stGetActionParamp_stVertex(0, p_SuperObjPerso))[0];
    stTempVector.i[1] = ((int*)fn_p_stGetActionParamp_stVertex(0, p_SuperObjPerso))[1];
    stTempVector.i[2] = ((int*)fn_p_stGetActionParamp_stVertex(0, p_SuperObjPerso))[2];
    fnv_TurnAWithB(p_SuperObjPerso, &stTempVector.v, fn_p_stGetActionParamp_stVertex(1, p_SuperObjPerso), &stAxis, &stCurrentCameraPos.v, fn_xGetActionParamxValue(2, p_SuperObjPerso), fn_lGetActionParamlValue(3, p_SuperObjPerso), fn_lGetActionParamlValue(4, p_SuperObjPerso));
    CAM_fn_vForceCameraPos(p_SuperObjPerso, &stTempVector.v);
    stTempVector.v.xX = 0.0f;
    stTempVector.v.xY = 0.0f;
    stTempVector.v.xZ = 1.0f;
    CAM_fn_vForceCameraTgt(p_SuperObjPerso, fn_p_stGetActionParamp_stVertex(1, p_SuperObjPerso), &stTempVector.v);
    return 1;
}

unsigned char fn_ucCamCinePosATgtBTurnPosV(struct HIE_tdstSuperObject_* p_SuperObjPerso)
{
    UV3 stTempVector;
    UV3 stCurrentCameraPos;
    struct MTH3D_tdstVector_ stAxis;
    if (g_stEngineStructure.stEngineTimer.ulCurrentTimerCount >= (unsigned int)(fn_lGetActionParamlValue(5, p_SuperObjPerso) + fn_lGetActionParamlValue(3, p_SuperObjPerso)))
    {
        p_SuperObjPerso->hLinkedObject.p_stCharacter->h_StandardGame->ulCustomBits &= ~0x8000;
        return 4;
    }
    {
        int* pPos = (int*)&p_SuperObjPerso->hGlobalMatrix->stTransformMatrix.stCol_3;
        stCurrentCameraPos.i[0] = pPos[0];
        stCurrentCameraPos.i[1] = pPos[1];
        stCurrentCameraPos.i[2] = pPos[2];
    }
    MAT_fn_vGetRotationVectors(p_SuperObjPerso->hGlobalMatrix, &stAxis, &stTempVector.v, &stTempVector.v);
    stTempVector.i[0] = ((int*)fn_p_stGetActionParamp_stVertex(0, p_SuperObjPerso))[0];
    stTempVector.i[1] = ((int*)fn_p_stGetActionParamp_stVertex(0, p_SuperObjPerso))[1];
    stTempVector.i[2] = ((int*)fn_p_stGetActionParamp_stVertex(0, p_SuperObjPerso))[2];
    fnv_TurnAWithB(p_SuperObjPerso, &stTempVector.v, fn_p_stGetActionParamp_stVertex(1, p_SuperObjPerso), &stAxis, &stCurrentCameraPos.v, fn_xGetActionParamxValue(2, p_SuperObjPerso), fn_lGetActionParamlValue(3, p_SuperObjPerso), fn_lGetActionParamlValue(4, p_SuperObjPerso));
    CAM_fn_vForceCameraPos(p_SuperObjPerso, &stTempVector.v);
    stTempVector.v.xX = 0.0f;
    stTempVector.v.xY = 0.0f;
    stTempVector.v.xZ = 1.0f;
    CAM_fn_vForceCameraTgt(p_SuperObjPerso, fn_p_stGetActionParamp_stVertex(1, p_SuperObjPerso), &stTempVector.v);
    return 1;
}

unsigned char fn_ucCamCinePosATgtBTurnTgtH(struct HIE_tdstSuperObject_* p_SuperObjPerso)
{
    UV3 stCurrentCameraPos;
    UV3 stTempVector;
    struct MTH3D_tdstVector_ stTempVector1;
    struct MTH3D_tdstVector_ stAxis;
    if (g_stEngineStructure.stEngineTimer.ulCurrentTimerCount >= (unsigned int)(fn_lGetActionParamlValue(5, p_SuperObjPerso) + fn_lGetActionParamlValue(3, p_SuperObjPerso)))
    {
        p_SuperObjPerso->hLinkedObject.p_stCharacter->h_StandardGame->ulCustomBits &= ~0x8000;
        return 4;
    }
    {
        int* pPos = (int*)&p_SuperObjPerso->hGlobalMatrix->stTransformMatrix.stCol_3;
        stCurrentCameraPos.i[0] = pPos[0];
        stCurrentCameraPos.i[1] = pPos[1];
        stCurrentCameraPos.i[2] = pPos[2];
    }
    MAT_fn_vGetRotationVectors(p_SuperObjPerso->hGlobalMatrix, &stTempVector.v, &stTempVector.v, &stAxis);
    stTempVector.i[0] = ((int*)fn_p_stGetActionParamp_stVertex(1, p_SuperObjPerso))[0];
    stTempVector.i[1] = ((int*)fn_p_stGetActionParamp_stVertex(1, p_SuperObjPerso))[1];
    stTempVector.i[2] = ((int*)fn_p_stGetActionParamp_stVertex(1, p_SuperObjPerso))[2];
    fnv_TurnAWithB(p_SuperObjPerso, &stTempVector.v, &stCurrentCameraPos.v, &stAxis, fn_p_stGetActionParamp_stVertex(0, p_SuperObjPerso), fn_xGetActionParamxValue(2, p_SuperObjPerso), fn_lGetActionParamlValue(3, p_SuperObjPerso), fn_lGetActionParamlValue(4, p_SuperObjPerso));
    stTempVector1.xX = 0.0f;
    stTempVector1.xY = 0.0f;
    stTempVector1.xZ = 1.0f;
    CAM_fn_vForceCameraTgt(p_SuperObjPerso, &stTempVector.v, &stTempVector1);
    fn_vSetActionParamp_stVertex(0, p_SuperObjPerso, &stTempVector.v);
    return 1;
}

unsigned char fn_ucCamCinePosATgtBTurnTgtV(struct HIE_tdstSuperObject_* p_SuperObjPerso)
{
    UV3 stCurrentCameraPos;
    UV3 stTempVector;
    struct MTH3D_tdstVector_ stTempVector1;
    struct MTH3D_tdstVector_ stAxis;
    if (g_stEngineStructure.stEngineTimer.ulCurrentTimerCount >= (unsigned int)(fn_lGetActionParamlValue(5, p_SuperObjPerso) + fn_lGetActionParamlValue(3, p_SuperObjPerso)))
    {
        p_SuperObjPerso->hLinkedObject.p_stCharacter->h_StandardGame->ulCustomBits &= ~0x8000;
        return 4;
    }
    {
        int* pPos = (int*)&p_SuperObjPerso->hGlobalMatrix->stTransformMatrix.stCol_3;
        stCurrentCameraPos.i[0] = pPos[0];
        stCurrentCameraPos.i[1] = pPos[1];
        stCurrentCameraPos.i[2] = pPos[2];
    }
    MAT_fn_vGetRotationVectors(p_SuperObjPerso->hGlobalMatrix, &stAxis, &stTempVector.v, &stTempVector.v);
    stTempVector.i[0] = ((int*)fn_p_stGetActionParamp_stVertex(1, p_SuperObjPerso))[0];
    stTempVector.i[1] = ((int*)fn_p_stGetActionParamp_stVertex(1, p_SuperObjPerso))[1];
    stTempVector.i[2] = ((int*)fn_p_stGetActionParamp_stVertex(1, p_SuperObjPerso))[2];
    fnv_TurnAWithB(p_SuperObjPerso, &stTempVector.v, &stCurrentCameraPos.v, &stAxis, fn_p_stGetActionParamp_stVertex(0, p_SuperObjPerso), fn_xGetActionParamxValue(2, p_SuperObjPerso), fn_lGetActionParamlValue(3, p_SuperObjPerso), fn_lGetActionParamlValue(4, p_SuperObjPerso));
    stTempVector1.xX = 0.0f;
    stTempVector1.xY = 0.0f;
    stTempVector1.xZ = 1.0f;
    CAM_fn_vForceCameraTgt(p_SuperObjPerso, &stTempVector.v, &stTempVector1);
    fn_vSetActionParamp_stVertex(0, p_SuperObjPerso, &stTempVector.v);
    return 1;
}
