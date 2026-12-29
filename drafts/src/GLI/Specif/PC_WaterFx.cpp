#include <stdlib.h>
#include <string.h>
#include <math.h>
extern "C" {
#include "GLI.h"
#include "GEO.h"
#include "HMU/Scr/HMU_Mem.h"
#include "HMU/Scr/HMU_Public.h"
#include "GAM.h"
#include "ISI.h"
#include "MTH.h"
#include "ago.h"
#include "GLI/Specif/textu_st.h"
#include "GLI/Specif/mater_st.h"
#include "GLI/Specif/d3d8.h"
}
#include "GLI/Specif/d3dx8math.h"

class CUnknownClock
{
public:
    CUnknownClock(void);
    void FUN_00419300(float fPeriod);
    BOOL FUN_00497b30(float fTime);

    float m_fPeriod;
    float m_fLast;
    float m_fUnknown08;
};

struct tdstWaterVertex
{
    MTH3D_tdstVector_ stPosition;
    unsigned long     ulColor;
};

class CUnknownWater
{
public:
    CUnknownWater(void);
    ~CUnknownWater();
    unsigned long FUN_004980c0(D3DXVECTOR3 *p_stPosition, D3DXVECTOR3 *d_stPoints, ISI_tdstColor_ *d_stRLI, unsigned long ulNbPoints);
    void FUN_00498560(MTH3D_tdstVector_ *p_stPosition, float fForce);
    BOOL FUN_004986c0(MTH3D_tdstVector_ *p_stPosition, BOOL bRain, float fForce);
    void FUN_004987b0(MTH3D_tdstVector_ *p_stPosition, MTH3D_tdstVector_ *p_stMove);
    void FUN_00498840(void);
    void FUN_00498d10(MTH3D_tdstVector_ *p_stPosition, float fForce);
    void FUN_00498e90(D3DMATRIX *p_stMatrix);
    void FUN_004993a0(D3DMATRIX *p_stMatrix);
    void FUN_00499730(void);

    short                            *m_a2_p_xBlock[2];
    short                            *m_a2_p_xHeight[2];
    D3DXVECTOR4                       m_stMin;
    D3DXVECTOR4                       m_stMax;
    D3DXVECTOR4                       m_stLocalMin;
    D3DXVECTOR4                       m_stLocalMax;
    float                             m_fStepX;
    float                             m_fStepY;
    unsigned long                     m_ulNbColumns;
    unsigned long                     m_ulNbLines;
    unsigned long                     m_ulNbCellsX;
    unsigned long                     m_ulNbCellsY;
    unsigned long                     m_ulCurrent;
    GLI_tdstMaterial_                *m_hMaterial;
    GEO_tdstElementIndexedTriangles_ *m_hKey;
    GEO_tdstGeometricObject_         *m_p_stObject;
    void                             *m_hRLI;
    BOOL                              m_bRain;
    float                             m_fRainForce;
    D3DMATRIX                         m_stMatrix;
    BOOL                              m_bPlaced;
    BOOL                              m_bWaiting;
    MTH3D_tdstVector_                 m_stMove;
    MTH3D_tdstVector_                 m_stWaitingPosition;
    float                             m_fWaitingForce;
    BOOL                              m_bWaitingRain;
    unsigned long                     m_ulNbVertices;
    unsigned long                     m_ulNbPrimitives;
    unsigned long                     m_ulNbIndices;
    IDirect3DVertexBuffer8           *m_p_stVertices;
    IDirect3DVertexBuffer8           *m_p_stWaves;
    IDirect3DIndexBuffer8            *m_p_stIndices;
    tdstWaterVertex                  *m_p_stLockedVertices;
    MTH2D_tdstVector_                *m_p_stLockedWaves;
    CUnknownClock                     m_stClock;
};

class CUnknownWaterList
{
public:
    struct Node
    {
        CUnknownWater *m_pItem;
        Node          *m_pNext;
    };

    CUnknownWaterList(void);
    ~CUnknownWaterList();
    void Clear(void);
    void Add(CUnknownWater *pItem);
    CUnknownWater *Find(GEO_tdstElementIndexedTriangles_ *hKey);

    Node *m_pFirst;
};

extern "C" {
extern IDirect3DDevice8 *GLI_g_p_stD3DDevice;
unsigned char FUN_00470670(void);
void FUN_00499780(void);
}

DWORD DAT_0063be78;
BOOL  DAT_0063be7c;

CUnknownClock::CUnknownClock(void)
{
    m_fPeriod = 1.0f;
    m_fLast = 0.0f;
    m_fUnknown08 = 0.0f;
}

BOOL CUnknownClock::FUN_00497b30(float fTime)
{
    BOOL bResult = fTime >= m_fLast;

    if (bResult)
    {
        m_fLast += m_fPeriod;
        if (m_fLast < fTime)
            m_fLast = fTime + m_fPeriod;
    }
    return bResult;
}

void CUnknownClock::FUN_00419300(float fPeriod)
{
    m_fPeriod = fPeriod;
}

