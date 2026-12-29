#include <stddef.h>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <math.h>
extern "C" {
#include "GAM.h"
#include "GLI.h"
#include "MTH.h"
#include "MAT.h"
#include "SCT.h"
#include "TXT.h"
#include "ago.h"
}
#include "ago/AGO3.h"

inline void* operator new(size_t, void* p)
{
    return p;
}

unsigned int AGO3_g_Parts[2048];
unsigned int g_hLastAllocatedAGO3;
int g_bReInitAGO;
unsigned int g_dwAGOHandle;
unsigned int AGO_gProcessTrameCounter;
unsigned int g_ulNumberOfAgos3;
unsigned int AGO_g_WasDisplayedInMirror_DoNOT_Burry;
int AGO_g_WeirdAura;
float UpMul = 0.15f;
int AGO3_g_Impose_SUB_BlendingMode;
static const int AGO3_C_WaveEnvelopedFistShape[51] =
{
    11, 28, 36, 44, 49, 53, 56, 58, 60, 61, 62, 63, 63, 63, 63, 63,
    62, 60, 59, 57, 54, 51, 47, 43, 40, 36, 32, 29, 26, 23, 20, 17,
    15, 14, 12, 10, 9, 8, 7, 7, 6, 4, 4, 3, 3, 2, 2, 1,
    1, 0, 0
};
static const int AGO3_C_HUShape[25] =
{
    20, 20, 21, 22, 23, 25, 27, 29, 31, 33, 36, 40, 42, 45, 48,
    53, 57, 62, 67, 74, 80, 87, 95, 106, 118
};

extern "C" void FUN_00485870(ACP_tdxHandleOfMaterial hMaterial);
extern "C" void GLI_vDrawWorldQuadWithUVsAndFade(GLD_tdstViewportAttributes_* hVp, MTH3D_tdstVector_* p_stP1, MTH3D_tdstVector_* p_stP2, MTH3D_tdstVector_* p_stP3, MTH3D_tdstVector_* p_stP4, float fU0, float fV0, float fU1, float fV1, GLI_tdstMaterial_* hMaterial, float fAlpha, float fFade);
extern "C" int GLI_vDrawWorldSpriteWithUVsOrientedOpt(MTH3D_tdstVector_* param0, GLI_tdstMaterial_* hVisualMaterial, float SizeX, float SizeY, float U1, float V1, float U2, float V2, GLD_tdstViewportAttributes_* _p_stViewport, unsigned int AnimTime, float fAngle);
extern "C" void GLI_vDrawWorldQuadWithUVsAndAlpha(GLD_tdstViewportAttributes_* hVp, float* x1, float* x2, float* x3, float* x4, float U1, float V1, float U2, float V2, float fAlpha1, float fAlpha2, float fAlpha3, float fAlpha4, GLI_tdstMaterial_* pMaterial);
extern "C" void GLI_v_CalculateVectorsFor3DRain(MAT_tdstTransformation_* pInvertedCam, MTH3D_tdstVector_* pDirection, float sx, float sy);
extern "C" MTH3D_tdstVector_ GLI_g_stXVect;
extern "C" MTH3D_tdstVector_ GLI_g_stYVect;
extern "C" void GLI_vDrawWorldOrthoPlanarOrientedSprite(float* param0, void* pMaterial, float fscaleX, float fscaleY, GLD_tdstViewportAttributes_* _p_stViewport, MTH3D_tdstVector_* p_stV1, MTH3D_tdstVector_* p_stV2, float fAngle);
extern "C" int GLI_vDrawWorldSpriteColor(MTH3D_tdstVector_* pPosition, GLI_tdstMaterial_* pMaterial, float SizeX, float SizeY, GLD_tdstViewportAttributes_* _p_stViewport, unsigned int AnimTime, unsigned int ulColor);
extern "C" int GLI_vDrawWorldOrthoPlanarSpriteColor(MTH3D_tdstVector_* param0, GLI_tdstMaterial_* hVisualMaterial, float SizeX, float SizeY, GLD_tdstViewportAttributes_* _p_stViewport, unsigned int AnimTime, MTH3D_tdstVector_* p_stV1, MTH3D_tdstVector_* p_stV2, unsigned int ulColor);

extern "C" float AGO2_g_pfCosTable[];
extern "C" float* p_fCosTable = AGO2_g_pfCosTable;

inline float AGO3_xFastSin(float xAngle)
{
    return p_fCosTable[(int)(xAngle * 81.48733f) & 0x1ff];
}

inline float AGO3_xFastCos(float xAngle)
{
    return p_fCosTable[((int)(xAngle * 81.48733f) + 0x80) & 0x1ff];
}

extern "C" void GLI_vEnableDepthTest(void);
extern "C" void GLI_vDisableDepthTest(void);
extern "C" int GLI_g_UseAlphaTest;
extern "C" int GLI_vDrawWorldOrthoPlanarSprite(MTH3D_tdstVector_* p_stPosition, GLI_tdstMaterial_* hVisualMaterial, float SizeX, float SizeY, GLD_tdstViewportAttributes_* p_stViewport, unsigned int AnimTime, MTH3D_tdstVector_* p_stV1, MTH3D_tdstVector_* p_stV2);
extern "C" void GLI_vDrawWorldSemiLookatSpriteWithUVs(MTH3D_tdstVector_* p_stPosition, MTH3D_tdstVector_* p_stDirection, GLI_tdstMaterial_* hMaterial, float fSize, GLD_tdstViewportAttributes_* hVp, float fU0, float fV0, float fU1, float fV1);

extern "C" void FUN_004a8350(void);
extern "C" unsigned int AGO3_dwGetLastHandle(void);
extern "C" void AGO3_DisplayTransitionMessage(GLD_tdstViewportAttributes_* hVp);

int AGO3_LinkChainComputing::m_hHandle;

extern unsigned int AGO_G_CurrentVU1Frame;

int AGO3_FistSmoke::m_hHandle;

AGO3_TurningFistSmoke* AGO3_TurningFistSmoke::m_pAGO3_TFS_Object;
int AGO3_TurningFistSmoke::m_bInProgress[2];
C_Vector AGO3_TurningFistSmoke::m_a_stInitialSpriteDirection[2];
C_Vector AGO3_TurningFistSmoke::m_a_stInitialSpritePosition[2];

int AGO3_WaveEnvelopedFist2::m_hHandle;
MTH3D_tdstVector_ AGO3_Chain::m_stLastPosition;

int AGO3_WaveEnvelopedFist::m_hHandle;

int AGO3_Transition::m_hHandle;

int AGO3_Snowboard_SnowEffect::m_hHandle;

int AGO3_SwirlingBubbles::m_hHandle;

char AGO3_Transition::m_szThreeDots[4] = "...";

int AGO3_SphericalRadiance::m_a_hHandle[10];

float AGO3_LightExplosion::m_a_fCloudExpansionTrajectory1[] =
{
    0.28079998f, 0.432f, 0.58320004f, 0.6696f, 0.7128f,
    0.7344f, 0.756f, 0.756f, 0.77760005f, 0.77760005f
};

float AGO3_LightExplosion::m_a_fCloudExpansionTrajectory2[] =
{
    0.072000004f, 0.1728f, 0.36f, 0.47520006f, 0.7056f,
    0.8496f, 0.9504001f, 1.008f, 1.0368001f, 1.0224f
};

float AGO3_LightExplosion::m_a_fAnimatedCloud[][4] =
{
    { 0.0f, 0.75f, 0.25f, 1.0f },
    { 0.25f, 0.75f, 0.5f, 1.0f },
    { 0.5f, 0.75f, 0.75f, 1.0f },
    { 0.75f, 0.75f, 1.0f, 1.0f },
    { 0.0f, 0.5f, 0.25f, 0.75f },
    { 0.25f, 0.5f, 0.5f, 0.75f },
    { 0.5f, 0.5f, 0.75f, 0.75f },
    { 0.75f, 0.5f, 1.0f, 0.75f },
    { 0.0f, 0.25f, 0.25f, 0.5f },
    { 0.25f, 0.25f, 0.5f, 0.5f },
    { 0.5f, 0.25f, 0.75f, 0.5f },
    { 0.75f, 0.25f, 1.0f, 0.5f }
};

float AGO3_LightExplosion::m_a_fParticleID[][4] =
{
    { 0.0f, 0.0f, 0.25f, 0.25f },
    { 0.25f, 0.0f, 0.5f, 0.25f },
    { 0.5f, 0.0f, 0.75f, 0.25f },
    { 0.75f, 0.0f, 1.0f, 0.25f }
};

const float AGO3_ScoreDisplay::m_a_fUV[12][2] =
{
    { 0.5f, 0.8333333f }, { 0.5f, 0.6666667f }, { 0.5f, 0.5f }, { 0.5f, 0.33333334f }, { 0.5f, 0.16666667f }, { 0.5f, 0.0f },
    { 0.0f, 0.8333333f }, { 0.0f, 0.6666667f }, { 0.0f, 0.5f }, { 0.0f, 0.33333334f }, { 0.0f, 0.16666667f }, { 0.0f, 0.0f }
};

const float AGO3_ScoreDisplay::m_a_fSize[2] = { 0.5f, 0.16666667f };

int AGO3_ScoreDisplay::m_a_dwScore[12] = { -1, 10, 30, 100, 250, 1500, -2, 20, 60, 200, 500, 3000 };

void AGO3_ScrollMatUV::Display(GLD_tdstViewportAttributes_* hVp)
{
}

void AGO3_Chain::Process(void)
{
    m_Finished = 1;
}

int AGO3_HurricaneUpper::Kill_Enabled(void)
{
    return 0;
}

void AGO3_LightExplosion::DesInit(void)
{
    m_Finished = 1;
}

void AGO3_DigitalScoreDisplay::Display(GLD_tdstViewportAttributes_* hVp)
{

}

void AGO3_OrientedTarget::DesInit(void)
{
    m_Finished = 1;
}

void AGO3_Transition::Display(GLD_tdstViewportAttributes_* hVp)
{

}

void AGO3_vInit(void)
{
    FUN_004a8350();
    memset(AGO3_g_Parts, 0, sizeof(AGO3_g_Parts));
}

static unsigned int DAT_005c1098 = 0xFFFFFFFF;

void AGO3_vProcessAll(void)
{
    unsigned int i;
    unsigned int* p = AGO3_g_Parts;

    if (DAT_005c1098 == g_stEngineStructure.stEngineTimer.ulTrameNumber)
        return;
    DAT_005c1098 = g_stEngineStructure.stEngineTimer.ulTrameNumber;
    for (i = 2048; i != 0; i--, p++)
    {
        if (*p)
            ((AGO3_Part*)AGO2_MEM_GetPointerFromHandle(*p))->Process();
    }
}

void AGO3_vDisplayAll(GLD_tdstViewportAttributes_* hVp)
{
    float xAlphaTemp;
    unsigned int i;

    xAlphaTemp = GLI_vGetGlobalAlpha();
    for (i = 0; i < 2048; i++)
    {
        if (AGO3_g_Parts[i])
        {
            ((AGO3_Part*)AGO2_MEM_GetPointerFromHandle(AGO3_g_Parts[i]))->Display(hVp);
            GLI_vSetGlobalAlpha(xAlphaTemp);
        }
    }
    if (SCT_g_DrawingMirrored)
        AGO_g_WasDisplayedInMirror_DoNOT_Burry = 1;
    else
        AGO_g_WasDisplayedInMirror_DoNOT_Burry = 0;
}

void AGO3_vBurryDiedParts(void)
{
    AGO3_Part* pPart;
    unsigned int i;

    if (AGO_g_WasDisplayedInMirror_DoNOT_Burry || fn_bIsEngineInPause() || EngineIsFrozen())
        return;
    for (i = 0; i < 2048; i++)
    {
        if (AGO3_g_Parts[i])
        {
            pPart = (AGO3_Part*)AGO2_MEM_GetPointerFromHandle(AGO3_g_Parts[i]);
            if (pPart->m_Finished)
            {
                pPart->DesInit();
                AGO2_MEM_FreeFromHandle(AGO3_g_Parts[i]);
                AGO3_g_Parts[i] = 0;
                g_ulNumberOfAgos3--;
            }
        }
    }
}

void FUN_004a8350(void)
{
    unsigned int i;
    AGO3_Part* pPart;

    for (i = 0; i < 2048; i++)
    {
        if (AGO3_g_Parts[i])
        {
            pPart = (AGO3_Part*)AGO2_MEM_GetPointerFromHandle(AGO3_g_Parts[i]);
            if (pPart)
            {
                pPart->DesInit();
                AGO2_MEM_FreeFromHandle(AGO3_g_Parts[i]);
                AGO3_g_Parts[i] = 0;
                g_ulNumberOfAgos3--;
            }
        }
    }
}

void AGO3_Part::Display(GLD_tdstViewportAttributes_* hVp)
{
    GLI_vDrawWorldSpriteOpt((MTH3D_tdstVector_*)&m_Position, m_pMat1, 1.0f, 1.0f, hVp, 1);
}

void AGO3_Part::Process(void)
{
    m_Finished = 1;
}

void AGO3_SimpleSparks::Init(MTH3D_tdstVector_* pPosition, GLI_tdstMaterial_* pMat1, MTH3D_tdstVector_* pParam, float fParameter)
{
    C_Vector* pVect;
    C_Vector* pWork;
    unsigned int i;
    m_Finished = 0;
    m_Position = *pPosition;
    m_pMat1 = pMat1;
    m_fCreationTime = g_ffFrameTime;
    m_NbParticles = (unsigned int)fParameter;
    if (m_NbParticles == 0)
        m_NbParticles = 1;
    m_hArray = AGO2_MEM_Alloc(m_NbParticles << 5);
    if (m_hArray)
    {
        pVect = (C_Vector*)AGO2_MEM_GetPointerFromHandle(m_hArray);
        for (i = 0; i < m_NbParticles; i++)
        {
            pVect[i << 1] = *pPosition;
            pWork = &pVect[(i << 1) + 1];
            pWork->Vector[0] = FLOAT_RANGED_RANDOM(-1.0f, 1.0f);
            pWork->Vector[1] = FLOAT_RANGED_RANDOM(-1.0f, 1.0f);
            pWork->Vector[2] = FLOAT_RANGED_RANDOM(-1.0f, 1.0f);
            pWork->Vector[3] = 0.0f;
        }
    }
    else
    {
        m_Finished = 1;
    }
    m_fSize = 0.2f;
    m_fTransparency = 255.0f;
}

void AGO3_SimpleSparks::DesInit(void)
{
    if (m_hArray) {
        AGO2_MEM_FreeFromHandle(m_hArray);
        m_hArray = 0;
    }
}

void AGO3_SimpleSparks::Process(void)
{
    C_Vector* pVect;
    C_Vector VTemp;
    unsigned int i;

    if (m_hArray)
    {
        pVect = (C_Vector*)AGO2_MEM_GetPointerFromHandle(m_hArray);
        for (i = 0; i < m_NbParticles; i++)
        {
            VTemp = pVect[(i << 1) + 1];
            VTemp *= g_fTimeDifference;
            pVect[i << 1] += VTemp;
            ((MTH3D_tdstVector_*)&pVect[(i << 1) + 1])->xZ -= 9.81f * g_fTimeDifference;
        }
        m_fTransparency -= 255.0f * g_fTimeDifference;
        if (m_fTransparency <= 0.0f)
        {
            m_fTransparency = 0.0f;
            m_Finished = 1;
        }
        m_fSize -= 0.5f * g_fTimeDifference;
        if (m_fSize <= 0.01f)
        {
            m_fSize = 0.01f;
        }
    }
}

void AGO3_SimpleSparks::Display(GLD_tdstViewportAttributes_* hVp)
{
    C_Vector* pVect;
    unsigned int i;

    if (m_hArray)
    {
        pVect = (C_Vector*)AGO2_MEM_GetPointerFromHandle(m_hArray);
        GLI_vSetGlobalAlpha(m_fTransparency);
        for (i = 0; i < m_NbParticles; i++)
            GLI_vDrawWorldSpriteOpt((MTH3D_tdstVector_*)&pVect[i << 1], m_pMat1, m_fSize, m_fSize, hVp, 1);
    }
}

void AGO3_GrowingUVAnimatedFireBallMoving::Init(MTH3D_tdstVector_* pPosition, MTH3D_tdstVector_* pDirection, GLI_tdstMaterial_* pMat1, float fParameter)
{
    m_fAngleSpeed = FLOAT_RANGED_RANDOM(-5.0f, 5.0f);
    m_fAnimationTime = FLOAT_RANGED_RANDOM(0.5f, 1.0f);
    m_Finished = 0;
    m_Position = *pPosition;
    m_pMat1 = pMat1;
    m_fCreationTime = g_ffFrameTime;
    m_Direction.Vector[0] = pDirection->xX;
    m_Direction.Vector[1] = pDirection->xY;
    m_Direction.Vector[2] = pDirection->xZ;
    m_fSize = FLOAT_RANGED_RANDOM(0.5f, 0.8f);
}

void AGO3_GrowingUVAnimatedFireBall::Init(MTH3D_tdstVector_* pPosition, GLI_tdstMaterial_* pMat1, float fParameter)
{
    m_fAngleSpeed = FLOAT_RANGED_RANDOM(-5.0f, 5.0f);
    m_fAnimationTime = FLOAT_RANGED_RANDOM(0.5f, 1.0f);
    m_Finished = 0;
    m_Position = *pPosition;
    m_pMat1 = pMat1;
    m_fCreationTime = g_ffFrameTime;
    m_fSize = FLOAT_RANGED_RANDOM(0.5f, 2.0f);
}

void AGO3_GrowingUVAnimatedFireBall::Process(void)
{
    int CurrentFrame;
    float TotalTime;

    TotalTime = g_ffFrameTime - m_fCreationTime;
    if (TotalTime >= m_fAnimationTime)
    {
        m_Finished = 1;
        return;
    }
    CurrentFrame = (int)(TotalTime * (16.0f / m_fAnimationTime));
    m_fCurrentU = 0.25f * (float)(CurrentFrame & 3);
    m_fCurrentV = 1.0f + -0.25f * (float)(CurrentFrame >> 2);
}

void AGO3_GrowingUVAnimatedFireBallMoving::Process(void)
{
    C_Vector Temp;
    int CurrentFrame;
    float TotalTime;

    TotalTime = g_ffFrameTime - m_fCreationTime;
    if (TotalTime >= m_fAnimationTime)
    {
        m_Finished = 1;
        return;
    }
    CurrentFrame = (int)(TotalTime * (16.0f / m_fAnimationTime));
    m_fCurrentU = 0.25f * (float)(CurrentFrame & 3);
    m_fCurrentV = 1.0f + -0.25f * (float)(CurrentFrame >> 2);

    Temp = m_Direction;
    Temp *= 8.0f * g_fTimeDifference;
    m_Position += Temp;
    m_Position.Vector[2] += UpMul * (g_ffFrameTime - m_fCreationTime);
    m_fSize += 0.7f * g_fTimeDifference;
}

void AGO3_GrowingUVAnimatedFireBallMoving::Display(GLD_tdstViewportAttributes_* hVp)
{
    GLI_vSetGlobalAlpha(50.0f);
    GLI_vDrawWorldSpriteWithUVsOrientedOpt((MTH3D_tdstVector_*)&m_Position, m_pMat1, m_fSize, m_fSize, m_fCurrentU, m_fCurrentV, 0.25f + m_fCurrentU, -0.25f + m_fCurrentV, hVp, 1, g_ffFrameTime * m_fAngleSpeed);
}

void AGO3_GrowingUVAnimatedFireBall::Display(GLD_tdstViewportAttributes_* hVp)
{
    GLI_vSetGlobalAlpha(50.0f);
    GLI_vDrawWorldSpriteWithUVsOrientedOpt((MTH3D_tdstVector_*)&m_Position, m_pMat1, m_fSize, m_fSize, m_fCurrentU, m_fCurrentV, 0.25f + m_fCurrentU, -0.25f + m_fCurrentV, hVp, 1, g_ffFrameTime * m_fAngleSpeed);
}

void AGO3_GrowingFireBall::Display(GLD_tdstViewportAttributes_* hVp)
{
    GLI_vSetGlobalAlpha(255.0f);
    GLI_vDrawWorldSpriteWithUVsOrientedOpt((MTH3D_tdstVector_*)&m_Position, m_pMat1, m_fSize, m_fSize, 0.0f, 0.0f, 1.0f, 1.0f, hVp, 1, g_ffFrameTime * m_fAngleSpeed);
}

void AGO3_Target::Init(MTH3D_tdstVector_* pPosition, MTH3D_tdstVector_* pDirection, GLI_tdstMaterial_* pMat1, float fParameter)
{
    float fSize;

    if (pDirection->xY == 0.0f)
        fSize = 0.75f;
    else
        fSize = pDirection->xY * 0.01f;
    m_Finished = 0;
    m_Position = *pPosition;
    m_pMat1 = pMat1;
    m_fCreationTime = g_ffFrameTime;
    m_fSize = (float)cos(3.0f * g_ffFrameTime) * (0.25f * fParameter) + fSize * fParameter;
    m_fOrientation = pDirection->xX;
}

void AGO3_Target::Process(void)
{
    m_Finished = 1;
}

void AGO3_Target::Display(GLD_tdstViewportAttributes_* hVp)
{
    GLI_vSetGlobalAlpha(255.0f);
    GLI_vDisableDepthTest();
    GLI_vDrawWorldSpriteWithUVsOrientedOpt((MTH3D_tdstVector_*)&m_Position, m_pMat1, m_fSize, m_fSize, 0.0f, 1.0f, 1.0f, 0.0f, hVp, 1, 5.0f * g_ffFrameTime * m_fOrientation);
    GLI_vEnableDepthTest();
}

void AGO3_Smoke::Init(MTH3D_tdstVector_* pPosition, GLI_tdstMaterial_* pMat1, float fParameter)
{
    C_Vector Position;
    unsigned int i;
    AGO3Smoke_InternalData_* p;
    ((MTH3D_tdstVector_*)&Position)->xX = pPosition->xX;
    ((MTH3D_tdstVector_*)&Position)->xY = pPosition->xY;
    ((MTH3D_tdstVector_*)&Position)->xZ = pPosition->xZ;
    Position.Vector[3] = 1.0f;
    m_Finished = 0;
    m_Position = *pPosition;
    m_pMat1 = pMat1;
    m_fCreationTime = g_ffFrameTime;
    p = m_Sprites;
    for (i = 0; i < 8; i++)
    {
        p->Position = *pPosition;
        p->Position.Vector[0] += FLOAT_RANGED_RANDOM(-1.5f, 1.5f);
        p->Position.Vector[1] += FLOAT_RANGED_RANDOM(-1.5f, 1.5f);
        p->Position.Vector[2] += FLOAT_RANGED_RANDOM(-1.5f, 1.5f);
        p->fTransparency = FLOAT_RANGED_RANDOM(40.0f, 40.0f);
        p->Direction[0] = FLOAT_RANGED_RANDOM(-1.5f, 1.5f);
        p->Direction[1] = FLOAT_RANGED_RANDOM(-1.5f, 1.5f);
        p->Direction[2] = FLOAT_RANGED_RANDOM(1.5f, 2.6f);
        p->Direction[3] = 0.0f;
        p->fRotationSpeed = FLOAT_RANGED_RANDOM(-3.0f, 3.0f);
        p->fCurrentAngle = FLOAT_RANGED_RANDOM(-6.0f, 6.0f);
        p->fSize = FLOAT_RANGED_RANDOM(0.75f, 1.5f);
        p->fAnimationSpeed = FLOAT_RANGED_RANDOM(25.0f, 40.0f);
        p->fCurrentAnimTime = 0.0f;
        p++;
    }
}

void AGO3_Smoke::Process(void)
{
    C_Vector Direction;
    float Time;
    unsigned int NbFinished;
    unsigned int i;
    AGO3Smoke_InternalData_* p;

    NbFinished = 0;
    Time = g_fTimeDifference;
    p = m_Sprites;
    for (i = 0; i < 8; i++, p++)
    {
        if (p->fTransparency <= 0.0f)
        {
            NbFinished++;
            continue;
        }
        Direction = p->Direction;
        Direction *= Time;
        p->Position += Direction;
        p->fTransparency -= 20.0f * Time;
        p->fCurrentAngle += Time * p->fRotationSpeed;
        p->fSize += 0.4f * Time;
        p->fCurrentAnimTime += p->fAnimationSpeed * Time;
    }
    if (NbFinished == 8)
        m_Finished = 1;
}

void AGO3_Smoke::Display(GLD_tdstViewportAttributes_* hVp)
{
    float v2;
    float v1;
    float u2;
    float u1;
    unsigned int i;
    AGO3Smoke_InternalData_* p;
    p = m_Sprites;
    for (i = 0; i < 8; i++)
    {
        if (p->fTransparency > 0.0f)
        {
            GLI_vSetGlobalAlpha(p->fTransparency > 255.0f ? 255.0f : p->fTransparency);
            GLI_vDrawWorldSpriteWithUVsOrientedOpt((MTH3D_tdstVector_*)&p->Position, m_pMat1, p->fSize, p->fSize, 0.0f, 1.0f, 1.0f, 0.0f, hVp, 1, p->fCurrentAngle);
        }
        p++;
    }
    GLI_vSetGlobalAlpha(255.0f);
}

void AGO3_BeamWithUVs::Process(void)
{
    m_Finished = 1;
}

void AGO3_BeamWithUVs::Init(MTH3D_tdstVector_* pPosition, MTH3D_tdstVector_* pDirection, GLI_tdstMaterial_* pMat1, float fSize, float fRepetition)
{
    m_Finished = 0;
    m_Position = *pPosition;
    m_pMat1 = pMat1;
    m_fCreationTime = g_ffFrameTime;
    m_Direction.Vector[0] = pDirection->xX;
    m_Direction.Vector[1] = pDirection->xY;
    m_Direction.Vector[2] = pDirection->xZ;
    m_fSize = fSize;
    m_fRepetition = fRepetition;
}

void AGO3_BeamWithUVs::Display(GLD_tdstViewportAttributes_* hVp)
{
    GLI_vSetGlobalAlpha(255.0f);
    GLI_vDrawWorldSemiLookatSpriteWithUVs((MTH3D_tdstVector_*)&m_Position, (MTH3D_tdstVector_*)&m_Direction, m_pMat1, m_fSize, hVp, 0.0f, 0.0f, 1.0f, m_fRepetition);
}

AGO3_WaveEnvelopedFist::AGO3_WaveEnvelopedFist(void)
{
    m_a_ulNbAGOs[0] = m_a_ulNbAGOs[1] = 0;
    m_a_ulFirstFree[0] = m_a_ulFirstFree[1] = 0;
    m_a_ulFirstSet[0] = m_a_ulFirstSet[1] = 0;
    m_fMainSize = 1.0f / 60.0f;
    if (AGO_bPrevAGOWasExtraParam)
        m_fMainSize = AGO_gExtraFloatParameter * (1.0f / 60.0f);
}

void AGO3_WaveEnvelopedFist::DesInit(void)
{
    m_a_ulNbAGOs[0] = m_a_ulNbAGOs[1] = 0;
    m_a_ulFirstFree[0] = m_a_ulFirstFree[1] = 0;
    m_a_ulFirstSet[0] = m_a_ulFirstSet[1] = 0;
    m_hHandle = 0;
    m_Finished = 1;
}

void AGO3_WaveEnvelopedFist::Init(MTH3D_tdstVector_* pPosition, MTH3D_tdstVector_* pDirection, GLI_tdstMaterial_* pMat1, float fColor)
{
    float fOneMinusColor;
    AGO3_WEF_SpriteData* pSpriteData;
    unsigned int ulFist;

    if (fColor < 0.0f)
    {
        ulFist = 1;
        fColor = -fColor;
    }
    else
        ulFist = 0;

    MTH3D_M_vCopyVector(&m_a_stPosition[ulFist], pPosition);
    if (m_a_ulNbAGOs[ulFist] == 0)
    {
        m_Finished = 0;
        m_Position = *pPosition;
        m_pMat1 = pMat1;
        m_fCreationTime = g_ffFrameTime;
        FUN_00485870(m_pMat1);
    }
    pSpriteData = &m_stSprite[ulFist][m_a_ulFirstFree[ulFist]];
    fOneMinusColor = 1.0f - fColor;
    m_a_ulColor[ulFist] = 0xFF000000 |
                          ((150 - (int)(21.5f * fOneMinusColor)) << 16) |
                          ((150 - (int)(25.0f * fOneMinusColor + 59.0f * fColor)) << 8) |
                          (150 - (int)(92.5f * fColor));
    pSpriteData->fSize = m_fMainSize;
    pSpriteData->fTransparency = 300.0f;
    MTH3D_M_vCopyVector(&pSpriteData->stPosition, pPosition);
    AGO_Define_OrthogonalVectors(pDirection, &pSpriteData->stInitialPosition, &pSpriteData->stAdditionnalVector);
    pSpriteData->ulNbIntermediates = 0;
    m_a_ulFirstFree[ulFist] = (m_a_ulFirstFree[ulFist] + 1) & 63;
    m_a_ulNbAGOs[ulFist]++;
}

