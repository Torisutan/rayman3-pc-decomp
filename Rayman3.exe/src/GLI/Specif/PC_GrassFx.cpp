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
#include "GLI/Specif/PC_DeviceState.h"
}

class CUnknownGrass
{
public:
    CUnknownGrass(void);
    ~CUnknownGrass();
    void FUN_00419300(GEO_tdstElementIndexedTriangles_ *hKey);
    void FUN_00497660(D3DMATRIX *p_stMatrix);
    BOOL FUN_004976e0(void);
    void FUN_004977f0(void);

    GEO_tdstElementIndexedTriangles_ *m_hKey;
    long                              m_lLayer;
    D3DMATRIX                         m_stMatrix;
    D3DMATRIX                         m_stLayerMatrix;
    BOOL                              m_bLast;
    unsigned long                     m_ulZWrite;
};

class CUnknownGrassList
{
public:
    struct Node
    {
        CUnknownGrass *m_pItem;
        Node          *m_pNext;
    };

    CUnknownGrassList(void);
    ~CUnknownGrassList();
    void Clear(void);
    void Add(CUnknownGrass *pItem);
    CUnknownGrass *Find(GEO_tdstElementIndexedTriangles_ *hKey);

    Node *m_pFirst;
};

extern "C" {
extern IDirect3DDevice8 *GLI_g_p_stD3DDevice;
}

CUnknownGrass::CUnknownGrass(void)
{
    m_hKey = NULL;
    m_bLast = FALSE;
}

CUnknownGrass::~CUnknownGrass()
{
    m_hKey = NULL;
}

void CUnknownGrass::FUN_00419300(GEO_tdstElementIndexedTriangles_ *hKey)
{
    m_hKey = hKey;
}

void CUnknownGrass::FUN_00497660(D3DMATRIX *p_stMatrix)
{
    if (m_bLast)
    {
        m_ulZWrite = DAT_007eaf60.ulZWriteEnable;
        if (DAT_007eaf60.ulZWriteEnable != FALSE)
        {
            GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, D3DRS_ZWRITEENABLE, FALSE);
            DAT_007eaf60.ulZWriteEnable = FALSE;
        }
    }
    else
    {
        m_lLayer = 4;
        m_stMatrix = *p_stMatrix;
        m_stLayerMatrix = *p_stMatrix;
        GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, D3DRS_ALPHAREF, 0);
    }
}

BOOL CUnknownGrass::FUN_004976e0(void)
{
    BOOL bMore;

    if (m_bLast)
    {
        if (DAT_007eaf60.ulZWriteEnable != m_ulZWrite)
        {
            GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, D3DRS_ZWRITEENABLE, m_ulZWrite);
            DAT_007eaf60.ulZWriteEnable = m_ulZWrite;
        }
        return FALSE;
    }
    bMore = m_lLayer > 0;
    if (m_lLayer == 4)
        m_stLayerMatrix.m[3][2] += 0.25f;
    m_lLayer--;
    if (bMore)
    {
        m_stLayerMatrix.m[3][2] -= 0.05f;
        GLI_g_p_stD3DDevice->lpVtbl->SetTransform(GLI_g_p_stD3DDevice, D3DTS_WORLD, &m_stLayerMatrix);
        GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, D3DRS_ALPHAREF, (unsigned long)(m_lLayer * 57.5f + 10.0f));
    }
    else
    {
        m_stLayerMatrix.m[3][2] = m_stMatrix.m[3][2] + 0.25f;
        GLI_g_p_stD3DDevice->lpVtbl->SetTransform(GLI_g_p_stD3DDevice, D3DTS_WORLD, &m_stLayerMatrix);
        GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, D3DRS_ALPHAREF, 0xC0);
        m_bLast = TRUE;
    }
    return bMore;
}

void CUnknownGrass::FUN_004977f0(void)
{
    GLI_g_p_stD3DDevice->lpVtbl->SetTransform(GLI_g_p_stD3DDevice, D3DTS_WORLD, &m_stMatrix);
    GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, D3DRS_ALPHAREF, 0xC0);
    m_bLast = FALSE;
}

CUnknownGrassList::CUnknownGrassList(void)
{
    m_pFirst = NULL;
}

CUnknownGrassList::~CUnknownGrassList()
{
    Clear();
}

void CUnknownGrassList::Clear(void)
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

void CUnknownGrassList::Add(CUnknownGrass *pItem)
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

CUnknownGrass *CUnknownGrassList::Find(GEO_tdstElementIndexedTriangles_ *hKey)
{
    Node *pNode = m_pFirst;

    while (pNode != NULL && pNode->m_pItem->m_hKey != hKey)
        pNode = pNode->m_pNext;
    if (pNode != NULL && pNode->m_pItem->m_hKey == hKey)
        return pNode->m_pItem;
    return NULL;
}

CUnknownGrassList DAT_0063be5c;
CUnknownGrassList DAT_0063be60;
CUnknownGrass    *DAT_0063be64;
BOOL              DAT_0063be68;
BOOL              DAT_0063be6c;
BOOL              DAT_005c04a4 = TRUE;

extern "C" void FUN_00497980(GEO_tdstElementIndexedTriangles_ *p_stElement)
{
    CUnknownGrass *pGrass;

    if (DAT_0063be5c.Find(p_stElement) == NULL)
    {
        pGrass = new CUnknownGrass;
        pGrass->FUN_00419300(p_stElement);
        DAT_0063be5c.Add(pGrass);
    }
}

extern "C" void FUN_004979e0(GEO_tdstElementIndexedTriangles_ *p_stElement)
{
    CUnknownGrass *pGrass;

    if (DAT_005c04a4)
    {
        pGrass = DAT_0063be5c.Find(p_stElement);
        if (pGrass != NULL)
            DAT_0063be64 = pGrass;
    }
}

extern "C" void FUN_00497a10(D3DMATRIX *p_stMatrix)
{
    if (DAT_0063be64 != NULL)
    {
        DAT_0063be64->FUN_00497660(p_stMatrix);
        DAT_0063be68 = TRUE;
        DAT_0063be6c = FALSE;
    }
}

extern "C" BOOL FUN_00497a40(void)
{
    if (DAT_0063be64 != NULL)
    {
        if (DAT_0063be64->FUN_004976e0())
            return TRUE;
        DAT_0063be6c = TRUE;
    }
    return FALSE;
}

extern "C" void FUN_00497a70(void)
{
    if (DAT_0063be64 != NULL)
    {
        DAT_0063be64->FUN_004977f0();
        DAT_0063be64 = NULL;
        DAT_0063be6c = FALSE;
        DAT_0063be68 = FALSE;
    }
}

extern "C" BOOL FUN_00497aa0(void)
{
    return DAT_0063be68;
}

extern "C" void FUN_00497ab0(void)
{
    DAT_0063be5c.Clear();
}

extern "C" long FUN_00497ac0(struct GEO_tdstElementIndexedTriangles_* p_stElement)
{
    struct GLI_tdstMaterial_* p_stMaterial = p_stElement->hVisualMaterial;
    long bFound = FALSE;
    unsigned long i;
    char *p_szName;

    for (i = 0; i < 4; i++)
    {
        if (p_stMaterial->a_stMultiMaterial[i].pst_Texture != NULL)
        {
            p_szName = p_stMaterial->a_stMultiMaterial[i].pst_Texture->szFileName;
            if (p_szName != NULL && *p_szName != 0 && strstr(p_szName, "grassfx") != NULL)
                bFound = TRUE;
        }
    }
    return bFound;
}
