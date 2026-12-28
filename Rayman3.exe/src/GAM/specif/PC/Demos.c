#include <stdio.h>
#include "GAM.h"
#include "MAT.h"
#include "POS.h"
#include "ago.h"
#include "SPO.h"
#include "SND.h"
#include "TMR.h"
#include "PLD.h"

#include "AI.h"

#include "MTH.h"
#include "GLI.h"
#include "TXT.h"
#include "GLI/Specif/PC_TextureFormat.h"

extern char g_szCDRomPath[];

__inline void MTH4D_vSetVector(struct MTH4D_tdstVector_ *_p_stDest, float _xX, float _xY, float _xZ, float _xW);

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

void GLI_fn_SinusEffect_vSetFreq( long _lXFreq, long _lYFreq, long _lZFreq );
void *__cdecl Mmg_fn_p_vGiveTheBeginingAddress(unsigned short uwModuleBlockId);

struct tdstDemoSOList_ *DEMO_p_stFindSO(struct HIE_tdstSuperObject_ *_hSuperObject);
void FUN_0044e8c0(void);

int gl_DEMO_ConstantSpeed = 0;
unsigned char *gp_DEMO_AllocatedMemory = NULL;
unsigned char *gp_DEMO_CurrentPosInMemory = NULL;
unsigned long gl_DEMO_NumberOfFrames = 0;
unsigned long gl_DEMO_CurrentFrame = 0;
unsigned long g_ulDEMO_ElapsedDemoTimerCount = 0;
struct LST2_tdstAnchorToDEMO_tdxHandleToDemoSOElementOpt* g_hDemoSOList = NULL;
int g_iNbMoveModule = 0;
unsigned short g_DEMO_KeybTest = 0;
int g_iNbFramesToWaitBeforePlaying = 0;
unsigned short g_DEMO_FirstInitFlag = 0;
unsigned short g_DEMO_AutoPlay = 0;
unsigned short g_DEMO_LoadDemo = 0;
int g_bTestInputDuringDemo = 0;
int g_as32DemoAGOTable[32];
char g_szDemoToLoad[20];
char g_szMapNameToLoadWhenDemoFinished[20];
unsigned char *g_aRemindedMoveModule[20];
unsigned long g_ulDEMO_StartDEMO_EngineTimerCount;
struct HIE_tdstSuperObject_* gp_stDynamicWorld;

__inline short fn_sCompressNumber(float xValue)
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

void fn_vDecompressTransform(struct MAT_tdstTransformation_ *_p_stMatrix, struct tdstDemoCompressedTransform_ *_p_stCompressedTransform)
{
    short *p_coef;
    struct MTH4D_tdstVector_ *p_stVector;

    _p_stMatrix->eType = _p_stCompressedTransform->uwType;
    p_coef = _p_stCompressedTransform->a_sCoef;
    p_stVector = &_p_stMatrix->stTransformMatrix.stCol_0;
    MTH4D_vSetVector(p_stVector, fn_fUncompressNumber(p_coef[0]), fn_fUncompressNumber(p_coef[1]), fn_fUncompressNumber(p_coef[2]), fn_fUncompressNumber(p_coef[3]));
    p_coef += 4;
    p_stVector = &_p_stMatrix->stTransformMatrix.stCol_1;
    MTH4D_vSetVector(p_stVector, fn_fUncompressNumber(p_coef[0]), fn_fUncompressNumber(p_coef[1]), fn_fUncompressNumber(p_coef[2]), fn_fUncompressNumber(p_coef[3]));
    p_coef += 4;
    p_stVector = &_p_stMatrix->stTransformMatrix.stCol_2;
    MTH4D_vSetVector(p_stVector, fn_fUncompressNumber(p_coef[0]), fn_fUncompressNumber(p_coef[1]), fn_fUncompressNumber(p_coef[2]), fn_fUncompressNumber(p_coef[3]));
    p_coef += 4;
    p_stVector = &_p_stMatrix->stTransformMatrix.stCol_3;
    MTH4D_vSetVector(p_stVector, fn_fUncompressNumber(p_coef[0]), fn_fUncompressNumber(p_coef[1]), fn_fUncompressNumber(p_coef[2]), fn_fUncompressNumber(p_coef[3]));
    p_coef += 4;
    p_stVector = &_p_stMatrix->stScaleVector;
    MTH4D_vSetVector(p_stVector, fn_fUncompressNumber(p_coef[0]), fn_fUncompressNumber(p_coef[1]), fn_fUncompressNumber(p_coef[2]), fn_fUncompressNumber(p_coef[3]));
}

__inline float fn_fUncompressNumber(short sValue)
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

__inline void MTH4D_vMulScalarVector(struct MTH4D_tdstVector_ *_p_stDest, float _xScalar, struct MTH4D_tdstVector_ *_p_stVector)
{
    MTH3D_M_vMulScalarVector(_p_stDest, _xScalar, _p_stVector);
    _p_stDest->xW = 1.0f;
}