CUnknownWater::CUnknownWater(void)
{
    m_a2_p_xBlock[0] = NULL;
    m_a2_p_xBlock[1] = NULL;
    m_ulCurrent = 0;
    m_bRain = FALSE;
    m_p_stVertices = NULL;
    m_p_stWaves = NULL;
    m_p_stLockedWaves = NULL;
    m_p_stIndices = NULL;
    m_p_stLockedVertices = NULL;
    m_ulNbIndices = 0;
    m_fRainForce = 10.0f;
    m_stMatrix.m[3][3] = m_stMatrix.m[2][2] = m_stMatrix.m[1][1] = m_stMatrix.m[0][0] = 1.0f;
    m_stMatrix.m[3][2] = m_stMatrix.m[3][1] = m_stMatrix.m[3][0] = m_stMatrix.m[0][3] = m_stMatrix.m[1][3] = m_stMatrix.m[2][3] =
        m_stMatrix.m[1][2] = m_stMatrix.m[0][2] = m_stMatrix.m[2][1] = m_stMatrix.m[0][1] = m_stMatrix.m[1][0] = m_stMatrix.m[2][0] = 0.0f;
    m_bPlaced = FALSE;
    m_bWaiting = FALSE;
    m_stMove.xX = m_stMove.xY = m_stMove.xZ = 0.0f;
    m_stClock.FUN_00419300(1.0f / 30.0f);
}

CUnknownWater::~CUnknownWater()
{
    if (m_a2_p_xBlock[0] != NULL)
        HMU_fn_vFree((void **)&m_a2_p_xBlock[0], 1);
    if (m_a2_p_xBlock[1] != NULL)
        HMU_fn_vFree((void **)&m_a2_p_xBlock[1], 1);
    if (m_p_stVertices != NULL)
    {
        m_p_stVertices->lpVtbl->Release(m_p_stVertices);
        m_p_stVertices = NULL;
    }
    if (m_p_stWaves != NULL)
    {
        m_p_stWaves->lpVtbl->Release(m_p_stWaves);
        m_p_stWaves = NULL;
    }
    if (DAT_0063be78 != 0)
    {
        GLI_g_p_stD3DDevice->lpVtbl->DeleteVertexShader(GLI_g_p_stD3DDevice, DAT_0063be78);
        DAT_0063be78 = 0;
    }
    if (m_p_stIndices != NULL)
    {
        m_p_stIndices->lpVtbl->Release(m_p_stIndices);
        m_p_stIndices = NULL;
    }
}

#define M_bSameSide(fNormal, fSide) (((fNormal) > 0.0f && (fSide) >= 0.0f) || ((fNormal) < 0.0f && (fSide) <= 0.0f))

BOOL FUN_00497ce0(float fA, float fB)
{
    return fabs(fA - fB) < 1e-6f;
}

void FUN_00497d00(D3DXVECTOR3 *p_stA, D3DXVECTOR3 *p_stB, D3DXVECTOR3 *p_stC, D3DXVECTOR3 *p_stPoint, D3DXVECTOR3 *p_stWeights)
{
    D3DXVECTOR3 stAC, stAB, stPA;
    BOOL  bAB = FALSE, bAC = FALSE, bBC = FALSE;
    long  i, j, k, lNb;
    float fDet, fT, fLength, fTotal;

    for (k = 0; k < 3; k++)
    {
        if (!FUN_00497ce0((*p_stA)[k], (*p_stB)[k]))
            bAB = TRUE;
        if (!FUN_00497ce0((*p_stA)[k], (*p_stC)[k]))
            bAC = TRUE;
        if (!FUN_00497ce0((*p_stC)[k], (*p_stB)[k]))
            bBC = TRUE;
        stAC[k] = (*p_stC)[k] - (*p_stA)[k];
        stPA[k] = (*p_stA)[k] - (*p_stPoint)[k];
        stAB[k] = (*p_stA)[k] - (*p_stB)[k];
    }
    lNb = bBC + bAC + bAB;
    if (lNb != 3)
    {
        if (lNb == 0)
        {
            p_stWeights->x = p_stWeights->y = p_stWeights->z = 1.0f / 3.0f;
            return;
        }
        if (lNb == 2)
        {
            if (bAB)
            {
                fLength = (float)sqrt(stPA[0] * stPA[0] + stPA[1] * stPA[1] + stPA[2] + stPA[2]);
                fTotal = (float)sqrt(stAB[0] * stAB[0] + stAB[1] * stAB[1] + stAB[2] + stAB[2]);
                fT = fLength / fTotal;
                p_stWeights->x = fT;
                p_stWeights->y = 1.0f - fT;
                p_stWeights->z = 0.0f;
                return;
            }
            if (bAC)
            {
                fLength = (float)sqrt(stPA[0] * stPA[0] + stPA[1] * stPA[1] + stPA[2] + stPA[2]);
                fTotal = (float)sqrt(stAC[0] * stAC[0] + stAC[1] * stAC[1] + stAC[2] + stAC[2]);
                fT = fLength / fTotal;
                p_stWeights->x = fT;
                p_stWeights->z = 1.0f - fT;
                p_stWeights->y = 0.0f;
            }
        }
        return;
    }
#define M_vSolve() \
    fT = (stPA[i] * stAB[j] - stPA[j] * stAB[i]) / fDet; \
    p_stWeights->z = fT; \
    p_stWeights->y = (fT * stAC[i] + stPA[i]) / stAB[i]; \
    p_stWeights->x = 1.0f - p_stWeights->y - p_stWeights->z; \
    return;
    i = 0;
    j = 0;
    while (i < 3 && FUN_00497ce0(stAB[i], 0.0f))
        i++;
    if (i != 3)
    {
        while (j < 3 && (FUN_00497ce0(stAC[j], 0.0f) || j == i))
            j++;
        if (j != 3)
        {
            fDet = stAC[j] * stAB[i] - stAC[i] * stAB[j];
            if (!FUN_00497ce0(fDet, 0.0f))
            {
                M_vSolve()
            }
            j++;
            if (j != 3)
            {
                fDet = stAC[j] * stAB[i] - stAC[i] * stAB[j];
                if (!FUN_00497ce0(fDet, 0.0f))
                {
                    M_vSolve()
                }
            }
        }
    }
    i = 0;
    j = 0;
    while (j < 3 && FUN_00497ce0(stAC[j], 0.0f))
        j++;
    if (j != 3)
    {
        while (i < 3 && (FUN_00497ce0(stAB[i], 0.0f) || j == i))
            i++;
        if (i != 3)
        {
            fDet = stAC[j] * stAB[i] - stAC[i] * stAB[j];
            if (!FUN_00497ce0(fDet, 0.0f))
            {
                M_vSolve()
            }
            i++;
            if (i != 3)
            {
                fDet = stAC[j] * stAB[i] - stAC[i] * stAB[j];
                if (!FUN_00497ce0(fDet, 0.0f))
                {
                    M_vSolve()
                }
            }
        }
    }
    p_stWeights->x = 1.0f;
    p_stWeights->y = 0.0f;
    p_stWeights->z = 0.0f;
}

