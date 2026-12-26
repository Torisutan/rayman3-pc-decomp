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

void* ISI_hComputeBlendRLI(void* hRLI1, void* hRLI2, short xNumISILOD, float xPercent)
{
    void* hReturnRad;
    struct ISI_tdstISI_ *hBlendISI, *hISI1, *hISI2;
    short xI, xNbVertex;
    struct ISI_tdstColor_ *p_stBlendTabCol, *p_stTabCol1, *p_stTabCol2;
    float *p_stBlendTabU, *p_stTabU1, *p_stTabU2;
    float xPercentComplement;

    hISI1 = (struct ISI_tdstISI_*)hRLI1;
    hISI2 = (struct ISI_tdstISI_*)hRLI2;

    hBlendISI = (struct ISI_tdstISI_*)ISI_fn_hCreateISI(hISI1->xNbISILOD);
    hReturnRad = hBlendISI;

    xNbVertex = hISI1->d_stISILOD[xNumISILOD].xNbVertexRLI;
    hBlendISI->d_stISILOD[xNumISILOD].xNbVertexRLI = hISI1->d_stISILOD[xNumISILOD].xNbVertexRLI;
    p_stBlendTabCol = (struct ISI_tdstColor_*)HMU_fn_p_vMalloc(xNbVertex * sizeof(struct ISI_tdstColor_), 0);
    hBlendISI->d_stISILOD[xNumISILOD].d_stVertexRLI = p_stBlendTabCol;

    p_stTabCol1 = hISI1->d_stISILOD[xNumISILOD].d_stVertexRLI;
    p_stTabCol2 = hISI2->d_stISILOD[xNumISILOD].d_stVertexRLI;

    p_stBlendTabU = (float*)HMU_fn_p_vMalloc(xNbVertex * sizeof(float), 0);
    hBlendISI->d_stISILOD[xNumISILOD].d_fLightMapU = (long)p_stBlendTabU;
    p_stTabU1 = (float*)hISI1->d_stISILOD[xNumISILOD].d_fLightMapU;
    p_stTabU2 = (float*)hISI2->d_stISILOD[xNumISILOD].d_fLightMapU;

    xPercentComplement = 1.0f - xPercent;
    for (xI = 0; xI < xNbVertex; xI++)
    {
        p_stBlendTabCol[xI].xRed = (short)(p_stTabCol1[xI].xRed * xPercentComplement + p_stTabCol2[xI].xRed * xPercent);
        p_stBlendTabCol[xI].xGreen = (short)(p_stTabCol1[xI].xGreen * xPercentComplement + p_stTabCol2[xI].xGreen * xPercent);
        p_stBlendTabCol[xI].xBlue = (short)(p_stTabCol1[xI].xBlue * xPercentComplement + p_stTabCol2[xI].xBlue * xPercent);
        p_stBlendTabCol[xI].xAlpha = (short)(p_stTabCol1[xI].xAlpha * xPercentComplement + p_stTabCol2[xI].xAlpha * xPercent);
        p_stBlendTabU[xI] = p_stTabU1[xI] * xPercentComplement + p_stTabU2[xI] * xPercent;
    }
    return hReturnRad;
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

short ISI_fn_xGetNbVertexRLI(void* _hISI)
{
    struct ISI_tdstISI_* hISI;

    hISI = (struct ISI_tdstISI_*)_hISI;
    return hISI->d_stISILOD->xNbVertexRLI;
}

struct ISI_tdstColor_* ISI_fn_dGetVertexRLI(void* _hISI)
{
    return ((struct ISI_tdstISI_*)_hISI)->d_stISILOD->d_stVertexRLI;
}
