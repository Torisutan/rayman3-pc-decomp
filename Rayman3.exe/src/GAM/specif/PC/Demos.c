#include "GAM.h"
#include "MAT.h"
#include "ago.h"
#include "SPO.h"
#include "SND.h"
#include "TMR.h"
#include "PLD.h"

#include "AI.h"

#include "MTH.h"

void DEMO_fn_vReadAndTreatAllExtendedFlag(unsigned short Demo_Flag);
void fn_vDemoReadCompressedTransform(struct tdstDemoCompressedTransform_* _p_stCompressedTransform);
extern unsigned char *g_aRemindedMoveModule[];
extern int g_iNbMoveModule;
extern int gl_DEMO_ConstantSpeed;
extern unsigned long gl_DEMO_NumberOfFrames;

extern unsigned long gl_DEMO_CurrentFrame;
extern unsigned long g_ulDEMO_ElapsedDemoTimerCount;
extern unsigned long g_ulDEMO_StartDEMO_EngineTimerCount;
extern unsigned char *gp_DEMO_AllocatedMemory;
extern unsigned char *gp_DEMO_CurrentPosInMemory;
extern unsigned short g_DEMO_FirstInitFlag;
extern unsigned short g_DEMO_AutoPlay;
extern unsigned short g_DEMO_LoadDemo;
extern char g_szDemoToLoad[];
extern int g_bTestInputDuringDemo;
extern int g_as32DemoAGOTable[32];

extern int g_iNbFramesToWaitBeforePlaying;
extern char g_szMapNameToLoadWhenDemoFinished[20];

#define DEMO_FLAG_NEW_ENGINE_FRAME      0x0001
#define DEMO_FLAG_STATE_CHANGE          0x0002
#define DEMO_FLAG_FRAME_CHANGE          0x0004
#define DEMO_FLAG_TRANSPARENCY_CHANGE   0x0008
#define DEMO_FLAG_TRANSLATION_COMPLETE  0x0010
#define DEMO_FLAG_TRANSLATION_DELTA     0x0020
#define DEMO_FLAG_4DXFORM_COMPLETE      0x0040
#define DEMO_FLAG_4DXFORM_DELTA         0x0080
#define DEMO_FLAG_ACTIVATE              0x0100
#define DEMO_FLAG_DESACTIVATE           0x0200
#define DEMO_FLAG_ACTIVATE_CANAL        0x0400
#define DEMO_FLAG_DESACTIVATE_CANAL     0x0800
#define DEMO_FLAG_IS_AN_ALWAYS          0x1000
#define DEMO_FLAG_COMPRESS_ACTOR_NUMBER 0x2000
#define DEMO_FLAG_EXTENDED              0x8000

#define DEMO_M_bTestFlag(_uwFlag, _eFlag) (((_uwFlag) & (_eFlag)) == (_eFlag) ? OutputDebugStringA(#_eFlag "\n"), 1 : 0)

void FUN_0044e8c0(void);

__inline float MTH4D_fn_xSqrVector(struct MTH4D_tdstVector_ *_p_stVector)
{
    float xX, xY, xZ;
    float xResult;

    xX = _p_stVector->xX;
    xY = _p_stVector->xY;
    xZ = _p_stVector->xZ;
    xResult = MTH_M_xAdd(MTH_M_xAdd(MTH_M_xSqr(xX), MTH_M_xSqr(xY)), MTH_M_xSqr(xZ));
    return xResult;
}

__inline void MTH4D_vCrossProductVector(struct MTH4D_tdstVector_ *_p_stDest, struct MTH4D_tdstVector_ *_p_stA, struct MTH4D_tdstVector_ *_p_stB)
{
    _p_stDest->xX = MTH_M_xMulSubMul(_p_stA->xY, _p_stB->xZ, _p_stA->xZ, _p_stB->xY);
    _p_stDest->xY = MTH_M_xMulSubMul(_p_stA->xZ, _p_stB->xX, _p_stA->xX, _p_stB->xZ);
    _p_stDest->xZ = MTH_M_xMulSubMul(_p_stA->xX, _p_stB->xY, _p_stA->xY, _p_stB->xX);
    _p_stDest->xW = 1.0f;
}