unsigned long CUnknownWater::FUN_004980c0(D3DXVECTOR3 *p_stPosition, D3DXVECTOR3 *d_stPoints, ISI_tdstColor_ *d_stRLI, unsigned long ulNbPoints)
{
    float                  a3_a4_fColor[3][4];
    float                  a4_fResult[4];
    D3DXVECTOR3            stWeights;
    float                 *d_fTransparency;
    float                  fNormal, fSide;
    D3DXVECTOR3            stEdge1, stEdge2;
    D3DXVECTOR3           *p_stA, *p_stB, *p_stC;
    GEO_tdstElementIndexedTriangles_ *p_stElement = m_hKey;
    unsigned long          ulNbFaces = p_stElement->xNbFaces;
    unsigned long          i, j, k;
    long                   lA, lB, lC;

    if (d_stRLI == NULL)
        a3_a4_fColor[0][0] = a3_a4_fColor[0][1] = a3_a4_fColor[0][2] = a3_a4_fColor[0][3] =
            a3_a4_fColor[1][0] = a3_a4_fColor[1][1] = a3_a4_fColor[1][2] = a3_a4_fColor[1][3] =
            a3_a4_fColor[2][0] = a3_a4_fColor[2][1] = a3_a4_fColor[2][2] = a3_a4_fColor[2][3] = 1.0f;
    if (m_p_stObject->d_dfVertexTransparency != 0)
        d_fTransparency = *m_p_stObject->d_dfVertexTransparency;
    else
        d_fTransparency = NULL;
    for (i = 0; i < ulNbFaces; i++)
    {
        lA = p_stElement->d_stListOfFacesTripled[i].a3_xIndex[0];
        lB = p_stElement->d_stListOfFacesTripled[i].a3_xIndex[1];
        lC = p_stElement->d_stListOfFacesTripled[i].a3_xIndex[2];
        p_stB = &d_stPoints[lB];
        p_stA = &d_stPoints[lA];
        p_stC = &d_stPoints[lC];
        D3DXVec3Subtract(&stEdge1, p_stB, p_stA);
        D3DXVec3Subtract(&stEdge2, p_stC, p_stB);
        fNormal = stEdge1.x * stEdge2.y - stEdge1.y * stEdge2.x;
        D3DXVec3Subtract(&stEdge2, p_stPosition, p_stB);
        fSide = stEdge1.x * stEdge2.y - stEdge1.y * stEdge2.x;
        if (!M_bSameSide(fNormal, fSide))
            continue;
        D3DXVec3Subtract(&stEdge1, p_stB, p_stPosition);
        D3DXVec3Subtract(&stEdge2, p_stC, p_stB);
        fSide = stEdge1.x * stEdge2.y - stEdge1.y * stEdge2.x;
        if (!M_bSameSide(fNormal, fSide))
            continue;
        D3DXVec3Subtract(&stEdge1, p_stC, p_stPosition);
        D3DXVec3Subtract(&stEdge2, p_stA, p_stC);
        fSide = stEdge1.x * stEdge2.y - stEdge1.y * stEdge2.x;
        if (!M_bSameSide(fNormal, fSide))
            continue;
        FUN_00497d00(&d_stPoints[lA], &d_stPoints[lB], &d_stPoints[lC], p_stPosition, &stWeights);
        if (d_stRLI != NULL)
        {
            a3_a4_fColor[0][0] = d_stRLI[lA].xRed;
            a3_a4_fColor[0][1] = d_stRLI[lA].xGreen;
            a3_a4_fColor[0][2] = d_stRLI[lA].xBlue;
            a3_a4_fColor[1][0] = d_stRLI[lB].xRed;
            a3_a4_fColor[1][1] = d_stRLI[lB].xGreen;
            a3_a4_fColor[1][2] = d_stRLI[lB].xBlue;
            a3_a4_fColor[2][0] = d_stRLI[lC].xRed;
            a3_a4_fColor[2][1] = d_stRLI[lC].xGreen;
            a3_a4_fColor[2][2] = d_stRLI[lC].xBlue;
        }
        if (d_fTransparency != NULL)
        {
            a3_a4_fColor[0][3] = d_fTransparency[lA] * 255.0f;
            a3_a4_fColor[1][3] = d_fTransparency[lB] * 255.0f;
            a3_a4_fColor[2][3] = d_fTransparency[lC] * 255.0f;
        }
        else
        {
            a3_a4_fColor[0][3] = 255.0f;
            a3_a4_fColor[1][3] = 255.0f;
            a3_a4_fColor[2][3] = 255.0f;
        }
        for (j = 0; j < 3; j++)
        {
            for (k = 0; k < 4; k++)
            {
                if (a3_a4_fColor[j][k] < 0.0f)
                    a3_a4_fColor[j][k] = 0.0f;
                else if (a3_a4_fColor[j][k] > 255.0f)
                    a3_a4_fColor[j][k] = 255.0f;
            }
        }
        a4_fResult[0] = stWeights.x * a3_a4_fColor[0][0] + stWeights.y * a3_a4_fColor[1][0] + stWeights.z * a3_a4_fColor[2][0];
        a4_fResult[1] = stWeights.x * a3_a4_fColor[0][1] + stWeights.y * a3_a4_fColor[1][1] + stWeights.z * a3_a4_fColor[2][1];
        a4_fResult[2] = stWeights.x * a3_a4_fColor[0][2] + stWeights.y * a3_a4_fColor[1][2] + stWeights.z * a3_a4_fColor[2][2];
        a4_fResult[3] = stWeights.x * a3_a4_fColor[0][3] + stWeights.y * a3_a4_fColor[1][3] + stWeights.z * a3_a4_fColor[2][3];
        return (((((((unsigned long)a4_fResult[3] << 8) | ((unsigned long)a4_fResult[0] & 0xff)) << 8) | ((unsigned long)a4_fResult[1] & 0xff)) << 8) | ((unsigned long)a4_fResult[2] & 0xff));
    }
    return 0;
}