void AGO3_WaveEnvelopedFist::Process(void)
{
    unsigned int ulFist;
    unsigned int ulNbAGOs;
    unsigned int ulFirstEntry;
    unsigned int ulEntry;
    AGO3_WEF_SpriteData* pSpriteData;
    MTH3D_tdstVector_* pPreviousSpritePosition;
    unsigned int i;
    MTH3D_tdstVector_* pPosition;
    float fMultiplier;
    float fInterval;
    MTH3D_tdstVector_ stStep;
    for (ulFist = 0; ulFist < 2; ulFist++)
    {
        ulNbAGOs = m_a_ulNbAGOs[ulFist];
        if (ulNbAGOs)
        {
            ulEntry = (m_a_ulFirstFree[ulFist] + 63) & 63;
            pSpriteData = &m_stSprite[ulFist][ulEntry];
            if (ulNbAGOs > 1)
            {
                pPreviousSpritePosition = &m_stSprite[ulFist][(ulEntry + 63) & 63].stPosition;
                pSpriteData->ulNbIntermediates = (int)(0.5f + 2.0f * g_fTimeDifference / g_stEngineStructure.stEngineTimer.xFrameLength) - 1;
                if (pSpriteData->ulNbIntermediates > 10)
                    pSpriteData->ulNbIntermediates = 10;
                fInterval = 1.0f / (float)(pSpriteData->ulNbIntermediates + 1);
                fMultiplier = fInterval;
                pPosition = &m_a_stPosition[ulFist];
                stStep.xX = pPreviousSpritePosition->xX - pPosition->xX;
                stStep.xY = pPreviousSpritePosition->xY - pPosition->xY;
                stStep.xZ = pPreviousSpritePosition->xZ - pPosition->xZ;
                for (i = 0; i < pSpriteData->ulNbIntermediates; i++)
                {
                    pSpriteData->a_stIntermediatePosition[i].xX = pPosition->xX + stStep.xX * fMultiplier;
                    pSpriteData->a_stIntermediatePosition[i].xY = pPosition->xY + stStep.xY * fMultiplier;
                    pSpriteData->a_stIntermediatePosition[i].xZ = pPosition->xZ + stStep.xZ * fMultiplier;
                    fMultiplier += fInterval;
                }
            }
            ulEntry = m_a_ulFirstSet[ulFist];
            pSpriteData = &m_stSprite[ulFist][ulEntry];
            while (ulNbAGOs--)
            {
                if (pSpriteData->fTransparency == 300.0f)
                    pSpriteData->fTransparency = 255.0f;
                else
                    pSpriteData->fTransparency -= 750.0f * g_fTimeDifference;
                if (pSpriteData->fTransparency <= 0.0f || pSpriteData->fTransparency > 255.0f)
                {
                    pSpriteData->fSize = 0.0f;
                    pSpriteData->fTransparency = 0.0f;
                }
                else
                {
                    pSpriteData->fSize = m_fMainSize * (float)AGO3_C_WaveEnvelopedFistShape[(int)((255.0f - pSpriteData->fTransparency) * 0.19607845f)];
                }
                ulEntry++;
                if (ulEntry == 64)
                {
                    ulEntry = 0;
                    pSpriteData = &m_stSprite[ulFist][0];
                }
                else
                {
                    pSpriteData++;
                }
            }
        }
    }
    if (!m_a_ulNbAGOs[0] && !m_a_ulNbAGOs[1])
    {
        m_hHandle = 0;
        m_Finished = 1;
    }
}

void AGO3_WaveEnvelopedFist::Display(GLD_tdstViewportAttributes_* hVp)
{
    unsigned int ulFist;
    unsigned int ulNbAGOs;
    unsigned int ulEntry;
    AGO3_WEF_SpriteData* pSpriteData;
    float fPreviousTransparency;
    float fTransparencyIncrement;
    float fTransparency;
    float fSize;
    unsigned int i;

    for (ulFist = 0; ulFist < 2; ulFist++)
    {
        ulNbAGOs = m_a_ulNbAGOs[ulFist];
        if (ulNbAGOs)
        {
            ulEntry = m_a_ulFirstSet[ulFist];
            pSpriteData = &m_stSprite[ulFist][ulEntry];
            while (ulNbAGOs--)
            {
                if (pSpriteData->fTransparency <= 0.0f)
                {
                    m_a_ulNbAGOs[ulFist]--;
                    m_a_ulFirstSet[ulFist] = (m_a_ulFirstSet[ulFist] + 1) & 0x3f;
                    pSpriteData->fTransparency = 0.0f;
                }
                else
                {
                    GLI_vSetGlobalAlpha(pSpriteData->fTransparency);
                    GLI_vDrawWorldOrthoPlanarSpriteColor(&pSpriteData->stPosition, m_pMat1, pSpriteData->fSize, pSpriteData->fSize, hVp, 0, &pSpriteData->stInitialPosition, &pSpriteData->stAdditionnalVector, m_a_ulColor[ulFist]);
                }
                if (pSpriteData->ulNbIntermediates && pSpriteData->ulNbIntermediates)
                {
                    fPreviousTransparency = m_stSprite[ulFist][ulEntry == 0 ? 63 : ulEntry - 1].fTransparency;
                    if (fPreviousTransparency == 300.0f)
                        fPreviousTransparency = 255.0f;
                    fTransparency = pSpriteData->fTransparency;
                    if (fTransparency == 300.0f)
                        fTransparency = 255.0f;
                    fTransparencyIncrement = (1.0f / (float)(pSpriteData->ulNbIntermediates + 1)) * (fPreviousTransparency - fTransparency);
                    for (i = 0; i < pSpriteData->ulNbIntermediates; i++)
                    {
                        fTransparency += fTransparencyIncrement;
                        fSize = m_fMainSize * (float)AGO3_C_WaveEnvelopedFistShape[(int)((255.0f - fTransparency) * 0.19607845f)];
                        GLI_vSetGlobalAlpha(fTransparency);
                        GLI_vDrawWorldOrthoPlanarSpriteColor(&pSpriteData->a_stIntermediatePosition[i], m_pMat1, fSize, fSize, hVp, 0, &pSpriteData->stInitialPosition, &pSpriteData->stAdditionnalVector, m_a_ulColor[ulFist]);
                    }
                }
                ulEntry++;
                if (ulEntry == 64)
                {
                    ulEntry = 0;
                    pSpriteData = &m_stSprite[ulFist][0];
                }
                else
                {
                    pSpriteData++;
                }
            }
        }
    }
}

AGO3_WaveEnvelopedFist2::AGO3_WaveEnvelopedFist2(void)
{
    m_a_ulNbAGOs[0] = m_a_ulNbAGOs[1] = 0;
    m_a_ulFirstFree[0] = m_a_ulFirstFree[1] = 0;
    m_a_ulFirstSet[0] = m_a_ulFirstSet[1] = 0;
    m_fMainSize = 0.0074074077f;
    if (AGO_bPrevAGOWasExtraParam)
        m_fMainSize = AGO_gExtraFloatParameter * 0.0074074077f;
}

void AGO3_WaveEnvelopedFist2::DesInit(void)
{
    m_a_ulNbAGOs[0] = m_a_ulNbAGOs[1] = 0;
    m_a_ulFirstFree[0] = m_a_ulFirstFree[1] = 0;
    m_a_ulFirstSet[0] = m_a_ulFirstSet[1] = 0;
    m_hHandle = 0;
    m_Finished = 1;
}

void AGO3_WaveEnvelopedFist2::Init(MTH3D_tdstVector_* pPosition, MTH3D_tdstVector_* pDirection, GLI_tdstMaterial_* pMat1, float fColor)
{
    float fOneMinusColor;
    AGO3_WEF_SpriteData* pSpriteData;
    unsigned int ulFist;

    if (fColor < 0.0f)
    {
        ulFist = 1;
        fColor = -fColor;
    }
    else
        ulFist = 0;

    MTH3D_M_vCopyVector(&m_a_stPosition[ulFist], pPosition);
    if (m_a_ulNbAGOs[ulFist] == 0)
    {
        m_Finished = 0;
        m_Position = *pPosition;
        m_pMat1 = pMat1;
        m_fCreationTime = g_ffFrameTime;
        FUN_00485870(m_pMat1);
    }
    pSpriteData = &m_stSprite[ulFist][m_a_ulFirstFree[ulFist]];
    fOneMinusColor = 1.0f - fColor;
    m_a_ulColor[ulFist] = 0xFF000000 |
                          ((150 - (int)(21.5f * fOneMinusColor)) << 16) |
                          ((150 - (int)(25.0f * fOneMinusColor + 59.0f * fColor)) << 8) |
                          (150 - (int)(92.5f * fColor));
    pSpriteData->fSize = m_fMainSize;
    pSpriteData->fTransparency = 300.0f;
    MTH3D_M_vCopyVector(&pSpriteData->stPosition, pPosition);
    pSpriteData->ulNbIntermediates = 0;
    m_a_ulFirstFree[ulFist] = (m_a_ulFirstFree[ulFist] + 1) & 63;
    m_a_ulNbAGOs[ulFist]++;
}

void AGO3_WaveEnvelopedFist2::Process(void)
{
    unsigned int ulFist;
    unsigned int ulNbAGOs;
    unsigned int ulEntry;
    AGO3_WEF_SpriteData* pSpriteData;
    MTH3D_tdstVector_* pPreviousSpritePosition;
    MTH3D_tdstVector_* pPosition;
    unsigned int i;
    float fMultiplier;
    float fInterval;
    MTH3D_tdstVector_ stStep;
    for (ulFist = 0; ulFist < 2; ulFist++)
    {
        ulNbAGOs = m_a_ulNbAGOs[ulFist];
        if (ulNbAGOs)
        {
            ulEntry = (m_a_ulFirstFree[ulFist] + 63) & 63;
            pSpriteData = &m_stSprite[ulFist][ulEntry];
            if (ulNbAGOs > 1)
            {
                pSpriteData->ulNbIntermediates = (int)(0.5f + 4.0f * g_fTimeDifference / g_stEngineStructure.stEngineTimer.xFrameLength) - 1;
                if (pSpriteData->ulNbIntermediates > 10)
                    pSpriteData->ulNbIntermediates = 10;
                fInterval = 1.0f / (float)(pSpriteData->ulNbIntermediates + 1);
                fMultiplier = fInterval;
                pPreviousSpritePosition = &m_stSprite[ulFist][(ulEntry + 63) & 63].stPosition;
                pPosition = &m_a_stPosition[ulFist];
                stStep.xX = pPreviousSpritePosition->xX - pPosition->xX;
                stStep.xY = pPreviousSpritePosition->xY - pPosition->xY;
                stStep.xZ = pPreviousSpritePosition->xZ - pPosition->xZ;
                for (i = 0; i < pSpriteData->ulNbIntermediates; i++)
                {
                    pSpriteData->a_stIntermediatePosition[i].xX = pPosition->xX + stStep.xX * fMultiplier;
                    pSpriteData->a_stIntermediatePosition[i].xY = pPosition->xY + stStep.xY * fMultiplier;
                    pSpriteData->a_stIntermediatePosition[i].xZ = pPosition->xZ + stStep.xZ * fMultiplier;
                    fMultiplier += fInterval;
                }
            }
            ulEntry = m_a_ulFirstSet[ulFist];
            pSpriteData = &m_stSprite[ulFist][ulEntry];
            while (ulNbAGOs--)
            {
                if (pSpriteData->fTransparency == 300.0f)
                    pSpriteData->fTransparency = 191.0f;
                else
                    pSpriteData->fTransparency -= 1000.0f * g_fTimeDifference;
                if (pSpriteData->fTransparency <= 0.0f || pSpriteData->fTransparency > 255.0f)
                {
                    pSpriteData->fSize = 0.0f;
                    pSpriteData->fTransparency = 0.0f;
                }
                else
                {
                    pSpriteData->fSize = m_fMainSize * (float)AGO3_C_WaveEnvelopedFistShape[(int)((255.0f - pSpriteData->fTransparency) * 0.19607845f)];
                }
                ulEntry++;
                if (ulEntry == 64)
                {
                    ulEntry = 0;
                    pSpriteData = &m_stSprite[ulFist][0];
                }
                else
                {
                    pSpriteData++;
                }
            }
        }
    }
    if (!m_a_ulNbAGOs[0] && !m_a_ulNbAGOs[1])
    {
        m_hHandle = 0;
        m_Finished = 1;
    }
}

void AGO3_WaveEnvelopedFist2::Display(GLD_tdstViewportAttributes_* hVp)
{
    unsigned int ulFist;
    unsigned int ulNbAGOs;
    unsigned int ulEntry;
    AGO3_WEF_SpriteData* pSpriteData;
    float fPreviousTransparency;
    float fTransparencyIncrement;
    float fTransparency;
    float fSize;
    unsigned int i;
    unsigned int ulIndex;

    for (ulFist = 0; ulFist < 2; ulFist++)
    {
        ulNbAGOs = m_a_ulNbAGOs[ulFist];
        if (ulNbAGOs)
        {
            ulEntry = m_a_ulFirstSet[ulFist];
            pSpriteData = &m_stSprite[ulFist][ulEntry];
            while (ulNbAGOs--)
            {
                if (pSpriteData->fTransparency <= 0.0f)
                {
                    m_a_ulNbAGOs[ulFist]--;
                    m_a_ulFirstSet[ulFist] = (m_a_ulFirstSet[ulFist] + 1) & 0x3f;
                }
                else
                {
                    GLI_vSetGlobalAlpha(pSpriteData->fTransparency);
                    GLI_vDrawWorldSpriteColor(&pSpriteData->stPosition, m_pMat1, pSpriteData->fSize, pSpriteData->fSize, hVp, 0, m_a_ulColor[ulFist]);
                }
                if (pSpriteData->ulNbIntermediates && pSpriteData->ulNbIntermediates)
                {
                    fPreviousTransparency = m_stSprite[ulFist][ulEntry == 0 ? 63 : ulEntry - 1].fTransparency;
                    if (fPreviousTransparency == 300.0f)
                        fPreviousTransparency = 191.0f;
                    fTransparency = pSpriteData->fTransparency;
                    if (fTransparency == 300.0f)
                        fTransparency = 191.0f;
                    fTransparencyIncrement = (1.0f / (float)(pSpriteData->ulNbIntermediates + 1)) * (fPreviousTransparency - fTransparency);
                    for (i = 0; i < pSpriteData->ulNbIntermediates; i++)
                    {
                        ulIndex = (int)((255.0f - fTransparency) * 0.19607845f);
                        if (ulIndex >= 51)
                            ulIndex = 50;
                        fTransparency += fTransparencyIncrement;
                        fSize = m_fMainSize * (float)AGO3_C_WaveEnvelopedFistShape[ulIndex];
                        GLI_vSetGlobalAlpha(fTransparency);
                        GLI_vDrawWorldSpriteColor(&pSpriteData->a_stIntermediatePosition[i], m_pMat1, fSize, fSize, hVp, 0, m_a_ulColor[ulFist]);
                    }
                }
                ulEntry++;
                if (ulEntry == 64)
                {
                    ulEntry = 0;
                    pSpriteData = &m_stSprite[ulFist][0];
                }
                else
                {
                    pSpriteData++;
                }
            }
        }
    }
}

void AGO3_ShootSmoke::Init(MTH3D_tdstVector_* pPosition, MTH3D_tdstVector_* pDirection, GLI_tdstMaterial_* pMat1, float fParameter)
{
    unsigned int i;
    m_Finished = 0;
    m_Position = *pPosition;
    m_pMat1 = pMat1;
    m_fCreationTime = g_ffFrameTime;
    m_fTime = 0.0f;
    m_fTransparency = 255.0f;
    m_fScale = 0.5f;
    AGO_Define_OrthogonalVectors(pDirection, &m_stInitialPosition, &m_stAdditionnalVector);
    MTH3D_M_vCopyVector(&m_stAxes.stCol_0, &m_stInitialPosition);
    MTH3D_M_vCopyVector(&m_stAxes.stCol_1, pDirection);
    MTH3D_M_vCopyVector(&m_stAxes.stCol_2, &m_stAdditionnalVector);
    for (i = 0; i < 14; i++)
    {
        m_a_fXYNoise[i][0] = FLOAT_RANGED_RANDOM(-0.1f, 0.1f);
        m_a_fXYNoise[i][1] = FLOAT_RANGED_RANDOM(-0.3f, 0.3f);
        m_a_fXYNoise[i][2] = FLOAT_RANGED_RANDOM(-0.1f, 0.1f);
        m_a_fScale[i] = FLOAT_RANGED_RANDOM(0.6f, 1.4f);
        m_a_fTransparency[i] = FLOAT_RANGED_RANDOM(0.0f, 128.0f);
    }
}

void AGO3_ShootSmoke::Process(void)
{
    if (m_fTime > 1.3f)
        m_Finished = 1;
    m_fTime += g_fTimeDifference;
}

void AGO3_ShootSmoke::Display(GLD_tdstViewportAttributes_* hVp)
{
    MTH3D_tdstVector_ stSpritePos;
    float fPercentage;
    float fScale;
    float fRayTime;
    float fAngle;
    float fRay;
    unsigned int i;

    if (m_fTime > 0.3f)
    {
        fPercentage = 1.0f - (m_fTime - 0.3f);
        m_fScale = 0.5f * fPercentage;
        m_fTransparency = 255.0f * fPercentage;
        fRayTime = 0.3f;
    }
    else
        fRayTime = m_fTime;
    fAngle = fRayTime * (1.5707964f / 0.3f);
    fRay = AGO3_xFastCos(fAngle);
    if (m_fTime > 0.3f)
        fRay += 0.39999998f * m_fTime;
    fAngle = 0.0f;
    for (i = 0; i < 14; i++)
    {
        stSpritePos.xX = m_a_fXYNoise[i][0] + fRay * AGO3_xFastSin(fAngle);
        stSpritePos.xY = m_a_fXYNoise[i][1];
        stSpritePos.xZ = m_a_fXYNoise[i][2] + fRay * AGO3_xFastCos(fAngle);
        MTH3D_M_vMulMatrixVector(&stSpritePos, &m_stAxes, &stSpritePos);
        stSpritePos.xX += m_Position.Vector[0];
        stSpritePos.xY += m_Position.Vector[1];
        stSpritePos.xZ += m_Position.Vector[2];
        GLI_vSetGlobalAlpha(m_fTransparency - m_a_fTransparency[i]);
        fScale = m_fScale * m_a_fScale[i];
        if (i < 7)
            GLI_vDrawWorldSpriteWithUVsOpt(&stSpritePos, m_pMat1, fScale, fScale, 0.0f, 0.5f, 1.0f, 1.0f, hVp, 1);
        else
            GLI_vDrawWorldSpriteWithUVsOpt(&stSpritePos, m_pMat1, fScale, fScale, 0.0f, 0.0f, 1.0f, 0.5f, hVp, 1);
        fAngle += 0.44879895f;
    }
}

AGO3_TurningFistSmoke::AGO3_TurningFistSmoke(void)
{
    m_pAGO3_TFS_Object = this;
    m_a_ulNbAGOs[0] = m_a_ulNbAGOs[1] = 0;
    m_a_ulFirstFree[0] = m_a_ulFirstFree[1] = 0;
    m_a_ulFirstSet[0] = m_a_ulFirstSet[1] = 0;
    m_fMainSize = 0.4f / 27.0f;
}

void AGO3_TurningFistSmoke::Init(MTH3D_tdstVector_* pPosition, MTH3D_tdstVector_* pDirection, GLI_tdstMaterial_* pMat1, float fForwardSpeed)
{
    unsigned int i;
    float fInterval;
    float fMultiplier;
    float fX;
    float fY;
    C_Vector cvRandomDirection;
    C_Vector cvDirection;
    C_Vector a_cvDirection[2];
    unsigned int ulFist;
    unsigned int ulFirstEntry;
    AGO3_TFS_SpriteData* pSpriteData;
    MTH3D_tdstVector_* pPrevious;

    ulFist = fForwardSpeed < 0.0f ? 1 : 0;
    if (m_a_ulNbAGOs[ulFist] == 0)
    {
        m_Finished = 0;
        m_Position = *pPosition;
        m_pMat1 = pMat1;
        m_fCreationTime = g_ffFrameTime;
        m_bInProgress[ulFist] = 1;
        m_a_stInitialSpritePosition[ulFist] = m_Position;
        m_a_stInitialSpriteDirection[ulFist].Vector[0] = pDirection->xX;
        m_a_stInitialSpriteDirection[ulFist].Vector[1] = pDirection->xY;
        m_a_stInitialSpriteDirection[ulFist].Vector[2] = pDirection->xZ;
    }
    else
    {
        pPosition->xX = m_a_stInitialSpritePosition[ulFist].Vector[0];
        pPosition->xY = m_a_stInitialSpritePosition[ulFist].Vector[1];
        pPosition->xZ = m_a_stInitialSpritePosition[ulFist].Vector[2];
        pDirection->xX = m_a_stInitialSpriteDirection[ulFist].Vector[0];
        pDirection->xY = m_a_stInitialSpriteDirection[ulFist].Vector[1];
        pDirection->xZ = m_a_stInitialSpriteDirection[ulFist].Vector[2];
    }
    ulFirstEntry = m_a_ulFirstFree[ulFist];
    pSpriteData = &m_stSprite[ulFist][ulFirstEntry];
    pSpriteData->fSize = m_fMainSize;
    pSpriteData->fTransparency = 300.0f;
    MTH3D_M_vCopyVector(&pSpriteData->stPosition, pPosition);
    if (m_a_ulNbAGOs[ulFist])
    {
        pPrevious = &m_stSprite[ulFist][(ulFirstEntry + 63) & 63].stPosition;
        pSpriteData->ulNbIntermediates = (int)(0.5f + g_fTimeDifference / g_stEngineStructure.stEngineTimer.xFrameLength) - 1;
        if (pSpriteData->ulNbIntermediates > 5)
            pSpriteData->ulNbIntermediates = 5;
        fInterval = 1.0f / (float)(pSpriteData->ulNbIntermediates + 1);
        fMultiplier = fInterval;
        for (i = 0; i < pSpriteData->ulNbIntermediates; i++)
        {
            pSpriteData->a_stIntermediatePosition[i].xX = pPosition->xX + fMultiplier * (pPrevious->xX - pPosition->xX);
            pSpriteData->a_stIntermediatePosition[i].xY = pPosition->xY + fMultiplier * (pPrevious->xY - pPosition->xY);
            pSpriteData->a_stIntermediatePosition[i].xZ = pPosition->xZ + fMultiplier * (pPrevious->xZ - pPosition->xZ);
            fMultiplier += fInterval;
        }
    }
    cvDirection = *pDirection;
    cvDirection.Normalize();
    cvDirection.Vector[0] = cvDirection.Vector[0];
    cvDirection.Vector[1] = cvDirection.Vector[1];
    cvDirection.Vector[2] = cvDirection.Vector[2];
    fX = 0.02f * cvDirection.Vector[0];
    fY = 0.02f * cvDirection.Vector[1];
    a_cvDirection[0].Vector[0] = fY;
    a_cvDirection[0].Vector[1] = -fX;
    a_cvDirection[0].Vector[2] = FLOAT_RANGED_RANDOM(0.02f, 0.1f);
    a_cvDirection[1].Vector[0] = -fY;
    a_cvDirection[1].Vector[1] = fX;
    a_cvDirection[1].Vector[2] = FLOAT_RANGED_RANDOM(0.02f, 0.1f);
    fX = 0.1f * cvDirection.Vector[0];
    fY = 0.1f * cvDirection.Vector[1];
    pSpriteData->a_stSpriteDirection[0].Vector[0] = fX;
    pSpriteData->a_stSpriteDirection[0].Vector[1] = fY;
    pSpriteData->a_stSpriteDirection[0].Vector[2] = FLOAT_RANGED_RANDOM(0.01f, 0.05f);
    pSpriteData->a_stSpriteDirection[1].Vector[0] = fX;
    pSpriteData->a_stSpriteDirection[1].Vector[1] = fY;
    pSpriteData->a_stSpriteDirection[1].Vector[2] = pSpriteData->a_stSpriteDirection[0].Vector[2];
    for (i = 0; i < 6; i++)
    {
        cvRandomDirection = cvDirection;
        cvRandomDirection *= -0.5f + (float)rand() / RAND_MAX;
        cvRandomDirection += (i & 1) == 0 ? a_cvDirection[0] : a_cvDirection[1];
        pSpriteData->a_stSpritePosition[0][i].xX = pPosition->xX + cvRandomDirection.Vector[0];
        pSpriteData->a_stSpritePosition[0][i].xY = pPosition->xY + cvRandomDirection.Vector[1];
        pSpriteData->a_ulType[i] = cvRandomDirection.Vector[2] >= 0.0f ? 0 : 1;
        pSpriteData->a_stSpritePosition[0][i].xZ = pPosition->xZ + cvRandomDirection.Vector[2];
    }
    m_a_ulFirstFree[ulFist] = (m_a_ulFirstFree[ulFist] + 1) & 63;
    m_a_ulNbAGOs[ulFist]++;
}

void AGO3_TurningFistSmoke::Process(void)
{
    unsigned int ulFist;
    unsigned int ulNbAGOs;
    float fTimeDifference;
    unsigned int ulEntry;
    AGO3_TFS_SpriteData* pSpriteData;
    unsigned int iSprite;
    unsigned int i;
    float fAngle;
    float fSpeed;

    for (ulFist = 0; ulFist < 2; ulFist++)
    {
        ulNbAGOs = m_a_ulNbAGOs[ulFist];
        if (ulNbAGOs)
        {
            ulEntry = m_a_ulFirstSet[ulFist];
            pSpriteData = &m_stSprite[ulFist][ulEntry];
            fTimeDifference = 30.0f * g_fTimeDifference;
            while (ulNbAGOs--)
            {
                C_Vector a_stSpriteDirection[2];

                if (pSpriteData->fTransparency <= 0.0f)
                {
                    m_a_ulNbAGOs[ulFist]--;
                    m_a_ulFirstSet[ulFist] = (m_a_ulFirstSet[ulFist] + 1) & 0x3f;
                }
                else
                {
                    pSpriteData->fSize += FLOAT_RANGED_RANDOM(0.1f, 1.3f) * g_fTimeDifference * 1.3f;
                }
                if (pSpriteData->fTransparency == 300.0f)
                    pSpriteData->fTransparency = 255.0f;
                else
                    pSpriteData->fTransparency -= FLOAT_RANGED_RANDOM(0.5f, 1.7f) * g_fTimeDifference * 500.0f;
                fAngle = pSpriteData->fTransparency / 255.0f * 1.5707964f;
                fSpeed = AGO3_xFastCos(fAngle) + 1.0f;
                a_stSpriteDirection[0] = pSpriteData->a_stSpriteDirection[0];
                a_stSpriteDirection[0] *= fTimeDifference * fSpeed;
                a_stSpriteDirection[1] = pSpriteData->a_stSpriteDirection[1];
                a_stSpriteDirection[1] *= fTimeDifference * fSpeed;
                for (iSprite = 0; iSprite < pSpriteData->ulNbIntermediates + 1; iSprite++)
                {
                    for (i = 0; i < 3; i++)
                    {
                        pSpriteData->a_stSpritePosition[iSprite][i].xX += a_stSpriteDirection[0].Vector[0];
                        pSpriteData->a_stSpritePosition[iSprite][i].xY += a_stSpriteDirection[0].Vector[1];
                        pSpriteData->a_stSpritePosition[iSprite][i].xZ += a_stSpriteDirection[0].Vector[2];
                    }
                    for (; i < 6; i++)
                    {
                        pSpriteData->a_stSpritePosition[iSprite][i].xX += a_stSpriteDirection[1].Vector[0];
                        pSpriteData->a_stSpritePosition[iSprite][i].xY += a_stSpriteDirection[1].Vector[1];
                        pSpriteData->a_stSpritePosition[iSprite][i].xZ += a_stSpriteDirection[1].Vector[2];
                    }
                }
                ulEntry++;
                if (ulEntry == 50)
                {
                    ulEntry = 0;
                    pSpriteData = &m_stSprite[ulFist][0];
                }
                else
                {
                    pSpriteData++;
                }
            }
        }
    }
    if (m_a_ulNbAGOs[0] == 0 && m_a_ulNbAGOs[1] == 0)
    {
        m_pAGO3_TFS_Object = 0;
        m_Finished = 1;
    }
}

