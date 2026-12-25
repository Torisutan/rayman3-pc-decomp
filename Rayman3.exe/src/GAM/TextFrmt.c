#include <stddef.h>
#include <string.h>
#include <stdlib.h>
#include "AI.h"
#include "GAM.h"
#include "MAT.h"
#include "MTH.h"
#include "IPT.h"
#include "MEC.h"
#include "MOR.h"
#include "PO.h"
#include "SCT.h"
#include "LST.h"
#include "RND.h"
#include "LDR/Specif/u_memory.h"
#include "LDR/Specif/u_script.h"
#include "SPO.h"

#define TFMT_C_xZero                  (0.0f)

struct tdstDefaultValuesForCharacter_ {
    float m_xCharWidth;
    float m_xLineHeight;
    float m_xCharZoom;
};

static unsigned int gs_hRandomHandleForTFMT;

struct tdstDefaultValuesForCharacter_ g_stDefaultValuesForCharacter;

void __cdecl TFMT_vInitScapingTable(MTH_tdxReal _xValue);

__inline void TFMT_vInitStatus(struct stTfmtStatus_* _p_stStatus, struct HIE_tdstSuperObject_* _hSuperObjPerso, float _xScreenWidth)
{
    OffsetObjectTable = 0;
    if (gs_hRandomHandleForTFMT == (unsigned int)-1)
        gs_hRandomHandleForTFMT = RND_fn_hReserveANewHandleIndex();

    _p_stStatus->xScreenWidth = _xScreenWidth;
    _p_stStatus->xBaseCharZ = 0.0f;
    _p_stStatus->xBaseCharX = 0.0f;
    _p_stStatus->xBaseToAddX = 0.0f;
    _p_stStatus->xCharWidth = g_stDefaultValuesForCharacter.m_xCharWidth;
    _p_stStatus->xLineHeight = g_stDefaultValuesForCharacter.m_xLineHeight;
    _p_stStatus->xCharZoom = g_stDefaultValuesForCharacter.m_xCharZoom;
    _p_stStatus->xCurCharZoom = 0.0f;
    _p_stStatus->cJustificationMode = 'l';
    _p_stStatus->hSourceObjectTable = fn_hGetObjectsTableOfFamilyByIndex(_hSuperObjPerso->hLinkedObject.p_stCharacter->h_3dData->h_Family, 0);
    _p_stStatus->xRandomPosRadius = 0.0f;
}

__inline void TFMT_vSetTranslation(struct MAT_tdstTransformation_* _hMatrix, tduTfmtV* _p_stVector)
{
    int* p_lDst;

    if (_hMatrix->eType == 1)
    {
        _hMatrix->eType = 2;
    }
    p_lDst = (int*)&_hMatrix->stTransformMatrix.stCol_3;
    p_lDst[0] = _p_stVector->i[0];
    p_lDst[1] = _p_stVector->i[1];
    p_lDst[2] = _p_stVector->i[2];
    _hMatrix->stTransformMatrix.stCol_3.xW = 1.0f;
}

__inline unsigned char fn_ucToTableElement(int _n)
{
    if (_n < ' ')
        _n = 0;
    else if (_n >= 'a' && _n <= 'z')
        _n -= ' ' + ' ';
    else if (_n >= 'A' && _n <= 'Z')
        _n -= ' ';
    else if (_n >= 160)
        _n -= ' ' + ' ';
    else
        _n -= ' ';

    return (unsigned char)_n;
}

__inline struct tdstFamilyList_* fn_h3dDataGetFamily(struct tdst3dData_* h_3dData) { return h_3dData->h_Family; }

void __cdecl TFMT_vSetDefaultValuesCharacter(
    MTH_tdxReal _xCharWidth, MTH_tdxReal _xLineHeight, MTH_tdxReal _xCharZoom)
{
	g_stDefaultValuesForCharacter.m_xCharWidth  = MTH_C_ZERO ;
	if ( MTH_M_bGreaterEqual(_xLineHeight, MTH_C_ZERO) )
	{
		g_stDefaultValuesForCharacter.m_xLineHeight = _xLineHeight;

	}
	if ( MTH_M_bGreaterEqual(_xCharZoom, MTH_C_ZERO) )
	{
		g_stDefaultValuesForCharacter.m_xCharZoom   = _xCharZoom;
	}
    TFMT_vInitScapingTable(_xCharWidth);
}