__inline void MTH4D_vMulScalarVector(struct MTH4D_tdstVector_ *_p_stDest, float _xScalar, struct MTH4D_tdstVector_ *_p_stVector)
{
    MTH3D_M_vMulScalarVector(_p_stDest, _xScalar, _p_stVector);
    _p_stDest->xW = 1.0f;
}

short fn_sCompressNumber(float xValue)
{
    char szBuffer[80];
    unsigned int ulValue;
    unsigned int sign_bit;
    int expf;
    unsigned int mantissa;

    ulValue = *(unsigned int *)&xValue;
    sign_bit = ulValue & 0x80000000;
    mantissa = ulValue & 0x7FFFFF;
    expf = (ulValue >> 23) & 0xFF;
    if (expf != 0)
    {
        expf -= 0x7F;
        if (expf < -15)
        {
            sprintf(szBuffer, "float abs val too small to be compressed %f -> 0\n", xValue);
            OutputDebugString(szBuffer);
            expf = -15;
            mantissa = 1;
        }
        else if (expf > 16)
        {
            expf = 16;
            mantissa = 0x3FF;
        }
        expf += 15;
        expf <<= 10;
    }
    ulValue = (mantissa >> 13);
    ulValue |= (sign_bit >> 16);
    ulValue |= expf;
    return (short)ulValue;
}

float FUN_0044b800(short sValue)
{
    unsigned int ulValue;
    unsigned int sign_bit;
    int expf;
    unsigned int mantissa;

    sign_bit = sValue & 0xFFFF8000;
    expf = (sValue >> 10) & 0x1F;
    mantissa = sValue & 0x3FF;
    sign_bit <<= 16;
    if (expf != 0)
    {
        expf += 0x70;
        expf <<= 23;
    }
    ulValue = (mantissa << 13);
    ulValue |= expf;
    ulValue |= sign_bit;
    return *(float *)&ulValue;
}

void fn_vDecompressVector(struct MTH3D_tdstVector_ *_p_stVector, signed char *_p_cCompressedVector, struct MTH3D_tdstVector_ *_p_stPreviousVector)
{
    _p_stVector->xX = _p_stPreviousVector->xX + _p_cCompressedVector[0] / 128.0f;
    _p_stVector->xY = _p_stPreviousVector->xY + _p_cCompressedVector[1] / 128.0f;
    _p_stVector->xZ = _p_stPreviousVector->xZ + _p_cCompressedVector[2] / 128.0f;
}

void DEMO_fn_vPrepareForReadNow(void)
{
    gp_DEMO_CurrentPosInMemory = gp_DEMO_AllocatedMemory;
    gl_DEMO_CurrentFrame = 0;
    OutputDebugStringA("PLAY DEMO\n");
    g_ulDEMO_ElapsedDemoTimerCount = 0;
    g_ulDEMO_StartDEMO_EngineTimerCount = g_stEngineStructure.stEngineTimer.ulCurrentTimerCount;
}

void DEMO_fn_vPrepareForRead(int _iNbFramesToWait)
{
    g_DEMO_KeybTest = 2;
    if (_iNbFramesToWait == 0)
        DEMO_fn_vPrepareForReadNow();
    else
        g_iNbFramesToWaitBeforePlaying = _iNbFramesToWait;
}

void DEMO_fn_vCloseFirstInit(void)
{
    g_DEMO_FirstInitFlag = 0;
}

char *DEMO_fn_pcBuildDemoPath(char *szFilename)
{
    unsigned int lSubMapNumber = ((unsigned int)fn_lGetSubMapNumber() & 0xFFFF0000) >> 16;

    if (lSubMapNumber == 0)
        sprintf(szFilename, "Demos\\%s\\", fn_p_szGetLevelName());
    else
        sprintf(szFilename, "Demos\\%s\\%02d\\", fn_p_szGetLevelName(), lSubMapNumber);
    return szFilename + strlen(szFilename);
}

void FUN_0044c6c0(void)
{
    g_DEMO_AutoPlay = 0;
    fn_vChangeEngineMode(2);
}