void AGO3_TurningFistSmoke::Display(GLD_tdstViewportAttributes_* hVp)
{
    unsigned int iSprite;
    unsigned int i;
    AGO3_TFS_SpriteData* pSpriteData;
    unsigned int ulEntry;
    unsigned int ulNbAGOs;
    unsigned int ulFist;
    for (ulFist = 0; ulFist < 2; ulFist++)
    {
        ulNbAGOs = m_a_ulNbAGOs[ulFist];
        if (ulNbAGOs)
        {
            ulEntry = (m_a_ulFirstFree[ulFist] + 49) % 50;
            pSpriteData = &m_stSprite[ulFist][ulEntry];
            while (ulNbAGOs--)
            {
                GLI_vSetGlobalAlpha(pSpriteData->fTransparency);
                for (i = 0; i < 6; i++)
                {
                    float fSize = pSpriteData->fSize;
                    if (pSpriteData->a_ulType[i] == 0)
                        GLI_vDrawWorldSpriteWithUVsOpt(&pSpriteData->a_stSpritePosition[0][i], m_pMat1, fSize, fSize, 0.0f, 0.5f, 1.0f, 1.0f, hVp, 1);
                    else
                        GLI_vDrawWorldSpriteWithUVsOpt(&pSpriteData->a_stSpritePosition[0][i], m_pMat1, fSize, fSize, 0.0f, 0.0f, 1.0f, 0.5f, hVp, 1);
                }
                if (pSpriteData->ulNbIntermediates)
                {
                    for (iSprite = 1; iSprite < pSpriteData->ulNbIntermediates + 1; iSprite++)
                    {
                        float fSize = pSpriteData->fSize;
                        for (i = 0; i < 6; i++)
                        {
                            if (pSpriteData->a_ulType[i] == 0)
                                GLI_vDrawWorldSpriteWithUVsOpt(&pSpriteData->a_stSpritePosition[iSprite][i], m_pMat1, fSize, fSize, 0.0f, 0.5f, 1.0f, 1.0f, hVp, 1);
                            else
                                GLI_vDrawWorldSpriteWithUVsOpt(&pSpriteData->a_stSpritePosition[iSprite][i], m_pMat1, fSize, fSize, 0.0f, 0.0f, 1.0f, 0.5f, hVp, 1);
                        }
                    }
                }
                if (ulEntry == 0)
                {
                    ulEntry = 49;
                    pSpriteData = &m_stSprite[ulFist][ulEntry];
                }
                else
                {
                    pSpriteData--;
                    ulEntry--;
                }
            }
        }
    }
}

AGO3_FistSmoke::AGO3_FistSmoke(void)
{
    m_hHandle = 0;
    m_a_ulNbAGOs[0] = m_a_ulNbAGOs[1] = 0;
    m_a_ulFirstFree[0] = m_a_ulFirstFree[1] = 0;
    m_a_ulFirstSet[0] = m_a_ulFirstSet[1] = 0;
    m_fMainSize = 0.4f / 27.0f;
}

void AGO3_FistSmoke::DesInit(void)
{
    m_a_ulNbAGOs[0] = m_a_ulNbAGOs[1] = 0;
    m_a_ulFirstFree[0] = m_a_ulFirstFree[1] = 0;
    m_a_ulFirstSet[0] = m_a_ulFirstSet[1] = 0;
    m_hHandle = 0;
    m_Finished = 1;
}

void AGO3_FistSmoke::Init(MTH3D_tdstVector_* pPosition, MTH3D_tdstVector_* pDirection, GLI_tdstMaterial_* pMat1, float fForwardSpeed)
{
    unsigned int i;
    unsigned int ulDirSwitch;
    AGO3_FS_SpriteData* pSpriteData;
    unsigned int ulFirstEntry;
    unsigned int ulFist;
    C_Vector cvRandomDirection;
    C_Vector cvDirection;
    C_Vector a_cvDirection[2];
    float fX;
    float fY;
    float fInterval;
    float fMultiplier;
    unsigned int iSprite;
    MTH3D_tdstVector_* pPrevious;
    MTH3D_tdstVector_ stDiff;
    float fMX;
    float fMY;
    float fMZ;

    ulFist = fForwardSpeed < 0.0f ? 1 : 0;
    if (m_a_ulNbAGOs[ulFist] == 0)
    {
        m_Finished = 0;
        m_Position = *pPosition;
        m_pMat1 = pMat1;
        m_fCreationTime = g_ffFrameTime;
    }
    ulFirstEntry = m_a_ulFirstFree[ulFist];
    pSpriteData = &m_stSprite[ulFist][ulFirstEntry];
    pSpriteData->fSize = m_fMainSize;
    pSpriteData->fTransparency = 300.0f;
    MTH3D_M_vCopyVector(&pSpriteData->stPosition, pPosition);
    for (i = 0; i < 6; i++)
        MTH3D_M_vCopyVector(&pSpriteData->a_stSpritePosition[0][i], pPosition);
    if (m_a_ulNbAGOs[ulFist])
    {
        pPrevious = &m_stSprite[ulFist][ulFirstEntry == 0 ? 63 : ulFirstEntry - 1].stPosition;
        stDiff.xX = pPrevious->xX - pPosition->xX;
        stDiff.xY = pPrevious->xY - pPosition->xY;
        stDiff.xZ = pPrevious->xZ - pPosition->xZ;
        pSpriteData->ulNbIntermediates = (int)(0.5f + g_fTimeDifference / g_stEngineStructure.stEngineTimer.xFrameLength) - 1;
        if (pSpriteData->ulNbIntermediates > 5)
            pSpriteData->ulNbIntermediates = 5;
        fInterval = 1.0f / (float)pSpriteData->ulNbIntermediates;
        fMultiplier = fInterval;
        for (iSprite = 1; iSprite < pSpriteData->ulNbIntermediates + 1; iSprite++)
        {
            fMX = stDiff.xX * fMultiplier;
            fMY = stDiff.xY * fMultiplier;
            fMZ = stDiff.xZ * fMultiplier;
            for (i = 0; i < 6; i++)
            {
                pSpriteData->a_stSpritePosition[iSprite][i].xX = pPosition->xX + fMX;
                pSpriteData->a_stSpritePosition[iSprite][i].xY = pPosition->xY + fMY;
                pSpriteData->a_stSpritePosition[iSprite][i].xZ = pPosition->xZ + fMZ;
            }
            fMultiplier += fInterval;
        }
    }
    else
    {
        pSpriteData->ulNbIntermediates = 0;
    }
    cvDirection = *pDirection;
    cvDirection.Normalize();
    fX = 0.02f * cvDirection.Vector[0];
    fY = 0.02f * cvDirection.Vector[1];
    a_cvDirection[0].Vector[0] = fY;
    a_cvDirection[0].Vector[1] = -fX;
    a_cvDirection[0].Vector[2] = FLOAT_RANGED_RANDOM(0.02f, 0.1f);
    a_cvDirection[1].Vector[0] = -fY;
    a_cvDirection[1].Vector[1] = fX;
    a_cvDirection[1].Vector[2] = FLOAT_RANGED_RANDOM(0.02f, 0.1f);
    fX = 0.01f * cvDirection.Vector[0];
    fY = 0.01f * cvDirection.Vector[1];
    pSpriteData->a_stSpriteDirection[0].Vector[0] = fY;
    pSpriteData->a_stSpriteDirection[0].Vector[1] = -fX;
    pSpriteData->a_stSpriteDirection[0].Vector[2] = FLOAT_RANGED_RANDOM(0.01f, 0.05f);
    pSpriteData->a_stSpriteDirection[1].Vector[0] = -fY;
    pSpriteData->a_stSpriteDirection[1].Vector[1] = fX;
    pSpriteData->a_stSpriteDirection[1].Vector[2] = pSpriteData->a_stSpriteDirection[0].Vector[2];
    ulDirSwitch = 0;
    for (iSprite = 0; iSprite < pSpriteData->ulNbIntermediates + 1; iSprite++)
    {
        for (i = 0; i < 6; i++)
        {
            cvRandomDirection = cvDirection;
            cvRandomDirection *= FLOAT_RANGED_RANDOM(-1.1f, 1.1f);
            cvRandomDirection += ulDirSwitch == 0 ? a_cvDirection[0] : a_cvDirection[1];
            pSpriteData->a_stSpritePosition[iSprite][i].xX = pPosition->xX + cvRandomDirection.Vector[0];
            pSpriteData->a_stSpritePosition[iSprite][i].xY = pPosition->xY + cvRandomDirection.Vector[1];
            pSpriteData->a_ulType[iSprite] = cvRandomDirection.Vector[2] >= 0.0f ? 0 : 1;
            pSpriteData->a_stSpritePosition[iSprite][i].xZ = pPosition->xZ + cvRandomDirection.Vector[2];
        }
        ulDirSwitch ^= 1;
    }
    m_a_ulFirstFree[ulFist]++;
    if (m_a_ulFirstFree[ulFist] == 64)
        m_a_ulFirstFree[ulFist] = 0;
    m_a_ulNbAGOs[ulFist]++;
}

void AGO3_FistSmoke::Process(void)
{
    unsigned int ulFist;
    unsigned int ulNbAGOs;
    float fTimeDifference;
    unsigned int ulEntry;
    AGO3_FS_SpriteData* pSpriteData;
    unsigned int iSprite;
    unsigned int i;

    for (ulFist = 0; ulFist < 2; ulFist++)
    {
        ulNbAGOs = m_a_ulNbAGOs[ulFist];
        if (ulNbAGOs)
        {
            ulEntry = m_a_ulFirstSet[ulFist];
            pSpriteData = &m_stSprite[ulFist][ulEntry];
            fTimeDifference = 30.0f * g_fTimeDifference;
            while (ulNbAGOs--)
            {
                C_Vector a_stSpriteDirection[2];

                if (pSpriteData->fTransparency <= 0.0f)
                {
                    m_a_ulNbAGOs[ulFist]--;
                    m_a_ulFirstSet[ulFist] = (m_a_ulFirstSet[ulFist] + 1) & 0x3f;
                }
                else
                {
                    pSpriteData->fSize += FLOAT_RANGED_RANDOM(0.1f, 1.3f) * g_fTimeDifference * 1.3f;
                }
                if (pSpriteData->fTransparency == 300.0f)
                    pSpriteData->fTransparency = 255.0f;
                else
                    pSpriteData->fTransparency -= FLOAT_RANGED_RANDOM(0.5f, 1.7f) * g_fTimeDifference * 1000.0f;
                a_stSpriteDirection[0] = pSpriteData->a_stSpriteDirection[0];
                a_stSpriteDirection[0] *= fTimeDifference;
                a_stSpriteDirection[1] = pSpriteData->a_stSpriteDirection[1];
                a_stSpriteDirection[1] *= fTimeDifference;
                for (iSprite = 0; iSprite < pSpriteData->ulNbIntermediates + 1; iSprite++)
                {
                    for (i = 0; i < 3; i++)
                    {
                        pSpriteData->a_stSpritePosition[iSprite][i].xX += a_stSpriteDirection[0].Vector[0];
                        pSpriteData->a_stSpritePosition[iSprite][i].xY += a_stSpriteDirection[0].Vector[1];
                        pSpriteData->a_stSpritePosition[iSprite][i].xZ += a_stSpriteDirection[0].Vector[2];
                    }
                    for (; i < 6; i++)
                    {
                        pSpriteData->a_stSpritePosition[iSprite][i].xX += a_stSpriteDirection[1].Vector[0];
                        pSpriteData->a_stSpritePosition[iSprite][i].xY += a_stSpriteDirection[1].Vector[1];
                        pSpriteData->a_stSpritePosition[iSprite][i].xZ += a_stSpriteDirection[1].Vector[2];
                    }
                }
                ulEntry++;
                if (ulEntry == 50)
                {
                    ulEntry = 0;
                    pSpriteData = &m_stSprite[ulFist][0];
                }
                else
                {
                    pSpriteData++;
                }
            }
        }
    }
    if (m_a_ulNbAGOs[0] == 0 && m_a_ulNbAGOs[1] == 0)
    {
        m_hHandle = 0;
        m_Finished = 1;
    }
}

void AGO3_FistSmoke::Display(GLD_tdstViewportAttributes_* hVp)
{
    unsigned int ulFist;
    unsigned int ulNbAGOs;
    unsigned int ulEntry;
    AGO3_FS_SpriteData* pSpriteData;
    float fTransparency;
    float fSize;
    unsigned int i;
    unsigned int iSprite;
    AGO3_FS_SpriteData* pPreviousSpriteData;
    float fTransparencyInterval;
    float fSizeInterval;

    for (ulFist = 0; ulFist < 2; ulFist++)
    {
        ulNbAGOs = m_a_ulNbAGOs[ulFist];
        if (ulNbAGOs)
        {
            ulEntry = m_a_ulFirstSet[ulFist];
            pSpriteData = &m_stSprite[ulFist][ulEntry];
            fTransparency = pSpriteData->fTransparency;
            fSize = pSpriteData->fSize;
            while (ulNbAGOs--)
            {
                GLI_vSetGlobalAlpha(fTransparency);
                for (i = 0; i < 6; i++)
                {
                    if (fSize > 0.0f)
                    {
                        if (pSpriteData->a_ulType[i] == 0)
                            GLI_vDrawWorldSpriteWithUVsOpt(&pSpriteData->a_stSpritePosition[0][i], m_pMat1, fSize, fSize, 0.0f, 0.5f, 1.0f, 1.0f, hVp, 1);
                        else
                            GLI_vDrawWorldSpriteWithUVsOpt(&pSpriteData->a_stSpritePosition[0][i], m_pMat1, fSize, fSize, 0.0f, 0.0f, 1.0f, 0.5f, hVp, 1);
                    }
                }
                if (pSpriteData->ulNbIntermediates)
                {
                    pPreviousSpriteData = &m_stSprite[ulFist][ulEntry == 0 ? 63 : ulEntry - 1];
                    fTransparencyInterval = pPreviousSpriteData->fTransparency;
                    fSizeInterval = pPreviousSpriteData->fSize;
                    fTransparencyInterval = (fTransparencyInterval - fTransparency) / (float)pSpriteData->ulNbIntermediates;
                    fSizeInterval = (fSizeInterval - fSize) / (float)pSpriteData->ulNbIntermediates;
                    for (iSprite = 1; iSprite < pSpriteData->ulNbIntermediates + 1; iSprite++)
                    {
                        fTransparency += fTransparencyInterval;
                        GLI_vSetGlobalAlpha(fTransparency);
                        fSize += fSizeInterval;
                        if (fSize > 0.0f)
                        {
                            for (i = 0; i < 6; i++)
                            {
                                if (pSpriteData->a_ulType[i] == 0)
                                    GLI_vDrawWorldSpriteWithUVsOpt(&pSpriteData->a_stSpritePosition[iSprite][i], m_pMat1, fSize, fSize, 0.0f, 0.5f, 1.0f, 1.0f, hVp, 1);
                                else
                                    GLI_vDrawWorldSpriteWithUVsOpt(&pSpriteData->a_stSpritePosition[iSprite][i], m_pMat1, fSize, fSize, 0.0f, 0.0f, 1.0f, 0.5f, hVp, 1);
                            }
                        }
                    }
                }
                ulEntry++;
                if (ulEntry == 50)
                {
                    ulEntry = 0;
                    pSpriteData = &m_stSprite[ulFist][0];
                }
                else
                {
                    pSpriteData++;
                }
            }
        }
    }
}

void AGO3_SpriteDurationFade::Init(MTH3D_tdstVector_* pPosition, MTH3D_tdstVector_* pDirection, GLI_tdstMaterial_* pMat1, float fFadeInDuration)
{
    m_Finished = 0;
    m_Position = *pPosition;
    m_pMat1 = pMat1;
    m_fCreationTime = g_ffFrameTime;
    m_fMainSize = pDirection->xX;
    m_fDisplayDuration = fFadeInDuration + pDirection->xY;
    m_fFadeOutDuration = pDirection->xZ;
    m_fFadeInDuration = fFadeInDuration;
    if (fFadeInDuration != 0.0f)
        m_fInvFadeInDurationAlpha = 255.0f / fFadeInDuration;
    if (m_fFadeOutDuration != 0.0f)
        m_fInvFadeOutDurationAlpha = 255.0f / m_fFadeOutDuration;
    m_fCurrentTime = 0.0f;
    m_fCurrentFadeOutTime = 0.0f;
    m_fTransparency = 255.0f;
}

void AGO3_SpriteDurationFade::Process(void)
{
    if (m_fCurrentTime < m_fFadeInDuration)
        m_fTransparency = m_fCurrentTime * m_fInvFadeInDurationAlpha;
    else if (m_fCurrentTime > m_fDisplayDuration)
    {
        m_fCurrentFadeOutTime += g_fTimeDifference;
        m_fTransparency = m_fInvFadeOutDurationAlpha * (m_fFadeOutDuration - m_fCurrentFadeOutTime);
    }
    else
        m_fTransparency = 255.0f;
    m_fCurrentTime += g_fTimeDifference;
}

void AGO3_SpriteDurationFade::Display(GLD_tdstViewportAttributes_* hVp)
{
    if (m_fTransparency > 0.0f)
    {
        GLI_vSetGlobalAlpha(m_fTransparency);
        GLI_vDrawWorldSpriteOpt((MTH3D_tdstVector_*)&m_Position, m_pMat1, m_fMainSize, m_fMainSize, hVp, 1);
    }
    else
        m_Finished = 1;
}

void AGO3_SpriteZoom::Init(MTH3D_tdstVector_* pPosition, MTH3D_tdstVector_* pDirection, GLI_tdstMaterial_* pMat1, float fParameter)
{
    m_Finished = 0;
    m_Position = *pPosition;
    m_pMat1 = pMat1;
    m_fCreationTime = g_ffFrameTime;
    m_fCurrentSize = m_fMainSize = pDirection->xX;
    m_fDisplayDuration = pDirection->xY;
    m_fZoomPercentage = pDirection->xZ;
    m_fCurrentTime = 0.0f;
    m_fCurrentZoom = 1.0f;
}

void AGO3_SpriteZoom::Process(void)
{
    if (m_fCurrentTime != 0.0f)
    {
        if (m_fZoomPercentage >= 1.0f)
            m_fCurrentZoom = 1.0f + (m_fZoomPercentage - 1.0f) * (m_fCurrentTime / m_fDisplayDuration);
        else
            m_fCurrentZoom = 1.0f - (1.0f - m_fZoomPercentage) * (m_fCurrentTime / m_fDisplayDuration);
        m_fCurrentSize = m_fMainSize * m_fCurrentZoom;
        if (m_fCurrentTime > m_fDisplayDuration)
        {
            m_fCurrentTime = m_fDisplayDuration;
            m_Finished = 1;
        }
    }
    m_fCurrentTime += g_fTimeDifference;
}

void AGO3_SpriteZoom::Display(GLD_tdstViewportAttributes_* hVp)
{
    GLI_vSetGlobalAlpha(255.0f);
    GLI_vDrawWorldSpriteOpt((MTH3D_tdstVector_*)&m_Position, m_pMat1, m_fCurrentSize, m_fCurrentSize, hVp, 1);
}

void AGO3_ScrollMatUV::Init(MTH3D_tdstVector_* pPosition, MTH3D_tdstVector_* pDirection, GLI_tdstMaterial_* pMat1, float fDuration)
{
    float fAcceleration;
    int iSwitch;
    m_Finished = 0;
    m_Position = *pPosition;
    m_pMat1 = pMat1;
    m_fCreationTime = g_ffFrameTime;
    m_a_stScroll[0].fFirstOffset = pPosition->xX;
    m_a_stScroll[0].fFinalOffset = pPosition->xY;
    m_a_stScroll[1].fFirstOffset = pDirection->xX;
    m_a_stScroll[1].fFinalOffset = pDirection->xY;
    m_fCurrentTime = 0.0f;
    m_fDuration = fDuration;
    if (fDuration != 0.0f)
    {
        m_fInverseOfDuration = 1.0f / fDuration;
    }
    else
    {
        m_fInverseOfDuration = 1.0f;
        m_Finished = 1;
    }
    GLI_xGetMaterialTextureScrollingCoef(pMat1, 0, &iSwitch, &m_a_stScroll[0].fOriginalValue, &m_a_stScroll[1].fOriginalValue);
    fAcceleration = pPosition->xZ;
    if (fAcceleration == 0.0f)
        m_a_stScroll[0].ulAcceleratorType = 0;
    else if (fAcceleration == 0.5f)
        m_a_stScroll[0].ulAcceleratorType = 1;
    else if (fAcceleration == 1.0f)
        m_a_stScroll[0].ulAcceleratorType = 2;
    else
    {
        m_a_stScroll[0].ulAcceleratorType = 3;
        m_a_stScroll[0].fAcceleration = fAcceleration - 1.0f;
    }
    fAcceleration = pDirection->xZ;
    if (fAcceleration == 0.0f)
        m_a_stScroll[1].ulAcceleratorType = 0;
    else if (fAcceleration == 0.5f)
        m_a_stScroll[1].ulAcceleratorType = 1;
    else if (fAcceleration == 1.0f)
        m_a_stScroll[1].ulAcceleratorType = 2;
    else
    {
        m_a_stScroll[1].ulAcceleratorType = 3;
        m_a_stScroll[1].fAcceleration = fAcceleration - 1.0f;
    }
}

void AGO3_ScrollMatUV::DesInit(void)
{
    m_Finished = 1;
    GLI_xSetMaterialTextureDecalage(m_pMat1, 0, 2, m_a_stScroll[0].fOriginalValue, m_a_stScroll[1].fOriginalValue);
}

void AGO3_ScrollMatUV::Process(void)
{
    unsigned int ulUV;
    unsigned int ulIterator;
    float fFinalValue[2];
    float fValue;
    if (m_Finished == 1)
        return;
    if (m_fCurrentTime == 0.0f)
    {
        fFinalValue[0] = m_a_stScroll[0].fFirstOffset;
        fFinalValue[1] = m_a_stScroll[1].fFirstOffset;
        m_fCurrentTime += g_fTimeDifference;
    }
    else
    {
        m_fCurrentTime += g_fTimeDifference;
        if (m_fCurrentTime >= m_fDuration)
            m_Finished = 1;
        fValue = m_fCurrentTime * m_fInverseOfDuration;
        for (ulUV = 0; ulUV < 2; ulUV++)
        {
            switch (m_a_stScroll[ulUV].ulAcceleratorType)
            {
                case 0:
                    fFinalValue[ulUV] = m_a_stScroll[ulUV].fOriginalValue;
                    break;
                case 1:
                    fFinalValue[ulUV] = MTH_M_xSqrt(fValue);
                    break;
                case 2:
                    fFinalValue[ulUV] = fValue;
                    break;
                case 3:
                    fFinalValue[ulUV] = fValue;
                    for (ulIterator = 0; ulIterator < (unsigned int)m_a_stScroll[ulUV].fAcceleration; ulIterator++)
                        fFinalValue[ulUV] = fValue * fFinalValue[ulUV];
                    break;
            }
            fFinalValue[ulUV] = m_a_stScroll[ulUV].fFirstOffset + fFinalValue[ulUV] * (m_a_stScroll[ulUV].fFinalOffset - m_a_stScroll[ulUV].fFirstOffset);
        }
    }
    GLI_xSetMaterialTextureDecalage(m_pMat1, 0, 2, fFinalValue[0], fFinalValue[1]);
}

void AGO3_Chain::Init(MTH3D_tdstVector_* p_stStartingPosition, MTH3D_tdstVector_* p_stEndingPosition, GLI_tdstMaterial_* pMat1, float fLinkType)
{
    float fSize;
    float fInvSize;
    m_Finished = 0;
    m_Position = *p_stStartingPosition;
    m_pMat1 = pMat1;
    m_fCreationTime = g_ffFrameTime;
    m_stDirection.xX = p_stEndingPosition->xX - p_stStartingPosition->xX;
    m_stDirection.xY = p_stEndingPosition->xY - p_stStartingPosition->xY;
    m_stDirection.xZ = p_stEndingPosition->xZ - p_stStartingPosition->xZ;
    m_fSize = m_stDirection.xX * m_stDirection.xX + m_stDirection.xY * m_stDirection.xY + m_stDirection.xZ * m_stDirection.xZ;
    m_fSize = MTH_M_xSqrt(m_fSize);
    if (m_fSize != 0.0f)
    {
        fInvSize = 1.0f / m_fSize;
        m_stDirection.xX *= fInvSize;
        m_stDirection.xY *= fInvSize;
        m_stDirection.xZ *= fInvSize;
    }
    m_fSize *= 0.5f;
    m_fIntermediateSize = m_fSize;
    m_stVector.xX = -m_stDirection.xY; m_stVector.xY = m_stDirection.xX; m_stVector.xZ = 0.0f;
    m_stPos.xX = 0.5f * (p_stStartingPosition->xX + p_stEndingPosition->xX);
    m_stPos.xY = 0.5f * (p_stStartingPosition->xY + p_stEndingPosition->xY);
    m_stPos.xZ = 0.5f * (p_stStartingPosition->xZ + p_stEndingPosition->xZ);
    if (fLinkType != 0.0f)
    {
        m_stIntermediateDirection.xX = p_stEndingPosition->xX - m_stLastPosition.xX;
        m_stIntermediateDirection.xY = p_stEndingPosition->xY - m_stLastPosition.xY;
        m_stIntermediateDirection.xZ = p_stEndingPosition->xZ - m_stLastPosition.xZ;
        fSize = m_stIntermediateDirection.xX * m_stIntermediateDirection.xX + m_stIntermediateDirection.xY * m_stIntermediateDirection.xY + m_stIntermediateDirection.xZ * m_stIntermediateDirection.xZ;
        fSize = MTH_M_xSqrt(fSize);
        if (fSize != 0.0f)
        {
            fInvSize = 1.0f / fSize;
            m_stIntermediateDirection.xX *= fInvSize;
            m_stIntermediateDirection.xY *= fInvSize;
            m_stIntermediateDirection.xZ *= fInvSize;
        }
        m_stIntermediateVector.xX = -m_stIntermediateDirection.xZ; m_stIntermediateVector.xY = 0.0f; m_stIntermediateVector.xZ = m_stIntermediateDirection.xX;
    }
    m_stLastPosition.xX = p_stStartingPosition->xX;
    m_stLastPosition.xY = p_stStartingPosition->xY;
    m_stLastPosition.xZ = p_stStartingPosition->xZ;
    m_fLinkType = fLinkType;
    m_fMainSize = 0.2f;
    if (AGO_bPrevAGOWasExtraParam)
    {
        if (AGO_gExtraFloatParameter != 0.0f)
            fInvSize = AGO_gExtraFloatParameter;
        else
            fInvSize = 1.0f;
        m_fMainSize *= fInvSize;
    }
}

void AGO3_Chain::Display(GLD_tdstViewportAttributes_* hVp)
{
    GLI_vSetGlobalAlpha(255.0f);
    GLI_vDrawWorldOrthoPlanarSprite((MTH3D_tdstVector_*)&m_stPos, m_pMat1, m_fMainSize, m_fSize, hVp, 0, &m_stVector, &m_stDirection);
    if (m_fLinkType != 0.0f)
    {
        GLI_vDrawWorldOrthoPlanarSprite((MTH3D_tdstVector_*)&m_Position, m_pMat1, m_fMainSize, m_fIntermediateSize, hVp, 0, &m_stIntermediateVector, &m_stIntermediateDirection);
    }
}