void fn_vDemoReadCompressedTransform(struct tdstDemoCompressedTransform_* _p_stCompressedTransform)
{
    short *p_coef;

    memset(_p_stCompressedTransform, 0, sizeof(struct tdstDemoCompressedTransform_));
    p_coef = _p_stCompressedTransform->a_sCoef;
    memcpy(&_p_stCompressedTransform->uwType, gp_DEMO_CurrentPosInMemory, 2);
    gp_DEMO_CurrentPosInMemory += 2;
    switch (_p_stCompressedTransform->uwType)
    {
    case 1:
        p_coef[0] = p_coef[5] = p_coef[10] = p_coef[15] = p_coef[16] = p_coef[17] = p_coef[18] = p_coef[19] = 0x3C00;
        break;
    case 2:
        p_coef[0] = p_coef[5] = p_coef[10] = p_coef[15] = p_coef[16] = p_coef[17] = p_coef[18] = p_coef[19] = 0x3C00;
        memcpy(&_p_stCompressedTransform->a_sCoef[12], gp_DEMO_CurrentPosInMemory, 6);
        gp_DEMO_CurrentPosInMemory += 6;
        break;
    case 3:
        memcpy(&_p_stCompressedTransform->a_sCoef[12], gp_DEMO_CurrentPosInMemory, 6);
        gp_DEMO_CurrentPosInMemory += 6;
        _p_stCompressedTransform->a_sCoef[15] = 0x3C00;
        memcpy(p_coef, gp_DEMO_CurrentPosInMemory, 2);
        gp_DEMO_CurrentPosInMemory += 2;
        p_coef[0] = p_coef[5] = p_coef[10] = p_coef[15] = p_coef[16] = p_coef[17] = p_coef[18] = p_coef[19] = p_coef[0];
        break;
    case 4:
        memcpy(&_p_stCompressedTransform->a_sCoef[12], gp_DEMO_CurrentPosInMemory, 6);
        gp_DEMO_CurrentPosInMemory += 6;
        _p_stCompressedTransform->a_sCoef[15] = 0x3C00;
        memcpy(&p_coef[16], gp_DEMO_CurrentPosInMemory, 6);
        gp_DEMO_CurrentPosInMemory += 6;
        p_coef[0] = p_coef[16];
        p_coef[5] = p_coef[17];
        p_coef[10] = p_coef[18];
        break;
    case 5:
    {
        struct MTH4D_tdstMatrix_ stMatrix;
        struct MTH4D_tdstVector_ *p_stVector;
        float xTemp;

        memcpy(&_p_stCompressedTransform->a_sCoef[12], gp_DEMO_CurrentPosInMemory, 6);
        gp_DEMO_CurrentPosInMemory += 6;
        _p_stCompressedTransform->a_sCoef[15] = 0x3C00;
        memcpy(p_coef, gp_DEMO_CurrentPosInMemory, 8);
        gp_DEMO_CurrentPosInMemory += 8;
        MAT_fn_vQuatToMatrix(&stMatrix, fn_fUncompressNumber(p_coef[0]), fn_fUncompressNumber(p_coef[1]), fn_fUncompressNumber(p_coef[2]), fn_fUncompressNumber(p_coef[3]));
        p_coef = _p_stCompressedTransform->a_sCoef;
        p_stVector = &stMatrix.stCol_0;
        xTemp = p_stVector->xX;
        *p_coef++ = fn_sCompressNumber(xTemp);
        xTemp = p_stVector->xY;
        *p_coef++ = fn_sCompressNumber(xTemp);
        xTemp = p_stVector->xZ;
        *p_coef++ = fn_sCompressNumber(xTemp);
        xTemp = p_stVector->xW;
        *p_coef++ = fn_sCompressNumber(xTemp);
        p_stVector = &stMatrix.stCol_1;
        xTemp = p_stVector->xX;
        *p_coef++ = fn_sCompressNumber(xTemp);
        xTemp = p_stVector->xY;
        *p_coef++ = fn_sCompressNumber(xTemp);
        xTemp = p_stVector->xZ;
        *p_coef++ = fn_sCompressNumber(xTemp);
        xTemp = p_stVector->xW;
        *p_coef++ = fn_sCompressNumber(xTemp);
        p_stVector = &stMatrix.stCol_2;
        xTemp = p_stVector->xX;
        *p_coef++ = fn_sCompressNumber(xTemp);
        xTemp = p_stVector->xY;
        *p_coef++ = fn_sCompressNumber(xTemp);
        xTemp = p_stVector->xZ;
        *p_coef++ = fn_sCompressNumber(xTemp);
        xTemp = p_stVector->xW;
        *p_coef++ = fn_sCompressNumber(xTemp);
        p_coef = _p_stCompressedTransform->a_sCoef;
        p_coef[16] = p_coef[17] = p_coef[18] = p_coef[19] = 0x3C00;
        break;
    }
    case 6:
    {
        struct MTH4D_tdstMatrix_ stMatrix;
        float xScale;
        struct MTH4D_tdstVector_ *p_stVector;
        float xTemp;

        memcpy(&_p_stCompressedTransform->a_sCoef[12], gp_DEMO_CurrentPosInMemory, 6);
        gp_DEMO_CurrentPosInMemory += 6;
        _p_stCompressedTransform->a_sCoef[15] = 0x3C00;
        memcpy(&_p_stCompressedTransform->a_sCoef[16], gp_DEMO_CurrentPosInMemory, 2);
        gp_DEMO_CurrentPosInMemory += 2;
        memcpy(p_coef, gp_DEMO_CurrentPosInMemory, 8);
        gp_DEMO_CurrentPosInMemory += 8;
        MAT_fn_vQuatToMatrix(&stMatrix, fn_fUncompressNumber(p_coef[0]), fn_fUncompressNumber(p_coef[1]), fn_fUncompressNumber(p_coef[2]), fn_fUncompressNumber(p_coef[3]));
        xScale = fn_fUncompressNumber(_p_stCompressedTransform->a_sCoef[16]);
        MTH4D_vMulScalarVector(&stMatrix.stCol_0, xScale, &stMatrix.stCol_0);
        stMatrix.stCol_0.xW = 0.0f;
        MTH4D_vMulScalarVector(&stMatrix.stCol_1, xScale, &stMatrix.stCol_1);
        stMatrix.stCol_1.xW = 0.0f;
        MTH4D_vMulScalarVector(&stMatrix.stCol_2, xScale, &stMatrix.stCol_2);
        stMatrix.stCol_2.xW = 0.0f;
        p_coef = _p_stCompressedTransform->a_sCoef;
        p_stVector = &stMatrix.stCol_0;
        xTemp = p_stVector->xX;
        *p_coef++ = fn_sCompressNumber(xTemp);
        xTemp = p_stVector->xY;
        *p_coef++ = fn_sCompressNumber(xTemp);
        xTemp = p_stVector->xZ;
        *p_coef++ = fn_sCompressNumber(xTemp);
        xTemp = p_stVector->xW;
        *p_coef++ = fn_sCompressNumber(xTemp);
        p_stVector = &stMatrix.stCol_1;
        xTemp = p_stVector->xX;
        *p_coef++ = fn_sCompressNumber(xTemp);
        xTemp = p_stVector->xY;
        *p_coef++ = fn_sCompressNumber(xTemp);
        xTemp = p_stVector->xZ;
        *p_coef++ = fn_sCompressNumber(xTemp);
        xTemp = p_stVector->xW;
        *p_coef++ = fn_sCompressNumber(xTemp);
        p_stVector = &stMatrix.stCol_2;
        xTemp = p_stVector->xX;
        *p_coef++ = fn_sCompressNumber(xTemp);
        xTemp = p_stVector->xY;
        *p_coef++ = fn_sCompressNumber(xTemp);
        xTemp = p_stVector->xZ;
        *p_coef++ = fn_sCompressNumber(xTemp);
        xTemp = p_stVector->xW;
        *p_coef++ = fn_sCompressNumber(xTemp);
        p_coef = _p_stCompressedTransform->a_sCoef;
        p_coef[17] = p_coef[18] = p_coef[16];
        p_coef[19] = 0x3C00;
        break;
    }
    case 7:
        memcpy(_p_stCompressedTransform, gp_DEMO_CurrentPosInMemory, sizeof(struct tdstDemoCompressedTransform_));
        gp_DEMO_CurrentPosInMemory += sizeof(struct tdstDemoCompressedTransform_);
        break;
    case 8:
        memcpy(_p_stCompressedTransform, gp_DEMO_CurrentPosInMemory, sizeof(struct tdstDemoCompressedTransform_));
        gp_DEMO_CurrentPosInMemory += sizeof(struct tdstDemoCompressedTransform_);
        break;
    }
}

void fn_vDecompressVector(struct MTH3D_tdstVector_ *_p_stVector, signed char *_p_cCompressedVector, struct MTH3D_tdstVector_ *_p_stPreviousVector)
{
    _p_stVector->xX = _p_stPreviousVector->xX + _p_cCompressedVector[0] / 128.0f;
    _p_stVector->xY = _p_stPreviousVector->xY + _p_cCompressedVector[1] / 128.0f;
    _p_stVector->xZ = _p_stPreviousVector->xZ + _p_cCompressedVector[2] / 128.0f;
}

