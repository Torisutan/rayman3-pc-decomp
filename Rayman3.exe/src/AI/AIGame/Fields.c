#include "AI.h"
#include "MTH.h"
#include "MAT.h"
#include "GAM.h"
#include "COL.h"
#include "IPT.h"
#include "MEC.h"

struct SYSTEMTIME_ {
    unsigned short wYear;
    unsigned short wMonth;
    unsigned short wDay;
    unsigned short wHour;
    unsigned short wMinute;
    unsigned short wSecond;
    unsigned short wMilliseconds;
};

unsigned char fn_ucSetFieldDefaultFunction(void)
{
    return 0;
}

unsigned char fn_ucGetFieldPrevComportIntell(struct HIE_tdstSuperObject_* hSuperObjPerso, struct tdstGetSetParam_* p_stGetSetParam)
{
    p_stGetSetParam->uDummy.uParam.pComport = hSuperObjPerso->hLinkedObject.p_stCharacter->h_Brain->p_stMind->p_stIntelligence->p_stPrevComport; p_stGetSetParam->eType = E_vt_Comport;
    return 1;
}

unsigned char fn_ucGetFieldPosition(struct HIE_tdstSuperObject_* hSuperObjPerso, struct tdstGetSetParam_* p_stGetSetParam)
{
    ((int*)p_stGetSetParam)[0] = ((int*)&hSuperObjPerso->hGlobalMatrix->stTransformMatrix.stCol_3)[0];
    ((int*)p_stGetSetParam)[1] = ((int*)&hSuperObjPerso->hGlobalMatrix->stTransformMatrix.stCol_3)[1];
    ((int*)p_stGetSetParam)[2] = ((int*)&hSuperObjPerso->hGlobalMatrix->stTransformMatrix.stCol_3)[2];
    p_stGetSetParam->eType = E_vt_Vector;
    return 1;
}

unsigned char fn_ucSetFieldOrientation(void)
{
    return 0;
}

unsigned char fn_ucGetFieldAbsoluteAxisX(struct HIE_tdstSuperObject_* hSuperObjPerso, struct tdstGetSetParam_* p_stGetSetParam)
{

    struct MTH3D_tdstVector_* p_stVecI = 0;
    struct MTH3D_tdstVector_* p_stVecJ = 0;
    struct MTH3D_tdstVector_* p_stVecK = 0;
    MAT_fn_vGetRotationVectors(hSuperObjPerso->hGlobalMatrix, p_stVecI, p_stVecJ, p_stVecK);
    ((unsigned int*)p_stGetSetParam)[0] = ((unsigned int*)p_stVecI)[0];
    ((unsigned int*)p_stGetSetParam)[1] = ((unsigned int*)p_stVecI)[1];
    ((unsigned int*)p_stGetSetParam)[2] = ((unsigned int*)p_stVecI)[2];
    p_stGetSetParam->eType = E_vt_Vector;
    return 1;
}

unsigned char fn_ucGetFieldAbsoluteAxisY(struct HIE_tdstSuperObject_* hSuperObjPerso, struct tdstGetSetParam_* p_stGetSetParam)
{

    struct MTH3D_tdstVector_* p_stVecI = 0;
    struct MTH3D_tdstVector_* p_stVecJ = 0;
    struct MTH3D_tdstVector_* p_stVecK = 0;
    MAT_fn_vGetRotationVectors(hSuperObjPerso->hGlobalMatrix, p_stVecI, p_stVecJ, p_stVecK);
    ((unsigned int*)p_stGetSetParam)[0] = ((unsigned int*)p_stVecJ)[0];
    ((unsigned int*)p_stGetSetParam)[1] = ((unsigned int*)p_stVecJ)[1];
    ((unsigned int*)p_stGetSetParam)[2] = ((unsigned int*)p_stVecJ)[2];
    p_stGetSetParam->eType = E_vt_Vector;
    return 1;
}

unsigned char fn_ucGetFieldAbsoluteAxisZ(struct HIE_tdstSuperObject_* hSuperObjPerso, struct tdstGetSetParam_* p_stGetSetParam)
{

    struct MTH3D_tdstVector_* p_stVecI = 0;
    struct MTH3D_tdstVector_* p_stVecJ = 0;
    struct MTH3D_tdstVector_* p_stVecK = 0;
    MAT_fn_vGetRotationVectors(hSuperObjPerso->hGlobalMatrix, p_stVecI, p_stVecJ, p_stVecK);
    ((unsigned int*)p_stGetSetParam)[0] = ((unsigned int*)p_stVecK)[0];
    ((unsigned int*)p_stGetSetParam)[1] = ((unsigned int*)p_stVecK)[1];
    ((unsigned int*)p_stGetSetParam)[2] = ((unsigned int*)p_stVecK)[2];
    p_stGetSetParam->eType = E_vt_Vector;
    return 1;
}

unsigned char fn_ucGetFieldPadHorizontalAxis(void* p_stContext, struct tdstGetSetParam_* p_stGetSetParam)
{
    p_stGetSetParam->uDummy.uParam.lValue = IPT_fn_vGetHAxisForPadNumber(AI_g_ucLastMarioPadUsed); p_stGetSetParam->eType = E_vt_Integer;
    return 1;
}

unsigned char fn_ucGetFieldPadVerticalAxis(void* p_stContext, struct tdstGetSetParam_* p_stGetSetParam)
{
    p_stGetSetParam->uDummy.uParam.lValue = IPT_fn_wGetVAxisForPadNumber(AI_g_ucLastMarioPadUsed); p_stGetSetParam->eType = E_vt_Integer;
    return 1;
}

unsigned char fn_ucGetFieldPadAnalogForce(void* p_stContext, struct tdstGetSetParam_* p_stGetSetParam)
{
    *(float*)p_stGetSetParam = IPT_fn_xGetAnalogForceForPadNumber(AI_g_ucLastMarioPadUsed);
    p_stGetSetParam->eType = E_vt_Float;
    return 1;
}

unsigned char fn_ucGetFieldPadTrueAnalogForce(void* p_stContext, struct tdstGetSetParam_* p_stGetSetParam)
{
    *(float*)p_stGetSetParam = IPT_fn_xGetTrueAnalogForceForPadNumber(AI_g_ucLastMarioPadUsed);
    p_stGetSetParam->eType = E_vt_Float;
    return 1;
}

unsigned char fn_ucGetFieldPadRotationAngle(void* p_stContext, struct tdstGetSetParam_* p_stGetSetParam)
{
    *(float*)p_stGetSetParam = IPT_fn_xGetRotationAngleForPadNumber(AI_g_ucLastMarioPadUsed);
    p_stGetSetParam->eType = E_vt_Float;
    return 1;
}

unsigned char fn_ucGetFieldPadSector(void* p_stContext, struct tdstGetSetParam_* p_stGetSetParam)
{
    *(int*)p_stGetSetParam = IPT_fn_xGetSectorForPadNumber(AI_g_ucLastMarioPadUsed);
    p_stGetSetParam->eType = E_vt_Integer;
    return 1;
}

unsigned char fn_ucSetFieldSystemDate(void)
{
    return 1;
}

unsigned char fn_ucSetFieldSystemTime(void)
{
    return 1;
}