void DEMO_fn_vAskToLoadDemo(char *pcDemoName)
{
    strcpy(g_szDemoToLoad, pcDemoName);
    g_DEMO_LoadDemo = 1;
}

void DEMO_fn_vLoadDemoIfNeeded(void)
{
    if (g_DEMO_LoadDemo)
    {
        DEMO_fn_vLoadFromFile(g_szDemoToLoad);
        g_DEMO_LoadDemo = 0;
    }
}

void DEMO_fn_vSetTestInputDuringDemo(int _bTestInput)
{
    g_bTestInputDuringDemo = _bTestInput;
}

void DEMO_fn_vSetMapToLoadWhenDemoFinished(char *_szMapName)
{
    strncpy(g_szMapNameToLoadWhenDemoFinished, _szMapName, 20);
    g_szMapNameToLoadWhenDemoFinished[19] = 0;
}

int FUN_0044c760(int lIndex)
{
    return g_as32DemoAGOTable[lIndex];
}

void FUN_0044c770(int lValue, int lIndex)
{
    g_as32DemoAGOTable[lIndex] = lValue;
}

struct tdstState_ *FUN_0044c780(struct HIE_tdstSuperObject_ *hSO, int lIndex)
{
    struct tdstState_ *h_State;
    struct tdstFamilyList_ *h_Family = hSO->hLinkedObject.p_stCharacter->h_3dData->h_Family;

    if (lIndex < LST2_M_StaticGetNumberOfElements(&h_Family->hForStateArray))
    {
        h_State = LST2_M_StaticGetFirstElement(&h_Family->hForStateArray);
        for (; lIndex > 0; lIndex--)
            h_State = LST2_M_StaticGetNextElement(h_State);
        return h_State;
    }
    return NULL;
}

void DEMO_fn_vReadAndChangeActivationDesactivation(struct HIE_tdstSuperObject_* hSO)
{
    unsigned short wSO_Number;
    unsigned short Demo_Flag;
    struct tdstEngineObject_* p_stObj;
    unsigned char ucChannelNumber;
    struct HIE_tdstSuperObject_* hChannelSO;

    wSO_Number = 0;
    Demo_Flag = 0;
    if (g_DEMO_KeybTest == 2)
    {
        memcpy(&Demo_Flag, gp_DEMO_CurrentPosInMemory, 2);
        gp_DEMO_CurrentPosInMemory += 2;
        memcpy(&wSO_Number, gp_DEMO_CurrentPosInMemory, 2);
        gp_DEMO_CurrentPosInMemory += 2;
        p_stObj = hSO->hLinkedObject.p_stCharacter;
        if (DEMO_M_bTestFlag(Demo_Flag, DEMO_FLAG_ACTIVATE))
        {
            p_stObj->h_StandardGame->ucMiscFlags |= 4;
            PLA_fn_bDoAnimPlayerForCharacter(hSO, 0, 0);
        }
        if (DEMO_M_bTestFlag(Demo_Flag, DEMO_FLAG_DESACTIVATE))
        {
            p_stObj->h_StandardGame->ucMiscFlags &= ~4;
            PLA_fn_vDesInitAllChildOfCharacter(hSO, p_stObj);
        }
        if (DEMO_M_bTestFlag(Demo_Flag, DEMO_FLAG_ACTIVATE_CANAL))
        {
            memcpy(&ucChannelNumber, gp_DEMO_CurrentPosInMemory, 1);
            gp_DEMO_CurrentPosInMemory += 1;
            hChannelSO = hSO->hLinkedObject.p_stCharacter->h_3dData->hArrayOfChannels ? hSO->hLinkedObject.p_stCharacter->h_3dData->hArrayOfChannels[ucChannelNumber].hSupObject : NULL;
            if (hChannelSO)
                hChannelSO->ulFlags &= ~0x83;
        }
        if (DEMO_M_bTestFlag(Demo_Flag, DEMO_FLAG_DESACTIVATE_CANAL))
        {
            memcpy(&ucChannelNumber, gp_DEMO_CurrentPosInMemory, 1);
            gp_DEMO_CurrentPosInMemory += 1;
            hChannelSO = hSO->hLinkedObject.p_stCharacter->h_3dData->hArrayOfChannels ? hSO->hLinkedObject.p_stCharacter->h_3dData->hArrayOfChannels[ucChannelNumber].hSupObject : NULL;
            if (hChannelSO)
                hChannelSO->ulFlags |= 0x83;
        }
    }
}