void DEMO_fn_vAllocateMemory(void)
{
    gp_DEMO_AllocatedMemory = HMU_fn_p_vMalloc(0x1F4000, 1);
    if (gp_DEMO_AllocatedMemory == NULL)
    {
        __asm int 3
    }
    g_szMapNameToLoadWhenDemoFinished[0] = 0;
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

void DEMO_fn_vLoadFromFile(char *szDemoName)
{
    char szFileName[260];
    char szName[256];
    unsigned long ulSize;
    FILE *p_stFile;

    DEMO_fn_pcBuildDemoPath(szFileName);
    strcat(szFileName, szDemoName);
    p_stFile = fopen(szFileName, "rb");
    if (p_stFile == NULL)
    {
        strcpy(szName, szFileName);
        sprintf(szFileName, "%s\\%s", g_szCDRomPath, szName);
        while ((p_stFile = fopen(szFileName, "rb")) == NULL)
        {
            if (Erm_fn_iMessageBox("Please insert the CD", "Please insert the CD", MB_TOPMOST | MB_ICONEXCLAMATION | MB_RETRYCANCEL) == IDCANCEL)
                exit(-1);
        }
        strcpy(szFileName, szName);
    }
    if (p_stFile != NULL)
    {
        fread(&gl_DEMO_NumberOfFrames, 4, 1, p_stFile);
        fread(&ulSize, 4, 1, p_stFile);
        fread(gp_DEMO_AllocatedMemory, ulSize, 1, p_stFile);
        fclose(p_stFile);
    }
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

void DEMO_fn_vReadAndTreatAllExtendedFlag(unsigned short Demo_Flag)
{
    static struct GLI_tdstMaterial_ *hSkinVisualMaterial;

    if (g_DEMO_KeybTest != 2)
        return;
    memcpy(&Demo_Flag, gp_DEMO_CurrentPosInMemory, 2);
    gp_DEMO_CurrentPosInMemory += 2;
    Demo_Flag &= 0x7FFF;
    {
        char szOutputMsg[8];

        sprintf(szOutputMsg, "%2d\n", Demo_Flag);
        OutputDebugStringA(szOutputMsg);
    }
    switch (Demo_Flag)
    {
    case 4:
    {
        unsigned char a10_ucParam[10];

        memcpy(a10_ucParam, gp_DEMO_CurrentPosInMemory, 10);
        gp_DEMO_CurrentPosInMemory += 10;
        fn_vChangeViewPortPercent(0, a10_ucParam[0], a10_ucParam[1], a10_ucParam[2], a10_ucParam[3], a10_ucParam[4], a10_ucParam[5], a10_ucParam[6], a10_ucParam[7], (char)a10_ucParam[8], (char)a10_ucParam[9]);
        break;
    }
    case 5:
    {
        unsigned short wSO_Number;
        unsigned char ucChannelNumber;
        unsigned char ucTransparencyValue;
        struct HIE_tdstSuperObject_ *hModuleSuperObject;
        struct tdstDemoSOList_ *p_stListElement;
        long i;

        memcpy(&wSO_Number, gp_DEMO_CurrentPosInMemory, 2);
        gp_DEMO_CurrentPosInMemory += 2;
        memcpy(&ucChannelNumber, gp_DEMO_CurrentPosInMemory, 1);
        gp_DEMO_CurrentPosInMemory += 1;
        memcpy(&ucTransparencyValue, gp_DEMO_CurrentPosInMemory, 1);
        gp_DEMO_CurrentPosInMemory += 1;
        LST2_M_StaticGetElementNumber(g_hDemoSOList, p_stListElement, wSO_Number, i);
        if (p_stListElement->hCharacterSupObject->hLinkedObject.p_stCharacter->h_3dData->hArrayOfChannels)
        {
            hModuleSuperObject = p_stListElement->hCharacterSupObject->hLinkedObject.p_stCharacter->h_3dData->hArrayOfChannels[ucChannelNumber].hSupObject;
            if (hModuleSuperObject)
            {
                hModuleSuperObject->ulFlags |= 0x10000;
                hModuleSuperObject->fTransparenceLevel = ucTransparencyValue;
            }
        }
        break;
    }
    case 6:
    case 7:
    {
        unsigned short wSO_Number;
        unsigned char ucChannelNumber;
        struct HIE_tdstSuperObject_ *hModuleSuperObject;
        long lValue;
        struct tdstDemoSOList_ *p_stListElement;
        long i;

        memcpy(&wSO_Number, gp_DEMO_CurrentPosInMemory, 2);
        gp_DEMO_CurrentPosInMemory += 2;
        memcpy(&ucChannelNumber, gp_DEMO_CurrentPosInMemory, 1);
        gp_DEMO_CurrentPosInMemory += 1;
        LST2_M_StaticGetElementNumber(g_hDemoSOList, p_stListElement, wSO_Number, i);
        if (p_stListElement->hCharacterSupObject->hLinkedObject.p_stCharacter->h_3dData->hArrayOfChannels)
        {
            hModuleSuperObject = p_stListElement->hCharacterSupObject->hLinkedObject.p_stCharacter->h_3dData->hArrayOfChannels[ucChannelNumber].hSupObject;
            if (hModuleSuperObject)
            {
                lValue = hModuleSuperObject->lDrawModeMask;
                if (Demo_Flag == 6)
                    lValue &= ~8;
                else
                {
                    lValue |= 8;
                    hModuleSuperObject->ulFlags &= ~0x10000;
                }
                hModuleSuperObject->lDrawModeMask = lValue;
            }
        }
        break;
    }
    case 8:
    case 9:
    case 26:
    {
        unsigned short wSO_Number;
        unsigned char ucChannelNumber;
        struct MTH3D_tdstVector_ stTranslationVector;
        struct tdstDemoCompressedTransform_ stCompressedTransform;

        g_aRemindedMoveModule[g_iNbMoveModule] = gp_DEMO_CurrentPosInMemory - 2;
        g_iNbMoveModule++;
        if (g_iNbMoveModule >= 20)
            g_iNbMoveModule--;
        memcpy(&wSO_Number, gp_DEMO_CurrentPosInMemory, 2);
        gp_DEMO_CurrentPosInMemory += 2;
        memcpy(&ucChannelNumber, gp_DEMO_CurrentPosInMemory, 1);
        gp_DEMO_CurrentPosInMemory += 1;
        if (Demo_Flag == 8)
        {
            memcpy(&stTranslationVector, gp_DEMO_CurrentPosInMemory, 12);
            gp_DEMO_CurrentPosInMemory += 12;
        }
        else if (Demo_Flag == 26)
            fn_vDemoReadCompressedTransform(&stCompressedTransform);
        break;
    }
    case 10:
    {
        unsigned short uwMaterialIndex;
        unsigned short uwShort;
        unsigned long PartType;
        struct MTH3D_tdstVector_ stPosition;
        struct MTH3D_tdstVector_ stDirection;
        short a3_fCompressedVector[3];
        float xParameter;
        void *hVisualMaterial;

        memcpy(&uwShort, gp_DEMO_CurrentPosInMemory, 2);
        gp_DEMO_CurrentPosInMemory += 2;
        PartType = uwShort;
        memcpy(a3_fCompressedVector, gp_DEMO_CurrentPosInMemory, 6);
        gp_DEMO_CurrentPosInMemory += 6;
        MTH3D_M_vSetVectorElements(&stPosition, fn_fUncompressNumber(a3_fCompressedVector[0]), fn_fUncompressNumber(a3_fCompressedVector[1]), fn_fUncompressNumber(a3_fCompressedVector[2]));
        memcpy(a3_fCompressedVector, gp_DEMO_CurrentPosInMemory, 6);
        gp_DEMO_CurrentPosInMemory += 6;
        MTH3D_M_vSetVectorElements(&stDirection, fn_fUncompressNumber(a3_fCompressedVector[0]), fn_fUncompressNumber(a3_fCompressedVector[1]), fn_fUncompressNumber(a3_fCompressedVector[2]));
        memcpy(&uwMaterialIndex, gp_DEMO_CurrentPosInMemory, 2);
        gp_DEMO_CurrentPosInMemory += 2;
        memcpy(&uwShort, gp_DEMO_CurrentPosInMemory, 2);
        gp_DEMO_CurrentPosInMemory += 2;
        xParameter = fn_fUncompressNumber(uwShort);
        hVisualMaterial = fn_hGetVisualMaterialFromIndex(uwMaterialIndex);
        if (PartType != 110)
        {
            if (PartType == 125 && !(stPosition.xY < 50.0))
            {
                stPosition.xY += 100.0;
                stDirection.xY += 100.0;
                AGO_vAddParticle(PartType, &stPosition, &stDirection, hVisualMaterial, xParameter);
            }
            else
                AGO_vAddParticle(PartType, &stPosition, &stDirection, hVisualMaterial, xParameter);
        }
        break;
    }
    case 43:
    {
        int iAGOHandle;

        memcpy(&iAGOHandle, gp_DEMO_CurrentPosInMemory, 4);
        gp_DEMO_CurrentPosInMemory += 4;
        AGO3_vKill(iAGOHandle);
        break;
    }
    case 11:
    {
        short wSO_Number;
        unsigned long ulSwitchMaterial;
        union _SND_tduRefEvt uRefEvt;
        long lSoundObjetType;
        struct tdstDemoSOList_ *p_stListElement;
        long i;

        memcpy(&wSO_Number, gp_DEMO_CurrentPosInMemory, 2);
        gp_DEMO_CurrentPosInMemory += 2;
        memcpy(&lSoundObjetType, gp_DEMO_CurrentPosInMemory, 4);
        gp_DEMO_CurrentPosInMemory += 4;
        memcpy(&ulSwitchMaterial, gp_DEMO_CurrentPosInMemory, 4);
        gp_DEMO_CurrentPosInMemory += 4;
        memcpy(&uRefEvt, gp_DEMO_CurrentPosInMemory, 4);
        gp_DEMO_CurrentPosInMemory += 4;
        uRefEvt.pstPtr = SND_fn_pstGetBlockEventFromId(uRefEvt.Id);
        SND_fn_vSetSwitchMaterial(ulSwitchMaterial);
        if (wSO_Number == -1)
            SND_fn_s32SendRequestSound(-1, -1, lSoundObjetType, uRefEvt, 0, NULL);
        else
        {
            LST2_M_StaticGetElementNumber(g_hDemoSOList, p_stListElement, wSO_Number, i);
            SND_fn_s32SendRequestSound((long)p_stListElement->hCharacterSupObject, -1, lSoundObjetType, uRefEvt, 0, NULL);
        }
        break;
    }
    case 12:
    {
        unsigned char ucSubCommand;
        char cChar;
        long l1;
        long l2;
        long l3;
        struct MTH3D_tdstVector_ stV;
        float x1;
        float x2;
        float x3;

        memcpy(&ucSubCommand, gp_DEMO_CurrentPosInMemory, 1);
        gp_DEMO_CurrentPosInMemory += 1;
        switch (ucSubCommand)
        {
        case 1:
            memcpy(&l1, gp_DEMO_CurrentPosInMemory, 4);
            gp_DEMO_CurrentPosInMemory += 4;
            memcpy(&l2, gp_DEMO_CurrentPosInMemory, 4);
            gp_DEMO_CurrentPosInMemory += 4;
            memcpy(&l3, gp_DEMO_CurrentPosInMemory, 4);
            gp_DEMO_CurrentPosInMemory += 4;
            GLI_fn_SinusEffect_vSetFreq(l1, l2, l3);
            GLI_fn_SinusEffect_vSetFreqRLI(l1, l2, l3);
            break;
        case 2:
            memcpy(&stV, gp_DEMO_CurrentPosInMemory, 12);
            gp_DEMO_CurrentPosInMemory += 12;
            GLI_fn_SinusEffect_vSetAmplitude(&stV);
            break;
        case 3:
            memcpy(&x1, gp_DEMO_CurrentPosInMemory, 4);
            gp_DEMO_CurrentPosInMemory += 4;
            memcpy(&x2, gp_DEMO_CurrentPosInMemory, 4);
            gp_DEMO_CurrentPosInMemory += 4;
            memcpy(&x3, gp_DEMO_CurrentPosInMemory, 4);
            gp_DEMO_CurrentPosInMemory += 4;
            GLI_vSetSinusEffectOnRLIAmp(x1, x2, x3);
            break;
        case 4:
            memcpy(&x1, gp_DEMO_CurrentPosInMemory, 4);
            gp_DEMO_CurrentPosInMemory += 4;
            memcpy(&x2, gp_DEMO_CurrentPosInMemory, 4);
            gp_DEMO_CurrentPosInMemory += 4;
            memcpy(&x3, gp_DEMO_CurrentPosInMemory, 4);
            gp_DEMO_CurrentPosInMemory += 4;
            GLI_vSetSinusEffectOnRLIBase(x1, x2, x3);
            break;
        case 5:
            memcpy(&cChar, gp_DEMO_CurrentPosInMemory, 1);
            gp_DEMO_CurrentPosInMemory += 1;
            GLI_fn_SinusEffect_vSetState(cChar);
            break;
        case 6:
            memcpy(&cChar, gp_DEMO_CurrentPosInMemory, 1);
            gp_DEMO_CurrentPosInMemory += 1;
            GLI_fn_SinusEffect_vSetFlag(cChar);
            break;
        }
        break;
    }
    case 13:
    {
        short wSO_Number;
        unsigned long ulFlagId;
        unsigned char ucSet;
        unsigned long ulFlag;
        unsigned long ulFlags;
        struct tdstDemoSOList_ *p_stListElement;
        long i;

        memcpy(&wSO_Number, gp_DEMO_CurrentPosInMemory, 2);
        gp_DEMO_CurrentPosInMemory += 2;
        memcpy(&ulFlagId, gp_DEMO_CurrentPosInMemory, 4);
        gp_DEMO_CurrentPosInMemory += 4;
        memcpy(&ucSet, gp_DEMO_CurrentPosInMemory, 1);
        gp_DEMO_CurrentPosInMemory += 1;
        LST2_M_StaticGetElementNumber(g_hDemoSOList, p_stListElement, wSO_Number, i);
        ulFlags = p_stListElement->hCharacterSupObject->ulFlags;
        ulFlag = 1 << ulFlagId;
        if (ucSet)
            ulFlags |= ulFlag;
        else
            ulFlags &= ~ulFlag;
        p_stListElement->hCharacterSupObject->ulFlags = ulFlags;
        break;
    }
    case 14:
    {
        short wSO_Number;
        long lDrawMask;
        struct tdstDemoSOList_ *p_stListElement;
        long i;

        memcpy(&wSO_Number, gp_DEMO_CurrentPosInMemory, 2);
        gp_DEMO_CurrentPosInMemory += 2;
        memcpy(&lDrawMask, gp_DEMO_CurrentPosInMemory, 4);
        gp_DEMO_CurrentPosInMemory += 4;
        LST2_M_StaticGetElementNumber(g_hDemoSOList, p_stListElement, wSO_Number, i);
        p_stListElement->hCharacterSupObject->lDrawModeMask = lDrawMask;
        if (p_stListElement->hCharacterSupObject->ulTypeOfLinkedObject == 2)
            p_stListElement->hCharacterSupObject->hLinkedObject.p_stCharacter->h_3dData->lDrawMask = lDrawMask;
        break;
    }
    case 15:
    {
        short wSO_Number;
        unsigned short uwModuleBlockId;
        unsigned long ulOffset;
        struct tdstDemoSOList_ *p_stListElement;
        long i;

        memcpy(&wSO_Number, gp_DEMO_CurrentPosInMemory, 2);
        gp_DEMO_CurrentPosInMemory += 2;
        LST2_M_StaticGetElementNumber(g_hDemoSOList, p_stListElement, wSO_Number, i);
        memcpy(&uwModuleBlockId, gp_DEMO_CurrentPosInMemory, 2);
        gp_DEMO_CurrentPosInMemory += 2;
        memcpy(&ulOffset, gp_DEMO_CurrentPosInMemory, 4);
        gp_DEMO_CurrentPosInMemory += 4;
        p_stListElement->hCharacterSupObject->hLinkedObject.p_stCharacter->h_3dData->h_CurrentObjectsTable = (struct tdstObjectsTablesList_ *)((char *)Mmg_fn_p_vGiveTheBeginingAddress(uwModuleBlockId) + ulOffset);
        break;
    }
    case 35:
    {
        short wSO_Number;
        unsigned short uwBlockId;
        unsigned long ulOffset;

        memcpy(&wSO_Number, gp_DEMO_CurrentPosInMemory, 2);
        gp_DEMO_CurrentPosInMemory += 2;
        memcpy(&uwBlockId, gp_DEMO_CurrentPosInMemory, 2);
        gp_DEMO_CurrentPosInMemory += 2;
        memcpy(&ulOffset, gp_DEMO_CurrentPosInMemory, 4);
        gp_DEMO_CurrentPosInMemory += 4;
        fn_vReInitObjectTable((struct tdstObjectsTablesList_ *)((char *)Mmg_fn_p_vGiveTheBeginingAddress(uwBlockId) + ulOffset));
        break;
    }
    case 36:
    {
        short wSO_Number;
        unsigned char ucObj1;
        unsigned char ucObj2;
        struct tdstDemoSOList_ *p_stListElement;
        long i;

        memcpy(&wSO_Number, gp_DEMO_CurrentPosInMemory, 2);
        gp_DEMO_CurrentPosInMemory += 2;
        LST2_M_StaticGetElementNumber(g_hDemoSOList, p_stListElement, wSO_Number, i);
        memcpy(&ucObj1, gp_DEMO_CurrentPosInMemory, 1);
        gp_DEMO_CurrentPosInMemory += 1;
        memcpy(&ucObj2, gp_DEMO_CurrentPosInMemory, 1);
        gp_DEMO_CurrentPosInMemory += 1;
        fn_vExchangeTwoObjectsInCurrentObjectsTable(p_stListElement->hCharacterSupObject, ucObj1, ucObj2);
        break;
    }
    case 40:
    {
        short wSO_Number;
        unsigned short uwMaterialIndex;
        struct tdstDemoSOList_ *p_stListElement;
        long i;

        memcpy(&wSO_Number, gp_DEMO_CurrentPosInMemory, 2);
        gp_DEMO_CurrentPosInMemory += 2;
        memcpy(&uwMaterialIndex, gp_DEMO_CurrentPosInMemory, 2);
        gp_DEMO_CurrentPosInMemory += 2;
        LST2_M_StaticGetElementNumber(g_hDemoSOList, p_stListElement, wSO_Number, i);
        hSkinVisualMaterial = fn_hGetVisualMaterialFromIndex(uwMaterialIndex);
        fn_vUpdateCharacterSkinList(p_stListElement->hCharacterSupObject->hLinkedObject.p_stCharacter->h_3dData, hSkinVisualMaterial, 0);
        break;
    }
    case 41:
    {
        short wSO_Number;
        unsigned char ucIndex;
        struct tdstDemoSOList_ *p_stListElement;
        long i;

        memcpy(&wSO_Number, gp_DEMO_CurrentPosInMemory, 2);
        gp_DEMO_CurrentPosInMemory += 2;
        memcpy(&ucIndex, gp_DEMO_CurrentPosInMemory, 1);
        gp_DEMO_CurrentPosInMemory += 1;
        LST2_M_StaticGetElementNumber(g_hDemoSOList, p_stListElement, wSO_Number, i);
        fn_vUpdateCharacterSkinList(p_stListElement->hCharacterSupObject->hLinkedObject.p_stCharacter->h_3dData, hSkinVisualMaterial, ucIndex);
        break;
    }
    case 16:
    case 27:
    case 28:
    {
        long NumeroVp;
        long iStringNumber;
        unsigned long ulStringLen;
        float xParameter;
        long hText;
        struct MTH3D_tdstVector_ stPosition;
        char *p_szString;
        char *szTableString;

        p_szString = NULL;
        hText = -1;
        memcpy(&NumeroVp, gp_DEMO_CurrentPosInMemory, 4);
        gp_DEMO_CurrentPosInMemory += 4;
        memcpy(&iStringNumber, gp_DEMO_CurrentPosInMemory, 4);
        gp_DEMO_CurrentPosInMemory += 4;
        memcpy(&stPosition, gp_DEMO_CurrentPosInMemory, 12);
        gp_DEMO_CurrentPosInMemory += 12;
        memcpy(&xParameter, gp_DEMO_CurrentPosInMemory, 4);
        gp_DEMO_CurrentPosInMemory += 4;
        if (Demo_Flag == 27)
        {
            memcpy(&ulStringLen, gp_DEMO_CurrentPosInMemory, 4);
            gp_DEMO_CurrentPosInMemory += 4;
            p_szString = gp_DEMO_CurrentPosInMemory;
            gp_DEMO_CurrentPosInMemory += ulStringLen;
        }
        else if (Demo_Flag == 16)
        {
            memcpy(&hText, gp_DEMO_CurrentPosInMemory, 4);
            gp_DEMO_CurrentPosInMemory += 4;
            p_szString = FON_fn_szGetTextPointerForHandle(hText);
        }
        else if (Demo_Flag == 28)
        {
            memcpy(&hText, gp_DEMO_CurrentPosInMemory, 4);
            gp_DEMO_CurrentPosInMemory += 4;
            memcpy(&ulStringLen, gp_DEMO_CurrentPosInMemory, 4);
            gp_DEMO_CurrentPosInMemory += 4;
            p_szString = gp_DEMO_CurrentPosInMemory;
            gp_DEMO_CurrentPosInMemory += ulStringLen;
            szTableString = FON_fn_szGetTextPointerForHandle(hText);
            strcpy(szTableString, p_szString);
            p_szString = szTableString;
        }
        if ((hText == -1 || hText >= 20000) && strcmp(p_szString, "\\f3:a") != 0)
            JFFTXT_vAddText(iStringNumber, &stPosition, p_szString, xParameter);
        break;
    }
    case 17:
    {
        long iStringNumber;
        unsigned long ulRed;
        unsigned long ulGreen;
        unsigned long ulBlue;

        memcpy(&iStringNumber, gp_DEMO_CurrentPosInMemory, 4);
        gp_DEMO_CurrentPosInMemory += 4;
        memcpy(&ulRed, gp_DEMO_CurrentPosInMemory, 4);
        gp_DEMO_CurrentPosInMemory += 4;
        memcpy(&ulGreen, gp_DEMO_CurrentPosInMemory, 4);
        gp_DEMO_CurrentPosInMemory += 4;
        memcpy(&ulBlue, gp_DEMO_CurrentPosInMemory, 4);
        gp_DEMO_CurrentPosInMemory += 4;
        TXT_vSetColor(iStringNumber, ulRed, ulGreen, ulBlue);
        break;
    }
    case 18:
    {
        long iStringNumber;
        unsigned long ulTransparence;

        memcpy(&iStringNumber, gp_DEMO_CurrentPosInMemory, 4);
        gp_DEMO_CurrentPosInMemory += 4;
        memcpy(&ulTransparence, gp_DEMO_CurrentPosInMemory, 4);
        gp_DEMO_CurrentPosInMemory += 4;
        TXT_vSetTransparence(iStringNumber, ulTransparence);
        break;
    }
    case 19:
    {
        long iStringNumber;

        memcpy(&iStringNumber, gp_DEMO_CurrentPosInMemory, 4);
        gp_DEMO_CurrentPosInMemory += 4;
        TXT_vDoFadeIn(iStringNumber);
        break;
    }
    case 20:
    {
        long iStringNumber;

        memcpy(&iStringNumber, gp_DEMO_CurrentPosInMemory, 4);
        gp_DEMO_CurrentPosInMemory += 4;
        TXT_vDoFadeOut(iStringNumber);
        break;
    }
    case 21:
    {
        long iStringNumber;
        long bFrameMode;

        memcpy(&iStringNumber, gp_DEMO_CurrentPosInMemory, 4);
        gp_DEMO_CurrentPosInMemory += 4;
        memcpy(&bFrameMode, gp_DEMO_CurrentPosInMemory, 4);
        gp_DEMO_CurrentPosInMemory += 4;
        TXT_vSetFrameMode(iStringNumber, bFrameMode);
        break;
    }
    case 22:
    {
        short wSO_Number;
        struct GEO_tdstColor_ stColor;
        struct tdstMSLight_ *h_MSLight;
        struct tdstDemoSOList_ *p_stListElement;
        long i;

        memcpy(&wSO_Number, gp_DEMO_CurrentPosInMemory, 2);
        gp_DEMO_CurrentPosInMemory += 2;
        memcpy(&stColor, gp_DEMO_CurrentPosInMemory, 16);
        gp_DEMO_CurrentPosInMemory += 16;
        LST2_M_StaticGetElementNumber(g_hDemoSOList, p_stListElement, wSO_Number, i);
        h_MSLight = M_GetEngineObject(p_stListElement->hCharacterSupObject)->h_MSLight;
        fn_vMSLightSetColorRGBA(h_MSLight, stColor.xR, stColor.xG, stColor.xB, stColor.xA);
        break;
    }
    case 23:
    {
        short wSO_Number;
        short bOnOff;
        struct tdstMSLight_ *h_MSLight;
        struct tdstDemoSOList_ *p_stListElement;
        long i;

        memcpy(&wSO_Number, gp_DEMO_CurrentPosInMemory, 2);
        gp_DEMO_CurrentPosInMemory += 2;
        memcpy(&bOnOff, gp_DEMO_CurrentPosInMemory, 2);
        gp_DEMO_CurrentPosInMemory += 2;
        LST2_M_StaticGetElementNumber(g_hDemoSOList, p_stListElement, wSO_Number, i);
        h_MSLight = M_GetEngineObject(p_stListElement->hCharacterSupObject)->h_MSLight;
        fn_vMSLightSetOnOff(h_MSLight, (unsigned char)bOnOff);
        break;
    }
    case 24:
    {
        short wSO_Number;
        short bLocal;
        short bOnlyLocal;
        struct tdstMSLight_ *h_MSLight;
        struct HIE_tdstSuperObject_ *p_SuperObjPersoTreated;
        struct HIE_tdstSuperObject_ *hSector;
        struct tdstDemoSOList_ *p_stListElement;
        long i;

        memcpy(&wSO_Number, gp_DEMO_CurrentPosInMemory, 2);
        gp_DEMO_CurrentPosInMemory += 2;
        memcpy(&bLocal, gp_DEMO_CurrentPosInMemory, 2);
        gp_DEMO_CurrentPosInMemory += 2;
        memcpy(&bOnlyLocal, gp_DEMO_CurrentPosInMemory, 2);
        gp_DEMO_CurrentPosInMemory += 2;
        LST2_M_StaticGetElementNumber(g_hDemoSOList, p_stListElement, wSO_Number, i);
        p_SuperObjPersoTreated = p_stListElement->hCharacterSupObject;
        h_MSLight = M_GetEngineObject(p_SuperObjPersoTreated)->h_MSLight;
        if (bLocal)
        {
            SECT_fn_vIsolateDNMLightsListNode(fn_hMSLightGetLightNodeInSector(h_MSLight));
            if (bOnlyLocal)
                p_SuperObjPersoTreated->ulFlags |= 0x20000;
            else
                p_SuperObjPersoTreated->ulFlags &= ~0x20000;
            fn_vMSLightSetLocalLight(h_MSLight, TRUE);
            fn_vMSLightSetOnlyLocalLight(h_MSLight, (unsigned char)bOnlyLocal);
        }
        else
        {
            hSector = GAM_fn_hGetCurrentSector(p_SuperObjPersoTreated);
            if (bOnlyLocal)
                p_SuperObjPersoTreated->ulFlags |= 0x20000;
            else
                p_SuperObjPersoTreated->ulFlags &= ~0x20000;
            if (hSector)
            {
                SECT_fn_vIsolateDNMLightsListNode(fn_hMSLightGetLightNodeInSector(h_MSLight));
                SECT_fn_vAddTailDNMLightsListNode(hSector, fn_hMSLightGetLightNodeInSector(h_MSLight));
            }
            fn_vMSLightSetLocalLight(h_MSLight, FALSE);
            fn_vMSLightSetOnlyLocalLight(h_MSLight, (unsigned char)bOnlyLocal);
        }
        break;
    }
    case 25:
    {
        short wSO_Number;
        struct MTH3D_tdstVector_ stTranslationVector;
        struct tdstDemoSOList_ *p_stListElement;
        long i;

        memcpy(&wSO_Number, gp_DEMO_CurrentPosInMemory, 2);
        gp_DEMO_CurrentPosInMemory += 2;
        memcpy(&stTranslationVector, gp_DEMO_CurrentPosInMemory, 12);
        gp_DEMO_CurrentPosInMemory += 12;
        LST2_M_StaticGetElementNumber(g_hDemoSOList, p_stListElement, wSO_Number, i);
        POS_fn_vSetTranslationVector(HIE_fn_hGetSuperObjectGlobalMatrix(p_stListElement->hCharacterSupObject), &stTranslationVector);
        p_stListElement->hCharacterSupObject->lLastComputeFrame = HIE_gs_lCurrentFrame;
        HIE_fn_vComputeNewRelativeMatrix(p_stListElement->hCharacterSupObject);
        break;
    }
    case 44:
    {
        short wSO_Number;
        unsigned short u16Type;
        short s16CompressedFloat;
        float xParameter;
        struct MAT_tdstTransformation_ stRotationMatrix;
        struct MAT_tdstTransformation_ *hMatrix;
        struct HIE_tdstSuperObject_ *hSpo;
        struct tdstDemoSOList_ *p_stListElement;
        long i;

        memcpy(&wSO_Number, gp_DEMO_CurrentPosInMemory, 2);
        gp_DEMO_CurrentPosInMemory += 2;
        memcpy(&u16Type, gp_DEMO_CurrentPosInMemory, 2);
        gp_DEMO_CurrentPosInMemory += 2;
        memcpy(&s16CompressedFloat, gp_DEMO_CurrentPosInMemory, 2);
        gp_DEMO_CurrentPosInMemory += 2;
        xParameter = fn_fUncompressNumber(s16CompressedFloat);
        LST2_M_StaticGetElementNumber(g_hDemoSOList, p_stListElement, wSO_Number, i);
        fn_vComputeRotationMatrix(u16Type, xParameter, NULL, &stRotationMatrix);
        hSpo = p_stListElement->hCharacterSupObject;
        HIE_fn_vUpdateGlobalMatrix(hSpo);
        hMatrix = hSpo->hGlobalMatrix;
        MAT_fn_vCompose(hMatrix, hMatrix, &stRotationMatrix);
        MAT_fn_vNormalize(hMatrix);
        hSpo->lLastComputeFrame = HIE_gs_lCurrentFrame;
        HIE_fn_vComputeNewRelativeMatrix(hSpo);
        break;
    }
    case 38:
    {
        short wSO_Number;
        struct MTH3D_tdstVector_ stTranslationVector;
        struct tdstDemoSOList_ *p_stListElement;
        long i;

        memcpy(&wSO_Number, gp_DEMO_CurrentPosInMemory, 2);
        gp_DEMO_CurrentPosInMemory += 2;
        memcpy(&stTranslationVector, gp_DEMO_CurrentPosInMemory, 12);
        gp_DEMO_CurrentPosInMemory += 12;
        LST2_M_StaticGetElementNumber(g_hDemoSOList, p_stListElement, wSO_Number, i);
        fn_v_TranslateOneCharacterImmediateTeleportation(p_stListElement->hCharacterSupObject, &stTranslationVector);
        break;
    }
    case 29:
    {
        short wSO_Number;
        unsigned short u16SubAnim;
        unsigned short u16LoopAndFlags;
        short s16Frame;
        unsigned char bMerge;
        unsigned long ulLoop;
        struct tdstDemoSOList_ *p_stListElement;
        long i;

        memcpy(&wSO_Number, gp_DEMO_CurrentPosInMemory, 2);
        gp_DEMO_CurrentPosInMemory += 2;
        memcpy(&u16SubAnim, gp_DEMO_CurrentPosInMemory, 2);
        gp_DEMO_CurrentPosInMemory += 2;
        memcpy(&u16LoopAndFlags, gp_DEMO_CurrentPosInMemory, 2);
        gp_DEMO_CurrentPosInMemory += 2;
        memcpy(&s16Frame, gp_DEMO_CurrentPosInMemory, 2);
        gp_DEMO_CurrentPosInMemory += 2;
        LST2_M_StaticGetElementNumber(g_hDemoSOList, p_stListElement, wSO_Number, i);
        bMerge = (u16LoopAndFlags >> 14) & 1;
        ulLoop = u16LoopAndFlags & 0x3FFF;
        fn_vAddSubAnimation(p_stListElement->hCharacterSupObject, u16SubAnim, FALSE, ulLoop, bMerge, fn_fUncompressNumber(s16Frame));
        break;
    }
    case 30:
    case 31:
    {
        short wSO_Number;
        unsigned short u16SubAnim;
        struct tdstDemoSOList_ *p_stListElement;
        long i;

        memcpy(&wSO_Number, gp_DEMO_CurrentPosInMemory, 2);
        gp_DEMO_CurrentPosInMemory += 2;
        memcpy(&u16SubAnim, gp_DEMO_CurrentPosInMemory, 2);
        gp_DEMO_CurrentPosInMemory += 2;
        LST2_M_StaticGetElementNumber(g_hDemoSOList, p_stListElement, wSO_Number, i);
        if (Demo_Flag == 30)
            fn_vRemoveSubAnimation(p_stListElement->hCharacterSupObject, u16SubAnim);
        else if (Demo_Flag == 31)
            fn_vStopSubAnimationAtEnd(p_stListElement->hCharacterSupObject, u16SubAnim);
        break;
    }
    case 32:
    {
        short wSO_Number;
        unsigned char u8Max;
        struct tdstDemoSOList_ *p_stListElement;
        long i;

        memcpy(&wSO_Number, gp_DEMO_CurrentPosInMemory, 2);
        gp_DEMO_CurrentPosInMemory += 2;
        memcpy(&u8Max, gp_DEMO_CurrentPosInMemory, 1);
        gp_DEMO_CurrentPosInMemory += 1;
        LST2_M_StaticGetElementNumber(g_hDemoSOList, p_stListElement, wSO_Number, i);
        lCreateCheapCharacterList(u8Max, p_stListElement->hCharacterSupObject);
        break;
    }
    case 33:
    {
        unsigned char ucListIndex;
        short a3_fCompressedVector[3];
        struct MTH3D_tdstVector_ stPosition;

        memcpy(&ucListIndex, gp_DEMO_CurrentPosInMemory, 1);
        gp_DEMO_CurrentPosInMemory += 1;
        memcpy(a3_fCompressedVector, gp_DEMO_CurrentPosInMemory, 6);
        gp_DEMO_CurrentPosInMemory += 6;
        MTH3D_M_vSetVectorElements(&stPosition, fn_fUncompressNumber(a3_fCompressedVector[0]), fn_fUncompressNumber(a3_fCompressedVector[1]), fn_fUncompressNumber(a3_fCompressedVector[2]));
        AddCheapCharacter(ucListIndex, &stPosition);
        break;
    }
    case 34:
    {
        unsigned char ucListIndex;
        unsigned char ucCharIndex;
        unsigned char bActivate;

        memcpy(&ucListIndex, gp_DEMO_CurrentPosInMemory, 1);
        gp_DEMO_CurrentPosInMemory += 1;
        memcpy(&ucCharIndex, gp_DEMO_CurrentPosInMemory, 1);
        gp_DEMO_CurrentPosInMemory += 1;
        memcpy(&bActivate, gp_DEMO_CurrentPosInMemory, 1);
        gp_DEMO_CurrentPosInMemory += 1;
        ActivateCheapCharacter(ucListIndex, ucCharIndex, bActivate);
        break;
    }
    case 39:
    {
        short wSO_Number;
        unsigned char ucBitIndex;
        unsigned char bSetOrClear;
        unsigned long ulMask;
        unsigned long ulCurrentBits;
        struct tdstStandardGame_ *hStdGame;
        struct tdstDemoSOList_ *p_stListElement;
        long i;

        memcpy(&wSO_Number, gp_DEMO_CurrentPosInMemory, 2);
        gp_DEMO_CurrentPosInMemory += 2;
        memcpy(&ucBitIndex, gp_DEMO_CurrentPosInMemory, 1);
        gp_DEMO_CurrentPosInMemory += 1;
        LST2_M_StaticGetElementNumber(g_hDemoSOList, p_stListElement, wSO_Number, i);
        bSetOrClear = ucBitIndex & 0x80;
        ulMask = 1 << (ucBitIndex & 0x7F);
        hStdGame = p_stListElement->hCharacterSupObject->hLinkedObject.p_stCharacter->h_StandardGame;
        ulCurrentBits = hStdGame->ulCustomBits;
        if (bSetOrClear)
            ulCurrentBits |= ulMask;
        else
            ulCurrentBits &= ~ulMask;
        hStdGame->ulCustomBits = ulCurrentBits;
        break;
    }
    case 45:
    {
        unsigned char ucMode;

        memcpy(&ucMode, gp_DEMO_CurrentPosInMemory, 1);
        gp_DEMO_CurrentPosInMemory += 1;
        fn_vToggleCinemascope(ucMode);
        break;
    }
    case 46:
    {
        unsigned short wSO_Number;
        unsigned short u16TmpStateId;
        unsigned short u16PreviousStateNumber;
        unsigned short uwPreviousFrame;
        unsigned short u16WantedStateNumber;
        unsigned short uwFirstFrameInWantedState;
        unsigned short u16NbFrames;
        short s16CompressedNLParameter;
        float xNLParameter;
        struct HIE_tdstSuperObject_ *hSO;
        struct tdstState_ *h_PreviousState;
        struct tdstState_ *h_WantedState;
        struct tdstState_ *h_ResultState;
        unsigned long ulNbFramesForIntermAnim;
        struct tdstDemoSOList_ *p_stListElement;
        long i;

        memcpy(&wSO_Number, gp_DEMO_CurrentPosInMemory, 2);
        gp_DEMO_CurrentPosInMemory += 2;
        memcpy(&u16TmpStateId, gp_DEMO_CurrentPosInMemory, 2);
        gp_DEMO_CurrentPosInMemory += 2;
        memcpy(&u16PreviousStateNumber, gp_DEMO_CurrentPosInMemory, 2);
        gp_DEMO_CurrentPosInMemory += 2;
        memcpy(&uwPreviousFrame, gp_DEMO_CurrentPosInMemory, 2);
        gp_DEMO_CurrentPosInMemory += 2;
        memcpy(&u16WantedStateNumber, gp_DEMO_CurrentPosInMemory, 2);
        gp_DEMO_CurrentPosInMemory += 2;
        memcpy(&uwFirstFrameInWantedState, gp_DEMO_CurrentPosInMemory, 2);
        gp_DEMO_CurrentPosInMemory += 2;
        memcpy(&u16NbFrames, gp_DEMO_CurrentPosInMemory, 2);
        gp_DEMO_CurrentPosInMemory += 2;
        memcpy(&s16CompressedNLParameter, gp_DEMO_CurrentPosInMemory, 2);
        gp_DEMO_CurrentPosInMemory += 2;
        LST2_M_StaticGetElementNumber(g_hDemoSOList, p_stListElement, wSO_Number, i);
        hSO = p_stListElement->hCharacterSupObject;
        h_PreviousState = FUN_0044c780(hSO, u16PreviousStateNumber);
        h_WantedState = FUN_0044c780(hSO, u16WantedStateNumber);
        ulNbFramesForIntermAnim = u16NbFrames;
        xNLParameter = fn_fUncompressNumber(s16CompressedNLParameter);
        fn_vChangeStorageBank(hSO->hLinkedObject.p_stCharacter->h_3dData->h_Family->ucStorageBank);
        h_ResultState = fn_hMergeAnimForInterpolation(fn_p_stGetAnimInState(h_PreviousState), uwPreviousFrame, h_WantedState, uwFirstFrameInWantedState, hSO, ulNbFramesForIntermAnim, xNLParameter);
        FUN_0044c770((int)h_ResultState, u16TmpStateId);
        printf("-> tmp st %08x\n", h_ResultState);
        break;
    }
    case 47:
    {
        short s16CineNumber;
        struct CINE_tdstCine_ *hCine;

        memcpy(&s16CineNumber, gp_DEMO_CurrentPosInMemory, 2);
        gp_DEMO_CurrentPosInMemory += 2;
        hCine = CINE_fn_hGetCineAtIndex(s16CineNumber);
        fn_vLaunchEngineCinematics(hCine);
        break;
    }
    default:
        printf("unknown extended demo flag:0x%04x\n", Demo_Flag);
        break;
    }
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

void FUN_0044de70(struct MTH4D_tdstMatrix_ *p_stMatrix)
{
    MTH4D_vMulScalarVector(&p_stMatrix->stCol_0, 1.0f / MTH_M_xSqrt(MTH4D_fn_xSqrVector(&p_stMatrix->stCol_0)), &p_stMatrix->stCol_0);
    MTH4D_vMulScalarVector(&p_stMatrix->stCol_1, 1.0f / MTH_M_xSqrt(MTH4D_fn_xSqrVector(&p_stMatrix->stCol_1)), &p_stMatrix->stCol_1);
    MTH4D_vCrossProductVector(&p_stMatrix->stCol_2, &p_stMatrix->stCol_0, &p_stMatrix->stCol_1);
    MTH4D_vCrossProductVector(&p_stMatrix->stCol_1, &p_stMatrix->stCol_2, &p_stMatrix->stCol_0);
}

void DEMO_fn_vGetACompleteCharacterPosition(struct HIE_tdstSuperObject_ *hSO)
{
    unsigned short wSO_Number;
    unsigned short Demo_Flag;
    unsigned char ucSO_Number;
    unsigned short uwDelta;
    short wStateNumber;
    unsigned short uwForcedFrame;
    signed char a3_cCoef[3];
    struct MTH3D_tdstVector_ stTranslation;
    struct tdstDemoCompressedTransform_ stCompressedTransform;
    struct tdstDemoSOList_ *p_stListElement;
    struct tdst3dData_ *h3dData;
    struct MAT_tdstTransformation_ *hMatrix;
    struct tdstState_ *p_stTmpState;
    unsigned char bNoDisplay;
    unsigned char bIsCamera;
    int lOldConstantSpeed;
    long i;

    h3dData = hSO->hLinkedObject.p_stCharacter->h_3dData;
    if (g_DEMO_KeybTest == 2 && g_iNbFramesToWaitBeforePlaying == 0)
    {
        p_stListElement = DEMO_p_stFindSO(hSO);
        hMatrix = hSO->hLocalMatrix;
        bIsCamera = CAM_fn_bSuperObjectIsACamera(hSO);
        memcpy(&Demo_Flag, gp_DEMO_CurrentPosInMemory, 2);
        gp_DEMO_CurrentPosInMemory += 2;
        if (DEMO_M_bTestFlag(Demo_Flag, DEMO_FLAG_COMPRESS_ACTOR_NUMBER))
        {
            memcpy(&ucSO_Number, gp_DEMO_CurrentPosInMemory, 1);
            gp_DEMO_CurrentPosInMemory += 1;
            wSO_Number = ucSO_Number;
        }
        else
        {
            memcpy(&wSO_Number, gp_DEMO_CurrentPosInMemory, 2);
            gp_DEMO_CurrentPosInMemory += 2;
        }
        if (DEMO_M_bTestFlag(Demo_Flag, DEMO_FLAG_NEW_ENGINE_FRAME))
        {
            char szOutputMsg[8];

            memcpy(&uwDelta, gp_DEMO_CurrentPosInMemory, 2);
            gp_DEMO_CurrentPosInMemory += 2;
            g_ulDEMO_ElapsedDemoTimerCount += uwDelta;
            gl_DEMO_CurrentFrame++;
            sprintf(szOutputMsg, "CF:%4d\n", gl_DEMO_CurrentFrame);
            OutputDebugStringA(szOutputMsg);
        }
        if (DEMO_M_bTestFlag(Demo_Flag, DEMO_FLAG_TRANSLATION_COMPLETE))
        {
            memcpy(&p_stListElement->_stTrs, gp_DEMO_CurrentPosInMemory, 12);
            gp_DEMO_CurrentPosInMemory += 12;
            POS_fn_vSetTranslationVector(hMatrix, &p_stListElement->_stTrs);
        }
        if (DEMO_M_bTestFlag(Demo_Flag, DEMO_FLAG_TRANSLATION_DELTA))
        {
            memcpy(a3_cCoef, gp_DEMO_CurrentPosInMemory, 3);
            gp_DEMO_CurrentPosInMemory += 3;
            fn_vDecompressVector(&p_stListElement->_stTrs, a3_cCoef, &p_stListElement->_stTrs);
            POS_fn_vSetTranslationVector(hMatrix, &p_stListElement->_stTrs);
        }
        if (DEMO_M_bTestFlag(Demo_Flag, DEMO_FLAG_4DXFORM_COMPLETE))
        {
            memcpy(&stTranslation, gp_DEMO_CurrentPosInMemory, 12);
            gp_DEMO_CurrentPosInMemory += 12;
            fn_vDemoReadCompressedTransform(&stCompressedTransform);
            memcpy(&p_stListElement->stCompressedTransform, &stCompressedTransform, 42);
            fn_vDecompressTransform(hMatrix, &stCompressedTransform);
            POS_fn_vSetTranslationVector(hMatrix, &stTranslation);
            MTH3D_M_vCopyVector(&p_stListElement->_stTrs, &stTranslation);
        }
        if (DEMO_M_bTestFlag(Demo_Flag, DEMO_FLAG_4DXFORM_DELTA))
        {
            fn_vDemoReadCompressedTransform(&stCompressedTransform);
            memcpy(&p_stListElement->stCompressedTransform, &stCompressedTransform, 42);
            fn_vDecompressTransform(hMatrix, &stCompressedTransform);
            MAT_fn_vTranslate(hMatrix, &p_stListElement->_stTrs);
            p_stListElement->_stTrs.xX = hMatrix->stTransformMatrix.stCol_3.xX;
            p_stListElement->_stTrs.xY = hMatrix->stTransformMatrix.stCol_3.xY;
            p_stListElement->_stTrs.xZ = hMatrix->stTransformMatrix.stCol_3.xZ;
        }
        if (bIsCamera)
            FUN_0044de70(&hMatrix->stTransformMatrix);
        if (DEMO_M_bTestFlag(Demo_Flag, DEMO_FLAG_STATE_CHANGE))
        {
            memcpy(&wStateNumber, gp_DEMO_CurrentPosInMemory, 2);
            gp_DEMO_CurrentPosInMemory += 2;
            p_stListElement->wStateNumber = wStateNumber;
        }
        else
            wStateNumber = p_stListElement->wStateNumber;
        if (DEMO_M_bTestFlag(Demo_Flag, DEMO_FLAG_FRAME_CHANGE))
        {
            char szOutputMsg[8];

            memcpy(&uwForcedFrame, gp_DEMO_CurrentPosInMemory, 2);
            gp_DEMO_CurrentPosInMemory += 2;
            sprintf(szOutputMsg, "%4d\n", uwForcedFrame);
            OutputDebugStringA(szOutputMsg);
            p_stListElement->uwCurrentFrame = uwForcedFrame;
        }
        else
            uwForcedFrame = p_stListElement->uwCurrentFrame;
        *hSO->hGlobalMatrix = *hSO->hLocalMatrix;
        if (DEMO_M_bTestFlag(Demo_Flag, DEMO_FLAG_FRAME_CHANGE) || DEMO_M_bTestFlag(Demo_Flag, DEMO_FLAG_STATE_CHANGE))
        {
            bNoDisplay = FALSE;
            if (wStateNumber == 0x7FFF)
                p_stTmpState = h3dData->h_CurrentState;
            else if (wStateNumber >= 0)
            {
                LST2_M_StaticGetElementNumber(&h3dData->h_Family->hForStateArray, p_stTmpState, wStateNumber, i);
            }
            else
            {
                wStateNumber = -1 - wStateNumber;
                printf("switch to interm state # %d\n", wStateNumber);
                p_stTmpState = (struct tdstState_ *)FUN_0044c760(wStateNumber);
                if (p_stTmpState == NULL)
                {
                    printf("interm state is null : ignore it !\n");
                    p_stTmpState = h3dData->h_CurrentState;
                }
            }
            if (p_stTmpState != h3dData->h_CurrentState || uwForcedFrame == 0)
            {
                PLA_fn_bSetNewState(hSO, p_stTmpState, TRUE, FALSE, TRUE, FALSE, 0.0f, FALSE);
                if (hSO->hLinkedObject.p_stCharacter->h_Micro == NULL)
                    PLA_fn_vSetCurrFrame(hSO, uwForcedFrame);
            }
            else
            {
                lOldConstantSpeed = g_bAnimConstantSpeed;
                if (h3dData->h_CurrentState->p_stAnim)
                {
                    if (uwForcedFrame > *(unsigned short *)h3dData->h_CurrentState->p_stAnim)
                    {
                        uwForcedFrame = 1;
                        printf("forcing to %d\n", uwForcedFrame);
                        bNoDisplay = TRUE;
                    }
                }
                h3dData->xCurrentFrame = (float)(unsigned short)(uwForcedFrame - 1);
                g_bAnimConstantSpeed = 1;
                PLA_fn_bDoAnimPlayerForCharacter(hSO, bNoDisplay, FALSE);
                g_bAnimConstantSpeed = lOldConstantSpeed;
            }
        }
        if (DEMO_M_bTestFlag(Demo_Flag, DEMO_FLAG_TRANSPARENCY_CHANGE))
        {
            memcpy(&p_stListElement->ucTransparence, gp_DEMO_CurrentPosInMemory, 1);
            gp_DEMO_CurrentPosInMemory += 1;
            hSO->fTransparenceLevel = p_stListElement->ucTransparence;
            if (p_stListElement->ucTransparence == 0xFF)
                hSO->lDrawModeMask |= 8;
            else
            {
                hSO->lDrawModeMask &= ~8;
                PLA_fn_vUpdateTransparencyForModules(hSO);
            }
        }
    }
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

void FUN_0044e8f0(void)
{
    g_hDemoSOList = NULL;
}

void DEMO_fn_vDesInitGame(void)
{
    FUN_0044e8f0();
}

__inline void MTH4D_vSetVector(struct MTH4D_tdstVector_ *_p_stDest, float _xX, float _xY, float _xZ, float _xW)
{
    _p_stDest->xX = _xX;
    _p_stDest->xY = _xY;
    _p_stDest->xZ = _xZ;
    _p_stDest->xW = _xW;
}
