#include <math.h>
#include "AI.h"
#include "MTH.h"
#include "AI/AIBase/ActParam.h"
#include "MAT.h"
#include "GAM.h"
#include "COL.h"
#include "TMR.h"
#include "GEO.h"
#include "GMT.h"
#include "IPT.h"
#include "MEC.h"
#include "MOR.h"
#include "PO.h"
#include "SCT.h"
#include "SPO.h"
#include "AI/AIBase/Specif/ActTable.h"
#include "PLD.h"

#define MTH3D_M_vSubVector(_d, _a, _b) { struct MTH3D_tdstVector_* _pd = (_d); struct MTH3D_tdstVector_* _pa = (_a); struct MTH3D_tdstVector_* _pb = (_b); _pd->xX = _pa->xX - _pb->xX; _pd->xY = _pa->xY - _pb->xY; _pd->xZ = _pa->xZ - _pb->xZ; }

#define MTH3D_M_vSubVectorOld(_d, _a, _b) { (_d)->xX = (_a)->xX - (_b)->xX; (_d)->xY = (_a)->xY - (_b)->xY; (_d)->xZ = (_a)->xZ - (_b)->xZ; }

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
