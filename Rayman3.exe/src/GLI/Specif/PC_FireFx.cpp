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
#include "ago/C_Vector.h"

struct tdstFireParticle
{
    C_Vector stPosition;
    C_Vector stSpeed;
    float    fAlpha;
    float    fAlphaSpeed;
    float    fSize;
    float    fUnknown2C;
};

class CUnknownFireBase
{
public:
    virtual ~CUnknownFireBase() {}
};

class CUnknownFire : public CUnknownFireBase
{
public:
    CUnknownFire(GEO_tdstElementIndexedTriangles_ *hKey);
    virtual ~CUnknownFire();
    void FUN_004970d0(MTH3D_tdstVector_ *p_stPosition, GLI_tdstMaterial_ *p_stMaterial);
    void FUN_00497150(tdstFireParticle *p_stParticle);
    void FUN_00497290(float fTime);
    void FUN_00497400(GLD_tdstViewportAttributes_ *p_stViewport, GLI_tdstMaterial_ *p_stMaterial);

    GEO_tdstElementIndexedTriangles_ *m_hKey;
    C_Vector                          m_stPosition;
    float                             m_fUnknown18;
    tdstFireParticle                 *m_d_stParticles;
    unsigned long                     m_ulNbParticles;
    BOOL                              m_bFirst;
    float                             m_fLastTime;
};

class CUnknownFireList
{
public:
    struct Node
    {
        CUnknownFire *m_pItem;
        Node         *m_pNext;
    };

    CUnknownFireList(void);
    ~CUnknownFireList();
    void Clear(void);
    void Add(CUnknownFire *pItem);
    CUnknownFire *Find(GEO_tdstElementIndexedTriangles_ *hKey);

    Node *m_pFirst;
};

CUnknownFire::CUnknownFire(GEO_tdstElementIndexedTriangles_ *hKey)
{
    m_ulNbParticles = 30;
    m_hKey = hKey;
    m_d_stParticles = (tdstFireParticle *)HMU_fn_p_vMalloc(m_ulNbParticles * sizeof(tdstFireParticle), 1);
    m_bFirst = TRUE;
    m_fLastTime = (float)g_stEngineStructure.stEngineTimer.ulCurrentTimerCount;
}

CUnknownFire::~CUnknownFire()
{
    if (m_d_stParticles != NULL)
    {
        HMU_fn_vFree((void **)&m_d_stParticles, 1);
        m_d_stParticles = NULL;
    }
}

void CUnknownFire::FUN_004970d0(MTH3D_tdstVector_ *p_stPosition, GLI_tdstMaterial_ *p_stMaterial)
{
    unsigned long i, ulNb;

    m_stPosition = *p_stPosition;
    p_stMaterial->a_stMultiMaterial[0].a2_fSpeedTrans[0] = p_stMaterial->a_stMultiMaterial[0].a2_fSpeedTrans[1] =
        p_stMaterial->a_stMultiMaterial[0].a2_fDynamicTrans[0] = p_stMaterial->a_stMultiMaterial[0].a2_fDynamicTrans[1] = 0.0f;
    ulNb = m_ulNbParticles;
    for (i = 0; i != ulNb; i++)
        FUN_00497150(&m_d_stParticles[i]);
    for (i = 0; i < 100; i++)
        FUN_00497290(0.016f);
    m_bFirst = FALSE;
}

void CUnknownFire::FUN_00497150(tdstFireParticle *p_stParticle)
{
    C_Vector *p_stSpeed = &p_stParticle->stSpeed;

    p_stSpeed->Vector[0] = FLOAT_RANGED_RANDOM(-2.0f, 2.0f);
    p_stSpeed->Vector[1] = FLOAT_RANGED_RANDOM(-2.0f, 2.0f);
    p_stSpeed->Vector[2] = FLOAT_RANGED_RANDOM(4.3f, 7.2f);
    p_stSpeed->Vector[3] = 0.0f;
    p_stParticle->stPosition = m_stPosition;
    p_stParticle->stPosition.Vector[0] += FLOAT_RANGED_RANDOM(-0.2f, 0.2f);
    p_stParticle->stPosition.Vector[1] += FLOAT_RANGED_RANDOM(-0.2f, 0.2f);
    p_stParticle->fAlpha = FLOAT_RANGED_RANDOM(50.0f, 80.0f);
    p_stParticle->fAlphaSpeed = FLOAT_RANGED_RANDOM(50.0f, 100.0f);
    p_stParticle->fSize = FLOAT_RANGED_RANDOM(0.6f, 0.85f);
}