void CUnknownWater::FUN_00498560(MTH3D_tdstVector_ *p_stPosition, float fForce)
{
    float         xX, xY;
    unsigned long ulPlace, ulNbColumns, ulNbPlaces;
    float         fMin;

    if (!m_bPlaced)
        return;
    xX = p_stPosition->xX;
    xY = p_stPosition->xY;
    if (xX < m_stMax.x && xX > m_stMin.x && xY < m_stMax.y && xY > m_stMin.y)
    {
        ulNbColumns = m_ulNbColumns;
        ulNbPlaces = m_ulNbLines * ulNbColumns;
        ulPlace = (unsigned long)((xX - m_stMin.x) / m_fStepX + (float)((unsigned long)((xY - m_stMin.y) / m_fStepY) * ulNbColumns));
        if (ulPlace + ulNbColumns > ulNbPlaces)
            ulPlace = ulNbPlaces - ulNbColumns - 1;
        fMin = -fForce;
        m_a2_p_xHeight[0][ulPlace] = (short)FLOAT_RANGED_RANDOM(fMin, fForce);
        m_a2_p_xHeight[0][ulPlace + 1] = (short)FLOAT_RANGED_RANDOM(fMin, fForce);
        m_a2_p_xHeight[0][ulPlace + ulNbColumns] = (short)FLOAT_RANGED_RANDOM(fMin, fForce);
    }
}

BOOL CUnknownWater::FUN_004986c0(MTH3D_tdstVector_ *p_stPosition, BOOL bRain, float fForce)
{
    BOOL  bResult = FALSE;
    float xX, xY;

    if (m_bPlaced)
    {
        xX = p_stPosition->xX;
        xY = p_stPosition->xY;
        if (xX < m_stMax.x && xX > m_stMin.x && xY < m_stMax.y && xY > m_stMin.y)
        {
            m_bRain = bRain;
            m_fRainForce = fForce;
            if (fForce == 0.0f)
                m_bRain = FALSE;
            m_bWaiting = FALSE;
            FUN_00499780();
        }
    }
    else if (!m_bWaiting)
    {
        m_stWaitingPosition.xX = p_stPosition->xX;
        m_stWaitingPosition.xY = p_stPosition->xY;
        m_fWaitingForce = fForce;
        m_bWaiting = TRUE;
        DAT_0063be7c = TRUE;
        m_bWaitingRain = bRain;
        bResult = TRUE;
    }
    return bResult;
}

void CUnknownWater::FUN_004987b0(MTH3D_tdstVector_ *p_stPosition, MTH3D_tdstVector_ *p_stMove)
{
    if (p_stPosition->xX < m_stLocalMax.x && p_stPosition->xX > m_stLocalMin.x && p_stPosition->xY < m_stLocalMax.y && p_stPosition->xY > m_stLocalMin.y)
    {
        m_stMin.x = m_stLocalMin.x + p_stMove->xX;
        m_stMin.y = m_stLocalMin.y + p_stMove->xY;
        m_stMin.z = m_stLocalMin.z + p_stMove->xZ;
        m_stMax.x = m_stLocalMax.x + p_stMove->xX;
        m_stMax.y = m_stLocalMax.y + p_stMove->xY;
        m_stMax.z = m_stLocalMax.z + p_stMove->xZ;
        m_stMove.xX = p_stMove->xX;
        m_stMove.xY = p_stMove->xY;
        m_stMove.xZ = p_stMove->xZ;
    }
}