AGO3_HurricaneUpper::AGO3_HurricaneUpper(void)
{
    unsigned int i;
    AGO3_HU_SpriteData* pSpriteData;

    m_fMainSize = 0.058333334f;
    m_fMainRotation = 0.0f;
    pSpriteData = m_a_stSprite;
    for (i = 0; i < 25; i++)
    {
        pSpriteData->fSize = m_fMainSize * (float)AGO3_C_HUShape[i];
        pSpriteData->fTransparency = 255.0f;
        pSpriteData++;
    }
    m_bAlive = 1;
    m_bIsActive = 0;
    m_fTime = 1.0f;
    m_fEndTime = 0.0f;
    m_ulFirstSprite = 0;
}

void AGO3_HurricaneUpper::Init(MTH3D_tdstVector_* pPosition, MTH3D_tdstVector_* pDirection, GLI_tdstMaterial_* pMat1, float fParameter)
{
    float fPositionZ;
    float fLength;
    MTH3D_tdstVector_ stVerticalDir;
    unsigned int ulLayer;
    float fDirAngle;
    float fBend;
    AGO3_HU_SpriteData* pSpriteData;
    MTH3D_tdstVector_ stHorizontalDir;

    m_Finished = 0;
    AGO3_Part::m_Position = *pPosition;
    m_pMat1 = pMat1;
    m_fCreationTime = g_ffFrameTime;
    m_Position.xX = pPosition->xX;
    m_Position.xY = pPosition->xY;
    m_Position.xZ = pPosition->xZ - 1.5f;
    if (!m_bIsActive)
    {
        pDirection->xZ = 0;
        fLength = pDirection->xX * pDirection->xX + pDirection->xY * pDirection->xY;
        if (fLength)
        {
            fLength = 1.0f / MTH_M_xSqrt(fLength);
            pDirection->xX *= fLength;
            pDirection->xY *= fLength;
            fDirAngle = acosf(pDirection->xX);
            if (pDirection->xY < 0.0f)
            {
                if (pDirection->xX < 0.0f)
                    fDirAngle = 6.2831855f - fDirAngle;
                else
                    fDirAngle = -fDirAngle;
            }
            fDirAngle += 2.3561945f;
            stHorizontalDir.xX = (float)cos(fDirAngle);
            stHorizontalDir.xY = (float)sin(fDirAngle);
        }
        else
        {
            stHorizontalDir.xX = stHorizontalDir.xY = 0.70710677f;
        }
        fPositionZ = m_Position.xZ;
        stVerticalDir.xZ = 1.0f;
        fBend = 0.34202015f;
        pSpriteData = m_a_stSprite;
        for (ulLayer = 0; ulLayer < 25; ulLayer++)
        {
            stVerticalDir.xX = stHorizontalDir.xX * fBend;
            stVerticalDir.xY = stHorizontalDir.xY * fBend;
            fLength = 1.0f / MTH_M_xSqrt(stVerticalDir.xX * stVerticalDir.xX + stVerticalDir.xY * stVerticalDir.xY + stVerticalDir.xZ * stVerticalDir.xZ);
            stVerticalDir.xX *= fLength;
            stVerticalDir.xY *= fLength;
            stVerticalDir.xZ *= fLength;
            pSpriteData->fPositionZ = fPositionZ;
            AGO_Define_OrthogonalVectors(&stVerticalDir, &m_a_stInitialPosition[ulLayer], &m_a_stAdditionnalVector[ulLayer]);
            pSpriteData->pstInitialPosition = &m_a_stInitialPosition[ulLayer];
            pSpriteData->pstAdditionnalVector = &m_a_stAdditionnalVector[ulLayer];
            fPositionZ += 0.12f;
            fBend += 0.0065824934f;
            pSpriteData++;
        }
        m_bIsActive = 1;
    }
    m_fMainRotation += g_fTimeDifference * (6.2831855f * 5.0f);
    m_bAlive = 1;
    m_fTime = 0;
}

void AGO3_HurricaneUpper::Process(void)
{
    unsigned int ulSprite;
    unsigned int ulSprite2;
    AGO3_HU_SpriteData* pSpriteData;
    float fPositionZ;
    float fMultiplier;
    float fMultiplier2;
    float fOneMinusMultiplier;
    unsigned int ulDying;
    float fPercentageUntilDeath;
    float fPercentageUntilTop;
    float* pTime;
    float* pEndTime;
    MTH3D_tdstVector_* pInitialPos;
    MTH3D_tdstVector_* pAdditionalVect;

    fMultiplier2 = 1.0f;
    pTime = &m_fTime;
    if (m_bIsActive)
    {
        ulDying = m_bAlive == 0;
        *pTime += g_fTimeDifference;
        fPercentageUntilTop = *pTime / 0.025f;
        fMultiplier = fPercentageUntilTop;
        if (fMultiplier > fMultiplier2)
            fMultiplier = fMultiplier2;
        fOneMinusMultiplier = 1.0f - fMultiplier;
        ulSprite2 = m_ulFirstSprite;
        pSpriteData = &m_a_stSprite[ulSprite2];
        if (ulDying)
        {
            pEndTime = &m_fEndTime;
            if (m_fEndTime == 0.0f)
            {
                *pEndTime = 0.6f;
            }
            else if (m_fEndTime <= 0.0f)
            {
                m_bIsActive = 0;
                *pEndTime = 0.0f;
                m_fMainRotation = 0.0f;
            }
            else
            {
                *pEndTime = m_fEndTime - g_fTimeDifference;
            }
            fMultiplier2 = *pEndTime / 0.6f;
            if (fMultiplier2 > 1.0f)
                fMultiplier2 = 1.0f;
        }
        m_fMainRotation += g_fTimeDifference * (6.2831855f * 5.0f);
        fPositionZ = m_Position.xZ;
        fPercentageUntilDeath = 1.0f;
        for (ulSprite = 0; ulSprite < 25; ulSprite++)
        {
            if (pSpriteData->fTransparency != 0.0f)
            {
                pSpriteData->fSize = m_fMainSize * ((float)AGO3_C_HUShape[ulSprite] * fOneMinusMultiplier + (float)AGO3_C_HUShape[ulSprite + 1] * fMultiplier);
                pSpriteData->fTransparency = ulSprite == 0 ? 255.0f * fMultiplier : ulSprite == 24 ? 255.0f * fOneMinusMultiplier : 255.0f;
                if (ulDying && fPercentageUntilDeath >= fMultiplier2)
                {
                    pSpriteData->fTransparency = 255.0f * (fMultiplier2 - fPercentageUntilDeath);
                    if (pSpriteData->fTransparency <= 0.0f)
                        pSpriteData->fTransparency = 0.0f;
                }
                if (pSpriteData->fTransparency > 255.0f)
                    pSpriteData->fTransparency = 255.0f;
                pSpriteData->fPositionZ = fPositionZ;
            }
            fPositionZ += 0.12f;
            ulSprite2 = ulSprite2 == 24 ? 0 : ulSprite2 + 1;
            if (ulSprite2 == 25)
                ulSprite2 = 0;
            pSpriteData = &m_a_stSprite[ulSprite2];
            fPercentageUntilDeath -= 1.0f / 24.0f;
        }
        if (!ulDying && *pTime >= 0.025f)
        {

            unsigned int ulIndex;
            *pTime -= 0.025f;

            m_ulFirstSprite = ulIndex = (m_ulFirstSprite + 24) & 24;
            pSpriteData = &m_a_stSprite[ulIndex];
            fMultiplier = fPercentageUntilTop - 1.0f;

            pSpriteData->fSize = m_fMainSize * ((float)AGO3_C_HUShape[0] * (1.0f - fMultiplier) + (float)AGO3_C_HUShape[1] * fMultiplier);
            pSpriteData->fTransparency = 255.0f * fMultiplier;
            pSpriteData->fPositionZ = m_Position.xZ + 0.12f * fMultiplier;
            pInitialPos = m_a_stInitialPosition;
            pAdditionalVect = m_a_stAdditionnalVector;
            for (ulSprite = 0; ulSprite < 25; ulSprite++)
            {
                pSpriteData->pstInitialPosition = pInitialPos++;
                pSpriteData->pstAdditionnalVector = pAdditionalVect++;
                ulIndex = ulIndex == 24 ? 0 : ulIndex + 1;
                if (ulIndex == 25)
                    ulIndex = 0;
                pSpriteData = &m_a_stSprite[ulIndex];
            }
        }
        m_bAlive = 0;
    }
    if (!m_bIsActive)
        m_bIsActive = 0;
}

void AGO3_HurricaneUpper::Display(GLD_tdstViewportAttributes_* hVp)
{
    MTH3D_tdstVector_ Position;
    unsigned int ulLayer;
    float fAngle;
    AGO3_HU_SpriteData* pSpriteData;

    if (m_bIsActive) {
        Position.xX = m_Position.xX;
        Position.xY = m_Position.xY;
        fAngle = m_fMainRotation;
        pSpriteData = m_a_stSprite;
        ulLayer = 0;
        do {
            Position.xZ = pSpriteData->fPositionZ;
            if (pSpriteData->fTransparency >= 0.0f) {
                GLI_vSetGlobalAlpha(pSpriteData->fTransparency);
                GLI_vDrawWorldOrthoPlanarOrientedSprite((float*)&Position, m_pMat1, pSpriteData->fSize, pSpriteData->fSize, hVp, pSpriteData->pstInitialPosition, pSpriteData->pstAdditionnalVector, fAngle);
            }
            fAngle += 0.34906585f;
            pSpriteData++;
        } while (++ulLayer < 25);
    } else {
        m_Finished = 1;
    }
}

static const float DAT_005aa3cc = 1.0f;
static const float DAT_005aa3d0 = 2.0f;
static const float DAT_005aa3d4 = 0.5f;
static const float DAT_005aa3d8 = 85.0f;
static const float DAT_005aa3dc = 0.4f;
static const float DAT_0063e0f0 = DAT_005aa3cc / 3.0f;
static const float DAT_0063e1a0 = DAT_005aa3d0 / 3.0f;

AGO3_CanRipple::AGO3_CanRipple(void)
{
    AGO3_CR_SpriteData* pSpriteData;
    unsigned int ulSprite;

    m_fMainSize = 0.4f;
    m_fTime = 0.0f;
    m_fTime2 = 0.0f;
    m_bRegeneration = 1;
    m_ulFirstSprite = 0;
    pSpriteData = m_a_stSprite;
    for (ulSprite = 0; ulSprite < 4; ulSprite++)
    {
        pSpriteData->ulType = ulSprite ? 1 : 0;
        pSpriteData++;
    }
}

void AGO3_CanRipple::Init(MTH3D_tdstVector_* p_stStartingPosition, MTH3D_tdstVector_* p_stDirection, GLI_tdstMaterial_* pMat1, float fStartStop)
{
    AGO3_CR_SpriteData* pSpriteData;
    unsigned int ulSprite;
    m_Finished = 0;
    m_Position = *p_stStartingPosition;
    m_pMat1 = pMat1;
    m_fCreationTime = g_ffFrameTime;
    AGO_Define_OrthogonalVectors(p_stDirection, &m_stInitialPosition, &m_stAdditionnalVector);
    m_ulDirection = (p_stDirection->xX != 0.0f) ? 0 : ((p_stDirection->xY != 0.0f) ? 1 : 2);
    if (fStartStop == 0.0f)
    {
        m_bRegeneration = 0;
        m_fTime2 = m_fTime;
    }
    else if (fStartStop == 1.0f)
    {
        m_bRegeneration = 1;
    }
    else if (fStartStop == 2.0f)
    {
        pSpriteData = &m_a_stSprite[m_ulFirstSprite];
        for (ulSprite = 0; ulSprite < 4; ulSprite++)
        {
            pSpriteData->ulType = (ulSprite == 0) ? 0 : 2;
            pSpriteData++;
        }
    }
}

void AGO3_CanRipple::Process(void)
{
    int bGenerateNewSprite;
    unsigned int ulSpriteLimit;
    unsigned int ulSprite2;
    float fTransparency;
    float fPosition;
    float fMultiplier;
    float fPercentage;
    unsigned int ulSprite;
    AGO3_CR_SpriteData* pSpriteData;
    m_fTime += g_fTimeDifference;
    if (m_fTime >= DAT_005aa3d4)
        bGenerateNewSprite = 1;
    else
        bGenerateNewSprite = 0;
    fPercentage = m_fTime / DAT_005aa3d4;
    if (!m_bRegeneration)
    {
        m_fTime2 += g_fTimeDifference;
        ulSpriteLimit = m_fTime2 > 0.0f ? (unsigned int)(m_fTime2 / DAT_005aa3d4) : 0;
        if (ulSpriteLimit >= 3)
            m_Finished = 1;
    }
    fMultiplier = 1.0f + DAT_0063e1a0 * fPercentage;
    fTransparency = 255.0f + DAT_005aa3d8 - DAT_005aa3d8 * fPercentage;
    fPosition = DAT_0063e0f0 * fPercentage;
    ulSprite = m_ulFirstSprite;
    pSpriteData = &m_a_stSprite[ulSprite];
    for (ulSprite2 = 0; ulSprite2 < 4; ulSprite2++)
    {
        if (pSpriteData->ulType == 0)
        {
            if (bGenerateNewSprite)
                pSpriteData->ulType = 1;
            else
                pSpriteData->fTransparency = 255.0f * fPercentage;
        }
        if (pSpriteData->ulType == 1)
            pSpriteData->fTransparency = fTransparency;
        pSpriteData->fSize = m_fMainSize * fMultiplier;
        pSpriteData->fPosition = fPosition;
        fMultiplier += DAT_0063e1a0;
        fTransparency -= DAT_005aa3d8;
        fPosition += DAT_0063e0f0;
        ulSprite++;
        ulSprite &= 3;
        pSpriteData = &m_a_stSprite[ulSprite];
    }
    if (bGenerateNewSprite)
    {
        m_fTime -= DAT_005aa3d4;
        m_ulFirstSprite = (m_ulFirstSprite + 3) & 3;
        pSpriteData = &m_a_stSprite[m_ulFirstSprite];
        if (m_bRegeneration)
        {
            fPercentage = m_fTime / DAT_005aa3d4;
            pSpriteData->fSize = m_fMainSize * (1.0f + DAT_0063e1a0 * fPercentage);
            pSpriteData->fTransparency = 255.0f * fPercentage;
            pSpriteData->fPosition = DAT_0063e0f0 * fPercentage + m_Position.Vector[m_ulDirection];
            pSpriteData->ulType = 0;
        }
        else
        {
            pSpriteData->fTransparency = 0.0f;
            pSpriteData->ulType = 2;
        }
    }
}

void AGO3_CanRipple::Display(GLD_tdstViewportAttributes_* hVp)
{
    MTH3D_tdstVector_ stposition;
    AGO3_CR_SpriteData* pSpriteData;
    unsigned int ulSprite2;
    unsigned int ulSprite;
    float fWay;
    unsigned int ulNumRipples;
    float fFirstPosition;

    stposition.xX = m_Position.Vector[0];
    stposition.xY = m_Position.Vector[1];
    stposition.xZ = m_Position.Vector[2];
    ulSprite = m_ulFirstSprite;
    pSpriteData = &m_a_stSprite[ulSprite];
    ulNumRipples = 2;
    fWay = 1.0f;
    while (ulNumRipples--)
    {
        fFirstPosition = m_Position.Vector[m_ulDirection] + fWay * (DAT_005aa3dc * 0.5f);
        for (ulSprite2 = 0; ulSprite2 < 4; ulSprite2++)
        {
            stposition.xZ = fFirstPosition + pSpriteData->fPosition * fWay;
            GLI_vSetGlobalAlpha(pSpriteData->fTransparency);
            GLI_vDrawWorldOrthoPlanarSprite(&stposition, m_pMat1, pSpriteData->fSize, pSpriteData->fSize, hVp, 0, &m_stInitialPosition, &m_stAdditionnalVector);
            ulSprite++;
            ulSprite &= 3;
            pSpriteData = &m_a_stSprite[ulSprite];
        }
        fWay = -1.0f;
    }
}

AGO3_SwirlingBubbles::AGO3_SwirlingBubbles(void)
{
    m_fAngle = 0.0f;
    m_ulNbBubbles = 0;
    m_ulFirstFree = 0;
    m_ulFirstSet = 0;
    m_bAlive = 0;
    m_bGenerationInProgress = 0;
    m_stLastPos.xX = 0.0f;
    m_stLastPos.xY = 0.0f;
    m_stLastPos.xZ = 0.0f;
}

void AGO3_SwirlingBubbles::DesInit(void)
{
    m_hHandle = 0;
    m_Finished = 1;
}

void AGO3_SwirlingBubbles::Init(MTH3D_tdstVector_* pPosition, MTH3D_tdstVector_* pDirection, GLI_tdstMaterial_* pMat1, float fParameter)
{
    m_bAlive = 1;
    if (m_bGenerationInProgress)
    {
        m_stLastPos.xX = m_Position.Vector[0];
        m_stLastPos.xY = m_Position.Vector[1];
        m_stLastPos.xZ = m_Position.Vector[2];
    }
    m_Finished = 0;
    m_Position = *pPosition;
    m_pMat1 = pMat1;
    m_fCreationTime = g_ffFrameTime;
    m_stDirection.xX = pDirection->xX;
    m_stDirection.xY = pDirection->xY;
    m_stDirection.xZ = pDirection->xZ;
}

void AGO3_SwirlingBubbles::Process(void)
{
    float fDelay;
    float fBackwardMultiplier;
    unsigned int ulNbBubbles;
    unsigned int ulBubble2;
    MTH3D_tdstVector_ stV1;
    MTH3D_tdstVector_ stStep;
    MTH3D_tdstVector_ stV2;
    MTH3D_tdstVector_ stOffset;
    MTH3D_tdstVector_ stOppositeOffset;
    float fSin;
    float fCos;
    float fNorm1;
    unsigned int ulNbNewBubbles;
    float fInvNbRaws;
    float fAngle;
    unsigned int ulNbRaws;
    AGO3_SB_SpriteData* pSpriteData;
    MTH3D_tdstVector_ stPosition;
    unsigned int ulBubble;

    if (m_bAlive)
    {
        fAngle = 25.132742f * g_fTimeDifference;
        MTH3D_M_vNullVector(&stStep);
        if (m_bGenerationInProgress)
        {
            ulNbRaws = 2 * (int)(0.5f + g_fTimeDifference / g_stEngineStructure.stEngineTimer.xFrameLength);
            fInvNbRaws = 1.0f / (float)ulNbRaws;
            fAngle *= fInvNbRaws;
            stStep.xX = fInvNbRaws * (m_Position.Vector[0] - m_stLastPos.xX);
            stStep.xY = fInvNbRaws * (m_Position.Vector[1] - m_stLastPos.xY);
            stStep.xZ = fInvNbRaws * (m_Position.Vector[2] - m_stLastPos.xZ);
            stPosition.xX = m_stLastPos.xX + stStep.xX;
            stPosition.xY = m_stLastPos.xY + stStep.xY;
            stPosition.xZ = m_stLastPos.xZ + stStep.xZ;
        }
        else
        {
            ulNbRaws = 1;
            MTH3D_M_vCopyVector(&stPosition, (MTH3D_tdstVector_*)&m_Position);
        }
        ulNbNewBubbles = ulNbRaws * 4;
        if (m_ulNbBubbles + ulNbNewBubbles >= 0x200)
        {
            m_ulFirstSet = (m_ulFirstSet + ulNbNewBubbles) & 0x1ff;
            m_ulNbBubbles -= ulNbNewBubbles;
        }
        while (ulNbRaws--)
        {
            m_fAngle += fAngle;
            m_fAngle -= m_fAngle >= 6.2831855f ? 6.2831855f : 0.0f;
            stV1.xX = -m_stDirection.xY;
            stV1.xY = m_stDirection.xX;
            stV1.xZ = 0.0f;
            fNorm1 = 1.0f / MTH_M_xSqrt(stV1.xZ + (stV1.xX * stV1.xX + stV1.xY * stV1.xY));
            stV1.xX *= fNorm1;
            stV1.xY *= fNorm1;
            stV1.xZ *= fNorm1;
            stV2.xX = m_stDirection.xY * stV1.xZ - m_stDirection.xZ * stV1.xY;
            stV2.xY = m_stDirection.xZ * stV1.xX - m_stDirection.xX * stV1.xZ;
            stV2.xZ = m_stDirection.xX * stV1.xY - m_stDirection.xY * stV1.xX;
            fSin = AGO3_xFastSin(m_fAngle);
            fCos = AGO3_xFastCos(m_fAngle);
            stOffset.xX = 0.9f * (fCos * stV2.xX + fSin * stV1.xX);
            stOffset.xY = 0.9f * (fCos * stV2.xY + fSin * stV1.xY);
            stOffset.xZ = 0.9f * (fCos * stV2.xZ + fSin * stV1.xZ);
            stOppositeOffset.xX = -stOffset.xX;
            stOppositeOffset.xY = -stOffset.xY;
            stOppositeOffset.xZ = -stOffset.xZ;
            for (ulBubble = 0; ulBubble < 1; ulBubble++)
            {
                pSpriteData = &m_stSprite[m_ulFirstFree];
                pSpriteData->stPosition.xX = stPosition.xX + stOffset.xX;
                pSpriteData->stPosition.xY = stPosition.xY + stOffset.xY;
                pSpriteData->stPosition.xZ = stPosition.xZ + stOffset.xZ;
                pSpriteData->stDirection.xX = -m_stDirection.xX;
                pSpriteData->stDirection.xY = -m_stDirection.xY;
                pSpriteData->stDirection.xZ = -m_stDirection.xZ;
                pSpriteData->fSize = 0.04f * FLOAT_RANGED_RANDOM(0.5f, 2.0f);
                pSpriteData->fDelay = 1.0f;
                pSpriteData->fTimeBeforeDeath = 10.0f;
                m_ulFirstFree = (m_ulFirstFree + 1) & 0x1ff;
                m_ulNbBubbles++;
            }
            for (ulBubble = 0; ulBubble < 1; ulBubble++)
            {
                pSpriteData = &m_stSprite[m_ulFirstFree];
                pSpriteData->stPosition.xX = stPosition.xX + stOppositeOffset.xX;
                pSpriteData->stPosition.xY = stPosition.xY + stOppositeOffset.xY;
                pSpriteData->stPosition.xZ = stPosition.xZ + stOppositeOffset.xZ;
                pSpriteData->stDirection.xX = -m_stDirection.xX;
                pSpriteData->stDirection.xY = -m_stDirection.xY;
                pSpriteData->stDirection.xZ = -m_stDirection.xZ;
                pSpriteData->fSize = 0.04f * FLOAT_RANGED_RANDOM(0.5f, 2.0f);
                pSpriteData->fDelay = 1.0f;
                pSpriteData->fTimeBeforeDeath = 10.0f;
                m_ulFirstFree = (m_ulFirstFree + 1) & 0x1ff;
                m_ulNbBubbles++;
            }
            if (m_bGenerationInProgress & ulNbRaws)
            {
                stPosition.xX += stStep.xX;
                stPosition.xY += stStep.xY;
                stPosition.xZ += stStep.xZ;
            }
        }
    }
    m_bGenerationInProgress = m_bAlive;
    ulNbBubbles = m_ulNbBubbles;
    if (ulNbBubbles == 0)
    {
        m_Finished = 1;
    }
    else
    {
        ulBubble = m_ulFirstSet;
        pSpriteData = &m_stSprite[ulBubble];
        for (ulBubble2 = 0; ulBubble2 < ulNbBubbles; ulBubble2++)
        {
            pSpriteData->fTimeBeforeDeath -= g_fTimeDifference;
            if (pSpriteData->fTimeBeforeDeath <= 0.0)
            {
                m_ulFirstSet = (m_ulFirstSet + 1) & 0x200;
                m_ulNbBubbles--;
                ulBubble = (ulBubble + 1) & 0x1ff;
                pSpriteData = &m_stSprite[ulBubble];
            }
            else
            {
                pSpriteData->fDelay -= g_fTimeDifference;
                fDelay = pSpriteData->fDelay;
                if (fDelay < 0.0f)
                    fDelay = 0.0f;
                fBackwardMultiplier = fDelay * g_fTimeDifference;
                pSpriteData->stPosition.xX += FLOAT_RANGED_RANDOM(-0.02f, 0.02f) + pSpriteData->stDirection.xX * fBackwardMultiplier;
                pSpriteData->stPosition.xY += FLOAT_RANGED_RANDOM(-0.02f, 0.02f) + pSpriteData->stDirection.xY * fBackwardMultiplier;
                pSpriteData->stPosition.xZ += (1.0f - fDelay) * g_fTimeDifference + pSpriteData->stDirection.xZ * fBackwardMultiplier + 0.1f * pSpriteData->fSize;
                ulBubble = (ulBubble + 1) & 0x1ff;
                pSpriteData = &m_stSprite[ulBubble];
            }
        }
    }
    m_bAlive = 0;
}

void AGO3_SwirlingBubbles::Display(GLD_tdstViewportAttributes_* hVp)
{
    unsigned int ulBubble;
    unsigned int ulBubble2;
    AGO3_SB_SpriteData* pSpriteData;

    ulBubble = 0;
    pSpriteData = &m_stSprite[m_ulFirstSet];
    ulBubble2 = m_ulFirstSet;
    while (ulBubble < m_ulNbBubbles)
    {
        GLI_vDrawWorldSpriteOpt((MTH3D_tdstVector_*)&pSpriteData->stPosition, m_pMat1, pSpriteData->fSize, pSpriteData->fSize, hVp, 1);
        ulBubble2 = (ulBubble2 + 1) & 511;
        ulBubble++;
        pSpriteData = &m_stSprite[ulBubble2];
    }
}

AGO3_SphericalRadiance::AGO3_SphericalRadiance(void)
{
    float fAcceleration;

    m_ulNumRays = 25;
    m_fInnerRadius = 1.0f;
    m_fOuterRadius = 3.0f;
    if (AGO_bPrevAGOWasExtraParam)
    {
        m_fDuration = AGO_gExtraFloatParameter;
        m_bHalfSphere = (AGO_gExtraParameter1[0] != 0.0f) ? 1 : 0;
        m_a_stScroll[1].fFirstOffset = AGO_gExtraParameter2[0];
        m_a_stScroll[1].fFinalOffset = AGO_gExtraParameter2[1];
        m_a_stScroll[1].fAcceleration = AGO_gExtraParameter2[2];
    }
    else
    {
        m_fDuration = 1.0f;
        m_bHalfSphere = 0;
        m_a_stScroll[1].fFirstOffset = 0.0f;
        m_a_stScroll[1].fFinalOffset = 0.0f;
        m_a_stScroll[1].fAcceleration = 1.0f;
    }
    m_fInverseOfDuration = 1.0f / m_fDuration;
    fAcceleration = m_a_stScroll[1].fAcceleration;
    if (fAcceleration == 0.0f)
        m_a_stScroll[1].ulAcceleratorType = 0;
    else if (fAcceleration == 0.5f)
        m_a_stScroll[1].ulAcceleratorType = 1;
    else if (fAcceleration == 1.0f)
        m_a_stScroll[1].ulAcceleratorType = 2;
    else
    {
        m_a_stScroll[1].ulAcceleratorType = 3;
        m_a_stScroll[1].fAcceleration = fAcceleration - 1.0f;
    }
    m_fCurrentTime = 0.0f;
    m_Finished = 0;
}

void AGO3_SphericalRadiance::Init(MTH3D_tdstVector_* pPosition, MTH3D_tdstVector_* pDirection, GLI_tdstMaterial_* pMat1, float fParameter)
{
    m_Position = *pPosition;
    m_pMat1 = pMat1;
    if (pDirection->xX >= 0.0f)
    {
        m_ulNumRays = (unsigned int)pDirection->xX;
        if (m_ulNumRays > 25)
            m_ulNumRays = 25;
    }
    if (pDirection->xY >= 0.0f)
        m_fInnerRadius = pDirection->xY;
    if (pDirection->xZ >= 0.0f)
        m_fOuterRadius = pDirection->xZ;
}

