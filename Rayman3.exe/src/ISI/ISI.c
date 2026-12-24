#include "AI.h"
#include "MTH.h"
#include "HMU.h"
#include "INO.h"
#include "IPT.h"
#include "ISI.h"

#include "GLI.h"

struct ISI_tdstISILOD_ {
    short xNbVertexRLI;
    struct ISI_tdstColor_* d_stVertexRLI;
    int d_fLightMapU;
};

unsigned char IPT_fn_ucGetFirstValidJoystick(void)
{
    unsigned char ucReturn;
    unsigned int i;

    ucReturn = 0xFF;
    for (i = 2; i <= 17 && ucReturn == 0xFF; i++)
    {
        if (IPT_g_hInputStructure.a_stDevice[i].ucValideAndActiveDevice == 2)
            ucReturn = (unsigned char)(i - 2);
    }
    return ucReturn;
}

struct ISI_tdstColor_* ISI_fn_hCreateISILOD(void* _hISI, short _xNumISILOD, short _xNbVertexRLI)
{
    short xI;
    struct ISI_tdstColor_* d_stColor;
    struct ISI_tdstISI_* hISI = (struct ISI_tdstISI_*)_hISI;

    hISI->d_stISILOD[_xNumISILOD].xNbVertexRLI = _xNbVertexRLI;
    d_stColor = (struct ISI_tdstColor_*)HMU_fn_p_vMalloc(_xNbVertexRLI * sizeof(struct ISI_tdstColor_), 0);
    hISI->d_stISILOD[_xNumISILOD].d_stVertexRLI = d_stColor;
    for (xI = 0; xI < _xNbVertexRLI; xI++)
    {
        d_stColor[xI].xRed = 32000;
        d_stColor[xI].xGreen = 32000;
        d_stColor[xI].xBlue = 32000;
        d_stColor[xI].xAlpha = 0;
    }
    return d_stColor;
}

float* FUN_005874e0(void* _hISI, short _xNumISILOD, short _xNbVertexRLI)
{
    short xI;
    float* d_fLightMapU;

    d_fLightMapU = (float*)HMU_fn_p_vMalloc(_xNbVertexRLI * sizeof(float), 0);
    ((struct ISI_tdstISI_*)_hISI)->d_stISILOD[_xNumISILOD].d_fLightMapU = (long)d_fLightMapU;
    for (xI = 0; xI < _xNbVertexRLI; xI++)
        d_fLightMapU[xI] = 0.5f;
    return d_fLightMapU;
}

void* ISI_fn_hCreateISI(short _xNbISILOD)
{
    short xI;
    struct ISI_tdstISI_* hISI;

    hISI = (struct ISI_tdstISI_*)HMU_fn_p_vMalloc(sizeof(struct ISI_tdstISI_), 0);
    hISI->xNbISILOD = _xNbISILOD;
    hISI->d_stISILOD = (struct ISI_tdstISILOD_*)HMU_fn_p_vMalloc(_xNbISILOD * sizeof(struct ISI_tdstISILOD_), 0);
    for (xI = 0; xI < _xNbISILOD; xI++)
    {
        hISI->d_stISILOD[xI].xNbVertexRLI = 0;
        hISI->d_stISILOD[xI].d_stVertexRLI = 0;
        hISI->d_stISILOD[xI].d_fLightMapU = 0;
    }
    return hISI;
}

void ISI_fn_vFreeISI(void* _hISI)
{
    short xI;
    struct ISI_tdstISI_* hCpyISI;
    hCpyISI = (struct ISI_tdstISI_*)_hISI;
    for (xI = 0; xI < hCpyISI->xNbISILOD; xI++) {
        if (hCpyISI->d_stISILOD[xI].d_stVertexRLI != 0) {
            HMU_fn_vFree((void**)&hCpyISI->d_stISILOD[xI].d_stVertexRLI, 0);
        }
        if (hCpyISI->d_stISILOD[xI].d_fLightMapU != 0) {
            HMU_fn_vFree((void**)&hCpyISI->d_stISILOD[xI].d_fLightMapU, 0);
        }
    }
    HMU_fn_vFree((void**)&hCpyISI->d_stISILOD, 0);
    HMU_fn_vFree((void**)&hCpyISI, 0);
}

short ISI_fn_xGetNbVertexRLILOD(void* _hISI, short _xNumISILOD)
{
    struct ISI_tdstISI_* hISI;

    hISI = (struct ISI_tdstISI_*)_hISI;
    return hISI->d_stISILOD[_xNumISILOD].xNbVertexRLI;
}

struct ISI_tdstColor_* ISI_fn_dGetVertexRLILOD(void* _hISI, short _xNumISILOD)
{
    struct ISI_tdstISI_* hISI;

    hISI = (struct ISI_tdstISI_*)_hISI;
    return hISI->d_stISILOD[_xNumISILOD].d_stVertexRLI;
}

int ISI_fn_dGetVertexRLILODLightMapU(void* _hISI, short _xNumISILOD)
{

    char* pcLOD;
    int iIndex;
    struct ISI_tdstISI_* hISI;
    hISI = (struct ISI_tdstISI_*)_hISI;
    pcLOD = (char*)hISI->d_stISILOD;
    pcLOD = pcLOD + 8;
    return ((int*)pcLOD)[iIndex = (int)_xNumISILOD * 3];
}

struct ISI_tdstColor_* ISI_fn_dGetVertexRLI(void* _hISI)
{
    return ((struct ISI_tdstISI_*)_hISI)->d_stISILOD->d_stVertexRLI;
}