void __cdecl TFMT_vInitFormatterStatus(struct stTfmtStatus_ *_p_stStatus,
                                       struct HIE_tdstSuperObject_ *_hSuperObjPerso,
                                       MTH_tdxReal _xScreenWidth)
{
    OffsetObjectTable = 0;

	if ( gs_hRandomHandleForTFMT == -1 )
		gs_hRandomHandleForTFMT = RND_fn_hReserveANewHandleIndex();

    _p_stStatus->xScreenWidth = _xScreenWidth;
    _p_stStatus->xBaseCharX = _p_stStatus->xBaseCharZ = TFMT_C_xZero;
    _p_stStatus->xBaseToAddX = TFMT_C_xZero;
	_p_stStatus->xCharWidth = g_stDefaultValuesForCharacter.m_xCharWidth;
	_p_stStatus->xLineHeight = g_stDefaultValuesForCharacter.m_xLineHeight;
	_p_stStatus->xCharZoom = g_stDefaultValuesForCharacter.m_xCharZoom;
    _p_stStatus->xCurCharZoom = TFMT_C_xZero;
    _p_stStatus->cJustificationMode = 'l';
    _p_stStatus->hSourceObjectTable = fn_hGetObjectsTableOfFamilyByIndex(
        fn_h3dDataGetFamily(M_GetMSHandle(_hSuperObjPerso,3dData)), 0);
    _p_stStatus->xRandomPosRadius = TFMT_C_xZero;
}

char* TFMT_pszReadNextChar(struct stTfmtStatus_* _p_stStatus, struct HIE_tdstSuperObject_* _hSuperObjPerso, char* _pszCurrentChar, unsigned char* _p_ucReturnedChar, unsigned char* _p_bLineBreak)
{
    unsigned char ucChar;
    int lValue;
    float xZoom;
    unsigned char ucTemp;

    *_p_bLineBreak = 0;
    if (_pszCurrentChar != NULL && (ucChar = *_pszCurrentChar++) != 0)
    {
        while (ucChar == '/')
        {
            switch (*_pszCurrentChar)
            {
                case 'L':
                case 'l':
                    *_p_bLineBreak = 1;
                    _p_stStatus->xBaseToAddX = 0.0f;
                    _p_stStatus->xBaseCharX = 0.0f;
                    _p_stStatus->xBaseCharZ -= _p_stStatus->xLineHeight;
                    break;

                case 'Z':
                case 'z':
                    _pszCurrentChar++;
                    _p_stStatus->xCharZoom = (float)atoi(_pszCurrentChar) / 1000.0f;
                    break;

                case 'W':
                case 'w':
                    _pszCurrentChar++;
                    _p_stStatus->xCharWidth = _p_stStatus->xCharZoom * ((float)atoi(_pszCurrentChar) / 1000.0f);
                    break;

                case 'H':
                case 'h':
                    _pszCurrentChar++;
                    _p_stStatus->xLineHeight = _p_stStatus->xCharZoom * ((float)atoi(_pszCurrentChar) / 1000.0f);
                    break;

                case 'C':
                case 'c':
                    _pszCurrentChar++;
                    _p_stStatus->hSourceObjectTable = fn_hGetObjectsTableOfFamilyByIndex(fn_h3dDataGetFamily(_hSuperObjPerso->hLinkedObject.p_stCharacter->h_3dData), (short)atoi(_pszCurrentChar));
                    break;

                case 'o':
                case 'O':
                    _pszCurrentChar++;
                    OffsetObjectTable = atoi(_pszCurrentChar);
                    break;

                case 'J':
                case 'j':
                    _pszCurrentChar++;
                    _p_stStatus->cJustificationMode = *_pszCurrentChar;
                    break;

                case 'R':
                case 'r':
                    _pszCurrentChar++;
                    lValue = atoi(_pszCurrentChar);
                    _p_stStatus->xRandomPosRadius = (float)lValue / 1000.0f;
                    RDN_fn_vSetRandomSeed(gs_hRandomHandleForTFMT, lValue);
                    break;

                case '/':
                    _pszCurrentChar++;
                    break;

                case ':':
                    _pszCurrentChar++;
                    break;
            }

            do
            {
                _pszCurrentChar++;
            } while (*_pszCurrentChar != ':');
            _pszCurrentChar++;

            ucChar = *_pszCurrentChar;
            if (!*_p_bLineBreak)
                _pszCurrentChar++;
        }

        if (_p_stStatus->xBaseCharX == 0.0f && ucChar == ' ')
        {
            do
            {
                ucChar = *_pszCurrentChar++;
            } while (ucChar == ' ');
        }

        _p_stStatus->xBaseCharX += _p_stStatus->xBaseToAddX;

        if (!*_p_bLineBreak)
        {
            if (_p_stStatus->xCharWidth)
            {
                _p_stStatus->xBaseToAddX = _p_stStatus->xCharWidth;
            }
            else
            {
                xZoom = _p_stStatus->xCharZoom;
                if (MTH_M_bIsNull(xZoom))
                {
                    if (TFMT_ga_ulNbScale)
                        xZoom = TFMT_ga_fLetterScale[0];
                    else
                        xZoom = 1.0f;
                }
                _p_stStatus->xBaseToAddX = MTH_M_xMul(xZoom, TFMT_ga_fLetterSpacing[fn_ucToTableElement(ucChar)]);
            }
        }
    }
    else
    {
        *_p_bLineBreak = 1;
        *_p_ucReturnedChar = 0;
        return NULL;
    }

    *_p_ucReturnedChar = ucChar;
    return _pszCurrentChar;
}