void DEMO_fn_vReadAlwaysActivationDesactivation(struct HIE_tdstSuperObject_* hSO)
{
    unsigned short wSO_Number;
    struct MAT_tdstTransformation_ p_stPosMatrix;
    struct MTH3D_tdstVector_ stTempVector;
    int otObjectModelType;
    unsigned short Demo_Flag;
    short wAlwaysNumber;

    wSO_Number = 0;
    Demo_Flag = 0;
    MAT_fn_vSetIdentity(&p_stPosMatrix);
    printf("DEMO_fn_vReadAlwaysActivationDesactivation(0x%08x)\n", hSO);
    if (g_DEMO_KeybTest == 2)
    {
        memcpy(&Demo_Flag, gp_DEMO_CurrentPosInMemory, 2);
        gp_DEMO_CurrentPosInMemory += 2;
        memcpy(&wSO_Number, gp_DEMO_CurrentPosInMemory, 2);
        gp_DEMO_CurrentPosInMemory += 2;
        memcpy(&wAlwaysNumber, gp_DEMO_CurrentPosInMemory, 2);
        gp_DEMO_CurrentPosInMemory += 2;
        if (DEMO_M_bTestFlag(Demo_Flag, DEMO_FLAG_ACTIVATE))
        {
            memcpy(&otObjectModelType, gp_DEMO_CurrentPosInMemory, 4);
            gp_DEMO_CurrentPosInMemory += 4;
            memcpy(&stTempVector, gp_DEMO_CurrentPosInMemory, 12);
            gp_DEMO_CurrentPosInMemory += 12;
            printf("activate\n");
            MAT_M_vSetTranslation(&p_stPosMatrix, &stTempVector);
            fn_p_stDemoAllocateAlways(otObjectModelType, gp_stDynamicWorld, MC_fn_hGetCharacterInMainCharacterNode(MC_fn_hGetFirstMainCharNode()), 0, &p_stPosMatrix, wAlwaysNumber);
            hSO->hLinkedObject.p_stCharacter->h_StandardGame->ucMiscFlags |= 2;
        }
        if (DEMO_M_bTestFlag(Demo_Flag, DEMO_FLAG_DESACTIVATE))
        {
            printf("desactivate\n");
            fn_vKillEngineObjectOrAlwaysByPointer(hSO->hLinkedObject.p_stCharacter);
        }
    }
}

void FUN_0044de70(struct MTH4D_tdstMatrix_ *p_stMatrix)
{
    MTH4D_vMulScalarVector(&p_stMatrix->stCol_0, 1.0f / MTH_M_xSqrt(MTH4D_fn_xSqrVector(&p_stMatrix->stCol_0)), &p_stMatrix->stCol_0);
    MTH4D_vMulScalarVector(&p_stMatrix->stCol_1, 1.0f / MTH_M_xSqrt(MTH4D_fn_xSqrVector(&p_stMatrix->stCol_1)), &p_stMatrix->stCol_1);
    MTH4D_vCrossProductVector(&p_stMatrix->stCol_2, &p_stMatrix->stCol_0, &p_stMatrix->stCol_1);
    MTH4D_vCrossProductVector(&p_stMatrix->stCol_1, &p_stMatrix->stCol_2, &p_stMatrix->stCol_0);
}

struct tdstDemoSOList_ *DEMO_p_stFindSO(struct HIE_tdstSuperObject_ *_hSuperObject)
{
    struct tdstDemoSOList_ *p_stListElement;

    for (p_stListElement = g_hDemoSOList->hFirstElementSLk; p_stListElement != NULL; p_stListElement = p_stListElement->hNextBrotherSLk)
        if (p_stListElement->hCharacterSupObject == _hSuperObject)
            return p_stListElement;
    return NULL;
}

