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

static unsigned int gs_hRandomHandleForTFMT = (unsigned int)-1;

struct tdstDefaultValuesForCharacter_ g_stDefaultValuesForCharacter = { MTH_C_ZERO, 2.0f, 0.0f };

#define GetLetterSpacing(n) (TFMT_ga_fLetterSpacing[(n)])

void __cdecl TFMT_vInitScapingTable(MTH_tdxReal _xValue);

int OffsetObjectTable = 0;
unsigned int TFMT_ga_ulNbScale = 0;
float TFMT_ga_fLetterScale[50];
float TFMT_ga_fLetterSpacing[256];
int g_bFreeTextAfficheBlocs[30];
int gp_SuperObjPersoGenerated[30];
struct stInfoTextAffiche_ g_stInfoTextAffiche[30];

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

short TFMT_wPositionModulesAccordingToText(
    struct stTfmtStatus_ *_p_stStatus, struct HIE_tdstSuperObject_ *_hSuperObjPerso,
    char *_pszText, int _lStart, int _lEnd, MTH_tdxReal _xScreenWidth,
    struct stTfmtLineResults_ *_d_stLineResults, short _wNbLines)
{
    short wNbCharsInCurrentLine, wCurrentChar = 0, wCurrentLine = 0;
    struct tdstObjectsTablesList_ *hTargetObjectTable = fn_h3dDataGetCurrentObjectsTable(M_GetMSHandle(_hSuperObjPerso,3dData));
    short wNbObjectsInTargetTable = fn_uwGetObjectTableNumberOfelements(hTargetObjectTable);

    char *pszInitText = _pszText, *pszEndText = _pszText + (_lEnd >= 0 ? _lEnd : strlen(_pszText));

    _pszText += _lStart;

    TFMT_vInitFormatterStatus(_p_stStatus, _hSuperObjPerso, _xScreenWidth);

    while ( (_pszText < pszEndText) && *_pszText )
    {

        wNbCharsInCurrentLine = TFMT_uwGetNbCharsFillingALine(_p_stStatus, _hSuperObjPerso, _pszText, &_xScreenWidth);

        switch ( _p_stStatus->cJustificationMode )
        {
        case 'r':
            _xScreenWidth = MTH_M_xSub(_p_stStatus->xScreenWidth, _xScreenWidth);
            break;

        case 'c':
            _xScreenWidth = MTH_M_xDiv(MTH_M_xSub(_p_stStatus->xScreenWidth, _xScreenWidth), MTH_C_2);
            break;

        default:
            _xScreenWidth = MTH_C_ZERO;
        }

        if ( _d_stLineResults && (_wNbLines >= 0) )
            _d_stLineResults[wCurrentLine].wStartChar = (short) (_pszText - pszInitText);

        while ( (wNbCharsInCurrentLine --) && (_pszText < pszEndText) )
        {
            unsigned char ucChar;
            ACP_tdxBool bLineBreak;
            short wSourceObject, wNbObjectsInSourceTable;

            _pszText = TFMT_pszReadNextChar ( _p_stStatus , _hSuperObjPerso , _pszText , & ucChar , & bLineBreak ) ;

            if ( ! _d_stLineResults )
            {
                if ( ucChar < ' ' )
                {
                    wSourceObject = -1 ;
                }
                else
                {
                    unsigned char ucTemp = fn_ucToTableElement ( ucChar ) ;
                    wSourceObject = (short) ( ucTemp + OffsetObjectTable ) ;
                }

                wNbObjectsInSourceTable = fn_uwGetObjectTableNumberOfelements(_p_stStatus->hSourceObjectTable);
                if ( wSourceObject >= 0 && wSourceObject < wNbObjectsInSourceTable )
                {
                    struct MAT_tdstTransformation_ *hChannelLocalMatrix;
                    struct HIE_tdstSuperObject_ *hChannelSuperObject;

                    fn_vCopyObjectFromObjectTabletoAnother(hTargetObjectTable, _p_stStatus->hSourceObjectTable, wCurrentChar, wSourceObject);

                    hChannelSuperObject = fn_hGetSuperObjectInChannel(fn_h3dDataGetChannelSOList(M_GetMSHandle(_hSuperObjPerso,3dData)), wCurrentChar);
                    if ( hChannelSuperObject )
                    {
                        struct MTH3D_tdstVector_ stV1;

                        hChannelLocalMatrix = HIE_fn_hGetSuperObjectMatrix(hChannelSuperObject);

                        MTH3D_M_vSetVectorElements(
                            &stV1,
                            MTH_M_xAdd(_xScreenWidth, MTH_M_xAdd(_p_stStatus->xBaseCharX, RND_fn_xGetRealRandomValue(gs_hRandomHandleForTFMT, MTH_M_xNeg(_p_stStatus->xRandomPosRadius), _p_stStatus->xRandomPosRadius))),
                            MTH_C_ZERO,
                            MTH_M_xAdd(_p_stStatus->xBaseCharZ, RND_fn_xGetRealRandomValue(gs_hRandomHandleForTFMT, MTH_M_xNeg(_p_stStatus->xRandomPosRadius), _p_stStatus->xRandomPosRadius))
                        );
                        POS_fn_vSetTranslationVector(hChannelLocalMatrix, &stV1);

                        if ( MTH_M_bDifferentWithEpsilon(_p_stStatus->xCharZoom, MTH_C_ONE, 0.0001f) )
                        {
                            MTH3D_M_vSetVectorElements(&stV1, _p_stStatus->xCharZoom, _p_stStatus->xCharZoom, _p_stStatus->xCharZoom);
                            MAT_fn_vSetScale(hChannelLocalMatrix, &stV1);
                        }
                    }
                }
            }
            wCurrentChar ++;
        }

        if ( _d_stLineResults && (_wNbLines >= 0) )
        {
            _d_stLineResults[wCurrentLine].wEndChar = (short) (_pszText - pszInitText);
            _d_stLineResults[wCurrentLine].stLineOrigin.xX = _xScreenWidth;
            _d_stLineResults[wCurrentLine].stLineOrigin.xY = MTH_C_ZERO;
            _d_stLineResults[wCurrentLine].stLineOrigin.xZ =(_p_stStatus->xBaseCharZ)  ;
        }

        if ( _pszText < pszEndText )
        {
            if ( *_pszText == '/' )
            {
                ACP_tdxBool bLineBreak;
                do
                {
                    unsigned char ucChar;

                    _pszText = TFMT_pszReadNextChar(_p_stStatus, _hSuperObjPerso, _pszText, & ucChar, &bLineBreak);
                } while ( !bLineBreak );
            }
            else
            {
                _p_stStatus->xBaseCharZ -= _p_stStatus->xLineHeight;
                _p_stStatus->xBaseCharX = _p_stStatus->xBaseToAddX = MTH_C_ZERO;
            }
        }

        _wNbLines --;
        wCurrentLine ++;
    }