void CUnknownWater::FUN_00498840(void)
{
    BOOL               bIndicesDone = FALSE;
    D3DXVECTOR3       *p_stPoint;
    D3DXVECTOR3       *d_stPoints;
    ISI_tdstColor_    *d_stRLI;
    tdstWaterVertex   *p_stVertex;
    unsigned short    *p_uwIndex;
    unsigned short     uwLow, uwHigh, uwLast;
    unsigned long      ulNbPoints, ulNbIndices, i, j;

    m_hMaterial = m_hKey->hVisualMaterial;
    ulNbPoints = m_p_stObject->xNbPoints;
    d_stPoints = (D3DXVECTOR3 *)m_p_stObject->d_stListOfPoints;
    p_stPoint = d_stPoints;
    m_stMax.x = m_stMin.x = p_stPoint->x;
    m_stMax.y = m_stMin.y = p_stPoint->y;
    m_stMax.z = m_stMin.z = p_stPoint->z;
    m_stMax.w = m_stMin.w = 1.0f;
    for (i = 0; i < ulNbPoints; i++)
    {
        if (p_stPoint->x < m_stMin.x)
            m_stMin.x = p_stPoint->x;
        if (p_stPoint->x > m_stMax.x)
            m_stMax.x = p_stPoint->x;
        if (p_stPoint->y < m_stMin.y)
            m_stMin.y = p_stPoint->y;
        if (p_stPoint->y > m_stMax.y)
            m_stMax.y = p_stPoint->y;
        p_stPoint++;
    }
    m_stLocalMin.x = m_stMin.x;
    m_stLocalMin.y = m_stMin.y;
    m_stLocalMin.z = m_stMin.z;
    m_stLocalMax.x = m_stMax.x;
    m_stLocalMax.y = m_stMax.y;
    m_stLocalMax.z = m_stMax.z;
    m_ulNbCellsX = (unsigned long)((m_stMax.x - m_stMin.x) / 0.65f);
    m_ulNbCellsY = (unsigned long)((m_stMax.y - m_stMin.y) / 0.65f);
    m_ulNbCellsX = (m_ulNbCellsX + 15) & ~15;
    m_ulNbColumns = m_ulNbCellsX + 1;
    m_ulNbLines = m_ulNbCellsY + 1;
    m_fStepX = (m_stMax.x - m_stMin.x) / m_ulNbCellsX;
    m_fStepY = (m_stMax.y - m_stMin.y) / m_ulNbCellsY;
    m_a2_p_xBlock[0] = (short *)HMU_fn_p_vMalloc(m_ulNbColumns * m_ulNbLines * sizeof(short) + 4, 1);
    m_a2_p_xBlock[1] = (short *)HMU_fn_p_vMalloc(m_ulNbLines * m_ulNbColumns * sizeof(short) + 4, 1);
    m_a2_p_xHeight[0] = (short *)(((unsigned long)m_a2_p_xBlock[0] + 4) & ~7);
    m_a2_p_xHeight[1] = (short *)(((unsigned long)m_a2_p_xBlock[1] + 4) & ~7);
    m_ulNbVertices = m_ulNbColumns * m_ulNbLines;
    m_ulNbPrimitives = 2 * ((m_ulNbLines - 3) * (m_ulNbColumns + 2) + 2 * m_ulNbColumns);
    if (m_p_stVertices == NULL)
    {
        if (FAILED(GLI_g_p_stD3DDevice->lpVtbl->CreateVertexBuffer(GLI_g_p_stD3DDevice, m_ulNbVertices * sizeof(tdstWaterVertex), (FUN_00470670() ? 0 : D3DUSAGE_SOFTWAREPROCESSING) | D3DUSAGE_DYNAMIC | D3DUSAGE_WRITEONLY, D3DFVF_XYZ | D3DFVF_DIFFUSE, D3DPOOL_DEFAULT, &m_p_stVertices)))
            return;
    }
    else
        bIndicesDone = TRUE;
    if (m_p_stWaves == NULL)
    {
        if (FAILED(GLI_g_p_stD3DDevice->lpVtbl->CreateVertexBuffer(GLI_g_p_stD3DDevice, m_ulNbVertices * sizeof(MTH2D_tdstVector_), (FUN_00470670() ? 0 : D3DUSAGE_SOFTWAREPROCESSING) | D3DUSAGE_DYNAMIC | D3DUSAGE_WRITEONLY, D3DFVF_TEX1, D3DPOOL_DEFAULT, &m_p_stWaves)))
            return;
    }
    ulNbIndices = 2 * (m_ulNbLines + 2 * (m_ulNbLines - 1) * m_ulNbColumns - 2);
    if (m_p_stIndices == NULL)
    {
        if (FAILED(GLI_g_p_stD3DDevice->lpVtbl->CreateIndexBuffer(GLI_g_p_stD3DDevice, ulNbIndices * sizeof(unsigned short), D3DUSAGE_WRITEONLY, D3DFMT_INDEX16, D3DPOOL_DEFAULT, &m_p_stIndices)))
        {
            m_p_stVertices->lpVtbl->Release(m_p_stVertices);
            m_p_stVertices = NULL;
            m_p_stWaves->lpVtbl->Release(m_p_stWaves);
            m_p_stWaves = NULL;
            return;
        }
    }
    if (!bIndicesDone)
    {
        if (FAILED(m_p_stIndices->lpVtbl->Lock(m_p_stIndices, 0, ulNbIndices * sizeof(unsigned short), (BYTE **)&p_uwIndex, 0)))
            return;
        uwLast = (unsigned short)(m_ulNbLines - 2);
        uwLow = 0;
        uwHigh = (unsigned short)m_ulNbColumns;
        m_ulNbIndices = 0;
        for (j = 0; j < m_ulNbLines - 1; j++)
        {
            for (i = 0; i < m_ulNbColumns; i++)
            {
                *p_uwIndex++ = uwHigh++;
                *p_uwIndex++ = uwLow++;
                m_ulNbIndices += 2;
            }
            if (j != uwLast)
            {
                *p_uwIndex++ = uwLow - 1;
                *p_uwIndex++ = (unsigned short)(uwLow - m_ulNbColumns);
                *p_uwIndex++ = (unsigned short)(uwLow - m_ulNbColumns);
                *p_uwIndex++ = (unsigned short)(uwLow + m_ulNbColumns);
                m_ulNbIndices += 4;
            }
        }
        m_p_stIndices->lpVtbl->Unlock(m_p_stIndices);
    }
    if (SUCCEEDED(m_p_stVertices->lpVtbl->Lock(m_p_stVertices, 0, m_ulNbVertices * sizeof(tdstWaterVertex), (BYTE **)&m_p_stLockedVertices, 0)))
    {
        D3DXVECTOR3 stPosition;

        p_stVertex = m_p_stLockedVertices;
        stPosition.x = m_stMin.x;
        stPosition.y = m_stMin.y;
        stPosition.z = m_stMin.z;
        d_stRLI = m_hRLI != NULL ? ISI_fn_dGetVertexRLI(m_hRLI) : NULL;
        for (j = 0; j < m_ulNbLines; j++)
        {
            stPosition.x = m_stMin.x;
            for (i = 0; i < m_ulNbColumns; i++)
            {
                unsigned long ulColor = FUN_004980c0(&stPosition, d_stPoints, d_stRLI, ulNbPoints);
                MTH3D_M_vSetVectorElements(&p_stVertex->stPosition, stPosition.x, stPosition.y, stPosition.z);
                p_stVertex->ulColor = ulColor;
                p_stVertex++;
                stPosition.x += m_fStepX;
            }
            stPosition.y += m_fStepY;
        }
        m_p_stVertices->lpVtbl->Unlock(m_p_stVertices);
        for (i = 0; i < m_ulNbLines * m_ulNbColumns; i++)
        {
            m_a2_p_xHeight[0][i] = 0;
            m_a2_p_xHeight[1][i] = 0;
        }
    }
}