void AGO3_SphericalRadiance::Process(void)
{
    unsigned int ulIterator;
    unsigned int ulUV;
    float fInternalDistance;
    AGO3_SR_SpriteData* pstSprite;
    float fi;
    float basey;
    float basex;
    float fTime;
    float time;
    float ss2;
    float cc2;
    float ss1;
    float cc1;
    float s4;
    float c4;
    float s3;
    float c3;
    float s2;
    float c2;
    float s1;
    float c1;
    float anglez3;
    float anglex3;
    float anglez2;
    float anglex2;
    float anglez;
    float anglex;
    unsigned int i;
    MTH3D_tdstVector_ stV1;
    MTH3D_tdstVector_ stV2;
    MTH3D_tdstVector_ stV3;

    if (m_Finished != 1)
    {
        m_fDuration -= g_fTimeDifference;
        if (m_fCurrentTime == 0.0f)
        {
            m_fFinalValue[1] = m_a_stScroll[1].fFirstOffset;
            m_fCurrentTime += g_fTimeDifference;
        }
        else
        {
            m_fCurrentTime += g_fTimeDifference;
            if (m_fDuration <= 0.0f)
                m_Finished = 1;
            fTime = m_fCurrentTime * m_fInverseOfDuration;
            for (ulUV = 1; ulUV < 2; ulUV++)
            {
                switch (m_a_stScroll[ulUV].ulAcceleratorType)
                {
                case 0:
                    m_fFinalValue[ulUV] = 0.0f;
                    break;
                case 1:
                    m_fFinalValue[ulUV] = MTH_M_xSqrt(fTime);
                    break;
                case 2:
                    m_fFinalValue[ulUV] = fTime;
                    break;
                case 3:
                    m_fFinalValue[ulUV] = fTime;
                    for (ulIterator = 0; ulIterator < (unsigned int)m_a_stScroll[ulUV].fAcceleration; ulIterator++)
                        m_fFinalValue[ulUV] *= fTime;
                    break;
                }
                m_fFinalValue[ulUV] = m_a_stScroll[ulUV].fFirstOffset + m_fFinalValue[ulUV] * (m_a_stScroll[ulUV].fFinalOffset - m_a_stScroll[ulUV].fFirstOffset);
            }
        }
        if (m_fDuration <= 0.0f)
        {
            m_Finished = 1;
        }
        else
        {
            time = 0.1f * g_ffFrameTime;
            fi = 0.0f;
            pstSprite = m_a_stSprite;
            for (i = 0; i < m_ulNumRays; i++)
            {
                anglex = 0.9f * time + 0.1354f * fi;
                anglez = 0.81112f * time + 0.2321f * fi;
                basex = AGO3_xFastSin((time + fi));
                basey = AGO3_xFastCos((time + fi));
                anglex2 = anglex + 0.035f * basex;
                anglez2 = anglez + 0.035f * basey;
                anglex3 = 0.5f * (anglex + anglex2);
                anglez3 = 0.5f * (anglez + anglez2);
                anglex -= (float)(unsigned int)(int)anglex;
                anglez -= (float)(unsigned int)(int)anglez;
                anglex2 -= (float)(unsigned int)(int)anglex2;
                anglez2 -= (float)(unsigned int)(int)anglez2;
                anglex3 -= (float)(unsigned int)(int)anglex3;
                anglez3 -= (float)(unsigned int)(int)anglez3;
                anglex *= 6.283f;
                anglez *= 6.283f;
                anglex2 *= 6.283f;
                anglez2 *= 6.283f;
                anglex3 *= 6.283f;
                anglez3 *= 6.283f;
                s1 = AGO3_xFastSin(anglex);
                c1 = AGO3_xFastCos(anglex);
                s2 = AGO3_xFastSin(anglez);
                c2 = AGO3_xFastCos(anglez);
                s3 = AGO3_xFastSin(anglex2);
                c3 = AGO3_xFastCos(anglex2);
                s4 = AGO3_xFastSin(anglez2);
                c4 = AGO3_xFastCos(anglez2);
                ss1 = AGO3_xFastSin(anglex3);
                cc1 = AGO3_xFastCos(anglex3);
                ss2 = AGO3_xFastSin(anglez3);
                cc2 = AGO3_xFastCos(anglez3);
                stV1.xX = 0.57735026f * (c1 + s1 * s2 + s1 * c2);
                stV1.xY = 0.57735026f * (s1 + -c1 * s2 - c1 * c2);
                stV1.xZ = 0.57735026f * (-c2 + s2);
                stV2.xX = 0.57735026f * (c3 + s3 * s4 + s3 * c4);
                stV2.xY = 0.57735026f * (s3 + -c3 * s4 - c3 * c4);
                stV2.xZ = 0.57735026f * (-c4 + s4);
                stV3.xX = 0.57735026f * (cc1 + ss1 * ss2 + ss1 * cc2);
                stV3.xY = 0.57735026f * (ss1 + -cc1 * ss2 - cc1 * cc2);
                stV3.xZ = 0.57735026f * (-cc2 + ss2);
                if (m_bHalfSphere)
                {
                    stV1.xZ = (float)fabs(stV1.xZ);
                    stV2.xZ = (float)fabs(stV2.xZ);
                    stV3.xZ = (float)fabs(stV3.xZ);
                }
                pstSprite->P3.xX = m_Position.Vector[0] + stV1.xX * m_fOuterRadius;
                pstSprite->P3.xY = m_Position.Vector[1] + stV1.xY * m_fOuterRadius;
                pstSprite->P3.xZ = m_Position.Vector[2] + stV1.xZ * m_fOuterRadius;
                pstSprite->P4.xX = m_Position.Vector[0] + stV2.xX * m_fOuterRadius;
                pstSprite->P4.xY = m_Position.Vector[1] + stV2.xY * m_fOuterRadius;
                pstSprite->P4.xZ = m_Position.Vector[2] + stV2.xZ * m_fOuterRadius;
                fInternalDistance = m_fOuterRadius - m_fInnerRadius;
                stV3.xX *= fInternalDistance;
                stV3.xY *= fInternalDistance;
                stV3.xZ *= fInternalDistance;
                pstSprite->P5.xX = pstSprite->P3.xX - stV3.xX;
                pstSprite->P5.xY = pstSprite->P3.xY - stV3.xY;
                pstSprite->P5.xZ = pstSprite->P3.xZ - stV3.xZ;
                pstSprite->P6.xX = pstSprite->P4.xX - stV3.xX;
                pstSprite->P6.xY = pstSprite->P4.xY - stV3.xY;
                pstSprite->P6.xZ = pstSprite->P4.xZ - stV3.xZ;
                fi += 1.0f;
                pstSprite++;
            }
        }
    }
}

void AGO3_SphericalRadiance::Display(GLD_tdstViewportAttributes_* hVp)
{
    AGO3_SR_SpriteData* pstSprite;
    unsigned int i;

    pstSprite = m_a_stSprite;
    for (i = 0; i < m_ulNumRays; i++)
    {
        GLI_vSetGlobalAlpha(255.0f);
        GLI_vDrawWorldQuadWithUVsAndFade(hVp, &pstSprite->P5, &pstSprite->P6, &pstSprite->P4, &pstSprite->P3, m_fFinalValue[0], m_fFinalValue[1], 1.0f + m_fFinalValue[0], 1.0f + m_fFinalValue[1], m_pMat1, 1.0f, 0.1f);
        pstSprite++;
    }
}

AGO3_LightExplosion::AGO3_LightExplosion(void)
{
    m_fDuration = 0.0f;
    m_ulCloudID = 0;
}

void AGO3_LightExplosion::Init(MTH3D_tdstVector_* p_stPosition, MTH3D_tdstVector_* p_stDirection, GLI_tdstMaterial_* pMat1, float fSize)
{
    float fNorm;
    float fSpriteAngle;
    float c2;
    float s1;
    float c1;
    float s2;
    float fi;
    float fAnglex;
    float fAnglez;
    AGO3_LE_SpriteData* pSpriteData;
    unsigned int i;

    m_Finished = 0;
    m_Position = *p_stPosition;
    m_pMat1 = pMat1;
    m_fCreationTime = g_ffFrameTime;
    if (AGO_bPrevAGOWasExtraParam)
        m_pLightMat = (int)AGO_gExtraMaterial;
    MTH3D_M_vCopyVector(&m_stDirection, p_stDirection);
    m_fSize = fSize;
    m_bInit = 1;
    pSpriteData = m_a_stCloud;
    fi = g_ffFrameTime - (float)(unsigned int)g_ffFrameTime;
    fi = 8.647f + 0.1f * fi;
    fSpriteAngle = 0.0f;
    for (i = 0; i < 12; i++)
    {
        fAnglex = 0.1354f * fi;
        fAnglez = 0.2321f * fi;
        fAnglex -= (float)(unsigned int)(int)fAnglex;
        fAnglez -= (float)(unsigned int)(int)fAnglez;
        fAnglex *= 6.2831855f;
        fAnglez *= 6.2831855f;
        s1 = AGO3_xFastSin(fAnglex);
        c1 = AGO3_xFastCos(fAnglex);
        s2 = AGO3_xFastSin(fAnglez);
        c2 = AGO3_xFastCos(fAnglez);
        pSpriteData->stDirection.xX = c1 + s1 * s2 + s1 * c2;
        pSpriteData->stDirection.xY = s1 + -c1 * s2 - c1 * c2;
        pSpriteData->stDirection.xZ = -c2 + s2;
        fNorm = pSpriteData->stDirection.xX * pSpriteData->stDirection.xX + pSpriteData->stDirection.xY * pSpriteData->stDirection.xY + pSpriteData->stDirection.xZ * pSpriteData->stDirection.xZ;
        if (fNorm != 0.0f)
        {
            fNorm = 1.0f / MTH_M_xSqrt(fNorm);
            pSpriteData->stDirection.xX *= fNorm;
            pSpriteData->stDirection.xY *= fNorm;
            pSpriteData->stDirection.xZ *= fNorm;
            pSpriteData->stDirection.xX += p_stDirection->xX;
            pSpriteData->stDirection.xY += p_stDirection->xY;
            pSpriteData->stDirection.xZ += p_stDirection->xZ;
        }
        pSpriteData->fSize = m_fSize;
        pSpriteData->fTransparency = 255.0f;
        pSpriteData->fAngle = fSpriteAngle;
        MTH3D_M_vCopyVector(&pSpriteData->stPosition, p_stPosition);
        fi += 1.0f;
        fSpriteAngle += 0.13f * 6.2831855f;
        pSpriteData++;
    }
    pSpriteData = m_a_stParticle;
    fi = (float)rand() / RAND_MAX;
    for (i = 0; i < 20; i++)
    {
        fAnglex = 0.1354f * fi;
        fAnglez = 0.2321f * fi;
        fAnglex -= (float)(unsigned int)(int)fAnglex;
        fAnglez -= (float)(unsigned int)(int)fAnglez;
        fAnglex *= 6.2831855f;
        fAnglez *= 6.2831855f;
        s1 = AGO3_xFastSin(fAnglex);
        c1 = AGO3_xFastCos(fAnglex);
        s2 = AGO3_xFastSin(fAnglez);
        c2 = AGO3_xFastCos(fAnglez);
        pSpriteData->stDirection.xX = c1 + s1 * s2 + s1 * c2;
        pSpriteData->stDirection.xY = s1 + -c1 * s2 - c1 * c2;
        pSpriteData->stDirection.xZ = -c2 + s2;
        fNorm = pSpriteData->stDirection.xX * pSpriteData->stDirection.xX + pSpriteData->stDirection.xY * pSpriteData->stDirection.xY + pSpriteData->stDirection.xZ * pSpriteData->stDirection.xZ;
        if (fNorm != 0.0f)
        {
            fNorm = 2.0f * (1.0f / MTH_M_xSqrt(fNorm));
            pSpriteData->stDirection.xX *= fNorm;
            pSpriteData->stDirection.xY *= fNorm;
            pSpriteData->stDirection.xZ *= fNorm;
            pSpriteData->stDirection.xX += p_stDirection->xX;
            pSpriteData->stDirection.xY += p_stDirection->xY;
            pSpriteData->stDirection.xZ += p_stDirection->xZ;
        }
        pSpriteData->fSize = 0.25f * m_fSize;
        pSpriteData->fTransparency = 0.0f;
        pSpriteData->fAngle = 0.0f;
        MTH3D_M_vCopyVector(&pSpriteData->stPosition, p_stPosition);
        m_a_ulParticleID[i] = i & 3;
        fi += 1.0f;
        pSpriteData++;
    }
}

inline float AGO3_LE_xInterpolate(float* p_fTable, float fValue)
{
    unsigned int ulIndex;
    float fFrac;

    fValue = fValue < 0.0f ? 0.0f : (fValue > 9.0f ? 9.0f : fValue);
    ulIndex = (unsigned int)fValue;
    fFrac = fValue - (float)ulIndex;
    return p_fTable[ulIndex] + fFrac * (p_fTable[ulIndex < 9 ? ulIndex + 1 : 9] - p_fTable[ulIndex]);
}

void AGO3_LightExplosion::Process(void)
{
    float fParticlePercentage;
    float fAttraction;
    float fDirectionSpeed;
    float fMultiplier;
    float fValue;
    float fPercentage;
    float fTransparency;
    AGO3_LE_SpriteData* pSpriteData;
    unsigned int i;

    if (m_bInit)
    {
        m_fDuration = 0.0f;
        m_bInit = 0;
    }
    else
        m_fDuration += g_fTimeDifference;

    if (m_fDuration >= 1.0f)
    {
        m_Finished = 1;
        return;
    }

    fPercentage = m_fDuration / 0.75f;
    if (m_fDuration >= 0.55f)
        fTransparency = (0.75f - m_fDuration) * (255.0f / (0.75f - 0.55f));
    else
        fTransparency = 255.0f;

    pSpriteData = m_a_stCloud;
    fMultiplier = m_fSize * AGO3_LE_xInterpolate(m_a_fCloudExpansionTrajectory1, 10.0f * (m_fDuration / 0.75f));
    fDirectionSpeed = 0.25f;
    for (i = 0; i < 12; i += 2, pSpriteData += 2)
    {
        pSpriteData->stPosition.xX = m_Position.Vector[0] + pSpriteData->stDirection.xX * fMultiplier;
        pSpriteData->stPosition.xY = m_Position.Vector[1] + pSpriteData->stDirection.xY * fMultiplier;
        pSpriteData->stPosition.xZ = m_Position.Vector[2] + pSpriteData->stDirection.xZ * fMultiplier;
        pSpriteData->fTransparency = fTransparency;
        pSpriteData->fSize = (1.0f + 0.2f * fPercentage) * m_fSize;
        pSpriteData->fAngle += g_fTimeDifference * fDirectionSpeed;
        fDirectionSpeed *= -1.0f;
    }

    pSpriteData = &m_a_stCloud[1];
    fMultiplier = m_fSize * AGO3_LE_xInterpolate(m_a_fCloudExpansionTrajectory2, 10.0f * (m_fDuration / 0.75f));
    for (i = 1; i < 12; i += 2, pSpriteData += 2)
    {
        pSpriteData->stPosition.xX = m_Position.Vector[0] + pSpriteData->stDirection.xX * fMultiplier;
        pSpriteData->stPosition.xY = m_Position.Vector[1] + pSpriteData->stDirection.xY * fMultiplier;
        pSpriteData->stPosition.xZ = m_Position.Vector[2] + pSpriteData->stDirection.xZ * fMultiplier;
        pSpriteData->fTransparency = fTransparency;
        pSpriteData->fSize = 0.5f * ((1.0f + 0.2f * fPercentage) * m_fSize);
        pSpriteData->fAngle += g_fTimeDifference * fDirectionSpeed;
        fDirectionSpeed *= -1.0f;
    }

    if (m_fDuration < 0.15f)
        fTransparency = 0.0f;
    else if (m_fDuration >= 0.65f)
        fTransparency = (1.0f - m_fDuration) * (255.0f / (1.0f - 0.65f));
    else
        fTransparency = 255.0f;

    fParticlePercentage = m_fDuration;
    if (fParticlePercentage > 1.0f)
        fParticlePercentage = 1.0f;
    fParticlePercentage = 1.0f - fParticlePercentage;
    fAttraction = g_fTimeDifference * m_fSize * fParticlePercentage * 2.5f;
    fValue = (1.0f - fParticlePercentage) * g_fTimeDifference * (0.25f * 2.0f * 2.5f);
    pSpriteData = m_a_stParticle;
    for (i = 0; i < 20; i++)
    {
        pSpriteData->stPosition.xX += pSpriteData->stDirection.xX * fAttraction;
        pSpriteData->stPosition.xY += pSpriteData->stDirection.xY * fAttraction;
        pSpriteData->stPosition.xZ += pSpriteData->stDirection.xZ * fAttraction - fValue + 0.5f * (m_stDirection.xZ * fAttraction);
        pSpriteData->fTransparency = fTransparency;
        pSpriteData++;
    }

    m_ulCloudID = (unsigned int)(12.0f * fPercentage);
    m_ulCloudID = m_ulCloudID > 11 ? 11 : m_ulCloudID;
}

void AGO3_LightExplosion::Display(GLD_tdstViewportAttributes_* hVp)
{
    float* pfUV;
    AGO3_LE_SpriteData* pSpriteData;
    unsigned int i;
    pfUV = m_a_fAnimatedCloud[m_ulCloudID];
    pSpriteData = m_a_stCloud;
    for (i = 0; i < 12; i++)
    {
        if (pSpriteData->fTransparency != 0.0f)
        {
            GLI_vSetGlobalAlpha(pSpriteData->fTransparency);
            GLI_vDrawWorldSpriteWithUVsOrientedOpt(&pSpriteData->stPosition, m_pMat1, pSpriteData->fSize, pSpriteData->fSize, pfUV[0], pfUV[1], pfUV[2], pfUV[3], hVp, 1, pSpriteData->fAngle);
        }
        pSpriteData++;
    }
    pSpriteData = m_a_stParticle;
    for (i = 0; i < 20; i++)
    {
        if (pSpriteData->fTransparency != 0.0f)
        {
            pfUV = m_a_fParticleID[m_a_ulParticleID[i]];
            GLI_vSetGlobalAlpha(pSpriteData->fTransparency);
            GLI_vDrawWorldSpriteWithUVsOpt(&pSpriteData->stPosition, m_pMat1, pSpriteData->fSize, pSpriteData->fSize, pfUV[0], pfUV[1], pfUV[2], pfUV[3], hVp, 1);
        }
        pSpriteData++;
    }
}

void AGO3_ScoreDisplay::Init(MTH3D_tdstVector_* pPosition, MTH3D_tdstVector_* pDirection, GLI_tdstMaterial_* pMat1, float fScore)
{
    unsigned int dwScoreID;
    int dwScore;

    dwScore = (unsigned int)fScore;
    m_Finished = 0;
    m_Position = *pPosition;
    m_pMat1 = pMat1;
    m_fCreationTime = g_ffFrameTime;
    m_fMainSize = pDirection->xX;
    m_fDisplayDuration = pDirection->xY;
    m_fFadeDuration = pDirection->xZ;
    m_fCurrentTime = 0;
    m_fCurrentFadeTime = 0;
    m_fTransparency = 255.0f;
    m_dwScoreID = 0;
    for (dwScoreID = 0; dwScoreID < 12; dwScoreID++)
    {
        if (m_a_dwScore[dwScoreID] == dwScore)
        {
            m_dwScoreID = dwScoreID;
            break;
        }
    }
}

void AGO3_ScoreDisplay::Process(void)
{
    if (m_fCurrentTime > m_fDisplayDuration)
    {
        m_fCurrentFadeTime += g_fTimeDifference;
        m_fTransparency = 255.0f * ((m_fFadeDuration - m_fCurrentFadeTime) / m_fFadeDuration);
    }
    m_fCurrentTime += g_fTimeDifference;
}

void AGO3_ScoreDisplay::Display(GLD_tdstViewportAttributes_* hVp)
{
    if (m_fTransparency > 0.0f)
    {
        GLI_vSetGlobalAlpha(m_fTransparency);
        GLI_vDrawWorldSpriteWithUVsOpt((MTH3D_tdstVector_*)&m_Position, m_pMat1, m_fMainSize, (1.0f / 3.0f) * m_fMainSize, m_a_fUV[m_dwScoreID][0], m_a_fUV[m_dwScoreID][1], m_a_fSize[0] + m_a_fUV[m_dwScoreID][0], m_a_fSize[1] + m_a_fUV[m_dwScoreID][1], hVp, 1);
    }
    else
    {
        m_Finished = 1;
    }
}

void AGO3_DisplayDigitalScore(GLD_tdstViewportAttributes_* hVp)
{
    if (AGO3_DigitalScoreDisplay::m_a_hHandle[1])
        ((AGO3_DigitalScoreDisplay*)AGO2_MEM_GetPointerFromHandle(AGO3_DigitalScoreDisplay::m_a_hHandle[1]))->DisplayScore(hVp);
}

static const float DAT_005aa618 = 0.09375f;
const float AGO3_DigitalScoreDisplay::m_a_fDigitUV[10][2] =
{
    { 0.9140625f, 0.84375f }, { 0.9140625f, 0.75f }, { 0.9140625f, 0.65625f }, { 0.9140625f, 0.5625f }, { 0.9140625f, 0.46875f },
    { 0.9140625f, 0.375f }, { 0.9140625f, 0.28125f }, { 0.9140625f, 0.1875f }, { 0.9140625f, 0.09375f }, { 0.9140625f, 0.0f }
};
const float AGO3_DigitalScoreDisplay::m_a_fScoreContainer[12] =
{
    0.0f, 0.0f, 0.890625f, 0.3203125f,
    0.0f, 0.3359375f, 0.875f, 0.4921875f,
    0.0f, 0.515625f, 0.875f, 0.671875f
};
const float AGO3_DigitalScoreDisplay::m_a_fDigitXY[2][5][2] =
{
    { { 0.625f, 0.0703125f }, { 0.484375f, 0.0703125f }, { 0.3515625f, 0.0703125f }, { 0.2109375f, 0.0703125f }, { 0.0703125f, 0.0703125f } },
    { { 0.7109375f, 0.0234375f }, { 0.6015625f, 0.0234375f }, { 0.5f, 0.0234375f }, { 0.390625f, 0.0234375f }, { 0.0f, 0.0f } }
};
const float AGO3_DigitalScoreDisplay::m_a_fDigitSize[2] = { 0.0859375f, 0.0859375f };
const float AGO3_DigitalScoreDisplay::m_a_fDigitSizeOnContainer[4] = { 0.140625f, 0.171875f, 0.1015625f, 0.1171875f };
const unsigned int AGO3_DigitalScoreDisplay::m_a_dwNumDigits[2] = { 5, 4 };
const float AGO3_DigitalScoreDisplay::m_a_fVibrationFrequency[4] = { 0.0f, 0.06666667f, 0.06666667f, 0.06666667f };
int AGO3_DigitalScoreDisplay::m_bVisible[2] = { 1, 0 };
float AGO3_DigitalScoreDisplay::m_a_fVibrationRange[4] = { 0.0f, 0.5f, 0.7f, 1.0f };
float AGO3_DigitalScoreDisplay::m_a_fVibrationDelay[2] = { 2.0f, 4.0f };
unsigned int AGO3_DigitalScoreDisplay::m_dwComboID = 1;
float AGO3_DigitalScoreDisplay::m_fHeightDifference = 0.5f * (m_a_fDigitSize[1] - DAT_005aa618);
int AGO3_DigitalScoreDisplay::m_a_hHandle[2];
float AGO3_DigitalScoreDisplay::m_fSpinningTime[2];
float AGO3_DigitalScoreDisplay::m_fSpinningBaseTime[2];
float AGO3_DigitalScoreDisplay::m_a_fScoreToAdd[2];
float AGO3_DigitalScoreDisplay::m_a_fScoreToAddPerSec[2];
float AGO3_DigitalScoreDisplay::m_fComboTime;
unsigned int AGO3_DigitalScoreDisplay::m_dwComboStatus;
float AGO3_DigitalScoreDisplay::m_a_fComboPositionOnScreen[3][2];
float AGO3_DigitalScoreDisplay::m_a_fScoreOnScreen[4];
float AGO3_DigitalScoreDisplay::m_fPixelToScreen;
float AGO3_DigitalScoreDisplay::m_fContainerWidthPercentage;
float AGO3_DigitalScoreDisplay::m_a_fDigitScreenXY[2][5][2];
float AGO3_DigitalScoreDisplay::m_a_fDigitSizeOnScreen[4];
float AGO3_DigitalScoreDisplay::m_a_fGlowingPos[4];
float AGO3_DigitalScoreDisplay::m_a_fGlowing[4] = { 0.0f, 0.71875f, 0.890625f, 0.9921875f };
float AGO3_DigitalScoreDisplay::m_a_fDigitValue[2][5];
int AGO3_DigitalScoreDisplay::m_a_dwDigit[2][5];
float AGO3_DigitalScoreDisplay::m_a_fVibrationDisplacement[2];
int AGO3_DigitalScoreDisplay::m_bPaused;
float AGO3_DigitalScoreDisplay::m_fComboSpeed;
float AGO3_DigitalScoreDisplay::m_fInvComboSpeed;
float AGO3_DigitalScoreDisplay::m_fComboBlinkTime;
float AGO3_DigitalScoreDisplay::m_fVibrationTime;
float AGO3_DigitalScoreDisplay::m_fGlowingTime;
float AGO3_DigitalScoreDisplay::m_a_fDigitNumTurns[2][5];

AGO3_DigitalScoreDisplay::AGO3_DigitalScoreDisplay(void)
{
    if (m_fContainerWidthPercentage == 0.0f)
        SetSizes(16.25f);
    m_bFirstTime = 1;
    m_fComboSpeed = 0.0f;
    m_fInvComboSpeed = 1.0f;
    m_dwScore = 0;
    m_fScore = 0;
    m_dwCarryScoreDown = 0;
    m_dwCarryScoreUp = 0;
    m_bPaused = 0;
    m_fImpulse = 0;
}

void AGO3_DigitalScoreDisplay::SetSizes(float fContainerWidthPercentage)
{
    unsigned int dwScoreID;
    float m_fYPixelToScreen;
    float fRatio;
    unsigned int dwDigit;
    float fDeviceWidth;
    float fDeviceHeight;
    GLD_tdstDeviceAttributes_ stDeviceAttr;
    GLD_bGetDeviceAttributes(g_stEngineStructure.hGLDDevice, &stDeviceAttr);
    fDeviceWidth = (float)stDeviceAttr.dwWidth;
    fDeviceHeight = (float)stDeviceAttr.dwHeight;
    if (fDeviceHeight != 0.0f)
        fRatio = fDeviceWidth / fDeviceHeight;
    else
        fRatio = 1.0f;
    m_fContainerWidthPercentage = fContainerWidthPercentage;
    m_a_fScoreOnScreen[0] = fContainerWidthPercentage;
    m_fPixelToScreen = m_a_fScoreOnScreen[0] / (m_a_fScoreContainer[2] - m_a_fScoreContainer[0]);
    m_fYPixelToScreen = m_fPixelToScreen * fRatio;
    m_a_fScoreOnScreen[1] = m_fYPixelToScreen * (m_a_fScoreContainer[3] - m_a_fScoreContainer[1]);
    m_a_fScoreOnScreen[2] = m_fPixelToScreen * (m_a_fScoreContainer[6] - m_a_fScoreContainer[4]);
    m_a_fScoreOnScreen[3] = m_fYPixelToScreen * (m_a_fScoreContainer[7] - m_a_fScoreContainer[5]);
    m_a_fComboPositionOnScreen[0][0] = m_a_fScoreContainer[4] * m_fPixelToScreen;
    m_a_fComboPositionOnScreen[0][1] = (m_a_fScoreContainer[5] - 0.21875f) * m_fYPixelToScreen;
    m_a_fComboPositionOnScreen[1][0] = m_a_fComboPositionOnScreen[0][0];
    m_a_fComboPositionOnScreen[1][1] = (m_a_fScoreContainer[5] - 0.0625f) * m_fYPixelToScreen;
    m_a_fComboPositionOnScreen[2][0] = m_a_fComboPositionOnScreen[0][0];
    m_a_fComboPositionOnScreen[2][1] = m_a_fComboPositionOnScreen[0][1];
    for (dwScoreID = 0; dwScoreID < 2; dwScoreID++)
    {
        for (dwDigit = 0; dwDigit < 5; dwDigit++)
        {
            m_a_fDigitScreenXY[dwScoreID][dwDigit][0] = m_fPixelToScreen * m_a_fDigitXY[dwScoreID][dwDigit][0];
            m_a_fDigitScreenXY[dwScoreID][dwDigit][1] = m_fYPixelToScreen * m_a_fDigitXY[dwScoreID][dwDigit][1];
        }
    }
    m_a_fDigitSizeOnScreen[0] = m_a_fDigitSizeOnContainer[0] * m_fPixelToScreen;
    m_a_fDigitSizeOnScreen[1] = m_a_fDigitSizeOnContainer[1] * m_fYPixelToScreen;
    m_a_fDigitSizeOnScreen[2] = m_a_fDigitSizeOnContainer[2] * m_fPixelToScreen;
    m_a_fDigitSizeOnScreen[3] = m_a_fDigitSizeOnContainer[3] * m_fYPixelToScreen;
}