void CUnknownFire::FUN_00497290(float fTime)
{
    tdstFireParticle *d_stParticles;
    C_Vector          stMove;
    unsigned long     i, ulNb;
    float             fUp, fShrink, fCentre;

    if (g_stEngineStructure.bEngineFrozen)
        return;
    if (fTime > g_stEngineStructure.stEngineTimer.xFrameLength * 2.0f || fTime < 0.0f)
        fTime = g_stEngineStructure.stEngineTimer.xFrameLength;
    fUp = fTime * 50.0f;
    fShrink = fTime * 1.95f;
    m_fLastTime = (float)g_stEngineStructure.stEngineTimer.ulCurrentTimerCount;
    fCentre = (fTime / 0.032f) * 0.6f;
    ulNb = m_ulNbParticles;
    d_stParticles = m_d_stParticles;
    for (i = 0; i != ulNb; i++)
    {
        stMove = d_stParticles[i].stSpeed;
        stMove *= fTime;
        d_stParticles[i].stPosition += stMove;
        d_stParticles[i].stSpeed[2] += fUp;
        stMove = m_stPosition;
        stMove[0] -= d_stParticles[i].stPosition[0];
        stMove[1] -= d_stParticles[i].stPosition[1];
        stMove[2] = 0.0f;
        stMove[0] *= fCentre;
        stMove[1] *= fCentre;
        d_stParticles[i].stSpeed += stMove;
        d_stParticles[i].fAlpha -= d_stParticles[i].fAlphaSpeed * fTime;
        d_stParticles[i].fSize -= fShrink;
        if (d_stParticles[i].fAlpha <= 0.0f || d_stParticles[i].fSize <= 0.0f)
            FUN_00497150(&d_stParticles[i]);
    }
}

void CUnknownFire::FUN_00497400(GLD_tdstViewportAttributes_ *p_stViewport, GLI_tdstMaterial_ *p_stMaterial)
{
    tdstFireParticle *d_stParticles = m_d_stParticles, *p = d_stParticles;
    unsigned long     i, ulNb;

    GLI_vSetGlobalAlpha(0.9f);
    ulNb = m_ulNbParticles;
    for (i = 0; i != ulNb; p++, i++)
    {
        GLI_vSetGlobalAlpha(d_stParticles[i].fAlpha);
        GLI_vDrawWorldSpriteOpt((MTH3D_tdstVector_ *)&p->stPosition, p_stMaterial, d_stParticles[i].fSize, d_stParticles[i].fSize * 1.3f, p_stViewport, 1);
    }
    GLI_vEndWorldSprites();
}

CUnknownFireList::CUnknownFireList(void)
{
    m_pFirst = NULL;
}

CUnknownFireList::~CUnknownFireList()
{
    Clear();
}

void CUnknownFireList::Clear(void)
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

void CUnknownFireList::Add(CUnknownFire *pItem)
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

CUnknownFire *CUnknownFireList::Find(GEO_tdstElementIndexedTriangles_ *hKey)
{
    Node *pNode = m_pFirst;

    while (pNode != NULL && pNode->m_pItem->m_hKey != hKey)
        pNode = pNode->m_pNext;
    if (pNode != NULL && pNode->m_pItem->m_hKey == hKey)
        return pNode->m_pItem;
    return NULL;
}

CUnknownFireList DAT_0063be58;
CUnknownFireList DAT_0063be54;

extern "C" void FUN_004974f0(GLD_tdstViewportAttributes_ *p_stViewport, MTH3D_tdstVector_ *p_stPosition, GEO_tdstElementIndexedTriangles_ *p_stElement, GLI_tdstMaterial_ *p_stMaterial)
{
    CUnknownFire *pFire = DAT_0063be58.Find(p_stElement);

    if (pFire != NULL)
    {
        if (pFire->m_bFirst)
            pFire->FUN_004970d0(p_stPosition, p_stMaterial);
        pFire->FUN_00497290(((float)g_stEngineStructure.stEngineTimer.ulCurrentTimerCount - pFire->m_fLastTime) * 0.001f);
        pFire->FUN_00497400(p_stViewport, p_stMaterial);
        pFire->m_fLastTime = (float)g_stEngineStructure.stEngineTimer.ulCurrentTimerCount;
    }
}

extern "C" void FUN_00497580(void)
{
    DAT_0063be58.Clear();
}

extern "C" void FUN_00497590(GEO_tdstElementIndexedTriangles_ *p_stElement)
{
    if (DAT_0063be58.Find(p_stElement) == NULL)
        DAT_0063be58.Add(new CUnknownFire(p_stElement));
}

extern "C" long FUN_004975e0(struct GEO_tdstElementIndexedTriangles_* p_stElement)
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
            if (p_szName != NULL && *p_szName != 0 && strstr(p_szName, "firefx") != NULL)
                bFound = TRUE;
        }
    }
    return bFound;
}