void CUnknownWater::FUN_00498d10(MTH3D_tdstVector_ *p_stPosition, float fForce)
{
    unsigned long ulNbColumns = m_ulNbColumns;
    unsigned long ulNbPlaces = m_ulNbLines * ulNbColumns;
    float         xX = p_stPosition->xX;
    float         xY = p_stPosition->xY;
    unsigned long ulPlace;
    float         fMin;

    if (xX < m_stMax.x && xX > m_stMin.x && xY < m_stMax.y && xY > m_stMin.y && p_stPosition->xZ <= m_stMax.z)
    {
        ulPlace = (unsigned long)((xX - m_stMin.x) / m_fStepX + (float)((unsigned long)((xY - m_stMin.y) / m_fStepY) * ulNbColumns));
        if (ulPlace + ulNbColumns > ulNbPlaces)
            ulPlace = ulNbPlaces - ulNbColumns - 1;
        if (m_p_stLockedVertices[ulPlace].ulColor & 0xff000000)
        {
            fMin = fForce * 0.5f;
            m_a2_p_xHeight[0][ulPlace] = (short)FLOAT_RANGED_RANDOM(fMin, fForce);
            m_a2_p_xHeight[0][ulPlace + 1] = (short)FLOAT_RANGED_RANDOM(fMin, fForce);
            m_a2_p_xHeight[0][ulPlace + ulNbColumns] = (short)FLOAT_RANGED_RANDOM(fMin, fForce);
        }
    }
}

#define WATER_C_xScale (1.0f / 1024.0f)

static short fn_wSaturate(long lValue)
{
    return (short)(lValue < -32768 ? -32768 : lValue > 32767 ? 32767 : lValue);
}