void AGO3_DigitalScoreDisplay::DesInit(void)
{
    m_a_hHandle[m_hHandleID] = 0;
    m_bVisible[0] = 1;
    m_bVisible[1] = 0;
    m_fComboTime = 0;
    m_dwComboStatus = 0;
    m_a_fComboPositionOnScreen[2][1] = m_a_fComboPositionOnScreen[0][1];
    m_fSpinningTime[m_hHandleID] = 0;
    m_fSpinningBaseTime[m_hHandleID] = 0;
    m_a_fScoreToAdd[m_hHandleID] = 0;
    m_a_fScoreToAddPerSec[m_hHandleID] = 0;
}

static const float DAT_005aa6d0 = 1.0f;
static const float DAT_005aa6d4 = 0.1f;

void AGO3_DigitalScoreDisplay::FUN_004ae000(void)
{
    unsigned int i;

    m_dwScore = 0;
    for (i = 0; i < 5; i++)
    {
        m_a_dwDigit[m_hHandleID][i] = 0;
        m_a_fDigitValue[m_hHandleID][i] = 0;
        m_a_fDigitNumTurns[m_hHandleID][i] = 0;
    }
}

void AGO3_DigitalScoreDisplay::FUN_004ae040(void)
{
    m_a_hHandle[m_hHandleID] = 0;
    m_bVisible[0] = 1;
    m_bVisible[1] = 0;
    m_fComboTime = 0.0f;
    m_dwComboStatus = 0;
    m_a_fComboPositionOnScreen[2][1] = m_a_fComboPositionOnScreen[0][1];
    m_fSpinningTime[m_hHandleID] = 0.0f;
    m_fSpinningBaseTime[m_hHandleID] = 0.0f;
    m_a_fScoreToAdd[m_hHandleID] = 0.0f;
    m_a_fScoreToAddPerSec[m_hHandleID] = 0.0f;
}

void AGO3_DigitalScoreDisplay::Init(MTH3D_tdstVector_* pPosition, MTH3D_tdstVector_* pDirection, GLI_tdstMaterial_* pMat1, float fScoreToAdd)
{
    unsigned int iCarry;
    unsigned int i;
    unsigned int dwAuxScore;
    unsigned int dwScoreToSub;
    unsigned int dwScoreToAdd;

    m_Finished = 0;
    m_Position = *pPosition;
    m_pMat1 = pMat1;
    m_fCreationTime = g_ffFrameTime;
    if (AGO_bPrevAGOWasExtraParam)
    {
        m_a_fVibrationRange[1] = AGO_gExtraParameter1[0];
        m_a_fVibrationRange[2] = AGO_gExtraParameter1[1];
        m_a_fVibrationRange[3] = AGO_gExtraParameter1[2];
        m_a_fVibrationDelay[0] = AGO_gExtraParameter2[0];
        m_a_fVibrationDelay[1] = AGO_gExtraParameter2[1];
    }
    if (m_bFirstTime)
    {
        FUN_004ae000();
        m_bFirstTime = 0;
        m_a_fVibrationDisplacement[m_hHandleID] = 0;
    }
    if (pPosition->xZ != 0.0f && pPosition->xZ != m_fContainerWidthPercentage)
        SetSizes(pPosition->xZ);
    if (pDirection->xY != 0.0f && m_fComboSpeed != pDirection->xY)
    {
        m_fComboSpeed = pDirection->xY;
        m_fInvComboSpeed = 1.0f / m_fComboSpeed;
    }
    if (pDirection->xX == 1.0f)
    {
        FUN_004ae000();
    }
    else if (pDirection->xX == 0.0f)
    {
        if (m_hHandleID == 1)
        {
            if (m_dwComboStatus == 3)
            {
                if (m_fComboSpeed == -1.0f)
                {
                    m_bVisible[1] = 1;
                    m_dwComboStatus = 2;
                    m_a_fComboPositionOnScreen[2][1] = m_a_fComboPositionOnScreen[1][1];
                    m_fComboSpeed = 0.0f;
                    m_fImpulse = DAT_005aa6d0;
                }
                else
                {
                    m_fComboTime = m_fComboSpeed - m_fComboTime;
                    m_dwComboStatus = 1;
                }
            }
            else if (!m_bVisible[1])
            {
                if (m_fComboSpeed == -1.0f)
                {
                    m_bVisible[1] = 1;
                    m_dwComboStatus = 2;
                    m_a_fComboPositionOnScreen[2][1] = m_a_fComboPositionOnScreen[1][1];
                    m_fComboSpeed = 0.0f;
                    m_fImpulse = DAT_005aa6d0;
                }
                else
                {
                    m_dwComboStatus = 1;
                }
            }
        }
        else
        {
            m_bVisible[m_hHandleID] = 1;
        }
    }
    else if (pDirection->xX == 2.0f)
    {
        if (m_hHandleID == 1)
        {
            if (m_dwComboStatus == 1)
            {
                if (m_fComboSpeed == -1.0f)
                {
                    m_a_fComboPositionOnScreen[2][1] = m_a_fComboPositionOnScreen[0][1];
                    m_bVisible[1] = 0;
                    m_dwComboStatus = 0;
                    m_fComboSpeed = 0.0f;
                    m_fImpulse = -DAT_005aa6d0;
                }
                else
                {
                    m_fComboTime = m_fComboSpeed - m_fComboTime;
                    m_dwComboStatus = 3;
                }
            }
            else if (m_bVisible[1] == 1)
            {
                if (m_fComboSpeed == -1.0f)
                {
                    m_a_fComboPositionOnScreen[2][1] = m_a_fComboPositionOnScreen[0][1];
                    m_bVisible[1] = 0;
                    m_dwComboStatus = 0;
                    m_fComboSpeed = 0.0f;
                    m_fImpulse = -DAT_005aa6d0;
                }
                else
                {
                    m_dwComboStatus = 3;
                }
            }
        }
        else
        {
            m_bVisible[0] = 0;
        }
    }
    else if (pDirection->xX == 3.0f)
    {
        if (m_bPaused == 1)
            m_bPaused = 0;
        else
            m_bPaused = 1;
    }
    else if (pDirection->xX == 4.0f)
    {
        m_bPaused = 0;
    }
    if (pDirection->xX == 5.0f)
    {
        for (i = 0; i < 5; i++)
            m_a_dwDigit[m_hHandleID][i] = 0;
    }
    else if (fScoreToAdd != 0.0f)
    {
        m_a_fScoreToAdd[m_hHandleID] += fScoreToAdd;
        m_fSpinningTime[m_hHandleID] += 0.5f;
        if (m_fSpinningTime[m_hHandleID] > 1.0f)
            m_fSpinningTime[m_hHandleID] = 1.0f;
        m_fSpinningBaseTime[m_hHandleID] = m_fSpinningTime[m_hHandleID];
        m_a_fScoreToAddPerSec[m_hHandleID] = m_a_fScoreToAdd[m_hHandleID] / m_fSpinningBaseTime[m_hHandleID];
    }
    if (fScoreToAdd > 0.0f)
    {
        dwScoreToAdd = (unsigned int)fScoreToAdd;
        for (i = 0; i < 5; i++)
        {
            dwAuxScore = dwScoreToAdd / 10;
            m_a_dwDigitToAdd[i] = dwScoreToAdd - dwAuxScore * 10;
            dwScoreToAdd = dwAuxScore;
        }
        iCarry = 0;
        for (i = 0; i < 5; i++)
        {
            m_a_dwDigit[m_hHandleID][i] += m_a_dwDigitToAdd[i] + iCarry;
            if (m_a_dwDigit[m_hHandleID][i] >= 10)
            {
                m_a_dwDigit[m_hHandleID][i] -= 10;
                iCarry = 1;
            }
            else
            {
                iCarry = 0;
            }
        }
    }
    else if (fScoreToAdd < 0.0f)
    {
        dwScoreToSub = (unsigned int)-fScoreToAdd;
        for (i = 0; i < 5; i++)
        {
            dwAuxScore = dwScoreToSub / 10;
            m_a_dwDigitToAdd[i] = dwScoreToSub - dwAuxScore * 10;
            dwScoreToSub = dwAuxScore;
        }
        iCarry = 0;
        for (i = 0; i < 5; i++)
        {
            m_a_dwDigit[m_hHandleID][i] -= m_a_dwDigitToAdd[i] + iCarry;
            if (m_a_dwDigit[m_hHandleID][i] < 0)
            {
                m_a_dwDigit[m_hHandleID][i] += 10;
                iCarry = 1;
            }
            else
            {
                iCarry = 0;
            }
        }
    }
    if (pDirection->xX != 5.0f)
        m_a_fDigitNumTurns[m_hHandleID][0] += fScoreToAdd;
    m_dwVibrationType = (unsigned int)pDirection->xZ;
    m_dwVibrationType = m_fSpinningTime[m_hHandleID] != 0.0f ? 1 : 0;
    m_fInvCurrentVibrationFrequency = m_dwVibrationType ? 1.0f / m_a_fVibrationFrequency[m_dwVibrationType] : 1.0f;
    m_fCurrentHalfFrequency = 0.5 * m_a_fVibrationFrequency[m_dwVibrationType];
}

void AGO3_DigitalScoreDisplay::Process(void)
{
    float fGlowingStrength;
    float fVibrationPos;
    int i;
    int bCarryWasDone;
    int bOkToCarry;
    float fCarry;
    float fScoreToAdd;
    float fPercentage;

    if (!m_bPaused)
    {
        if (m_hHandleID == 1)
        {
            if (m_dwComboStatus == 1)
            {
                m_fComboTime += g_fTimeDifference;
                if (m_fComboTime >= m_fComboSpeed)
                {
                    m_fComboTime = m_fComboSpeed;
                    m_dwComboStatus = 2;
                }
                fPercentage = m_fComboTime * m_fInvComboSpeed;
                m_a_fComboPositionOnScreen[2][1] = (1.0f - fPercentage) * m_a_fComboPositionOnScreen[0][1] + fPercentage * m_a_fComboPositionOnScreen[1][1];
            }
            else if (m_dwComboStatus == 3)
            {
                m_fComboTime += g_fTimeDifference;
                if (m_fComboTime >= m_fComboSpeed)
                {
                    m_fComboTime = m_fComboSpeed;
                    m_dwComboStatus = 0;
                    m_bVisible[1] = 0;
                }
                fPercentage = m_fComboTime * m_fInvComboSpeed;
                m_a_fComboPositionOnScreen[2][1] = (1.0f - fPercentage) * m_a_fComboPositionOnScreen[1][1] + fPercentage * m_a_fComboPositionOnScreen[0][1];
            }
            else
            {
                m_fComboTime = 0.0f;
            }
        }
        if (m_fSpinningTime[m_hHandleID] != 0.0f)
        {
            m_fSpinningTime[m_hHandleID] -= g_fTimeDifference;
            if (m_fSpinningTime[m_hHandleID] <= 0.0f)
            {
                m_fSpinningTime[m_hHandleID] = 0.0f;
                m_a_fScoreToAdd[m_hHandleID] = 0.0f;
                m_a_fScoreToAddPerSec[m_hHandleID] = 0.0f;
                for (i = 0; i < 5; i++)
                {
                    m_a_fDigitNumTurns[m_hHandleID][i] = 0.0f;
                    m_a_fDigitValue[m_hHandleID][i] = (float)(int)m_a_dwDigit[m_hHandleID][i];
                }
                m_a_fVibrationDisplacement[m_hHandleID] = 0.0f;
            }
            else
            {
                fScoreToAdd = m_a_fScoreToAddPerSec[m_hHandleID] * g_fTimeDifference;
                fCarry = 0.0f;
                m_a_fScoreToAdd[m_hHandleID] -= fScoreToAdd;
                m_fScore += fScoreToAdd;
                m_dwScore = (unsigned int)m_fScore;
                bCarryWasDone = 0;
                if (fScoreToAdd > 0.0f)
                {
                    bOkToCarry = m_dwCarryScoreUp != m_dwScore;
                    for (i = 0; i < 5; i++)
                    {
                        m_a_fDigitNumTurns[m_hHandleID][i] += fCarry;
                        if (fScoreToAdd > m_a_fDigitNumTurns[m_hHandleID][i])
                            fScoreToAdd = m_a_fDigitNumTurns[m_hHandleID][i];
                        m_a_fDigitNumTurns[m_hHandleID][i] -= fScoreToAdd;
                        m_a_fDigitValue[m_hHandleID][i] += fScoreToAdd;
                        if (m_a_fDigitValue[m_hHandleID][i] > 9.0f && bOkToCarry)
                        {
                            fCarry = (float)(unsigned int)(0.1f * (1.0f + m_a_fDigitValue[m_hHandleID][i]));
                            m_a_fDigitValue[m_hHandleID][i] -= 10.0f * fCarry;
                            bCarryWasDone = 1;
                        }
                        else
                        {
                            fCarry = 0.0f;
                        }
                    }
                    if (bCarryWasDone)
                        m_dwCarryScoreUp = m_dwScore;
                }
                else if (fScoreToAdd < 0.0f)
                {
                    bOkToCarry = m_dwCarryScoreDown != m_dwScore;
                    for (i = 0; i < 5; i++)
                    {
                        m_a_fDigitNumTurns[m_hHandleID][i] -= fCarry;
                        if (fScoreToAdd < m_a_fDigitNumTurns[m_hHandleID][i])
                            fScoreToAdd = m_a_fDigitNumTurns[m_hHandleID][i];
                        m_a_fDigitNumTurns[m_hHandleID][i] -= fScoreToAdd;
                        m_a_fDigitValue[m_hHandleID][i] += fScoreToAdd;
                        if (m_a_fDigitValue[m_hHandleID][i] < 0.0f && bOkToCarry)
                        {
                            fCarry = (float)(unsigned int)(0.1f * (10.0f - m_a_fDigitValue[m_hHandleID][i]));
                            m_a_fDigitValue[m_hHandleID][i] += 10.0f * fCarry;
                            bCarryWasDone = 1;
                        }
                        else
                        {
                            fCarry = 0.0f;
                        }
                    }
                    if (bCarryWasDone)
                        m_dwCarryScoreDown = m_dwScore;
                }
            }
            if (m_fVibrationTime > m_a_fVibrationDelay[0])
                m_dwVibrationType = 2;
            if (m_fVibrationTime > m_a_fVibrationDelay[1])
                m_dwVibrationType = 3;
            m_fVibrationTime += g_fTimeDifference;
            fVibrationPos = (m_fSpinningTime[m_hHandleID] - (float)(unsigned int)(m_fInvCurrentVibrationFrequency * m_fSpinningTime[m_hHandleID]) * m_a_fVibrationFrequency[m_dwVibrationType]) * m_fInvCurrentVibrationFrequency;
            m_a_fVibrationDisplacement[m_hHandleID] = AGO3_xFastCos(fVibrationPos) * m_a_fVibrationRange[m_dwVibrationType];
            if (m_hHandleID == 1 && m_dwVibrationType >= 3)
            {
                if (m_fComboBlinkTime >= DAT_005aa6d4)
                {
                    m_fComboBlinkTime -= DAT_005aa6d4;
                    m_dwComboID ^= 3;
                }
                m_fComboBlinkTime += g_fTimeDifference;
                m_fGlowingTime += 2.0f * g_fTimeDifference;
                fGlowingStrength = 7.0f * AGO3_xFastCos((10.0f * m_fGlowingTime));
                if (fGlowingStrength < 0.0f)
                    fGlowingStrength = -fGlowingStrength;
                m_a_fGlowingPos[0] = m_Position.Vector[0] - fGlowingStrength;
                m_a_fGlowingPos[1] = m_Position.Vector[1] - fGlowingStrength;
                m_a_fGlowingPos[2] = fGlowingStrength + (m_a_fScoreOnScreen[0] + m_Position.Vector[0]);
                m_a_fGlowingPos[3] = fGlowingStrength + (m_a_fComboPositionOnScreen[2][1] + (m_a_fScoreOnScreen[3] + m_Position.Vector[1]));
            }
        }
        else
        {
            m_dwVibrationType = 0;
            m_a_fVibrationDisplacement[m_hHandleID] = 0.0f;
            if (m_fSpinningTime[m_hHandleID ^ 1] == 0.0f)
                m_fVibrationTime = 0.0f;
            if (m_hHandleID == 1)
            {
                m_dwComboID = 1;
                m_fComboBlinkTime = 0.0f;
            }
        }
        if (m_hHandleID == 1)
        {
            m_a_fVibrationDisplacement[m_hHandleID] += m_fImpulse;
            m_fImpulse = (float)(-m_fImpulse * 0.75);
        }
    }
}

void AGO3_DigitalScoreDisplay::FUN_004aebc0(GLD_tdstViewportAttributes_* hVp)
{
    GLI_vDraw2DSpriteWithPercentAndUVs(hVp, m_a_fGlowingPos[0], m_a_fGlowingPos[1], m_a_fGlowingPos[2], m_a_fGlowingPos[3], m_a_fGlowing[0], m_a_fGlowing[2], m_a_fGlowing[1], m_a_fGlowing[3], m_pMat1);
}

void AGO3_DigitalScoreDisplay::DisplayScore(GLD_tdstViewportAttributes_* hVp)
{
    float fX;
    float fBaseY;
    float fLoopY;
    float fX2;
    float fY2;
    float fDigit;
    float fPercentage;
    float fV;
    float fCutY;
    unsigned int dwDigit;
    unsigned int i;
    int iScoreID;

    if (m_hHandleID == 1 && m_bVisible[0])
    {
        fX = m_Position.Vector[0];
        fBaseY = m_Position.Vector[1];
        GLI_vSetGlobalAlpha(255.0f);
        if (m_dwVibrationType >= 3)
            FUN_004aebc0(hVp);
        for (iScoreID = 1; iScoreID >= 0; iScoreID--)
        {
            if (iScoreID == 1)
                fLoopY = m_a_fComboPositionOnScreen[2][1] + fBaseY;
            else
                fLoopY = fBaseY;
            fLoopY += m_a_fVibrationDisplacement[iScoreID];
            if (m_fSpinningTime[iScoreID] == 0.0f)
            {
                for (i = 0; i < m_a_dwNumDigits[iScoreID]; i++)
                {
                    dwDigit = m_a_dwDigit[iScoreID][i];
                    GLI_vDraw2DSpriteWithPercentAndUVs(hVp, fX + m_a_fDigitScreenXY[iScoreID][i][0], fLoopY + m_a_fDigitScreenXY[iScoreID][i][1], fX + m_a_fDigitScreenXY[iScoreID][i][0] + m_a_fDigitSizeOnScreen[iScoreID * 2], fLoopY + m_a_fDigitSizeOnScreen[iScoreID * 2 + 1] + m_a_fDigitScreenXY[iScoreID][i][1], m_a_fDigitUV[dwDigit][0], m_a_fDigitSize[0] + m_a_fDigitUV[dwDigit][0], m_a_fDigitUV[dwDigit][1], m_a_fDigitSize[1] + m_a_fDigitUV[dwDigit][1], m_pMat1);
                }
            }
            else
            {
                for (i = 0; i < m_a_dwNumDigits[iScoreID]; i++)
                {
                    fDigit = m_a_fDigitValue[iScoreID][i];
                    if (fDigit < 0.0f)
                        fDigit += 10.0f;
                    dwDigit = (unsigned int)fDigit;
                    fPercentage = fDigit - dwDigit;
                    if (dwDigit != 9)
                    {
                        fV = fPercentage * DAT_005aa618;
                        GLI_vDraw2DSpriteWithPercentAndUVs(hVp, fX + m_a_fDigitScreenXY[iScoreID][i][0], fLoopY + m_a_fDigitScreenXY[iScoreID][i][1], fX + m_a_fDigitScreenXY[iScoreID][i][0] + m_a_fDigitSizeOnScreen[iScoreID * 2], fLoopY + m_a_fDigitSizeOnScreen[iScoreID * 2 + 1] + m_a_fDigitScreenXY[iScoreID][i][1], m_a_fDigitUV[dwDigit][0], m_a_fDigitSize[0] + m_a_fDigitUV[dwDigit][0], m_a_fDigitUV[dwDigit][1] - fV, m_a_fDigitSize[1] + m_a_fDigitUV[dwDigit][1] - fV, m_pMat1);
                    }
                    else
                    {
                        fV = (1.0f - fPercentage) * DAT_005aa618;
                        fCutY = fPercentage * m_a_fDigitSizeOnScreen[iScoreID * 2 + 1];
                        GLI_vDraw2DSpriteWithPercentAndUVs(hVp, fX + m_a_fDigitScreenXY[iScoreID][i][0], fLoopY + m_a_fDigitScreenXY[iScoreID][i][1], fX + m_a_fDigitScreenXY[iScoreID][i][0] + m_a_fDigitSizeOnScreen[iScoreID * 2], fLoopY + m_a_fDigitScreenXY[iScoreID][i][1] + fCutY, m_a_fDigitUV[0][0], m_a_fDigitUV[0][0] + m_a_fDigitSize[0], m_a_fDigitUV[0][1] + fV, m_a_fDigitUV[0][1] + m_a_fDigitSize[1] - m_fHeightDifference, m_pMat1);
                        GLI_vDraw2DSpriteWithPercentAndUVs(hVp, fX + m_a_fDigitScreenXY[iScoreID][i][0], fLoopY + m_a_fDigitScreenXY[iScoreID][i][1] + fCutY, fX + m_a_fDigitScreenXY[iScoreID][i][0] + m_a_fDigitSizeOnScreen[iScoreID * 2], fLoopY + m_a_fDigitSizeOnScreen[iScoreID * 2 + 1] + m_a_fDigitScreenXY[iScoreID][i][1], m_a_fDigitUV[9][0], m_a_fDigitUV[9][0] + m_a_fDigitSize[0], m_a_fDigitUV[9][1], m_a_fDigitUV[9][1] + m_fHeightDifference + fV, m_pMat1);
                    }
                }
            }
            if (iScoreID == 1)
            {
                fX2 = m_a_fComboPositionOnScreen[0][0] + fX;
                fY2 = m_a_fVibrationDisplacement[1] + m_a_fComboPositionOnScreen[2][1] + fBaseY;
                GLI_vDraw2DSpriteWithPercentAndUVs(hVp, fX2, fY2, m_a_fScoreOnScreen[2] + fX2, m_a_fScoreOnScreen[3] + fY2, m_a_fScoreContainer[m_dwComboID * 4], m_a_fScoreContainer[m_dwComboID * 4 + 2], m_a_fScoreContainer[m_dwComboID * 4 + 1], m_a_fScoreContainer[m_dwComboID * 4 + 3], m_pMat1);
            }
        }
        fBaseY += m_a_fVibrationDisplacement[0];
        GLI_vDraw2DSpriteWithPercentAndUVs(hVp, fX, fBaseY, m_a_fScoreOnScreen[0] + fX, m_a_fScoreOnScreen[1] + fBaseY, m_a_fScoreContainer[0], m_a_fScoreContainer[2], m_a_fScoreContainer[1], m_a_fScoreContainer[3], m_pMat1);
    }
}

AGO3_Snowboard_SnowEffect::AGO3_Snowboard_SnowEffect(void)
{
    m_fWidth = 0.2f;
    m_fLength = 2.0f;
    m_fMaxVerticalAngle = 1.2217305f;
    m_bFirstInit = 1;
    m_fDistance = 0.0f;
    m_fVPosition = 0.0f;
    m_fUPosition = 0.0f;
    m_dwNumSnowParts = 0;
    m_dwFirstFreePart = 0;
    m_dwFirstUsedPart = 0;
    m_bOnAir = 0;
}

void AGO3_Snowboard_SnowEffect::DesInit(void)
{
    m_hHandle = 0;
    m_Finished = 1;
}

void AGO3_Snowboard_SnowEffect::Init(MTH3D_tdstVector_* p_stPosition, MTH3D_tdstVector_* p_stDirection, GLI_tdstMaterial_* pMat1, float fParameter)
{
    float xNorm;
    float fDistance;

    if (AGO_bPrevAGOWasExtraParam)
        m_pSnowParticleMat = (GLI_tdstMaterial_*)AGO_gExtraMaterial;

    if (!m_bFirstInit)
    {
        m_stDistanceVect.xX = p_stPosition->xX - m_stLastPosition.xX;
        m_stDistanceVect.xY = p_stPosition->xY - m_stLastPosition.xY;
        m_stDistanceVect.xZ = p_stPosition->xZ - m_stLastPosition.xZ;

        {
            float xZ = m_stDistanceVect.xZ, xX = m_stDistanceVect.xX, xY = m_stDistanceVect.xY;
            fDistance = MTH_M_xSqrt((xX * xX + xY * xY) + (xZ * xZ));
        }
        m_fDistance = fDistance;
        m_fVPosition += (1.0f / 7.0f) * fDistance;
        if (m_fVPosition > 1.0f)
            m_fVPosition -= (float)(unsigned int)m_fVPosition;

        m_fUPosition += fDistance * fParameter * (0.5f / 7.0f);
        if (m_fUPosition > 1.0f)
            m_fUPosition -= (float)(unsigned int)m_fUPosition;
        if (m_fUPosition < -1.0f)
            m_fUPosition += (float)(unsigned int)(-m_fUPosition);

    }
    else
    {
        m_bFirstInit = 0;
    }

    m_Finished = 0;
    m_Position = *p_stPosition;
    m_pMat1 = pMat1;
    m_fCreationTime = g_ffFrameTime;

    m_stLastPosition.xX = p_stPosition->xX;
    m_stLastPosition.xY = p_stPosition->xY;
    m_stLastPosition.xZ = p_stPosition->xZ;

    xNorm = 1.0f / MTH3D_M_xNormVector(p_stDirection);
    MTH3D_M_vMulScalarVector(&m_stDirection, xNorm, p_stDirection);

    m_fParameter = fParameter;

    if (fParameter == 4.0f)
    {
        m_dwEffectID = 4;
        m_fWidth = p_stPosition->xX;
        m_fLength = p_stPosition->xY;
        m_fMaxVerticalAngle = 6.2831855f * p_stPosition->xZ / 360.0f;
    }
    else if (m_fParameter >= -1.0f && m_fParameter <= 1.0f)
    {
        m_fParameter = -fParameter;
        m_dwEffectID = 0;
        m_fVerticalAngle = -m_fMaxVerticalAngle * m_fParameter;
        m_fSide = (float)(m_fParameter < 1.0f ? -1 : 1);
    }
    else
    {
        m_dwEffectID = (unsigned int)fParameter;
    }
}

void AGO3_Snowboard_SnowEffect::GeneratePartsOnGround(void)
{
    AGO3_SBS_tdstSnowPart_* pPart;
    unsigned int iPart;
    unsigned int iNumPartsPerCall;
    float fNumPartsPerCall;
    m_bOnAir = 0;
    fNumPartsPerCall = 32.0f;
    iNumPartsPerCall = (unsigned int)fNumPartsPerCall;
    for (iPart = 0; iPart < iNumPartsPerCall; iPart++)
    {
        pPart = &m_a_stSnowParticle[m_dwFirstFreePart];
        pPart->stPartPos.xX = m_Position.Vector[0] + m_stDistanceVect.xX * FLOAT_RANGED_RANDOM(-1.25f, 0.15f);
        pPart->stPartPos.xY = m_Position.Vector[1] + m_stDistanceVect.xY * FLOAT_RANGED_RANDOM(-1.25f, 0.15f);
        pPart->stPartPos.xZ = m_Position.Vector[2] + m_stDistanceVect.xZ * FLOAT_RANGED_RANDOM(-1.25f, 0.15f);
        pPart->stPartDir.xX = 0.5f * m_stDistanceVect.xX;
        pPart->stPartDir.xY = 0.5f * m_stDistanceVect.xY;
        pPart->stPartDir.xZ = 0.5f * m_stDistanceVect.xZ;
        pPart->fSize = 5.0f * FLOAT_RANGED_RANDOM(0.02f, 0.07f);
        pPart->fAngle = FLOAT_RANGED_RANDOM(0.0f, 6.2831855f);
        pPart->fAlpha = 128.0f;
        m_dwFirstFreePart = (m_dwFirstFreePart + 1) & 63;
        m_dwNumSnowParts++;
        if (m_dwNumSnowParts == 64)
            break;
    }
    if (m_dwNumSnowParts > 64)
        m_dwNumSnowParts = 64;
    pPart = &m_a_stSnowParticle[m_dwFirstUsedPart];
    for (iPart = 0; iPart < m_dwNumSnowParts; iPart++)
    {
        pPart->stPartPos.xX += FLOAT_RANGED_RANDOM(-0.2f, 0.2f) + pPart->stPartDir.xX;
        pPart->stPartPos.xY += FLOAT_RANGED_RANDOM(-0.2f, 0.2f) + pPart->stPartDir.xY;
        pPart->stPartPos.xZ += pPart->stPartDir.xZ;
        pPart->fAngle += 0.1f * m_fParameter;
        pPart++;
    }
}