unsigned short TFMT_uwGetNbCharsFillingALine(struct stTfmtStatus_* p_stStatus, struct HIE_tdstSuperObject_* hSuperObjPerso, char* pszText, float* p_xActualWidth)
{
    struct stTfmtStatus_ stTfmtStatusSave;
    unsigned char ucCurrentChar;
    short wCharIndex;
    unsigned char bLineBreak;
    {
        float xCurrentWidth;
        float xScreenWidth;
        float xNewWidth;

        wCharIndex = 0;

        xScreenWidth = p_stStatus->xScreenWidth; xCurrentWidth = 0.0f;

        stTfmtStatusSave = *p_stStatus;

        if (MTH_M_bLessZero(xScreenWidth))
            xScreenWidth = 1000.0f;

        do
        {
            pszText = TFMT_pszReadNextChar(p_stStatus, hSuperObjPerso, pszText, &ucCurrentChar, &bLineBreak);
            if (!bLineBreak)
            {
                xNewWidth = xCurrentWidth + p_stStatus->xCharWidth;
                if (xNewWidth < xScreenWidth)
                {
                    xCurrentWidth = xNewWidth;
                    wCharIndex++;
                }
                else
                {
                    bLineBreak = 1;
                }
            }
        } while (!bLineBreak);

        *p_stStatus = stTfmtStatusSave;
        *p_xActualWidth = xCurrentWidth;
    }
    return (unsigned short)wCharIndex;
}

long TFMT_lProcessFormater(struct stTfmtStatus_ *p_stStatus, char *szString,
                                  ACP_tdxBool *p_bLineBreak, ACP_tdxBool *p_bStartLine)
{
    long i = 1;

    switch (*(szString++))
    {
    case 'C':
    case 'c':
        p_stStatus->cJustificationMode = 'c';
        break;

    case 'H':
    case 'h':

        p_stStatus->xLineHeight = MTH_M_xDiv(MTH_M_xLongToReal(atoi(szString)), MTH_M_xLongToReal(1000));
        break;

    case 'L':
    case 'l':
        *p_bLineBreak = TRUE;
        *p_bStartLine = TRUE;
        p_stStatus->xBaseCharX = p_stStatus->xBaseToAddX = MTH_C_ZERO;
        p_stStatus->xBaseCharZ -= p_stStatus->xLineHeight;
        break;

    case 'W':
    case 'w':

        p_stStatus->xCharWidth = MTH_M_xDiv(MTH_M_xLongToReal(atoi(szString)), MTH_M_xLongToReal(1000));
        break;

    case 'Z':
    case 'z':

        p_stStatus->xCharZoom = MTH_M_xDiv(MTH_M_xLongToReal(atoi(szString)), MTH_M_xLongToReal(1000));
        break;

    case 'o':
    case 'O':
        OffsetObjectTable = atoi(szString);
        break;
    }
    while (*szString != ':')
    {
        szString++;
        i++;
    }
    return (++i);
}