void CUnknownWater::FUN_00498e90(D3DMATRIX *p_stMatrix)
{
    unsigned long     ulNbColumns, ulNbInside, ulX, ulPlace, i;
    short            *p_xNew, *p_xOld;
    MTH3D_tdstVector_ stPosition;
    long              lHeight;

    if (EngineIsFrozen() || fn_bIsEngineInPause())
        return;
    if (!m_stClock.FUN_00497b30((float)g_stEngineStructure.stEngineTimer.ulCurrentTimerCount))
        return;
    ulNbColumns = m_ulNbColumns;
    p_xNew = m_a2_p_xHeight[m_ulCurrent];
    p_xOld = m_a2_p_xHeight[m_ulCurrent ^ 1];
    if (m_p_stVertices == NULL)
        return;
    if (FAILED(m_p_stWaves->lpVtbl->Lock(m_p_stWaves, 0, m_ulNbVertices * sizeof(MTH2D_tdstVector_), (BYTE **)&m_p_stLockedWaves, D3DLOCK_DISCARD)))
        return;

    if (!m_bPlaced)
    {
        m_stMatrix.m[3][0] = p_stMatrix->m[3][0];
        m_stMatrix.m[3][1] = p_stMatrix->m[3][1];
        m_stMatrix.m[3][2] = p_stMatrix->m[3][2];
        m_stMax.x += p_stMatrix->m[3][0];
        m_stMax.y += p_stMatrix->m[3][1];
        m_stMax.z += p_stMatrix->m[3][2];
        m_stMin.x += p_stMatrix->m[3][0];
        m_stMin.y += p_stMatrix->m[3][1];
        m_stMin.z += p_stMatrix->m[3][2];
        m_bPlaced = TRUE;
        if (DAT_0063be7c)
            FUN_00499730();
    }

    if (!((float)fabs(AGO_g_stMainCharacterPreviousPosition.xX - AGO_g_stMainCharacterCurrentPosition.xX) < 0.001f
       && (float)fabs(AGO_g_stMainCharacterPreviousPosition.xY - AGO_g_stMainCharacterCurrentPosition.xY) < 0.001f
       && (float)fabs(AGO_g_stMainCharacterPreviousPosition.xZ - AGO_g_stMainCharacterCurrentPosition.xZ) < 0.001f))
    {
        stPosition = AGO_g_stMainCharacterFinalPosition;
        FUN_00498d10(&stPosition, 400.0f);
    }

    p_xNew += ulNbColumns;
    p_xOld += ulNbColumns;
    if (m_bRain)
    {
        for (i = (unsigned long)(ulNbColumns * 0.2f); i; i--)
        {
            ulX = (unsigned long)FLOAT_RANGED_RANDOM(1.0f, (float)(ulNbColumns - 2) + 1.0f);
            ulPlace = (unsigned long)FLOAT_RANGED_RANDOM(1.0f, (float)(m_ulNbLines - 2) + 1.0f) * ulNbColumns + ulX;
            m_a2_p_xHeight[0][ulPlace] = (short)(m_a2_p_xHeight[0][ulPlace] + FLOAT_RANGED_RANDOM(-m_fRainForce, m_fRainForce));
            m_a2_p_xHeight[0][ulPlace + 1] = (short)(m_a2_p_xHeight[0][ulPlace + 1] + FLOAT_RANGED_RANDOM(-m_fRainForce, m_fRainForce));
            m_a2_p_xHeight[0][ulPlace + ulNbColumns] = (short)(m_a2_p_xHeight[0][ulPlace + ulNbColumns] + FLOAT_RANGED_RANDOM(-m_fRainForce, m_fRainForce));
        }
    }

    ulNbInside = (m_ulNbLines - 2) * m_ulNbColumns;
    for (i = 0; i < (ulNbInside & ~3); i++)
    {
        lHeight = fn_wSaturate((long)p_xOld[i - ulNbColumns] + p_xOld[(long)i - 1]);
        lHeight = fn_wSaturate(lHeight + p_xOld[i + 1]);
        lHeight = fn_wSaturate(lHeight + p_xOld[i + ulNbColumns]);
        lHeight = fn_wSaturate(((short)(lHeight * 3) >> 3) + (p_xOld[i] >> 1));
        lHeight = fn_wSaturate(lHeight - p_xNew[i]);
        p_xNew[i] = fn_wSaturate(lHeight - (lHeight >> 5));
    }

    for (i = 0; i < ulNbColumns; i++, m_p_stLockedWaves++)
    {
        m_p_stLockedWaves->xX = 0.0f;
        m_p_stLockedWaves->xY = 0.0f;
    }
    for (i = 0; i < ulNbInside; i++, m_p_stLockedWaves++)
    {
        m_p_stLockedWaves->xX = (p_xNew[i] + p_xNew[(long)i - 1]) * WATER_C_xScale;
        m_p_stLockedWaves->xY = (p_xNew[i] + p_xNew[(long)i - (long)ulNbColumns]) * WATER_C_xScale;
    }
    for (i = 0; i < ulNbColumns; i++, m_p_stLockedWaves++)
    {
        m_p_stLockedWaves->xX = 0.0f;
        m_p_stLockedWaves->xY = 0.0f;
    }
    m_p_stWaves->lpVtbl->Unlock(m_p_stWaves);

    p_xNew = m_a2_p_xHeight[m_ulCurrent];
    for (i = 0; i < m_ulNbLines; i++, p_xNew += ulNbColumns)
    {
        p_xNew[0] = 0;
        p_xNew[ulNbColumns - 1] = 0;
    }
}

void CUnknownWater::FUN_004993a0(D3DMATRIX *p_stMatrix)
{
    m_stMatrix.m[3][0] = m_stMove.xX + p_stMatrix->m[3][0];
    m_stMatrix.m[3][1] = m_stMove.xY + p_stMatrix->m[3][1];
    m_stMatrix.m[3][2] = m_stMove.xZ + p_stMatrix->m[3][2];
    GLI_g_p_stD3DDevice->lpVtbl->SetTransform(GLI_g_p_stD3DDevice, D3DTS_WORLD, &m_stMatrix);
    if (DAT_0063be78 == 0)
    {
        DWORD a_ulDeclaration[] =
        {
            D3DVSD_STREAM(0),
            D3DVSD_REG(0, 2),
            D3DVSD_REG(D3DVSDE_DIFFUSE, D3DVSDT_D3DCOLOR),
            D3DVSD_STREAM(1),
            D3DVSD_REG(7, 1),
            D3DVSD_END()
        };
        GLI_g_p_stD3DDevice->lpVtbl->CreateVertexShader(GLI_g_p_stD3DDevice, a_ulDeclaration, NULL, &DAT_0063be78, 0);
    }
    GLI_g_p_stD3DDevice->lpVtbl->SetVertexShader(GLI_g_p_stD3DDevice, DAT_0063be78);
    GLI_g_p_stD3DDevice->lpVtbl->SetStreamSource(GLI_g_p_stD3DDevice, 0, m_p_stVertices, sizeof(tdstWaterVertex));
    GLI_g_p_stD3DDevice->lpVtbl->SetStreamSource(GLI_g_p_stD3DDevice, 1, m_p_stWaves, sizeof(MTH2D_tdstVector_));
    GLI_g_p_stD3DDevice->lpVtbl->SetIndices(GLI_g_p_stD3DDevice, m_p_stIndices, 0);
    GLI_g_p_stD3DDevice->lpVtbl->DrawIndexedPrimitive(GLI_g_p_stD3DDevice, D3DPT_TRIANGLESTRIP, 0, m_ulNbVertices, 0, m_ulNbPrimitives);
    m_ulCurrent ^= 1;
}