void AGO3_Snowboard_SnowEffect::GeneratePartsOnAir(void)
{
    AGO3_SBS_tdstSnowPart_* pPart;
    unsigned int iPart;
    static float fSizeMult;
    if (!m_bOnAir)
    {
        fSizeMult = 128.0f;
        m_bOnAir = 1;
    }
    else
    {
        fSizeMult *= 0.95f;
    }
    pPart = &m_a_stSnowParticle[m_dwFirstUsedPart];
    for (iPart = 0; iPart < m_dwNumSnowParts; iPart++)
    {
        pPart->stPartPos.xX += pPart->stPartDir.xX + FLOAT_RANGED_RANDOM(-0.05f, 0.05f);
        pPart->stPartPos.xY += pPart->stPartDir.xY + FLOAT_RANGED_RANDOM(-0.05f, 0.05f);
        pPart->stPartPos.xZ += pPart->stPartDir.xZ;
        pPart->fAngle += 0.1f * m_fParameter;
        pPart++;
    }
    for (iPart = 0; iPart < 16; iPart++)
    {
        pPart = &m_a_stSnowParticle[m_dwFirstFreePart];
        pPart->stPartPos.xX = m_Position.Vector[0] + m_stDistanceVect.xX * FLOAT_RANGED_RANDOM(-1.25f, 0.15f);
        pPart->stPartPos.xY = m_Position.Vector[1] + m_stDistanceVect.xY * FLOAT_RANGED_RANDOM(-1.25f, 0.15f);
        pPart->stPartPos.xZ = m_Position.Vector[2] + m_stDistanceVect.xZ * FLOAT_RANGED_RANDOM(-1.25f, 0.15f);
        pPart->stPartDir.xX = 0.5f * m_stDistanceVect.xX;
        pPart->stPartDir.xY = 0.5f * m_stDistanceVect.xY;
        pPart->stPartDir.xZ = 0.5f * m_stDistanceVect.xZ;
        pPart->fSize = 5.0f * FLOAT_RANGED_RANDOM(0.02f, 0.05f);
        pPart->fAngle = FLOAT_RANGED_RANDOM(0.0f, 6.2831855f);
        pPart->fAlpha = fSizeMult;
        m_dwFirstFreePart = (m_dwFirstFreePart + 1) & 63;
        m_dwNumSnowParts++;
    }
    if (m_dwNumSnowParts > 64)
        m_dwNumSnowParts = 64;
}

void AGO3_Snowboard_SnowEffect::GeneratePartsOnLanding(void)
{
    AGO3_SBS_tdstSnowPart_* pPart;
    unsigned int iPart;
    m_bOnAir = 0;
    pPart = m_a_stSnowParticle;
    for (iPart = 0; iPart < 64; iPart++)
    {
        pPart->stPartPos.xX = m_Position.Vector[0] + FLOAT_RANGED_RANDOM(-2.0f, 2.0f);
        pPart->stPartPos.xY = m_Position.Vector[1] + FLOAT_RANGED_RANDOM(-2.0f, 2.0f);
        pPart->stPartPos.xZ = m_Position.Vector[2] + FLOAT_RANGED_RANDOM(0.0f, 2.0f);
        pPart->stPartDir.xX = 0.0f;
        pPart->stPartDir.xY = 0.0f;
        pPart->stPartDir.xZ = 1.0f;
        pPart->fSize = 5.0f * FLOAT_RANGED_RANDOM(0.03f, 0.25f);
        pPart->fAngle = FLOAT_RANGED_RANDOM(0.0f, 6.2831855f);
        pPart->fAlpha = 128.0f;
        pPart++;
    }
    m_dwNumSnowParts = 64;
    m_dwFirstFreePart = 0;
}

void AGO3_Snowboard_SnowEffect::Process(void)
{
    if (m_dwEffectID == 0)
        GeneratePartsOnGround();
    else if (m_dwEffectID == 2)
        GeneratePartsOnAir();
    else if (m_dwEffectID == 3)
        GeneratePartsOnLanding();
    else if (m_dwEffectID == 5)
        m_Finished = 1;
}

void AGO3_Snowboard_SnowEffect::Display(GLD_tdstViewportAttributes_* hVp)
{
    unsigned int iPart;
    AGO3_SBS_tdstSnowPart_* pPart;
    if (!m_pSnowParticleMat) return;
    pPart = &m_a_stSnowParticle[m_dwFirstUsedPart];
    for (iPart = 0; iPart < m_dwNumSnowParts; iPart++)
    {
        GLI_vSetGlobalAlpha(pPart->fAlpha);
        GLI_vDrawWorldSpriteWithUVsOrientedOpt((MTH3D_tdstVector_*)&pPart->stPartPos, m_pMat1, pPart->fSize, pPart->fSize, 0.0f, 0.0f, 1.0f, 1.0f, hVp, 1, pPart->fAngle);
        pPart++;
    }
}

void AGO3_SpriteDurationFade2::Init(MTH3D_tdstVector_* pPosition, MTH3D_tdstVector_* pDirection, GLI_tdstMaterial_* pMat1, float fHeight)
{
    m_Finished = 0;
    m_Position = *pPosition;
    m_pMat1 = pMat1;
    m_fCreationTime = g_ffFrameTime;
    m_BottomPos = m_Position;
    m_BottomPos.Vector[2] -= fHeight;
    m_fMainSize = pDirection->xX;
    m_fDisplayDuration = pDirection->xY;
    m_fFadeDuration = pDirection->xZ;
    m_fCurrentTime = 0.0f;
    m_fCurrentFadeTime = 0.0f;
    m_fTransparency = 255.0f;
}

void AGO3_SpriteDurationFade2::Process(void)
{
    if (m_fCurrentTime > m_fDisplayDuration)
    {
        m_fCurrentFadeTime += g_fTimeDifference;
        m_fTransparency = 255.0f * ((m_fFadeDuration - m_fCurrentFadeTime) / m_fFadeDuration);
    }
    m_fCurrentTime += g_fTimeDifference;
}

void AGO3_SpriteDurationFade2::Display(GLD_tdstViewportAttributes_* hVp)
{
    if (m_fTransparency > 0.0f)
    {
        GLI_xRefreshAnimatedTextureIfNeeded(m_pMat1);
        GLI_vDrawWorldSemiLookatSprite((MTH3D_tdstVector_*)&m_BottomPos, (MTH3D_tdstVector_*)&m_Position, m_pMat1, m_fMainSize, hVp, 1.0f, 0, m_fTransparency, m_fTransparency);
    }
    else
        m_Finished = 1;
}

AGO3_CustomRipple::AGO3_CustomRipple(void)
{
    m_fMainSize = 0.4f;
    m_fTime = m_fTime2 = m_fGlobalTime = 0.0f;
    m_bRegeneration = 1;
    m_dwNumRipples = 0;
    m_ulFirstSprite = 0;
    m_bFirstTime = 1;
    m_fIntermediatePercentage = 1.0f;
    m_fSpaceBetweenTwoSprites = 1.0f;
    m_fTimeToReachNextLevel = 0.5f;
    m_fRippleFadeInDistance = 1.0f;
    m_fInvRippleFadeInDistance = 1.0f;
    m_fTotalDuration = m_fStartEndRippleTime = 0.0f;
    m_dwAutoStartStop = 0;
}

void AGO3_CustomRipple::Init(MTH3D_tdstVector_* p_stStartingPosition, MTH3D_tdstVector_* p_stDirection, GLI_tdstMaterial_* pMat1, float fStartStop)
{
    unsigned int ulSprite;
    AGO3_CR2_SpriteData* pSpriteData;
    float xNorm;
    float fInvNumRipples;

    m_Finished = 0;
    m_Position = *p_stStartingPosition;
    m_pMat1 = pMat1;
    m_fCreationTime = g_ffFrameTime;

    if (fStartStop == 0.0f)
    {
        m_bRegeneration = 0;
        m_fTime2 = m_fTime;
    }
    else if (fStartStop == 1.0f)
    {
        m_bRegeneration = 1;
    }

    if (!m_bFirstTime)
        return;

    if (AGO_bPrevAGOWasExtraParam)
    {
        m_fSpaceBetweenTwoSprites = AGO_gExtraParameter1[0];
        m_fMainSize = AGO_gExtraParameter1[1];
        if (m_fMainSize == 0.0f)
            m_fMainSize = 0.001f;
        m_fMaxSizePercentage = AGO_gExtraParameter1[2];
        if (m_fMaxSizePercentage == 0.0f)
            m_fMaxSizePercentage = 0.001f;
        m_fMaxSizePercentage = m_fMaxSizePercentage / m_fMainSize;
        m_fRippleFadeInDistance = AGO_gExtraParameter2[0];
        m_fTotalDuration = AGO_gExtraParameter2[2];
        m_dwAutoStartStop = (unsigned int)AGO_gExtraFloatParameter;
    }

    m_fRippleLength = p_stDirection->xX * p_stDirection->xX + p_stDirection->xY * p_stDirection->xY + p_stDirection->xZ * p_stDirection->xZ;
    if (m_fRippleLength > 0.0f)
        m_fRippleLength = MTH_M_xSqrt(m_fRippleLength);

    m_dwNumRipples = (unsigned int)(0.5f + m_fRippleLength / m_fSpaceBetweenTwoSprites);
    if (m_dwNumRipples > 64)
        m_dwNumRipples = 64;
    fInvNumRipples = m_dwNumRipples ? 1.0f / (float)(m_dwNumRipples - 1) : 1.0f;

    m_fSpaceBetweenTwoSprites = m_fRippleLength * fInvNumRipples;
    m_fIntermediatePercentage = m_fMaxSizePercentage * fInvNumRipples;
    m_fRippleFadeOutDistance = m_fRippleLength - m_fRippleFadeInDistance;
    if (m_fRippleFadeInDistance)
        m_fInvRippleFadeInDistance = 1.0f / m_fRippleFadeInDistance;

    if (AGO_bPrevAGOWasExtraParam)
        m_fTimeToReachNextLevel = m_fRippleLength * fInvNumRipples / AGO_gExtraParameter2[1];

    if (m_fTotalDuration != 0.0f && !(m_dwAutoStartStop & 2))
        m_fStartEndRippleTime = m_fTotalDuration - m_fTimeToReachNextLevel * (float)m_dwNumRipples;

    if (p_stDirection->xX != 0.0f && p_stDirection->xX != 0.0f && p_stDirection->xX != 0.0f)
    {
        xNorm = 1.0f / MTH3D_M_xNormVector(p_stDirection);
        MTH3D_M_vMulScalarVector(&m_stDirection, xNorm, p_stDirection);
        AGO_Define_OrthogonalVectors(&m_stDirection, &m_stInitialPosition, &m_stAdditionnalVector);
    }
    else
    {
        m_Finished = 1;
        return;
    }

    if (fStartStop == 2.0f)
    {
        pSpriteData = &m_a_stSprite[m_ulFirstSprite];
        for (ulSprite = 0; ulSprite < m_dwNumRipples; ulSprite++)
        {
            pSpriteData->ulType = ulSprite == 0 ? 0 : 2;
            pSpriteData++;
        }
    }
}

void AGO3_CustomRipple::Process(void)
{
    float fPosition;
    float fMultiplier;
    AGO3_CR2_SpriteData* pSpriteData;
    float fPercentage;
    unsigned int ulSprite;
    int bGenerateNewSprite;
    unsigned int ulSpriteLimit;
    unsigned int ulSprite2;

    m_fTime += g_fTimeDifference;
    m_fGlobalTime += g_fTimeDifference;

    bGenerateNewSprite = m_fTime >= m_fTimeToReachNextLevel ? 1 : 0;

    if (m_fTotalDuration != 0.0f)
    {
        if (m_fGlobalTime > m_fStartEndRippleTime)
            bGenerateNewSprite = 0;
        if (m_fGlobalTime > m_fTotalDuration)
        {
            m_Finished = 1;
            return;
        }
    }

    fPercentage = m_fTime / m_fTimeToReachNextLevel;

    if (!m_bRegeneration)
    {
        m_fTime2 += g_fTimeDifference;
        ulSpriteLimit = m_fTime2 > 0.0f ? (unsigned int)(m_fTime2 / m_fTimeToReachNextLevel) : 0;
        if (ulSpriteLimit >= m_dwNumRipples - 1)
            m_Finished = 1;
    }

    fMultiplier = 1.0f + m_fIntermediatePercentage * fPercentage;
    fPosition = m_fSpaceBetweenTwoSprites * fPercentage;

    ulSprite2 = m_ulFirstSprite;
    pSpriteData = &m_a_stSprite[ulSprite2];

    for (ulSprite = 0; ulSprite < m_dwNumRipples; ulSprite++)
    {
        if (!pSpriteData->ulType)
        {
            if (bGenerateNewSprite)
                pSpriteData->ulType = 1;
        }

        if (pSpriteData->ulType != 2)
        {
            if (fPosition < m_fRippleFadeInDistance)
                pSpriteData->fTransparency = 255.0f * fPosition / m_fRippleFadeInDistance;
            else if (fPosition > m_fRippleFadeOutDistance)
                pSpriteData->fTransparency = 255.0f - 255.0f * (fPosition - m_fRippleFadeOutDistance) / m_fRippleFadeInDistance;
            else
                pSpriteData->fTransparency = 255.0f;
        }

        ulSprite2++;
        pSpriteData->fSize = m_fMainSize * fMultiplier;
        pSpriteData->fPosition = fPosition;
        pSpriteData->stPosition.xX = m_Position.Vector[0] + m_stDirection.xX * fPosition;
        pSpriteData->stPosition.xY = m_Position.Vector[1] + m_stDirection.xY * fPosition;
        pSpriteData->stPosition.xZ = m_Position.Vector[2] + m_stDirection.xZ * fPosition;
        fMultiplier += m_fIntermediatePercentage;
        fPosition += m_fSpaceBetweenTwoSprites;
        if (ulSprite2 == m_dwNumRipples)
            ulSprite2 = 0;
        pSpriteData = &m_a_stSprite[ulSprite2];
    }

    if (bGenerateNewSprite)
    {
        m_fTime -= m_fTimeToReachNextLevel;
        m_ulFirstSprite += -1;
        if ((int)m_ulFirstSprite < 0)
            m_ulFirstSprite = m_dwNumRipples - 1;
        pSpriteData = &m_a_stSprite[m_ulFirstSprite];
        if (m_bRegeneration)
        {
            fPercentage = m_fTime / m_fTimeToReachNextLevel;
            pSpriteData->fSize = m_fMainSize * (1.0f + m_fIntermediatePercentage * fPercentage);
            fPosition = m_fSpaceBetweenTwoSprites * fPercentage;
            pSpriteData->fPosition = fPosition;
            pSpriteData->stPosition.xX = m_Position.Vector[0] + m_stDirection.xX * fPosition;
            pSpriteData->stPosition.xY = m_Position.Vector[1] + m_stDirection.xY * fPosition;
            pSpriteData->stPosition.xZ = m_Position.Vector[2] + m_stDirection.xZ * fPosition;
            pSpriteData->ulType = 0;
            if (fPosition < m_fRippleFadeInDistance)
                pSpriteData->fTransparency = 255.0f * fPosition / m_fRippleFadeInDistance;
            else if (fPosition > m_fRippleFadeOutDistance)
                pSpriteData->fTransparency = 255.0f - 255.0f * (fPosition - m_fRippleFadeOutDistance) / m_fRippleFadeInDistance;
            else
                pSpriteData->fTransparency = 255.0f;
        }
        else
        {
            pSpriteData->fTransparency = 0.0f;
            pSpriteData->ulType = 2;
        }
    }
}

void AGO3_CustomRipple::Display(GLD_tdstViewportAttributes_* hVp)
{
    unsigned int ulSprite2;
    unsigned int ulSprite;
    AGO3_CR2_SpriteData* pSpriteData;
    ulSprite = m_ulFirstSprite;
    pSpriteData = &m_a_stSprite[ulSprite];
    for (ulSprite2 = 0; ulSprite2 < m_dwNumRipples; ulSprite2++)
    {
        GLI_vSetGlobalAlpha(pSpriteData->fTransparency);
        GLI_vDrawWorldOrthoPlanarSprite((MTH3D_tdstVector_*)&pSpriteData->stPosition, m_pMat1, pSpriteData->fSize, pSpriteData->fSize, hVp, 0, &m_stInitialPosition, &m_stAdditionnalVector);
        ulSprite++;
        if (ulSprite == m_dwNumRipples)
            ulSprite = 0;
        pSpriteData = &m_a_stSprite[ulSprite];
    }
}

void AGO3_OrientedTarget::Process(void)
{
    m_Finished = 1;
}

AGO3_OrientedTarget::AGO3_OrientedTarget(void)
{
    m_fTiltedAngle = 0.5235988f;
}

void AGO3_OrientedTarget::Init(MTH3D_tdstVector_* pPosition, MTH3D_tdstVector_* pDirection, GLI_tdstMaterial_* pMat1, float fSize)
{
    m_Finished = 0;
    m_Position = *pPosition;
    m_pMat1 = pMat1;
    m_fCreationTime = g_ffFrameTime;
    m_stDirection.xX = pDirection->xX;
    m_stDirection.xY = pDirection->xY;
    m_stDirection.xZ = pDirection->xZ;
    m_fSize = fSize;
    if (AGO_bPrevAGOWasExtraParam)
        m_fTiltedAngle = AGO_gExtraFloatParameter * 0.017453292f;
}

void AGO3_OrientedTarget::Display(GLD_tdstViewportAttributes_* hVp)
{
    MTH3D_tdstVector_ stCameraPosition;
    MTH3D_tdstVector_ stToTarget;
    MTH3D_tdstVector_ stToCamera;
    MAT_tdstTransformation_ stTargetTransMat;
    MAT_tdstTransformation_ stInvCameraMatrix;
    MAT_tdstTransformation_ stCameraMatrix;
    MTH3D_tdstVector_ stX;
    MTH3D_tdstVector_ stY;
    float fLength1;
    float fLength2;
    float fZAngle;
    float fCos;

    GLI_xGetCameraMatrix(*(GLI_tdstCamera_**)hVp->p_vSpecificToXD, &stCameraMatrix);
    MAT_fn_vInvert(&stInvCameraMatrix, &stCameraMatrix);
    MTH3D_M_vCopyVector(&stCameraPosition, &stInvCameraMatrix.stTransformMatrix.stCol_3);
    AGO_GetMainCharacterPosition(&m_stDirection);
    MTH3D_M_vSubVector(&stToTarget, &m_stDirection, (MTH3D_tdstVector_*)&m_Position);
    MTH3D_M_vSubVector(&stToCamera, &stCameraPosition, (MTH3D_tdstVector_*)&m_Position);
    {
        MTH3D_tdstVector_ v0;
        MTH3D_tdstVector_ v1;
        MTH3D_tdstVector_ v2;

        MTH3D_M_vNormalizeVector(&v0, &stToCamera);
        AGO_Define_OrthogonalVectorsV1Flat(&v0, &v1, &v2);
        v1.xX = -v1.xX;
        v1.xY = -v1.xY;
        v1.xZ = -v1.xZ;
        v2.xX = -v2.xX;
        v2.xY = -v2.xY;
        v2.xZ = -v2.xZ;
        MAT_fn_vInitTransformationAndType(&stTargetTransMat, (MAT_tdeTranformationType_)5, &v1, &v2, &v0, 0);
    }
    fn_vTurnMatrixX(&stTargetTransMat, 1.5707964f - m_fTiltedAngle);
    fLength1 = stToCamera.xX * stToCamera.xX + stToCamera.xY * stToCamera.xY;
    if (fLength1)
    {
        fLength1 = MTH_M_xSqrt(fLength1);
        fLength2 = stToTarget.xX * stToTarget.xX + stToTarget.xY * stToTarget.xY;
        if (fLength2)
        {
            fLength2 = MTH_M_xSqrt(fLength2);
            fCos = (stToTarget.xX * stToCamera.xX + stToTarget.xY * stToCamera.xY) / (fLength2 * fLength1);
            if (fCos >= 0.9999989867f)
                fZAngle = 0.0f;
            else if (fCos <= -0.9999989867f)
                fZAngle = 3.1415927f;
            else
                fZAngle = acosf(fCos);
            if (stToCamera.xX * stToTarget.xY - stToCamera.xY * stToTarget.xX > 0.0f)
                fZAngle = -fZAngle;
            fn_vTurnMatrixZ(&stTargetTransMat, -fZAngle);
        }
    }
    stX.xX = stTargetTransMat.stTransformMatrix.stCol_0.xX * m_fSize;
    stX.xY = stTargetTransMat.stTransformMatrix.stCol_0.xY * m_fSize;
    stX.xZ = stTargetTransMat.stTransformMatrix.stCol_0.xZ * m_fSize;
    stY.xX = stTargetTransMat.stTransformMatrix.stCol_1.xX * m_fSize;
    stY.xY = stTargetTransMat.stTransformMatrix.stCol_1.xY * m_fSize;
    stY.xZ = stTargetTransMat.stTransformMatrix.stCol_1.xZ * m_fSize;
    m_a_fSpriteVertex[1][0] = m_Position.Vector[0] + stX.xX + stY.xX;
    m_a_fSpriteVertex[2][0] = m_Position.Vector[0] + stX.xX - stY.xX;
    m_a_fSpriteVertex[0][0] = m_Position.Vector[0] - stX.xX + stY.xX;
    m_a_fSpriteVertex[3][0] = m_Position.Vector[0] - stX.xX - stY.xX;
    m_a_fSpriteVertex[2][2] = m_Position.Vector[2] + stX.xZ - stY.xZ;
    m_a_fSpriteVertex[3][2] = m_Position.Vector[2] - stX.xZ - stY.xZ;
    m_a_fSpriteVertex[0][2] = m_Position.Vector[2] - stX.xZ + stY.xZ;
    m_a_fSpriteVertex[1][2] = m_Position.Vector[2] + stX.xZ + stY.xZ;
    m_a_fSpriteVertex[0][1] = m_Position.Vector[1] - stX.xY + stY.xY;
    m_a_fSpriteVertex[1][1] = m_Position.Vector[1] + stX.xY + stY.xY;
    m_a_fSpriteVertex[2][1] = m_Position.Vector[1] + stX.xY - stY.xY;
    m_a_fSpriteVertex[3][1] = m_Position.Vector[1] - stX.xY - stY.xY;
    GLI_vSetGlobalAlpha(255.0f);
    GLI_vDisableDepthTest();
    GLI_vDrawWorldQuadWithUVsOpt(hVp, m_a_fSpriteVertex[0], m_a_fSpriteVertex[1], m_a_fSpriteVertex[2], m_a_fSpriteVertex[3], 0.0f, 1.0f, 1.0f, 0.0f, m_pMat1);
    GLI_vEnableDepthTest();
}

void AGO3_DisplayTransitionMessage(GLD_tdstViewportAttributes_* hVp)
{
    if (AGO3_Transition::m_hHandle)
        ((AGO3_Transition*)AGO2_MEM_GetPointerFromHandle(AGO3_Transition::m_hHandle))->DisplayLoadingMessage(hVp);
}

AGO3_Transition::AGO3_Transition(void)
{
    m_fFadeDelay = 1.0f;
    m_fDelayBeforeMessage = 2.0f;
    m_fTime = m_fTimeSinceLoadingMessage = 0.0f;
    m_dwNbDots = 0;
    m_dwNbDots = strlen(m_szThreeDots);
}

void AGO3_Transition::DesInit(void)
{
    m_hHandle = 0;
    m_Finished = 1;
}

void AGO3_Transition::Init(MTH3D_tdstVector_* pPosition)
{
    if (AGO_bPrevAGOWasExtraParam)
    {
        if (AGO_gExtraParameter1[0] != 0.0f)
            m_fFadeDelay = AGO_gExtraParameter1[0];
        if (AGO_gExtraParameter1[1] != 0.0f)
            m_fDelayBeforeMessage = AGO_gExtraParameter1[1] + m_fFadeDelay;
    }
}

void AGO3_Transition::Process(void)
{
    MTH3D_tdstVector_ stColorVect;
    MTH3D_tdstVector_ stFadeVect;

    if (m_fTime == 0.0f) {
        stColorVect.xX = 1.0f;
        stFadeVect.xX = 0.0f;
        stFadeVect.xY = 0.0f;
        stFadeVect.xZ = 0.0f;
        AGO_vAddParticle(0x106, &stColorVect, &stFadeVect, NULL, m_fFadeDelay);
    }
    m_fTime += g_fTimeDifference;
    if (m_fTime >= m_fDelayBeforeMessage) {
        m_fTimeSinceLoadingMessage += g_fTimeDifference;
        if (m_fTimeSinceLoadingMessage > 0.33333334f) {
            m_fTimeSinceLoadingMessage -= 0.33333334f;
            m_dwNbDisplayedDots++;
            if (m_dwNbDisplayedDots > m_dwNbDots)
                m_dwNbDisplayedDots = 0;
            if (m_dwNbDisplayedDots)
                sprintf(m_szDots, "\\z306:%s", m_szThreeDots);
            m_szDots[m_dwNbDisplayedDots + 6] = 0;
        }
    }
}

void AGO3_Transition::DisplayLoadingMessage(GLD_tdstViewportAttributes_* hVp)
{
    char* p_szText;

    if (m_fTime >= m_fDelayBeforeMessage)
    {
        p_szText = FON_fn_szGetTextPointerForHandle(g_aBinDataForMenu[100].hText);
        sprintf(m_szLoadingMessage, "\\z306:%s", p_szText);
        if (p_szText)
        {
            float fMessageLenght;
            float fHeight;
            float fThreeDotsLength;

            g_p_stVpt = hVp;
            TXT_vReinitStates();
            TXT_fn_fComputePixelLengthOfString(m_szLoadingMessage, &fMessageLenght, &fHeight);
            fMessageLenght = 100.0f * (fMessageLenght / (float)hVp->dwWidth);
            fHeight = 100.0f * (fHeight / (float)hVp->dwHeight);
            fMessageLenght *= 10.0f;
            TXT_fn_fComputePixelLengthOfString(m_szThreeDots, &fThreeDotsLength, &fHeight);
            fThreeDotsLength = 100.0f * (fThreeDotsLength / (float)hVp->dwWidth);
            fHeight = 100.0f * (fHeight / (float)hVp->dwHeight);
            g_p_stVpt = 0;
            fThreeDotsLength *= 10.0f;
            m_fMessagePosition[0] = 900.0f - fMessageLenght - fThreeDotsLength;
            m_fThreeDotsPosition[0] = 900.0f - fThreeDotsLength;
            m_fThreeDotsPosition[1] = 900.0f;
            m_fMessagePosition[1] = 900.0f;
            TXT_vAfficheSimpleWithColor(hVp, m_szLoadingMessage, m_fMessagePosition[0], m_fMessagePosition[1], 0.0f, -1);
            TXT_vAfficheSimpleWithColor(hVp, m_szDots, m_fThreeDotsPosition[0], m_fThreeDotsPosition[1], 0.0f, -1);
        }
    }
}

AGO3_LinkChainComputing::AGO3_LinkChainComputing(void)
{
    m_fImpulseTime = 0.0f;
}