void TFMT_vChangeLetter(struct HIE_tdstSuperObject_* hSuperObjPerso, unsigned char ucPosLetter, unsigned char ucLetter)
{
    struct tdst3dData_* h_Current3dData;
    struct tdstAChannel_* hChannelArray;
    struct tdstAChannel_* p_stChannel;
    struct tdstObjectsTableElement_* d_stCurrentObjectsTable;
    short wSourceObject;
    short wNbObjectsInSourceTable;
    unsigned char ucTemp;
    h_Current3dData = hSuperObjPerso->hLinkedObject.p_stCharacter->h_3dData;
    d_stCurrentObjectsTable = h_Current3dData->h_CurrentObjectsTable->d_stObjectsTable;
    hChannelArray = h_Current3dData->hArrayOfChannels;
    wNbObjectsInSourceTable = (short)fn_uwGetObjectTableNumberOfelements(fn_hGetObjectsTableOfFamilyByIndex(fn_h3dDataGetFamily(h_Current3dData), 0));
    if (ucLetter < 32)
    {
        wSourceObject = -1;
    }
    else
    {
        ucTemp = fn_ucToTableElement(ucLetter);
        wSourceObject = (short)(ucTemp + OffsetObjectTable);
    }
    if (wSourceObject >= 0 && wSourceObject < wNbObjectsInSourceTable)
    {
        p_stChannel = &hChannelArray[ucPosLetter];
        p_stChannel->hSupObject->ulTypeOfLinkedObject = d_stCurrentObjectsTable[wSourceObject].h_Target ? HIE_C_ulPO : HIE_C_ulSuperObject;
        p_stChannel->hSupObject->hLinkedObject.p_Void = d_stCurrentObjectsTable[wSourceObject].h_Target;
    }
}

void TFMT_vInitTextAfficheStructure(void)
{
    int iCpt;

    for (iCpt = 0; iCpt < 30; iCpt++)
    {
        memset(&g_stInfoTextAffiche[iCpt], 0, sizeof(struct stInfoTextAffiche_));
        g_stInfoTextAffiche[iCpt].bFirstInit = 1;
        g_bFreeTextAfficheBlocs[iCpt] = 1;
        gp_SuperObjPersoGenerated[iCpt] = 0;
    }
}

unsigned char TFMT_ucNumberOfCurrentTextAffiche(struct HIE_tdstSuperObject_* p_SuperObjPersoTreated)
{
    unsigned char i;

    for (i = 0; i < 30; i++)
    {
        if ((int)p_SuperObjPersoTreated == gp_SuperObjPersoGenerated[i])
            return i;
    }
    return i;
}

unsigned char TFMT_ucSetNumber4CurrentTextAffiche(void)
{
    unsigned char i;

    for (i = 0; i < 30; i++)
    {
        if (g_bFreeTextAfficheBlocs[i])
        {
            g_bFreeTextAfficheBlocs[i] = 0;
            break;
        }
    }
    return i;
}

void TFMT_ucClearNumberOfCurrentTextAffiche(struct HIE_tdstSuperObject_* p_SuperObjPersoTreated)
{
    unsigned char i;

    for (i = 0; i < 30; i++)
    {
        if ((int)p_SuperObjPersoTreated == gp_SuperObjPersoGenerated[i])
        {
            g_bFreeTextAfficheBlocs[i] = 1;
            gp_SuperObjPersoGenerated[i] = 0;
            memset(&g_stInfoTextAffiche[i], 0, sizeof(struct stInfoTextAffiche_));
            g_stInfoTextAffiche[i].bFirstInit = 1;
            break;
        }
    }
}

void __cdecl TFMT_vInitScapingTable(MTH_tdxReal _xValue)
{
    long i;

    for (i = 0; i < TFMT_MAX_WIDTHTABLEELMENT; i++)
        TFMT_ga_fLetterSpacing[i] = _xValue;
}

void TFMT_vUpdateSpacingTable(char* szText)
{
    char* szCur;
    int i;

    szCur = strtok(szText, ":");
    TFMT_ga_fLetterSpacing[0] = (float)atol(szCur) / 1000.0f;
    i = 1;
    while (szCur != NULL && i < 256)
    {
        szCur = strtok(NULL, ":");
        if (szCur != NULL)
        {
            TFMT_ga_fLetterSpacing[i] = (float)atol(szCur) / 1000.0f; i++;
            szCur[-1] = ':';
        }
    }
}

void TFMT_vUpdateScaleTable(char* szText)
{
    char* szCur;
    int i;

    szCur = strtok(szText, ":");
    TFMT_ga_fLetterScale[0] = (float)atol(szCur) / 1000.0f;
    i = 1;
    while (szCur != NULL && i < 256)
    {
        szCur = strtok(NULL, ":");
        if (szCur != NULL)
        {
            TFMT_ga_fLetterScale[i] = (float)atol(szCur) / 1000.0f; i++;
            szCur[-1] = ':';
        }
    }
    TFMT_ga_ulNbScale = i;
}

struct tdstAnim3d_* fn_p_stGetAnimInState(struct tdstState_* h_State)
{
    return h_State->p_stAnim;
}