CUnknownWaterList::CUnknownWaterList(void)
{
    m_pFirst = NULL;
}

CUnknownWaterList::~CUnknownWaterList()
{
    Clear();
}

void CUnknownWaterList::Clear(void)
{
    Node *pNode = m_pFirst;
    Node *pNext;

    while (pNode != NULL)
    {
        pNext = pNode->m_pNext;
        delete pNode->m_pItem;
        HMU_fn_vFree((void **)&pNode, 1);
        pNode = pNext;
    }
    m_pFirst = NULL;
}

void CUnknownWaterList::Add(CUnknownWater *pItem)
{
    Node *pNode = (Node *)HMU_fn_p_vMalloc(sizeof(Node), 1);
    Node *pLast;

    pNode->m_pNext = NULL;
    pNode->m_pItem = pItem;
    if (m_pFirst == NULL)
        m_pFirst = pNode;
    else
    {
        pLast = m_pFirst;
        while (pLast->m_pNext != NULL)
            pLast = pLast->m_pNext;
        pLast->m_pNext = pNode;
    }
}

CUnknownWater *CUnknownWaterList::Find(GEO_tdstElementIndexedTriangles_ *hKey)
{
    Node *pNode = m_pFirst;

    while (pNode != NULL && pNode->m_pItem->m_hKey != hKey)
        pNode = pNode->m_pNext;
    if (pNode != NULL && pNode->m_pItem->m_hKey == hKey)
        return pNode->m_pItem;
    return NULL;
}

CUnknownWaterList DAT_0063be70;
CUnknownWaterList DAT_0063be74;

extern "C" void FUN_004995f0(GEO_tdstElementIndexedTriangles_ *p_stElement, D3DMATRIX *p_stMatrix)
{
    CUnknownWater *pWater = DAT_0063be70.Find(p_stElement);

    if (pWater != NULL)
    {
        pWater->FUN_00498e90(p_stMatrix);
        pWater->FUN_004993a0(p_stMatrix);
    }
}

extern "C" void FUN_00499620(void)
{
    DAT_0063be70.Clear();
}

extern "C" void FUN_00499630(void *hObject, GEO_tdstElementIndexedTriangles_ *p_stElement, long hRLI)
{
    CUnknownWater *pWater;

    if (DAT_0063be70.Find(p_stElement) == NULL)
    {
        pWater = new CUnknownWater;
        pWater->m_hKey = p_stElement;
        pWater->m_p_stObject = (GEO_tdstGeometricObject_ *)hObject;
        pWater->m_hRLI = (void *)hRLI;
        pWater->FUN_00498840();
        DAT_0063be70.Add(pWater);
    }
}

extern "C" void FUN_00499690(MTH3D_tdstVector_ *p_stPosition, float fForce)
{
    CUnknownWaterList::Node *pNode;

    for (pNode = DAT_0063be70.m_pFirst; pNode != NULL; pNode = pNode->m_pNext)
        pNode->m_pItem->FUN_00498560(p_stPosition, fForce);
}

extern "C" void FUN_004996c0(MTH3D_tdstVector_ *p_stPosition, int bRain, float fForce)
{
    CUnknownWaterList::Node *pNode;

    for (pNode = DAT_0063be70.m_pFirst; pNode != NULL; pNode = pNode->m_pNext)
        if (pNode->m_pItem->FUN_004986c0(p_stPosition, bRain, fForce))
            break;
}

extern "C" void FUN_00499700(MTH3D_tdstVector_ *p_stPosition, MTH3D_tdstVector_ *p_stMove)
{
    CUnknownWaterList::Node *pNode;

    for (pNode = DAT_0063be70.m_pFirst; pNode != NULL; pNode = pNode->m_pNext)
        pNode->m_pItem->FUN_004987b0(p_stPosition, p_stMove);
}

void CUnknownWater::FUN_00499730(void)
{
    CUnknownWaterList::Node *pNode;

    for (pNode = DAT_0063be70.m_pFirst; pNode != NULL && DAT_0063be7c; pNode = pNode->m_pNext)
        FUN_004986c0(&pNode->m_pItem->m_stWaitingPosition, pNode->m_pItem->m_bWaitingRain, (pNode->m_pItem->m_fWaitingForce));
}

extern "C" void FUN_00499780(void)
{
    CUnknownWaterList::Node *pNode;

    DAT_0063be7c = FALSE;
    for (pNode = DAT_0063be70.m_pFirst; pNode != NULL; pNode = pNode->m_pNext)
        DAT_0063be7c |= pNode->m_pItem->m_bWaiting;
}

extern "C" long FUN_004997b0(GEO_tdstElementIndexedTriangles_ *p_stElement)
{
    GLI_tdstMaterial_ *p_stMaterial = p_stElement->hVisualMaterial;
    long               bFound = FALSE;
    unsigned long      i;
    char              *p_szName;

    for (i = 0; i < 4; i++)
    {
        if (p_stMaterial->a_stMultiMaterial[i].pst_Texture != NULL)
        {
            p_szName = p_stMaterial->a_stMultiMaterial[i].pst_Texture->szFileName;
            if (p_szName != NULL && *p_szName != 0 && strstr(p_szName, "waterfx") != NULL)
                bFound = TRUE;
        }
    }
    return bFound;
}