void AGO3_LinkChainComputing::Init(MTH3D_tdstVector_* p_stStartingPosition, MTH3D_tdstVector_* p_stEndingDirection, GLI_tdstMaterial_* pMat1, float fFist)
{
    MTH3D_tdstVector_ v0;
    MTH3D_tdstVector_ v1;
    MTH3D_tdstVector_ stFistMove;
    unsigned int ulLLink;
    MTH3D_tdstVector_* pLinkPos;
    unsigned int ulNbLinks2;
    float fAverageLightningLength;
    float fConst2;
    float fConst1;
    float fNbLinks;
    float fCoef;
    float fR;
    float fX;
    float fY;
    float fZ;
    unsigned int ulFirst;
    unsigned int ulNbLinks;
    unsigned int ulFist;

    m_bInitWasDone = 1;
    if (AGO_bPrevAGOWasExtraParam)
    {
        m_pLightningMat = (GLI_tdstMaterial_*)AGO_gExtraMaterial;
        m_fImpulseDuration = AGO_gExtraParameter1[0];
        m_bImpulse = m_fImpulseDuration != 0.0f ? 1 : 0;
        m_bLightning = 1;
    }
    else
    {
        m_bLightning = 0;
        m_bImpulse = 0;
        m_fImpulseTime = 0;
    }
    ulFist = fFist < 0.0f ? 1 : 0;
    if (p_stEndingDirection->xX == 0.0f && p_stEndingDirection->xY == 0.0f && p_stEndingDirection->xZ == 0.0f)
    {
        m_stInitialFistPosition[ulFist].xX = p_stStartingPosition->xX;
        m_stInitialFistPosition[ulFist].xY = p_stStartingPosition->xY;
        m_stInitialFistPosition[ulFist].xZ = p_stStartingPosition->xZ;
        return;
    }
    fX = p_stStartingPosition->xX - p_stEndingDirection->xX;
    fY = p_stStartingPosition->xY - p_stEndingDirection->xY;
    fZ = p_stStartingPosition->xZ - p_stEndingDirection->xZ;
    fR = fX * fX + fY * fY + fZ * fZ;
    if (fR > 0.0f)
        fR = MTH_M_xSqrt(fR);
    ulNbLinks = (unsigned int)(2.0f * fR);
    ulNbLinks2 = ulNbLinks;
    MTH3D_M_vCopyVector(&v0, p_stEndingDirection);
    fNbLinks = (float)ulNbLinks;
    stFistMove.xX = p_stStartingPosition->xX - m_stInitialFistPosition[ulFist].xX;
    stFistMove.xY = p_stStartingPosition->xY - m_stInitialFistPosition[ulFist].xY;
    stFistMove.xZ = p_stStartingPosition->xZ - m_stInitialFistPosition[ulFist].xZ;
    fConst1 = 0.5f * fNbLinks;
    fAverageLightningLength = fConst1 * fConst1;
    fConst2 = -0.5f / fNbLinks;
    fCoef = 1.0f;
    pLinkPos = m_a_stLinkPos;
    ulFirst = 0;
    if (m_bLightning)
    {
        MTH3D_M_vCopyVector(pLinkPos, &v0);
        pLinkPos++;
    }
    m_ulNbLinks = ulNbLinks;
    for (; ulNbLinks != 0; ulNbLinks--)
    {
        float fOneMinusCoef;
        float fXBalance;
        float fYBalance;

        fOneMinusCoef = fConst2 * (fAverageLightningLength - (fCoef - fConst1) * (fCoef - fConst1));
        MTH3D_M_vMulScalarVector(&v1, fOneMinusCoef, &stFistMove);
        fXBalance = fCoef / fNbLinks;
        fYBalance = 1.0f - fXBalance;
        v1.xX += p_stStartingPosition->xX * fXBalance + p_stEndingDirection->xX * fYBalance;
        v1.xY += p_stStartingPosition->xY * fXBalance + p_stEndingDirection->xY * fYBalance;
        v1.xZ += p_stStartingPosition->xZ * fXBalance + p_stEndingDirection->xZ * fYBalance;
        AGO3_vAddPart(20, &v0, &v1, pMat1, (float)ulFirst, 0, 0, 0, 0.0f);
        if (m_bLightning)
        {
            MTH3D_M_vCopyVector(pLinkPos, &v1);
            pLinkPos++;
        }
        v0.xX = v1.xX;
        v0.xY = v1.xY;
        v0.xZ = v1.xZ;
        fCoef += 1.0f;
        ulFirst = 1;
    }
    m_ulNbLightnings = 0;
    if (m_bLightning && ulNbLinks2)
    {
        float fXBalance;
        float fYBalance;
        float fXProgression;
        float fYProgression;
        float fXCurrentBalance;
        float fYCurrentBalance;

        m_a_stLLinkPos[0].xX = v0.xX = m_a_stLinkPos[0].xX;
        m_a_stLLinkPos[0].xY = v0.xY = m_a_stLinkPos[0].xY;
        m_a_stLLinkPos[0].xZ = v0.xZ = m_a_stLinkPos[0].xZ;
        ulLLink = 1;
        fXBalance = FLOAT_RANGED_RANDOM(-1.0f, 1.0f) > 0.0f ? 1.0f : -1.0f;
        fXProgression = fXBalance;
        fXCurrentBalance = 1.0f;
        fYBalance = FLOAT_RANGED_RANDOM(-1.0f, 1.0f) > 0.0f ? 1.0f : -1.0f;
        fYProgression = fYBalance;
        fYCurrentBalance = 1.0f;
        while (1)
        {
            MTH3D_tdstVector_ v2;
            MTH3D_tdstVector_ stPerp1;
            MTH3D_tdstVector_ stPerp2;
            unsigned int ulPrevLLink;

            m_ulNbLightnings++;
            ulLLink += (unsigned int)(2.0f + (float)rand() / RAND_MAX);
            if (ulLLink > ulNbLinks2)
            {
                ulNbLinks2--;
                if (ulNbLinks2 == 0)
                {
                    m_ulNbLightnings = 0;
                }
                else
                {
                    m_a_stLLinkPos[m_ulNbLightnings].xX = m_a_stLinkPos[ulNbLinks2].xX;
                    m_a_stLLinkPos[m_ulNbLightnings].xY = m_a_stLinkPos[ulNbLinks2].xY;
                    m_a_stLLinkPos[m_ulNbLightnings].xZ = m_a_stLinkPos[ulNbLinks2].xZ;
                }
                break;
            }
            ulPrevLLink = ulLLink - 1;
            v2.xX = m_a_stLinkPos[ulLLink].xX - m_a_stLinkPos[ulPrevLLink].xX;
            v2.xY = m_a_stLinkPos[ulLLink].xY - m_a_stLinkPos[ulPrevLLink].xY;
            v2.xZ = m_a_stLinkPos[ulLLink].xZ - m_a_stLinkPos[ulPrevLLink].xZ;
            AGO_Define_OrthogonalVectorsV1Flat(&v2, &stPerp1, &stPerp2);
            fX = FLOAT_RANGED_RANDOM(0.0f, fXProgression) * stPerp1.xX;
            fX += FLOAT_RANGED_RANDOM(0.0f, fYProgression) * stPerp2.xX;
            m_a_stLLinkPos[m_ulNbLightnings].xX = m_a_stLinkPos[ulLLink].xX + fX;
            fY = FLOAT_RANGED_RANDOM(0.0f, fXProgression) * stPerp1.xY;
            fY += FLOAT_RANGED_RANDOM(0.0f, fYProgression) * stPerp2.xY;
            m_a_stLLinkPos[m_ulNbLightnings].xY = m_a_stLinkPos[ulLLink].xY + fY;
            fZ = FLOAT_RANGED_RANDOM(0.0f, fYProgression) * stPerp2.xZ;
            fZ += FLOAT_RANGED_RANDOM(0.0f, fXProgression) * stPerp1.xZ;
            m_a_stLLinkPos[m_ulNbLightnings].xZ = m_a_stLinkPos[ulLLink].xZ + fZ;
            fXCurrentBalance -= FLOAT_RANGED_RANDOM(0.2f, 0.4f);
            fXProgression = fXBalance * fXCurrentBalance;
            if (fXCurrentBalance < 0.0f)
            {
                fXCurrentBalance = 1.0f;
                fXBalance = -fXBalance;
            }
            fYCurrentBalance -= FLOAT_RANGED_RANDOM(0.2f, 0.4f);
            fYProgression = fYBalance * fYCurrentBalance;
            if (fYCurrentBalance < 0.0f)
            {
                fYCurrentBalance = 1.0f;
                fYBalance = -fYBalance;
            }
        }
    }
    m_stInitialFistPosition[ulFist].xX = p_stStartingPosition->xX * 0.9f + m_stInitialFistPosition[ulFist].xX * 0.1f;
    m_stInitialFistPosition[ulFist].xY = p_stStartingPosition->xY * 0.9f + m_stInitialFistPosition[ulFist].xY * 0.1f;
    m_stInitialFistPosition[ulFist].xZ = p_stStartingPosition->xZ * 0.9f + m_stInitialFistPosition[ulFist].xZ * 0.1f;
}

void AGO3_LinkChainComputing::Process(void)
{
    m_bCanDisplay = m_bInitWasDone;
    if (m_bImpulse)
    {
        m_fImpulseTime -= g_fTimeDifference;
        if (m_fImpulseTime < 0.0f)
            m_fImpulseTime += m_fImpulseDuration;
    }
    m_bInitWasDone = 0;
}

void AGO3_LinkChainComputing::Display(GLD_tdstViewportAttributes_* hVp)
{
    MAT_tdstTransformation_ TempMatrix;
    MTH3D_tdstVector_ v1;
    MTH3D_tdstVector_ v2;
    MTH3D_tdstVector_ stDirection;
    MTH3D_tdstVector_ stXVect;
    MTH3D_tdstVector_ stYVect;
    MTH3D_tdstVector_ stMiddle;
    float x1[3];
    float x2[3];
    float x3[3];
    float x4[3];
    unsigned int ulSpriteType;
    unsigned int ulLLink;

    if (m_bCanDisplay || m_bInitWasDone)
    {
        if (m_ulNbLightnings && m_ulNbLinks)
        {
            MAT_fn_vInvert(&TempMatrix, &((GLI_tdstCamera_*)*(int*)hVp->p_vSpecificToXD)->stMatrix);

            v1.xX = m_a_stLLinkPos[0].xX;
            v1.xY = m_a_stLLinkPos[0].xY;
            v1.xZ = m_a_stLLinkPos[0].xZ;

            ulLLink = 1;
            ulSpriteType = 0;
            while (ulLLink <= m_ulNbLightnings)
            {
                v2.xX = m_a_stLLinkPos[ulLLink].xX;
                v2.xY = m_a_stLLinkPos[ulLLink].xY;
                v2.xZ = m_a_stLLinkPos[ulLLink].xZ;

                if (m_ulNbLightnings == 1)
                {
                    GLI_vDrawWorldSemiLookatSpriteWithUVs(&v1, &v2, m_pLightningMat, 0.3f, hVp, 0.0f, 0.0f, 1.0f, 1.0f);
                    break;
                }

                stDirection.xX = v2.xX - v1.xX;
                stDirection.xY = v2.xY - v1.xY;
                stDirection.xZ = v2.xZ - v1.xZ;

                if (stDirection.xX == 0.0f && stDirection.xY == 0.0f && stDirection.xZ == 0.0f)
                {
                    ulLLink++;
                    continue;
                }

                stMiddle.xX = v1.xX + 0.5f * stDirection.xX;
                stMiddle.xY = v1.xY + 0.5f * stDirection.xY;
                stMiddle.xZ = v1.xZ + 0.5f * stDirection.xZ;

                GLI_v_CalculateVectorsFor3DRain(&TempMatrix, &stDirection, 0.3f, 0.5f * MTH3D_M_xNormVector(&stDirection));

                MTH3D_M_vCopyVector(&stXVect, &GLI_g_stXVect);
                MTH3D_M_vCopyVector(&stYVect, &GLI_g_stYVect);

                if (ulLLink & 1)
                {
                    x1[0] = stMiddle.xX - stXVect.xX - stYVect.xX;
                    x1[1] = stMiddle.xY - stXVect.xY - stYVect.xY;
                    x1[2] = stMiddle.xZ - stXVect.xZ - stYVect.xZ;

                    x2[0] = stMiddle.xX + stXVect.xX - stYVect.xX;
                    x2[1] = stMiddle.xY + stXVect.xY - stYVect.xY;
                    x2[2] = stMiddle.xZ + stXVect.xZ - stYVect.xZ;

                    if (ulSpriteType == 1)
                        GLI_vDrawWorldQuadWithUVsAndAlpha(hVp, x4, x3, x2, x1, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, m_pLightningMat);

                    x3[0] = stYVect.xX + stXVect.xX + stMiddle.xX;
                    x3[1] = stYVect.xY + stXVect.xY + stMiddle.xY;
                    x3[2] = stYVect.xZ + stXVect.xZ + stMiddle.xZ;

                    x4[0] = stMiddle.xX - stXVect.xX + stYVect.xX;
                    x4[1] = stMiddle.xY - stXVect.xY + stYVect.xY;
                    x4[2] = stMiddle.xZ - stXVect.xZ + stYVect.xZ;

                    if (ulLLink == m_ulNbLightnings)
                    {
                        ulSpriteType = 2;
                    }
                    else
                    {
                        ulSpriteType = 1;
                    }

                    GLI_vDrawWorldQuadWithUVsAndAlpha(hVp, x1, x2, x3, x4, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, m_pLightningMat);
                }

                v1.xX = v2.xX;
                v1.xY = v2.xY;
                v1.xZ = v2.xZ;
                ulLLink++;
            }
        }
    }
}

void AGO3_SphericalRadiance::DesInit(void)
{
    m_Finished = 1;
    m_a_hHandle[m_hHandleID] = 0;
}

#define AGO3_M_CREATE_PART(Class) \
    if (!g_bReInitAGO) \
    { \
        hParticle = AGO2_MEM_Alloc(sizeof(Class)); \
        if (hParticle) \
        { \
            p = new (AGO2_MEM_GetPointerFromHandle(hParticle)) Class; \
            AGO3_g_Parts[i] = hParticle; \
            g_ulNumberOfAgos3++; \
            g_hLastAllocatedAGO3 = hParticle; \
        } \
        else \
        { \
            g_hLastAllocatedAGO3 = 0; \
            return; \
        } \
    } \
    else \
    { \
        hParticle = g_dwAGOHandle; \
        p = (Class*)AGO2_MEM_GetPointerFromHandle(hParticle); \
    }

int FUN_004b13f0(void)
{
    unsigned int i;

    for (i = 0; i < 2048; i++)
    {
        if (!AGO3_g_Parts[i])
            break;
    }
    if (i < 2048)
        return i;
    return -1;
}

extern "C" void AGO3_vAddPart(unsigned int PartNumber, MTH3D_tdstVector_* pPosition, MTH3D_tdstVector_* pDirection, GLI_tdstMaterial_* pMat1, float fParam1, MTH3D_tdstVector_* V1, MTH3D_tdstVector_* V2, MTH3D_tdstVector_* V3, float fParam2)
{
    int i;
    unsigned int hParticle;

    i = FUN_004b13f0();
    if (i == -1)
        return;
    switch (PartNumber)
    {
        case 1:
        {
            AGO3_Part* p;

            AGO3_M_CREATE_PART(AGO3_Part);
            if (p)
            {
                p->m_Finished = 0;
                p->m_Position = *pPosition;
                p->m_pMat1 = pMat1;
                p->m_fCreationTime = g_ffFrameTime;
            }
            break;
        }
        case 2:
        {
            AGO3_SimpleSparks* p;

            AGO3_M_CREATE_PART(AGO3_SimpleSparks);
            if (p)
                p->Init(pPosition, pMat1, pDirection, fParam1);
            break;
        }
        case 3:
            break;
        case 4:
        {
            AGO3_GrowingFireBall* p;

            AGO3_M_CREATE_PART(AGO3_GrowingFireBall);
            if (p)
                p->Init(pPosition, pMat1, fParam1);
            break;
        }
        case 5:
        {
            AGO3_Target* p;

            AGO3_M_CREATE_PART(AGO3_Target);
            if (p)
                p->Init(pPosition, pDirection, pMat1, fParam1);
            break;
        }
        case 6:
            AGO_g_WeirdAura = 0;
            break;
        case 7:
        case 8:
            break;
        case 9:
        {
            AGO3_BeamWithUVs* p;

            AGO3_M_CREATE_PART(AGO3_BeamWithUVs);
            if (p)
                p->Init(pPosition, pDirection, pMat1, V1->xX, fParam1);
            break;
        }
        case 10:
        {
            AGO3_GrowingUVAnimatedFireBallMoving* p;

            AGO3_M_CREATE_PART(AGO3_GrowingUVAnimatedFireBallMoving);
            if (p)
                p->Init(pPosition, pDirection, pMat1, fParam1);
            break;
        }
        case 11:
            break;
        case 12:
            if (!AGO3_WaveEnvelopedFist::m_hHandle)
            {
                AGO3_WaveEnvelopedFist* p;

                AGO3_M_CREATE_PART(AGO3_WaveEnvelopedFist);
                if (p)
                {
                    AGO3_WaveEnvelopedFist::m_hHandle = hParticle;
                    p->Init(pPosition, pDirection, pMat1, fParam1);
                }
            }
            else
            {
                ((AGO3_WaveEnvelopedFist*)AGO2_MEM_GetPointerFromHandle(AGO3_WaveEnvelopedFist::m_hHandle))->Init(pPosition, pDirection, pMat1, fParam1);
            }
            break;
        case 13:
        {
            AGO3_ShootSmoke* p;

            AGO3_M_CREATE_PART(AGO3_ShootSmoke);
            if (p)
                p->Init(pPosition, pDirection, pMat1, fParam1);
            break;
        }
        case 14:
            if (!AGO3_WaveEnvelopedFist2::m_hHandle)
            {
                AGO3_WaveEnvelopedFist2* p;

                AGO3_M_CREATE_PART(AGO3_WaveEnvelopedFist2);
                if (p)
                {
                    AGO3_WaveEnvelopedFist2::m_hHandle = hParticle;
                    p->Init(pPosition, pDirection, pMat1, fParam1);
                }
            }
            else
            {
                ((AGO3_WaveEnvelopedFist2*)AGO2_MEM_GetPointerFromHandle(AGO3_WaveEnvelopedFist2::m_hHandle))->Init(pPosition, pDirection, pMat1, fParam1);
            }
            break;
        case 15:
            if (!AGO3_TurningFistSmoke::m_pAGO3_TFS_Object)
            {
                AGO3_TurningFistSmoke* p;

                AGO3_M_CREATE_PART(AGO3_TurningFistSmoke);
                if (p)
                    p->Init(pPosition, pDirection, pMat1, fParam1);
            }
            else
            {
                AGO3_TurningFistSmoke::m_pAGO3_TFS_Object->Init(pPosition, pDirection, pMat1, fParam1);
            }
            break;
        case 16:
            if (!AGO3_FistSmoke::m_hHandle)
            {
                AGO3_FistSmoke* p;

                AGO3_M_CREATE_PART(AGO3_FistSmoke);
                if (p)
                {
                    AGO3_FistSmoke::m_hHandle = hParticle;
                    p->Init(pPosition, pDirection, pMat1, fParam1);
                }
            }
            else
            {
                ((AGO3_FistSmoke*)AGO2_MEM_GetPointerFromHandle(AGO3_FistSmoke::m_hHandle))->Init(pPosition, pDirection, pMat1, fParam1);
            }
            break;
        case 17:
        {
            AGO3_SpriteDurationFade* p;

            AGO3_M_CREATE_PART(AGO3_SpriteDurationFade);
            if (p)
                p->Init(pPosition, pDirection, pMat1, fParam1);
            break;
        }
        case 18:
        {
            AGO3_SpriteZoom* p;

            AGO3_M_CREATE_PART(AGO3_SpriteZoom);
            if (p)
                p->Init(pPosition, pDirection, pMat1, fParam1);
            break;
        }
        case 19:
        {
            AGO3_ScrollMatUV* p;

            AGO3_M_CREATE_PART(AGO3_ScrollMatUV);
            if (p)
                p->Init(pPosition, pDirection, pMat1, fParam1);
            break;
        }
        case 20:
        {
            AGO3_Chain* p;

            AGO3_M_CREATE_PART(AGO3_Chain);
            if (p)
                p->Init(pPosition, pDirection, pMat1, fParam1);
            break;
        }
        case 21:
        {
            AGO3_Smoke* p;

            AGO3_M_CREATE_PART(AGO3_Smoke);
            if (p)
                p->Init(pPosition, pMat1, fParam1);
            break;
        }
        case 22:
        {
            AGO3_HurricaneUpper* p;

            AGO3_M_CREATE_PART(AGO3_HurricaneUpper);
            if (p)
                p->Init(pPosition, pDirection, pMat1, fParam1);
            break;
        }
        case 23:
        {
            AGO3_CanRipple* p;

            AGO3_M_CREATE_PART(AGO3_CanRipple);
            if (p)
                p->Init(pPosition, pDirection, pMat1, fParam1);
            break;
        }
        case 24:
            if (!AGO3_SwirlingBubbles::m_hHandle)
            {
                AGO3_SwirlingBubbles* p;

                AGO3_M_CREATE_PART(AGO3_SwirlingBubbles);
                if (p)
                {
                    AGO3_SwirlingBubbles::m_hHandle = hParticle;
                    p->Init(pPosition, pDirection, pMat1, fParam1);
                }
            }
            else
            {
                ((AGO3_SwirlingBubbles*)AGO2_MEM_GetPointerFromHandle(AGO3_SwirlingBubbles::m_hHandle))->Init(pPosition, pDirection, pMat1, fParam1);
            }
            break;
        case 25:
        {
            int iParam1;
            unsigned int ulHandleID;

            iParam1 = (int)fParam1;
            ulHandleID = iParam1 < 0 ? -iParam1 : iParam1;
            if (iParam1 >= 0 && !AGO3_SphericalRadiance::m_a_hHandle[ulHandleID > 9 ? 0 : ulHandleID])
            {
                AGO3_SphericalRadiance* p;

                AGO3_M_CREATE_PART(AGO3_SphericalRadiance);
                if (p)
                {
                    p->m_hHandleID = ulHandleID > 9 ? 0 : ulHandleID;
                    AGO3_SphericalRadiance::m_a_hHandle[ulHandleID > 9 ? 0 : ulHandleID] = hParticle;
                    p->Init(pPosition, pDirection, pMat1, 1.0f);
                }
            }
            else if (AGO3_SphericalRadiance::m_a_hHandle[ulHandleID > 9 ? 0 : ulHandleID])
            {
                if (iParam1 < 0)
                    ((AGO3_SphericalRadiance*)AGO2_MEM_GetPointerFromHandle(AGO3_SphericalRadiance::m_a_hHandle[ulHandleID > 9 ? 0 : ulHandleID]))->DesInit();
                else
                    ((AGO3_SphericalRadiance*)AGO2_MEM_GetPointerFromHandle(AGO3_SphericalRadiance::m_a_hHandle[ulHandleID > 9 ? 0 : ulHandleID]))->Init(pPosition, pDirection, pMat1, 0.0f);
            }
            break;
        }
        case 26:
        {
            AGO3_LightExplosion* p;

            AGO3_M_CREATE_PART(AGO3_LightExplosion);
            if (p)
                p->Init(pPosition, pDirection, pMat1, fParam1);
            break;
        }
        case 27:
        {
            AGO3_ScoreDisplay* p;

            AGO3_M_CREATE_PART(AGO3_ScoreDisplay);
            if (p)
                p->Init(pPosition, pDirection, pMat1, fParam1);
            break;
        }
        case 28:
            if (!AGO3_DigitalScoreDisplay::m_a_hHandle[0])
            {
                AGO3_DigitalScoreDisplay* p;

                AGO3_M_CREATE_PART(AGO3_DigitalScoreDisplay);
                if (p)
                {
                    p->m_hHandleID = 0;
                    AGO3_DigitalScoreDisplay::m_a_hHandle[0] = hParticle;
                    p->Init(pPosition, pDirection, pMat1, fParam1);
                }
            }
            else
            {
                ((AGO3_DigitalScoreDisplay*)AGO2_MEM_GetPointerFromHandle(AGO3_DigitalScoreDisplay::m_a_hHandle[0]))->Init(pPosition, pDirection, pMat1, fParam1);
            }
            break;
        case 29:
            if (!AGO3_DigitalScoreDisplay::m_a_hHandle[1])
            {
                AGO3_DigitalScoreDisplay* p;

                AGO3_M_CREATE_PART(AGO3_DigitalScoreDisplay);
                if (p)
                {
                    p->m_hHandleID = 1;
                    AGO3_DigitalScoreDisplay::m_a_hHandle[1] = hParticle;
                    p->Init(pPosition, pDirection, pMat1, fParam1);
                }
            }
            else
            {
                ((AGO3_DigitalScoreDisplay*)AGO2_MEM_GetPointerFromHandle(AGO3_DigitalScoreDisplay::m_a_hHandle[1]))->Init(pPosition, pDirection, pMat1, fParam1);
            }
            break;
        case 30:
        {
            AGO3_Snowboard_SnowEffect* p;

            AGO3_M_CREATE_PART(AGO3_Snowboard_SnowEffect);
            if (p)
                p->Init(pPosition, pDirection, pMat1, fParam1);
            break;
        }
        case 31:
        {
            AGO3_SpriteDurationFade2* p;

            AGO3_M_CREATE_PART(AGO3_SpriteDurationFade2);
            if (p)
                p->Init(pPosition, pDirection, pMat1, fParam1);
            break;
        }
        case 32:
        {
            AGO3_CustomRipple* p;

            AGO3_M_CREATE_PART(AGO3_CustomRipple);
            if (p)
                p->Init(pPosition, pDirection, pMat1, fParam1);
            break;
        }
        case 33:
        {
            AGO3_OrientedTarget* p;

            AGO3_M_CREATE_PART(AGO3_OrientedTarget);
            if (p)
                p->Init(pPosition, pDirection, pMat1, fParam1);
            break;
        }
        case 34:
            if (!AGO3_Transition::m_hHandle)
            {
                AGO3_Transition* p;

                AGO3_M_CREATE_PART(AGO3_Transition);
                if (p)
                {
                    AGO3_Transition::m_hHandle = hParticle;
                    p->Init(pPosition);
                }
            }
            else
            {
                ((AGO3_Transition*)AGO2_MEM_GetPointerFromHandle(AGO3_Transition::m_hHandle))->Init(pPosition);
            }
            break;
        case 999:
            if (!AGO3_LinkChainComputing::m_hHandle)
            {
                AGO3_LinkChainComputing* p;

                AGO3_M_CREATE_PART(AGO3_LinkChainComputing);
                if (p)
                {
                    AGO3_LinkChainComputing::m_hHandle = hParticle;
                    p->Init(pPosition, pDirection, pMat1, fParam1);
                }
            }
            else
            {
                ((AGO3_LinkChainComputing*)AGO2_MEM_GetPointerFromHandle(AGO3_LinkChainComputing::m_hHandle))->Init(pPosition, pDirection, pMat1, fParam1);
            }
            break;
    }
}

unsigned int AGO3_dwGetLastHandle(void)
{
    return g_hLastAllocatedAGO3;
}

extern "C" void AGO3_vKill(int iHandle)
{
    AGO3_Part* pPart;
    int i;

    for (i = 0; i < 2048; i++)
    {
        if (AGO3_g_Parts[i] == iHandle)
        {
            pPart = (AGO3_Part*)AGO2_MEM_GetPointerFromHandle(AGO3_g_Parts[i]);
            if (pPart && pPart->Kill_Enabled())
                pPart->m_Finished = 1;
            break;
        }
    }
}

extern "C" void AGO3_ReInit(unsigned int dwHandle, unsigned int dwPartNumber, MTH3D_tdstVector_* pPosition, MTH3D_tdstVector_* pDirection, GLI_tdstMaterial_* pMat1, float fParameter)
{
    int i;

    g_dwAGOHandle = 0;
    for (i = 0; i < 2048; i++)
    {
        if (AGO3_g_Parts[i] == dwHandle)
        {
            g_bReInitAGO = 1;
            g_dwAGOHandle = dwHandle;
            AGO3_vAddPart(dwPartNumber - 10000, pPosition, pDirection, pMat1, fParameter, NULL, NULL, NULL, 0.0f);
            g_bReInitAGO = 0;
            break;
        }
    }
}

void AGO3_LinkChainComputing::DesInit(void)
{
    m_hHandle = 0;
    m_Finished = 1;
}