    while ( wCurrentChar < wNbObjectsInTargetTable )
    {
        fn_vCopyObjectFromObjectTabletoAnother(hTargetObjectTable, _p_stStatus->hSourceObjectTable, wCurrentChar, 0);
        wCurrentChar ++;
    }

    return wCurrentLine;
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

void TEXT_vComputeLengthOgString(char* p_szString, struct stTfmtStatus_* p_stStatus)
{
    register long lNbChar = 0;
    MTH_tdxReal xZoom, xMaxScreenWidth = MTH_C_ZERO;
    ACP_tdxBool bLineBreak = FALSE, bStartLine = FALSE;

    while (*p_szString)
    {
        if (*p_szString == '/')
        {
            ++p_szString;
            p_szString += TFMT_lProcessFormater(p_stStatus, p_szString, &bLineBreak, &bStartLine);
            if (bLineBreak)
            {
                xMaxScreenWidth = MTH_M_xMax(xMaxScreenWidth, p_stStatus->xScreenWidth);
                p_stStatus->xScreenWidth = MTH_C_ZERO;
                bLineBreak = FALSE;
            }
        }
        else
        {
            xZoom = p_stStatus->xCharZoom;
            if (MTH_M_bEqualZero(xZoom))
            {
                if (TFMT_ga_ulNbScale)
                    xZoom = TFMT_ga_fLetterScale[(lNbChar % TFMT_ga_ulNbScale)];
                else
                    xZoom = MTH_C_ONE;
            }
            lNbChar++;
            p_stStatus->xScreenWidth += MTH_M_xMul(xZoom, p_stStatus->xCharWidth ? p_stStatus->xCharWidth : GetLetterSpacing(fn_ucToTableElement(*p_szString)));
            p_szString++;
        }
    }
    p_stStatus->xScreenWidth = MTH_M_xMax(p_stStatus->xScreenWidth, xMaxScreenWidth);
}

char* TFMT_pszReadNextChar2(struct stTfmtStatus_* _p_stStatus, struct HIE_tdstSuperObject_* _hSuperObjPerso, char * _pszCurrentChar, unsigned char* _p_ucReturnedChar, unsigned char* _p_bLineBreak, int bDisplayFullString, short * wCurrentChar, unsigned int* ulEvent, unsigned int** ulDelay, short * wCurrentChar4Channels, unsigned short* p_uwIndexOfChar)
{
    unsigned char ucChar;
    unsigned short uwLenString;
    int lNbChar;
    float xPrevZoom;

    struct stTfmtStatus_* p_stStatus;
    float xPrevWidth;
    float xZoom;
    float xWidth;
    unsigned char bStartLine;
    int i;
    unsigned char ucTemp;

    lNbChar = 0;
    xPrevWidth = 0.0f;
    xWidth = 0.0f;
    xZoom = 0.0f;
    xPrevZoom = 0.0f;
    *_p_bLineBreak = 0;

    if (!bDisplayFullString)
    {
        i = 0;
        bStartLine = 1;
        uwLenString = strlen(_pszCurrentChar);
        ucChar = _pszCurrentChar[*wCurrentChar];

        if (*ulEvent)
        {
            if (ucChar == '/')
            {

                ucChar = _pszCurrentChar[*wCurrentChar] + 1;
                if (ucChar == 'E' || ucChar == 'e')
                {
                    (*wCurrentChar)++;
                    *ulEvent = atoi(_pszCurrentChar + ++(*wCurrentChar));
                    while (_pszCurrentChar[(*wCurrentChar)++] != ':')
                        ;
                }
                else
                {
                    *ulEvent = 0;
                }
            }
            else
            {
                *ulEvent = 0;
            }
            *_p_ucReturnedChar = 0;
            _pszCurrentChar += uwLenString;
            return _pszCurrentChar;
        }

        while (ucChar == '/')
        {
            ucChar = _pszCurrentChar[++(*wCurrentChar)];

            if (ucChar == 'E' || ucChar == 'e')
            {
                *ulEvent = atoi(_pszCurrentChar + ++(*wCurrentChar));
                while (_pszCurrentChar[(*wCurrentChar)++] != ':')
                    ;
                *_p_ucReturnedChar = 0;
                _pszCurrentChar += uwLenString;
                return _pszCurrentChar;
            }

            if (ucChar == 'D' || ucChar == 'd' || ucChar == 'P' || ucChar == 'p')
            {
                **ulDelay = atoi(_pszCurrentChar + ++(*wCurrentChar));
                if (ucChar == 'P' || ucChar == 'p')
                    **ulDelay = -**ulDelay;
                while (_pszCurrentChar[(*wCurrentChar)++] != ':')
                    ;
                *_p_ucReturnedChar = 0;
                _pszCurrentChar += uwLenString;
                return _pszCurrentChar;
            }

            while (_pszCurrentChar[(*wCurrentChar)++] != ':')
                ;
            ucChar = _pszCurrentChar[*wCurrentChar];
        }

        *wCurrentChar4Channels = -1;

        for (; i <= *wCurrentChar; i++)
        {
            ucChar = _pszCurrentChar[i];
            if (ucChar == '/')
            {
                i += TFMT_lProcessFormater(_p_stStatus, _pszCurrentChar + i + 1, _p_bLineBreak, &bStartLine);
                continue;
            }

            xZoom = _p_stStatus->xCharZoom;
            if (MTH_M_bEqualZero(xZoom))
            {
                if (TFMT_ga_ulNbScale)
                    xZoom = TFMT_ga_fLetterScale[lNbChar % TFMT_ga_ulNbScale];
                else
                    xZoom = 1.0f;
            }
            _p_stStatus->xCurCharZoom = xZoom;

            if (_p_stStatus->xCharWidth)
            {
                xWidth = (p_stStatus = _p_stStatus)->xCharWidth;
            }
            else
            {
                ucTemp = fn_ucToTableElement(ucChar);
                xWidth = TFMT_ga_fLetterSpacing[ucTemp];
            }

            (*wCurrentChar4Channels)++;
            if (!bStartLine)
                _p_stStatus->xBaseToAddX += MTH_M_xMul(xPrevZoom, xPrevWidth);
            else
                bStartLine = 0;

            lNbChar++;
            xPrevZoom = xZoom;
            xPrevWidth = xWidth;
        }

        _p_stStatus->xCurCharWidth = MTH_M_xMul(xZoom, xWidth);
        _p_stStatus->xBaseCharX += _p_stStatus->xBaseToAddX;
    }
    else
    {
        bStartLine = 0;
        uwLenString = strlen(_pszCurrentChar);
        lNbChar = *p_uwIndexOfChar;

        while (*_pszCurrentChar++ == '/')
            _pszCurrentChar += TFMT_lProcessFormater(_p_stStatus, _pszCurrentChar, _p_bLineBreak, &bStartLine);
        ucChar = _pszCurrentChar[-1];

        xZoom = _p_stStatus->xCharZoom;
        if (MTH_M_bEqualZero(xZoom))
        {
            if (TFMT_ga_ulNbScale)
                xZoom = TFMT_ga_fLetterScale[lNbChar % TFMT_ga_ulNbScale];
            else
                xZoom = 1.0f;
        }
        _p_stStatus->xCurCharZoom = xZoom;

        if (!bStartLine)
            _p_stStatus->xBaseCharX += _p_stStatus->xBaseToAddX;
        else
            bStartLine = 0;

        if (_p_stStatus->xCharWidth)
        {
            _p_stStatus->xBaseToAddX = MTH_M_xMul(xZoom, _p_stStatus->xCharWidth);
        }
        else
        {
            ucTemp = fn_ucToTableElement(ucChar);
            _p_stStatus->xBaseToAddX = MTH_M_xMul(xZoom, TFMT_ga_fLetterSpacing[ucTemp]);
        }

        _p_stStatus->xCurCharWidth = _p_stStatus->xBaseToAddX;
        lNbChar++;
    }

    *_p_ucReturnedChar = ucChar;
    if (!bDisplayFullString)
        _pszCurrentChar += uwLenString;
    *p_uwIndexOfChar = lNbChar;
    return _pszCurrentChar;
}

void fn_vImplementFirstTimeChannelCreation(struct tdst3dData_* h_Current3dData, unsigned short uwNbChannels)
{
    struct tdstAChannel_* hChannelArray;

    h_Current3dData->ulNumberOfChannels = uwNbChannels;
    fn_vInitCSOList(&hChannelArray, uwNbChannels);
    fn_v3dDataSetChannelSOList(h_Current3dData, hChannelArray);
    fn_v3dDataSetFirstActiveChannel(h_Current3dData, hChannelArray);
}

void fn_vImplementChannelUpdate(struct HIE_tdstSuperObject_* _hSuperObjPerso, short _wCurrentChar4Channels, short _wSourceObject, float _xBaseCharX, float _xBaseCharZ, float _xCurCharWidth, float _xRandomPosRadius, float _xCurCharZoom)
{
    struct tdst3dData_* h_Current3dData;
    struct tdstAChannel_* hChannelArray;
    struct tdstAChannel_* p_stChannel;
    struct HIE_tdstSuperObject_* p_stSO_Child;
    struct MAT_tdstTransformation_* hChannelLocalMatrix;
    struct MTH3D_tdstVector_ stTransformation;
    struct tdstObjectsTableElement_* d_stCurrentObjectsTable;

    h_Current3dData = M_GetMSHandle(_hSuperObjPerso, 3dData);
    d_stCurrentObjectsTable = fn_h3dDataGetCurrentObjectsTable(h_Current3dData)->d_stObjectsTable;
    hChannelArray = fn_h3dDataGetChannelSOList(h_Current3dData);

    p_stSO_Child = PLA_fn_hFindNextFreeSupObj();
    HIE_fn_vSuperObjectAddTail(_hSuperObjPerso, p_stSO_Child);

    p_stChannel = &hChannelArray[_wCurrentChar4Channels];
    p_stChannel->bControlledChannel = TRUE;
    MAT_fn_vSetIdentity(HIE_fn_hGetSuperObjectMatrix(p_stSO_Child));
    p_stChannel->hSupObject = p_stSO_Child;

    HIE_M_vSetSuperObjectMember(p_stSO_Child, ulTypeOfLinkedObject, d_stCurrentObjectsTable[_wSourceObject].h_Target ? HIE_C_ulPO : HIE_C_ulSuperObject);
    HIE_M_vSetSuperObjectMember(p_stSO_Child, hLinkedObject.p_Void, d_stCurrentObjectsTable[_wSourceObject].h_Target);
    HIE_fn_vSetSuperObjectTransparenceLevel(p_stSO_Child, MTH_M_xLongToReal(255));

    if (_wCurrentChar4Channels)
    {
        hChannelArray[_wCurrentChar4Channels - 1].p_stNextActiveChannel = p_stChannel;
    }

    if (p_stSO_Child != NULL)
    {

        hChannelLocalMatrix = HIE_fn_hGetSuperObjectMatrix(p_stSO_Child);

        MTH3D_M_vSetVectorElements(&stTransformation,
            MTH_M_xAdd(MTH_M_xAdd(_xBaseCharX, RND_fn_xGetRealRandomValue(gs_hRandomHandleForTFMT, MTH_M_xNeg(_xRandomPosRadius), _xRandomPosRadius)),
                       MTH_M_xMul(_xCurCharWidth, MTH_M_xConstFloatToReal(0.5f))),
            MTH_C_ZERO,
            MTH_M_xAdd(_xBaseCharZ, RND_fn_xGetRealRandomValue(gs_hRandomHandleForTFMT, MTH_M_xNeg(_xRandomPosRadius), _xRandomPosRadius)));
        POS_fn_vSetTranslationVectorInlined(hChannelLocalMatrix, &stTransformation);

        if (MTH_M_xAbs(_xCurCharZoom - MTH_C_ONE) > 0.0001f)
        {
            MTH3D_M_vSetVectorElements(&stTransformation, _xCurCharZoom, _xCurCharZoom, _xCurCharZoom);
            MAT_fn_vSetScale(hChannelLocalMatrix, &stTransformation);
        }
    }
}

unsigned int TFMT_wPositionModulesAccordingToText2(struct stTfmtStatus_* _p_stStatus, struct HIE_tdstSuperObject_* _hSuperObjPerso, char* _pszText, int _lStart, int _lEnd, unsigned char* bFirstTimeZ, short* pwCurrentChar, unsigned int* ulDelay)
{
    struct tdst3dData_* h_Current3dData;
    short wCurrentChar = 0, wCurrentChar4Channels = 0;
    unsigned short uwLenOfString = 0, uwIndexOfChar;
    unsigned int ulEvent = 0;
    BOOL bDisplayFullString = FALSE;
    char *pszEndText = _pszText + (_lEnd >= 0 ? _lEnd : strlen(_pszText));

    if (*bFirstTimeZ == TRUE)
    {
        uwLenOfString = (unsigned short)strlen(_pszText);
    }

    wCurrentChar = *pwCurrentChar;

    if (wCurrentChar == -1)
    {
        bDisplayFullString = TRUE;
        wCurrentChar = 0;
    }

    _pszText += _lStart;
    uwIndexOfChar = (unsigned short)_lStart;

    TFMT_vInitFormatterStatus(_p_stStatus, _hSuperObjPerso, MTH_C_ZERO);

    h_Current3dData = M_GetMSHandle(_hSuperObjPerso, 3dData);

    while ((_pszText < pszEndText) && *_pszText)
    {

        while (_pszText < pszEndText)
        {
            unsigned char bLineBreak;
            unsigned char ucChar;
            short wSourceObject, wNbObjectsInSourceTable;

            _pszText = TFMT_pszReadNextChar2(_p_stStatus, _hSuperObjPerso, _pszText, &ucChar, &bLineBreak,
                                             bDisplayFullString, &wCurrentChar, &ulEvent, &ulDelay,
                                             &wCurrentChar4Channels, &uwIndexOfChar);

            wNbObjectsInSourceTable = fn_uwGetObjectTableNumberOfelements(_p_stStatus->hSourceObjectTable);

            if (ucChar < ' ')
            {
                wSourceObject = -1;
            }
            else
            {
                unsigned char ucTemp = fn_ucToTableElement(ucChar);
                wSourceObject = (short)(ucTemp + OffsetObjectTable);
            }

            if (wSourceObject < 0 || wSourceObject >= wNbObjectsInSourceTable)
            {
                *pwCurrentChar = wCurrentChar;
                return ulEvent;
            }
            else
            {

                if (*bFirstTimeZ == TRUE)
                {
                    fn_vImplementFirstTimeChannelCreation(h_Current3dData, uwLenOfString);
                    *bFirstTimeZ = FALSE;
                }

                fn_vImplementChannelUpdate(_hSuperObjPerso, wCurrentChar4Channels, wSourceObject,
                                           _p_stStatus->xBaseCharX, _p_stStatus->xBaseCharZ,
                                           _p_stStatus->xCurCharWidth, _p_stStatus->xRandomPosRadius,
                                           _p_stStatus->xCurCharZoom);
            }
            wCurrentChar4Channels++;
            *pwCurrentChar = ++wCurrentChar;
        }
    }

    return ulEvent;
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