unsigned char DEMO_fn_bUpdateDynamicHierarchy(void)
{
    unsigned long ulDEMO_ElapsedEngineTimerCount;
    int iEndOfUpdate;
    int iNewFrameInRecord;
    int iLate;
    unsigned short Demo_Flag;
    unsigned short wSO_Number;
    unsigned char ucSO_Number;
    unsigned char ucChannelNumber;
    int bSuperimposedSO;
    int i;
    int ii;
    unsigned char *p_cCurrentDemoPosition;
    struct tdstDemoSOList_ *p_stListElement;
    struct tdstEngineObject_ *p_stObj;
    struct tdstDemoCompressedTransform_ stCompressedTransform;
    struct MTH3D_tdstVector_ stTranslationVector;
    struct HIE_tdstSuperObject_ *hChild;
    struct MAT_tdstTransformation_ *hMatrix;

    if (g_iNbFramesToWaitBeforePlaying)
    {
        if (--g_iNbFramesToWaitBeforePlaying == 0)
            DEMO_fn_vPrepareForReadNow();
        return 1;
    }

    if (gl_DEMO_CurrentFrame >= gl_DEMO_NumberOfFrames || (g_bTestInputDuringDemo && gl_DEMO_CurrentFrame > 60))
    {
        FUN_0044e8c0();
        if (g_szMapNameToLoadWhenDemoFinished[0])
        {
            GAM_fn_vAskToChangeLevel(g_szMapNameToLoadWhenDemoFinished, 0);
            g_szMapNameToLoadWhenDemoFinished[0] = 0;
        }
        return 0;
    }

    ulDEMO_ElapsedEngineTimerCount = g_stEngineStructure.stEngineTimer.ulCurrentTimerCount - g_ulDEMO_StartDEMO_EngineTimerCount;
    if (!gl_DEMO_ConstantSpeed && g_ulDEMO_ElapsedDemoTimerCount > ulDEMO_ElapsedEngineTimerCount)
        TMR_fn_wWait(g_ulDEMO_ElapsedDemoTimerCount - ulDEMO_ElapsedEngineTimerCount);
    do
    {
        memcpy(&Demo_Flag, gp_DEMO_CurrentPosInMemory, 2);
        if (DEMO_M_bTestFlag(Demo_Flag, DEMO_FLAG_EXTENDED))
        {
            DEMO_fn_vReadAndTreatAllExtendedFlag(Demo_Flag);
        }
        else
        {
            if (DEMO_M_bTestFlag(Demo_Flag, DEMO_FLAG_COMPRESS_ACTOR_NUMBER))
            {
                memcpy(&ucSO_Number, gp_DEMO_CurrentPosInMemory + 2, 1);
                wSO_Number = ucSO_Number;
            }
            else
                memcpy(&wSO_Number, gp_DEMO_CurrentPosInMemory + 2, 2);
            if (wSO_Number < 0x4000)
                bSuperimposedSO = 0;
            else
            {
                bSuperimposedSO = 1;
                wSO_Number -= 0x4000;
            }
            LST2_M_StaticGetElementNumber(g_hDemoSOList, p_stListElement, wSO_Number, i);
            if (bSuperimposedSO)
                HIE_fn_SO_vSetSuperimposedFlag(p_stListElement->hCharacterSupObject);
            if (DEMO_M_bTestFlag(Demo_Flag, DEMO_FLAG_ACTIVATE) || DEMO_M_bTestFlag(Demo_Flag, DEMO_FLAG_DESACTIVATE) || DEMO_M_bTestFlag(Demo_Flag, DEMO_FLAG_ACTIVATE_CANAL) || DEMO_M_bTestFlag(Demo_Flag, DEMO_FLAG_DESACTIVATE_CANAL))
            {
                if (DEMO_M_bTestFlag(Demo_Flag, DEMO_FLAG_IS_AN_ALWAYS))
                    DEMO_fn_vReadAlwaysActivationDesactivation(p_stListElement->hCharacterSupObject);
                else
                    DEMO_fn_vReadAndChangeActivationDesactivation(p_stListElement->hCharacterSupObject);
            }
            else if (p_stListElement->hCharacterSupObject->ulTypeOfLinkedObject == 2)
            {
                p_stObj = p_stListElement->hCharacterSupObject->hLinkedObject.p_stCharacter;
                p_stObj->h_StandardGame->ucMiscFlags |= 4;
                p_stObj->h_StandardGame->ulLastTrame = g_stEngineStructure.stEngineTimer.ulTrameNumber - 1;
                fn_vTreatCharactersInSector(p_stListElement->hCharacterSupObject);
            }
        }
        if (gl_DEMO_CurrentFrame >= gl_DEMO_NumberOfFrames)
            break;
        iNewFrameInRecord = !DEMO_M_bTestFlag(Demo_Flag, DEMO_FLAG_EXTENDED) && DEMO_M_bTestFlag(Demo_Flag, DEMO_FLAG_NEW_ENGINE_FRAME);
        iLate = !gl_DEMO_ConstantSpeed && g_ulDEMO_ElapsedDemoTimerCount < ulDEMO_ElapsedEngineTimerCount;
        iEndOfUpdate = iNewFrameInRecord && !iLate;
        if (iNewFrameInRecord && !iEndOfUpdate)
        {
            AGO_vClearUnwanted110AGOsForDemos();
            SND_fn_vSynchroSound();
            g_iNbMoveModule = 0;
        }
    } while (!iEndOfUpdate);

    memset(&stTranslationVector, 0, 12);
    p_cCurrentDemoPosition = gp_DEMO_CurrentPosInMemory;
    for (ii = 0; ii < g_iNbMoveModule; ii++)
    {
        gp_DEMO_CurrentPosInMemory = g_aRemindedMoveModule[ii];
        memcpy(&Demo_Flag, gp_DEMO_CurrentPosInMemory, 2);
        gp_DEMO_CurrentPosInMemory += 2;
        Demo_Flag &= 0x7FFF;
        memcpy(&wSO_Number, gp_DEMO_CurrentPosInMemory, 2);
        gp_DEMO_CurrentPosInMemory += 2;
        memcpy(&ucChannelNumber, gp_DEMO_CurrentPosInMemory, 1);
        gp_DEMO_CurrentPosInMemory += 1;
        if (Demo_Flag == 8)
        {
            memcpy(&stTranslationVector, gp_DEMO_CurrentPosInMemory, 12);
            gp_DEMO_CurrentPosInMemory += 12;
        }
        else if (Demo_Flag == 0x1A)
            fn_vDemoReadCompressedTransform(&stCompressedTransform);
        LST2_M_StaticGetElementNumber(g_hDemoSOList, p_stListElement, wSO_Number, i);
        hChild = p_stListElement->hCharacterSupObject->hLinkedObject.p_stCharacter->h_3dData->hArrayOfChannels ? p_stListElement->hCharacterSupObject->hLinkedObject.p_stCharacter->h_3dData->hArrayOfChannels[ucChannelNumber].hSupObject : NULL;
        if (hChild)
        {
            hMatrix = hChild->hLocalMatrix;
            if (Demo_Flag != 9)
            {
                if (Demo_Flag == 0x1A)
                    fn_vDecompressTransform(hMatrix, &stCompressedTransform);
                else
                    MAT_M_vSetTranslation(hMatrix, &stTranslationVector);
            }
            HIE_fn_vInvalidateOneGlobalMatrix(hChild);
            for (hChild = p_stListElement->hCharacterSupObject->hFirstElementDyn; hChild; hChild = hChild->hNextBrotherDyn)
                HIE_fn_vInvalidateHierarchy(hChild);
            HIE_fn_vRefreshHierarchy(p_stListElement->hCharacterSupObject);
        }
    }
    gp_DEMO_CurrentPosInMemory = p_cCurrentDemoPosition;
    g_iNbMoveModule = 0;
    OutputDebugStringA("------------\n");
    return 1;
}

void FUN_0044e8c0(void)
{
    g_DEMO_KeybTest = 0;
    OutputDebugStringA("DEMO STOP    NORMAL PLAY\n");
    if (g_DEMO_AutoPlay == 1)
        FUN_0044c6c0();
    fn_vReinitTheMap();
}

void DEMO_fn_vDesInitGame(void)
{
    g_hDemoSOList = NULL;
}
