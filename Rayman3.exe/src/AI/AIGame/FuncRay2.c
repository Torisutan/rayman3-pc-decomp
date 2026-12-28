#define ONLY4DEBUG
#include <windows.h>
#include <stddef.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include "AI.h"
#include "MTH.h"
#include "MAT.h"
#include "COL.h"
#include "GAM.h"
#include "MEC.h"
#include "PCS.h"
#include "SCT.h"
#include "GLI.h"
#include "PO.h"
#include "POS.h"
#include "SHW.h"
#include "SPO.h"
#include "SVG.h"
#include "TMR.h"
#include "AI/AIBase/AIMacros.h"
#include "DataRay2.h"
#include "AI/AIGame/Specif/AITools.h"
#include "LDR/Specif/u_script.h"
#include "LDR/Specif/u_string.h"

#define AI_FR2_xNormEpsilon (1.0e-9f)

struct COL_tdstCollideObject_ *fn_hGetGeometricZdxOfTypeAtIndex(unsigned char ucZoneType,unsigned short uwIndex,struct HIE_tdstSuperObject_ * hSuperObj);

void fn_vInternGetZDxCenter( struct HIE_tdstSuperObject_ *_hCharacter, GMT_tdxMask _xMask, unsigned char _ucZoneType, ACP_tdxBool _bInGlobalCoordinates, struct MTH3D_tdstVector_ *_p_stReturnVector );
ACP_tdxBool __cdecl fn_vGetZoneCenter(struct COL_tdstCollideObject_ *_hGeoObj, struct MTH3D_tdstVector_ *_hZoneCenter);
LONG FUN_004d57b0(HKEY hKey, LPCTSTR szSubKey, LPTSTR szData);

__inline float MTH_M_xSqrNorm3(float _x, float _y, float _z) { return _x * _x + _y * _y + _z * _z; }

__inline float MTH_xCross(float _a, float _b, float _c, float _d) { float _r; _r = _a * _b - _c * _d; return _r; }

__inline unsigned char fn_ucIsMaskedMiscFlag(struct tdstStandardGame_* _hStdGame) { return (unsigned char)((_hStdGame->ucMiscFlags & 1) ? 1 : 0); }

extern long DAT_00754f2c;
void M2D_fn_vDisplayEndOfGameRecapPage(void);
int FUN_004ff000(void);
void FUN_004ff390(void);
long FUN_004ff4b0(void);
__inline HINSTANCE GotoURL(LPCTSTR url, int showcmd)
{
    char key[MAX_PATH + MAX_PATH];
    HINSTANCE hinst = ShellExecute(NULL, "open", url, NULL, NULL, showcmd);

    if ((UINT)hinst <= HINSTANCE_ERROR)
    {
        if (FUN_004d57b0(HKEY_CLASSES_ROOT, ".htm", key) == ERROR_SUCCESS)
        {
            lstrcat(key, "\\shell\\open\\command");
            if (FUN_004d57b0(HKEY_CLASSES_ROOT, key, key) == ERROR_SUCCESS)
            {
                char *pos;

                pos = strstr(key, "\"%1\"");
                if (pos == NULL)
                {
                    pos = strstr(key, "%1");
                    if (pos == NULL)
                        pos = key + lstrlen(key) - 1;
                    else
                        *pos = '\0';
                }
                else
                    *pos = '\0';

                lstrcat(pos, " ");
                lstrcat(pos, url);
                hinst = (HINSTANCE)WinExec(key, showcmd);
            }
        }
    }
    return hinst;
}

INLINE void MTH3D_M_vMulVectorASM(struct MTH3D_tdstVector_ *VectDest,struct MTH3D_tdstVector_ *VectA, struct MTH3D_tdstVector_ *VectB)
{
	__asm
	{
		mov eax,VectA
		mov ebx,VectB
		mov ecx,VectDest
		fld  dword ptr [eax]
		fmul dword ptr [ebx]
		fld  dword ptr [eax+4]
		fmul dword ptr [ebx+4]
		fld  dword ptr [eax+8]
		fmul dword ptr [ebx+8]
		fxch st(2)
		fstp dword ptr [ecx]
		fstp dword ptr [ecx+4]
		fstp dword ptr [ecx+8]
	}
}

void fn_vInitDistanceAct(void)
{
    g_DistanceActMin = 0.0f;
    g_DistanceActMax = 0.0f;
}

void fn_vSetDistanceActMin(float xDistACT)
{
    g_DistanceActMin = xDistACT;
}

void fn_vSetDistanceActMax(float xDistACT)
{
    g_DistanceActMax = xDistACT;
}

float FUN_004d1560(void)
{
    return g_DistanceActMin;
}

float FUN_004d1570(void)
{
    return g_DistanceActMax;
}

struct tdstNodeInterpret_ *fn_p_stCode4TextAffiche(
    struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_ *p_stTree, struct tdstGetSetParam_ *p_stValue)
{
    struct tdstGetSetParam_    stParam;
    long ulEvent = 0 ;
    struct tdstEngineObject_              *p_stEngineObject        = NULL ;
    struct HIE_tdstSuperObject_    *p_SuperObjPersoGenerated = NULL, *p_SuperObjPersoTreated   = NULL;
    struct tdstDynam_           *h_Dynam                  = NULL;
    struct MAT_tdstTransformation_ *hPersoGlobalMatrix = NULL;
    struct stTfmtStatus_        stStatus;
    struct MTH3D_tdstVector_      stVertex;
    MTH_tdxReal           xPosX = MTH_C_ZERO, xPosY = MTH_C_ZERO, xPosZ = MTH_C_ZERO;
    long                  lPosX, lPosY, lPosZ;
    long                  lStart = 0, lEnd = -1;
    MTH_tdxReal           xxPosX, xxPosY, xxPosZ;
    unsigned long         ulTimer = 0, ulDeltaTimer = 0;
    unsigned long         ulDelay;
    char                 *p_szString = NULL, szCopy[600];
    unsigned char         ucPersoId, ucNumberOfCurrentTextAffiche = 0, ucDelayId;
    short                 wPositionInString = 0;
    ACP_tdxBool bFirstTime  = TRUE ;
    unsigned char ucDestinationViewport = 0xFF;
    unsigned char ucViewPortIndex = 4;
    if (M_eFuncIdInterpret(p_stTree-1) == eFunc_MJTextAffiche)
    {
        M_EvalNextParameter(&stParam);
        ucDestinationViewport = M_GetSetParam_ucValue(&stParam);
        if (ucDestinationViewport == 0)
        {
            ucDestinationViewport = 0xFF;
            ucViewPortIndex = 4;
        }
        else
        {
            ucDestinationViewport--;
            if (ucDestinationViewport >= 4)
            {
                ucDestinationViewport = 3;
                ucViewPortIndex = ucDestinationViewport;
            }
            else
                ucViewPortIndex = ucDestinationViewport;
        }
    }
    ucPersoId = (unsigned char) M_ucVarIdInterpret(p_stTree);
    M_EvalNextParameter(&stParam);
    p_SuperObjPersoTreated = M_GetSetParam_p_stEngineObjValue(&stParam) ? M_GetSetParam_p_stSupObjValue(&stParam) : NULL;
    M_EvalNextParameter(&stParam);
    p_stEngineObject = M_GetSetParam_p_stEngineObjValue(&stParam);
    M_EvalNextParameter(&stParam);
    MTH3D_M_vGetVectorElements( &xxPosX, &xxPosY, &xxPosZ, &M_GetSetParam_stVectorValue(&stParam));
    lPosX = (long)xxPosX;
    lPosY = (long)xxPosY;
    lPosZ = (long)xxPosZ;
    M_EvalNextParameter(&stParam);
    p_szString = fn_szGetStringFromTextOrStringParam(&stParam);
    if (p_szString == NULL)
        p_szString = "No Text";
    if ( *p_szString == '/' && *(p_szString+1) == '-' )
    {
        char *szCur ;
        long i ;
        i = 0 ;
        szCur = p_szString + 2 ;
        switch ( *szCur )
        {
        case 'W' :
        case 'w' :
            TFMT_vUpdateSpacingTable(szCur+1);
            break ;
        case 'Z' :
        case 'z' :
            TFMT_vUpdateScaleTable(szCur+1);
            break ;
        }
        M_Full_GetSetParam_Integer(p_stValue, ulEvent );
        return fn_p_stSkipThisArgument(p_stTree) ;
    }
    strcpy(szCopy, p_szString);
    {
        char	*psz_Temp, *psz_Copy;
        int		i_Num;
        char	asz_Num[20];
        psz_Copy = szCopy;
        psz_Temp = p_szString;
        while(*psz_Temp)
        {
            if(psz_Temp[0] == '/')
            {
                if(psz_Temp[1] == '%')
                {
                    switch(psz_Temp[2])
                    {
                    case 'i':
                    case 'I':
                        i_Num = atoi(psz_Temp + 3);
                        _itoa(TEXT_gai_IntParameters[i_Num], asz_Num, 10);
                        strcpy(psz_Copy, asz_Num);
                        psz_Copy += strlen(asz_Num);
                        while(*psz_Temp != ':')
                            psz_Temp++;
                        psz_Temp++;
                        continue;
                        break;
                    case 'f':
                    case 'F':
                        i_Num = atoi(psz_Temp + 3);
                        sprintf(asz_Num, "%.3f", TEXT_gaf_FloatParameters[i_Num]);
                        strcpy(psz_Copy, asz_Num);
                        psz_Copy += strlen(asz_Num);
                        while(*psz_Temp != ':')
                            psz_Temp++;
                        psz_Temp++;
                        continue;
                        break;
                    }
                }
            }
            *psz_Copy++ = *psz_Temp++;
        }
        *psz_Copy = 0;
        p_szString = szCopy ;
    }
    ucDelayId = (unsigned char) M_ucVarIdInterpret(p_stTree);
    M_EvalNextParameter(&stParam);
    ulDelay = M_GetSetParam_ulValue(&stParam);
    if ( p_SuperObjPersoTreated != NULL )
    {
        ucNumberOfCurrentTextAffiche = TFMT_ucNumberOfCurrentTextAffiche( p_SuperObjPersoTreated );
        wPositionInString = g_stInfoTextAffiche[ucNumberOfCurrentTextAffiche].wCurrentLetterInString;
        bFirstTime = g_stInfoTextAffiche[ucNumberOfCurrentTextAffiche].bFirstInit;
        ulEvent = g_stInfoTextAffiche[ ucNumberOfCurrentTextAffiche ].ulEvent;
        if ( wPositionInString >= (short)strlen(p_szString) )
        {
            M_Full_GetSetParam_Integer(p_stValue, ulEvent );
            return(p_stTree);
        }
    }
    if (p_SuperObjPersoTreated==NULL)
    {
        MTH3D_M_vFillVector( &stVertex, MTH_C_ONE );
        if (p_stEngineObject!= NULL)
        {
            if (fn_ucIsAnAlwaysModel(p_stEngineObject))
            {
                struct MAT_tdstTransformation_ stMatrix;
                int otObjectModelType = p_stEngineObject->h_StandardGame->otObjectModelType;
                MAT_fn_vSetIdentity(&stMatrix);
                POS_fn_vSetTranslationVector(&stMatrix, &stVertex);
                p_SuperObjPersoGenerated = fn_p_stAllocateAlways(otObjectModelType, gp_stDynamicWorld, p_SuperObjPerso, 0, &stMatrix);
                if ( p_SuperObjPersoGenerated != NULL )
                {
                    register unsigned long ulTmpDelay = ulDelay;
                    p_SuperObjPersoGenerated->ucSuperImposedOnWhichViewport = ucDestinationViewport;
                    M_GetMSHandle(p_SuperObjPersoGenerated,3dData)->ucFlagEndState = TRUE;
                    ucNumberOfCurrentTextAffiche = TFMT_ucSetNumber4CurrentTextAffiche();
                    ulTimer = g_stEngineStructure.stEngineTimer.ulCurrentTimerCount;
                    g_stInfoTextAffiche[ucNumberOfCurrentTextAffiche].ulTimer = ulTimer;
                    g_stInfoTextAffiche[ucNumberOfCurrentTextAffiche].ulCurrentDelay = ulDelay;
                    gp_SuperObjPersoGenerated[ucNumberOfCurrentTextAffiche] = p_SuperObjPersoGenerated;
                    M_Full_GetSetParam_Perso(&stParam, p_SuperObjPersoGenerated);
                    ucPersoId = fn_ucSetDsgVar(ucPersoId, 0, AI_M_stGetMindOfSuperObj(p_SuperObjPerso), &stParam);
                    if ( !ulDelay )
                    {
                        wPositionInString = -1;
                        ulEvent = TFMT_wPositionModulesAccordingToText2(&stStatus, p_SuperObjPersoGenerated, p_szString, lStart, lEnd, &bFirstTime, &wPositionInString, &ulDelay);
                        wPositionInString = strlen(p_szString);
                    }
                    else
                    {
                        ulEvent = TFMT_wPositionModulesAccordingToText2(&stStatus, p_SuperObjPersoGenerated, p_szString, lStart, lEnd, &bFirstTime, &wPositionInString, &ulDelay);
                    }
                    if( ulDelay != ulTmpDelay )
                    {
                        if((int) ulDelay < 0)
                            ulDelay = -((int)ulDelay);
                        else
                            g_stInfoTextAffiche[ ucNumberOfCurrentTextAffiche ].ulCurrentDelay = ulDelay;
                    }
                    TEXT_vComputeLengthOgString(p_szString,&stStatus);
                    h_Dynam = M_GetMSHandle(p_SuperObjPersoGenerated,Dynam);
                    hPersoGlobalMatrix = HIE_fn_hGetSuperObjectGlobalMatrix(p_SuperObjPersoGenerated);
                    if(TEXT_gc_ViewportFixed)
                    {
                        struct MTH3D_tdstVector_ stScale;
                        stScale.xX = g_stEngineStructure.a_stFixViewportAttr[ucViewPortIndex].dwWidth / 640.0f;
                        stScale.xY = 1.0f;
                        stScale.xZ = g_stEngineStructure.a_stFixViewportAttr[ucViewPortIndex].dwHeight / 480.0f;
                        HIE_fn_SO_vSetSuperimposedFlag(p_SuperObjPersoGenerated);
                        xPosY = MTH_M_xDiv( lPosY, MTH_M_xConstFloatToReal(1000.0f)) ;
                        xPosZ = MTH_M_xDiv( lPosZ, MTH_M_xConstFloatToReal(1000.0f) );
                        if ( stStatus.cJustificationMode == 'c' )
                        {
                            xPosX = MTH_M_xDiv( MTH_M_xConstFloatToReal(500.0f), MTH_M_xConstFloatToReal(1000.0f) );
                            GLI_vGet3DVertexFromScreenPos( &g_stEngineStructure.a_stFixViewportAttr[ucViewPortIndex], &stVertex, xPosX, xPosY, xPosZ);
                            stVertex.xX = (stVertex.xX - stStatus.xScreenWidth * 0.5f) * stScale.xX;
                        }
                        else
                        {
                            xPosX = MTH_M_xDiv( lPosX, MTH_M_xConstFloatToReal(1000.0f) ) ;
                            GLI_vGet3DVertexFromScreenPos( &g_stEngineStructure.a_stFixViewportAttr[ucViewPortIndex], &stVertex, xPosX, xPosY, xPosZ);
                        }
                        MAT_fn_vSetScale(hPersoGlobalMatrix, &stScale);
                    }
                    else
                    {
                        HIE_fn_SO_vClearSuperimposedFlag(p_SuperObjPersoGenerated);
                        stVertex.xX = xxPosX;
                        stVertex.xY = xxPosY;
                        stVertex.xZ = xxPosZ;
                    }
                    POS_fn_vSetTranslationVector(hPersoGlobalMatrix, &stVertex);
                    if ( h_Dynam )
                    {
                        struct DNM_stDynamics *p_stDynamics = fn_p_stDynamGetDynamics(h_Dynam);
                        if ( p_stDynamics )
                            MEC_vInitTranslation( p_stDynamics, p_SuperObjPersoGenerated, &stVertex );
                    }
                    HIE_fn_vComputeNewRelativeMatrix(p_SuperObjPersoGenerated);
                    PLA_fn_vRefreshGlobalMatrixUnderCharacter(p_SuperObjPersoGenerated);
                }
            }
        }
    }
    else
    {
        {
            ulTimer      = g_stInfoTextAffiche[ ucNumberOfCurrentTextAffiche ].ulTimer;
            ulDeltaTimer = g_stEngineStructure.stEngineTimer.ulCurrentTimerCount-ulTimer;
            p_SuperObjPersoGenerated = p_SuperObjPersoTreated;
            bFirstTime               = g_stInfoTextAffiche[ ucNumberOfCurrentTextAffiche ].bFirstInit;
            if ( ulDeltaTimer>=ulDelay)
            {
                unsigned long ulTmpDelay = g_stInfoTextAffiche[ ucNumberOfCurrentTextAffiche ].ulCurrentDelay;
                ulDelay = ulTmpDelay;
                if (!ulDelay)
                {
                    while( (wPositionInString<(short)strlen(p_szString)) && (!ulDelay) )
                    {
                        ulEvent = TFMT_wPositionModulesAccordingToText2(&stStatus, p_SuperObjPersoGenerated, p_szString, lStart, lEnd, &bFirstTime, &wPositionInString, &ulDelay);
                    }
                }
                else
                {
                    ulEvent = TFMT_wPositionModulesAccordingToText2(&stStatus, p_SuperObjPersoGenerated, p_szString, lStart, lEnd, &bFirstTime, &wPositionInString, &ulDelay);
                }
                g_stInfoTextAffiche[ ucNumberOfCurrentTextAffiche ].ulTimer = g_stEngineStructure.stEngineTimer.ulCurrentTimerCount;
                if( ulDelay != ulTmpDelay )
                {
                    if((int) ulDelay < 0)
                        ulDelay = -((int)ulDelay);
                    else
                        g_stInfoTextAffiche[ ucNumberOfCurrentTextAffiche ].ulCurrentDelay = ulDelay;
                }
                g_stInfoTextAffiche[ ucNumberOfCurrentTextAffiche ].ulTimer = g_stEngineStructure.stEngineTimer.ulCurrentTimerCount;
            }
            else
            {
                if (ulEvent)
                {
                    register unsigned long  ulTmpDelay = g_stInfoTextAffiche[ ucNumberOfCurrentTextAffiche ].ulCurrentDelay;
                    unsigned long  ulCptDelay = ulTmpDelay;
                    ulEvent = TFMT_wPositionModulesAccordingToText2(&stStatus, p_SuperObjPersoGenerated, p_szString, lStart, lEnd, &bFirstTime, &wPositionInString, &ulCptDelay);
                    if( ulCptDelay != ulTmpDelay )
                    {
                        if((int) ulCptDelay < 0)
                            ulCptDelay = -((int)ulCptDelay);
                        else
                            g_stInfoTextAffiche[ ucNumberOfCurrentTextAffiche ].ulCurrentDelay = ulCptDelay;
                        ulDelay = ulCptDelay;
                    }
                }
            }
        }
    }
    g_stInfoTextAffiche[ucNumberOfCurrentTextAffiche].bFirstInit             = bFirstTime;
    g_stInfoTextAffiche[ ucNumberOfCurrentTextAffiche ].ulEvent                = ulEvent;
    g_stInfoTextAffiche[ucNumberOfCurrentTextAffiche].wCurrentLetterInString = wPositionInString;
    M_Full_GetSetParam_Integer( &stParam, ulDelay );
    ucDelayId = fn_ucSetDsgVar(ucDelayId, 0, AI_M_stGetMindOfSuperObj(p_SuperObjPerso), &stParam);
    M_Full_GetSetParam_Integer(p_stValue, ulEvent);
    return(p_stTree);
}

struct tdstNodeInterpret_ *__cdecl fn_p_stCode4PointsDair(
    struct HIE_tdstSuperObject_ *p_SuperObjPerso, struct tdstNodeInterpret_ *p_stTree, struct tdstGetSetParam_ *p_stValue)
{

	MTH_tdxReal		xValue = MTH_C_ZERO;
	MTH_tdxReal     xNumberOfAirPoints;
	MTH_tdxReal     xSign = MTH_C_ONE;
	struct tdstGetSetParam_ stParam;
	enum tdeFuncId_ eFuncId = M_eFuncIdInterpret(p_stTree-1);

    switch (eFuncId)
    {
    case eFunc_LitPointsDair:
        xValue = stExtendDatas4Ray.xAirPoints4Ray;
        break;

    case eFunc_LitPointsDairMax:
        xValue = stExtendDatas4Ray.xAirPointsMax4Ray;
        break;

    case eFunc_EnleveEtLitPointsDair:
        xSign = MTH_C_MinusONE;

    case eFunc_AjouteEtLitPointsDair:
        {

            M_EvalNextParameter( &stParam );
            xNumberOfAirPoints = MTH_M_xMul(xSign, M_ReturnParam_xValue( &stParam ));

            xValue = MTH_M_xAdd(stExtendDatas4Ray.xAirPoints4Ray, xNumberOfAirPoints);

            if (MTH_M_bGreater(xValue, stExtendDatas4Ray.xAirPointsMax4Ray))
                xValue = stExtendDatas4Ray.xAirPointsMax4Ray;
            else if (MTH_M_bLessZero(xValue))
                xValue = MTH_C_ZERO;

            stExtendDatas4Ray.xAirPoints4Ray = xValue;
        }
        break;

    case eFunc_EnleveEtLitPointsDairMax:
        xSign = MTH_C_MinusONE;

    case eFunc_AjouteEtLitPointsDairMax:
        {

            M_EvalNextParameter( &stParam );
            xNumberOfAirPoints = MTH_M_xMul(xSign, M_ReturnParam_xValue( &stParam ));

            xValue = MTH_M_xAdd(stExtendDatas4Ray.xAirPointsMax4Ray, xNumberOfAirPoints);

            if (MTH_M_bLessZero(xValue))
                xValue = MTH_C_ZERO;
            if (MTH_M_bLess(xValue, stExtendDatas4Ray.xAirPoints4Ray))
                stExtendDatas4Ray.xAirPoints4Ray = xValue;

            stExtendDatas4Ray.xAirPointsMax4Ray = xValue;
        }
        break;

		default:
			  return(p_stTree);
		  break;
  }

  M_Full_GetSetParam_Float(p_stValue, xValue );
  return(p_stTree);
}

struct tdstNodeInterpret_ *__cdecl fn_p_stCode4PointsDeMagie(
    struct HIE_tdstSuperObject_ *p_SuperObjPerso, struct tdstNodeInterpret_ *p_stTree, struct tdstGetSetParam_ *p_stValue)
{
  long lValue=0,
	   lNumberOfMagicPoints;
  struct tdstGetSetParam_ stParam		;
  enum tdeFuncId_ eFuncId=M_eFuncIdInterpret(p_stTree-1);

    switch (eFuncId)
    {
    case eFunc_LitPointsDeMagie:
        lValue = stExtendDatas4Ray.iMagicPoints4Ray;
        break;

    case eFunc_LitPointsDeMagieMax:
        lValue = stExtendDatas4Ray.iMagicPointsMax4Ray;
        break;

    case eFunc_AjouteEtLitPointsDeMagie:
        {

            M_EvalNextParameter( &stParam );

            lNumberOfMagicPoints = M_ReturnParam_lValue( &stParam );

            stExtendDatas4Ray.iMagicPoints4Ray += lNumberOfMagicPoints;

            if (stExtendDatas4Ray.iMagicPoints4Ray > stExtendDatas4Ray.iMagicPointsMax4Ray)
                stExtendDatas4Ray.iMagicPoints4Ray = stExtendDatas4Ray.iMagicPointsMax4Ray;

            lValue = stExtendDatas4Ray.iMagicPoints4Ray;
        }
        break;

    case eFunc_AjouteEtLitPointsDeMagieMax:
        {
            M_EvalNextParameter( &stParam );
            lNumberOfMagicPoints = M_ReturnParam_lValue( &stParam );
            stExtendDatas4Ray.iMagicPointsMax4Ray += lNumberOfMagicPoints;

            lValue = stExtendDatas4Ray.iMagicPointsMax4Ray;
        }
        break;

    case eFunc_EnleveEtLitPointsDeMagie:
        {
            M_EvalNextParameter( &stParam );
            lNumberOfMagicPoints = M_ReturnParam_lValue( &stParam );

            stExtendDatas4Ray.iMagicPoints4Ray -= lNumberOfMagicPoints;

            if (stExtendDatas4Ray.iMagicPoints4Ray < 0)
                stExtendDatas4Ray.iMagicPoints4Ray = 0;
            lValue = stExtendDatas4Ray.iMagicPoints4Ray;
        }
        break;

    case eFunc_EnleveEtLitPointsDeMagieMax:
        {
            M_EvalNextParameter( &stParam );
            lNumberOfMagicPoints = M_ReturnParam_lValue( &stParam );
            stExtendDatas4Ray.iMagicPointsMax4Ray -= lNumberOfMagicPoints;

            if (stExtendDatas4Ray.iMagicPointsMax4Ray < 0)
                stExtendDatas4Ray.iMagicPointsMax4Ray = 0;
            lValue = stExtendDatas4Ray.iMagicPointsMax4Ray;
        }
        break;

		default:
			  return(p_stTree);
		  break;
  }

  M_Full_GetSetParam_Integer(p_stValue, lValue );
  return(p_stTree);
}

void fn_vInitRecherchePerso(void)
{
    g_hCharacterMaskedForResearch = NULL;
}

void fn_vSetCharacterMaskedForResearch(struct HIE_tdstSuperObject_* hCharacter)
{
    g_hCharacterMaskedForResearch = hCharacter;
}

int FUN_004d2290(struct HIE_tdstSuperObject_ *hCharacter)
{
    return g_hCharacterMaskedForResearch == hCharacter;
}

struct HIE_tdstSuperObject_* fn_hGetClosestPersoInSector(struct HIE_tdstSuperObject_* _hCloserSO, float* _p_xBestDist, float* _p_xPrevWeight, struct HIE_tdstSuperObject_* _hMe, struct MTH3D_tdstVector_* _p_stMyVector, struct MTH3D_tdstVector_* _p_stActorSighting, struct MAT_tdstTransformation_* _p_stGlobToPerso, struct HIE_tdstSuperObject_* _hSector, unsigned int _ulFilterCustomBits, float _xXWeight, float _x2DWeight, float _x3DWeight, GMT_tdxMask _xMask, float _xCosXoY, float _xCosYoZ, struct tdstFamilyList_* _hFamily, enum tdeFuncId_ _eFuncId)
{
    struct SECT_tdstListOfSOCharacters_* hCharacterElement;
    struct HIE_tdstSuperObject_* hCharacterSO;
    int j;
    MTH_tdxReal xTmp;
    struct MTH3D_tdstVector_ stVector;
    struct tdstStandardGame_* hStdGame;
    unsigned long ulCustomBits;
#ifdef ONLY4DEBUG
    char *cName, *cCloserName;
    MS_tdxHandleToBrain hBrain;
#endif
    unsigned int bAICustomBits, bFieldOfVision;

    switch (_eFuncId)
    {
    case eFunc_PersoLePlusProcheExtended:
    case eFunc_NearerActorInFieldOfVisionExtended:
    case eFunc_NearerActorInFieldOfVisionWithOffsetExtended:
    case eFunc_NearerActorOfFamilyInFieldOfVisionExtended:
    case eFunc_NearerActorOfFamilyInFOVWithOffsetExtended:
    case eFunc_CibleLaPlusProcheExtended:
    case eFunc_CibleLaPlusProcheAvecAnglesExtended:
        bAICustomBits = TRUE;
        break;
    default:
        bAICustomBits = FALSE;
        break;
    }
    bFieldOfVision = (_eFuncId == eFunc_NearerActorInFieldOfVision
        || _eFuncId == eFunc_NearerActorInFieldOfVisionExtended
        || _eFuncId == eFunc_NearerActorOfFamilyInFieldOfVision
        || _eFuncId == eFunc_NearerActorOfFamilyInFieldOfVisionExtended
        || _eFuncId == eFunc_NearerActorInFieldOfVisionWithOffset
        || _eFuncId == eFunc_NearerActorInFieldOfVisionWithOffsetExtended
        || _eFuncId == eFunc_NearerActorOfFamilyInFOVWithOffset
        || _eFuncId == eFunc_NearerActorOfFamilyInFOVWithOffsetExtended);

    SECT_M_ForEachCharListInSector(_hSector, hCharacterElement, j)
    {
        hCharacterSO = SECT_GetCharacterInList(hCharacterElement);
        if (hCharacterSO != _hMe
            && (_hFamily == NULL || _hFamily == fn_h3dDataGetFamily(M_GetMSHandle(hCharacterSO, 3dData)))
            && !FUN_004d2290(hCharacterSO))
        {
#ifdef ONLY4DEBUG
            hBrain = M_GetMSHandle(hCharacterSO, Brain);
            if (hBrain)
                cName = AI_M_szGetPersoName(AI_M_stGetMindOfSuperObj(hCharacterSO));
#endif
            hStdGame = M_GetMSHandle(hCharacterSO, StandardGame);
            if (hStdGame)
            {
                if (bAICustomBits)
                    ulCustomBits = fn_ulStandardGameGetAICustomBits(hStdGame);
                else
                    ulCustomBits = fn_ulStandardGameGetCustomBits(hStdGame);
                if (!fn_bf1StandardGameGetIsDesactivateAtAll(hStdGame) && ((ulCustomBits & _ulFilterCustomBits) == _ulFilterCustomBits))
                {
                    POS_fn_vGetTranslationVector(HIE_fn_hGetSuperObjectGlobalMatrix(hCharacterSO), &stVector);

                    if (_eFuncId == eFunc_PersoLePlusProche || _eFuncId == eFunc_PersoLePlusProcheExtended)
                    {

                        xTmp = MTH3D_M_xVectorGap(&stVector, _p_stMyVector);
                        if (MTH_M_bLess(xTmp, *_p_xBestDist)
                            && (MTH_M_bGreater(xTmp, FUN_004d1560()) || MTH_M_bIsNullWithEpsilon(FUN_004d1560(), 0.001f))
                            && (MTH_M_bLess(xTmp, FUN_004d1570()) || MTH_M_bIsNullWithEpsilon(FUN_004d1570(), 0.001f)))
                        {
                            *_p_xBestDist = xTmp;
                            _hCloserSO = hCharacterSO;
#ifdef ONLY4DEBUG
                            hBrain = M_GetMSHandle(hCharacterSO, Brain);
                            if (hBrain)
                                cCloserName = AI_M_szGetPersoName(AI_M_stGetMindOfSuperObj(hCharacterSO));
#endif
                        }
                    }

                    else if (bFieldOfVision)
                    {
                        MTH3D_M_vSubVector(&stVector, _p_stMyVector, &stVector);
                        MTH3D_M_vNormalizeVector(&stVector, &stVector);
                        xTmp = MTH3D_M_xDotProductVector(_p_stActorSighting, &stVector);
                        if (MTH_M_bGreater(xTmp, 0.5f))
                        {
                            xTmp = MTH3D_M_xVectorGap(&stVector, _p_stMyVector);
                            if (MTH_M_bLess(xTmp, *_p_xBestDist)
                                && (MTH_M_bGreater(xTmp, FUN_004d1560()) || MTH_M_bIsNullWithEpsilon(FUN_004d1560(), 0.001f))
                                && (MTH_M_bLess(xTmp, FUN_004d1570()) || MTH_M_bIsNullWithEpsilon(FUN_004d1570(), 0.001f)))
                            {
                                *_p_xBestDist = xTmp;
                                _hCloserSO = hCharacterSO;
#ifdef ONLY4DEBUG
                                hBrain = M_GetMSHandle(hCharacterSO, Brain);
                                if (hBrain)
                                    cCloserName = AI_M_szGetPersoName(AI_M_stGetMindOfSuperObj(hCharacterSO));
#endif
                            }
                        }
                    }

                    else
                    {
                        struct MTH3D_tdstVector_ stTargetPosition;
                        MTH_tdxReal xNorm, xX, xY, xZ, xWeight;
                        MTH_tdxReal xNormXoY, xNormYoZ;

                        MAT_fn_vApplyOnVertex(&stTargetPosition, _p_stGlobToPerso, &stVector);
                        MTH3D_M_vGetVectorElements(&xX, &xY, &xZ, &stTargetPosition);
                        stTargetPosition.xZ = MTH_C_ZERO;
                        xNormXoY = MTH3D_M_xNormVector(&stTargetPosition);
                        stTargetPosition.xZ = xZ;
                        stTargetPosition.xX = MTH_C_ZERO;
                        xNormYoZ = MTH3D_M_xNormVector(&stTargetPosition);
                        stTargetPosition.xX = xX;

                        if (MTH_M_bGreater(MTH_M_xNeg(xY), MTH_M_xMul(_xCosXoY, xNormXoY))
                            && MTH_M_bGreater(MTH_M_xNeg(xY), MTH_M_xMul(_xCosYoZ, xNormYoZ)))
                        {

                            xNorm = MTH3D_M_xNormVector(&stTargetPosition);
                            xTmp = MTH_M_xAbs(xX);
                            if (MTH_M_bLess(xTmp, MTH_C_ONE))
                                xTmp = MTH_C_ONE;
                            xWeight = MTH_M_xDiv(_xXWeight, xTmp);
                            xTmp = MTH_M_xSqrt(MTH_M_xAdd(MTH_M_xSqr(xX), MTH_M_xSqr(xY)));
                            if (MTH_M_bLess(xTmp, MTH_C_ONE))
                                xTmp = MTH_C_ONE;
                            xWeight = MTH_M_xAdd(xWeight, MTH_M_xDiv(_x2DWeight, xTmp));
                            xTmp = xNorm;
                            if (MTH_M_bLess(xTmp, MTH_C_ONE))
                                xTmp = MTH_C_ONE;
                            xWeight = MTH_M_xAdd(xWeight, MTH_M_xDiv(_x3DWeight, xTmp));

                            if (MTH_M_bGreater(xWeight, *_p_xPrevWeight)
                                && (MTH_M_bGreater(xNorm, FUN_004d1560()) || MTH_M_bIsNullWithEpsilon(FUN_004d1560(), 0.001f))
                                && (MTH_M_bLess(xNorm, FUN_004d1570()) || MTH_M_bIsNullWithEpsilon(FUN_004d1570(), 0.001f)))
                            {
                                *_p_xPrevWeight = xWeight;
                                _hCloserSO = hCharacterSO;
#ifdef ONLY4DEBUG
                                hBrain = M_GetMSHandle(hCharacterSO, Brain);
                                if (hBrain)
                                    cCloserName = AI_M_szGetPersoName(AI_M_stGetMindOfSuperObj(hCharacterSO));
#endif
                            }
                        }
                    }
                }
            }
        }
    }
    return(_hCloserSO);
}

struct tdstNodeInterpret_* fn_p_stCode4PersoLePlusProche(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    struct tdstGetSetParam_ stParam;
    struct HIE_tdstSuperObject_ *hCurrentSectorPerso, *hGraphicSectorSO, *hCloserSO = NULL;
    struct SECT_tdstListOfSOSectorsInGraphicInteraction_* hGraphicElement;
    struct MTH3D_tdstVector_ stMyVector;
    struct MAT_tdstTransformation_ stGlobToPerso;
    float xBestDist = MTH_C_InfinitPlus;
    unsigned long ulCustomBitValue;
    float xXWeight = 0.0f, x2DWeight = 0.0f, x3DWeight = 0.0f;
    float xPrevWeight = -1.70141102e38f;
    struct MTH3D_tdstVector_ stActorSighting, stDirection;
    GMT_tdxMask xMask = 0;
    float xCosXoY = 0.8944f, xCosYoZ = 0.8944f;
    struct tdstFamilyList_* hFamily = NULL;
    enum tdeFuncId_ eFuncId = M_eFuncIdInterpret(p_stTree - 1);
    int i;
    struct HIE_tdstSuperObject_* hNewSuperObjPerso;

    fn_vGetUltraOperatorPerso(fn_ucGetFunctionUltraOperator(eFuncId), p_SuperObjPerso, &hNewSuperObjPerso);
    M_EvalNextParameter(&stParam);
    ulCustomBitValue = M_ReturnParam_lValue(&stParam);
    switch (eFuncId)
    {
    case eFunc_CibleLaPlusProche:
    case eFunc_CibleLaPlusProcheExtended:
    case eFunc_CibleLaPlusProcheAvecAngles:
    case eFunc_CibleLaPlusProcheAvecAnglesExtended:
        {
            struct MTH3D_tdstVector_ vI, vJ, vK;
            struct MAT_tdstTransformation_ stGlobPerso;

            M_EvalNextParameter(&stParam);
            xXWeight = M_ReturnParam_xValue(&stParam);
            M_EvalNextParameter(&stParam);
            x2DWeight = M_ReturnParam_xValue(&stParam);
            M_EvalNextParameter(&stParam);
            x3DWeight = M_ReturnParam_xValue(&stParam);
            M_EvalNextParameter(&stParam);
            stDirection = M_GetSetParam_stVectorValue(&stParam);
            xMask = 0x0001;
            if (eFuncId == eFunc_CibleLaPlusProcheAvecAngles || eFuncId == eFunc_CibleLaPlusProcheAvecAnglesExtended)
            {
                M_EvalNextParameter(&stParam);
                xCosXoY = M_ReturnParam_xValue(&stParam);
                xCosXoY = MTH_M_xCos(MTH_M_xDegToRad(xCosXoY));
                M_EvalNextParameter(&stParam);
                xCosYoZ = M_ReturnParam_xValue(&stParam);
                xCosYoZ = MTH_M_xCos(MTH_M_xDegToRad(xCosYoZ));
            }
            POS_fn_vCopyMatrix(&stGlobPerso, HIE_fn_hGetSuperObjectGlobalMatrix(hNewSuperObjPerso));
            if (!MTH3D_M_bIsNullVector(&stDirection))
            {
                MAT_fn_vGetRotationVectors(&stGlobPerso, &vI, &vJ, &vK);
                MTH3D_M_vNegVector(&stDirection, &stDirection);
                MTH3D_M_vNormalizeVector(&vJ, &stDirection);
                if (MTH_M_bEqualWithEpsilon(MTH3D_M_xDotProductVector(&vJ, &vK), MTH_C_ONE, 0.002f))
                {
                    MTH3D_M_vCrossProductVectorWithoutBuffer(&vK, &vI, &vJ);
                    MTH3D_M_vCrossProductVectorWithoutBuffer(&vI, &vJ, &vK);
                }
                else
                {
                    MTH3D_M_vCrossProductVectorWithoutBuffer(&vI, &vJ, &vK);
                    MTH3D_M_vCrossProductVectorWithoutBuffer(&vK, &vI, &vJ);
                }
                MAT_fn_vSetRotationVectors(&stGlobPerso, &vI, &vJ, &vK);
            }
            MAT_fn_vInvertRotation(&stGlobToPerso, &stGlobPerso);
        }
        break;
    case eFunc_PersoLePlusProche:
    case eFunc_PersoLePlusProcheExtended:
        POS_fn_vGetTranslationVector(HIE_fn_hGetSuperObjectGlobalMatrix(hNewSuperObjPerso), &stMyVector);
        break;
    case eFunc_NearerActorOfFamilyInFieldOfVision:
    case eFunc_NearerActorOfFamilyInFieldOfVisionExtended:
    case eFunc_NearerActorOfFamilyInFOVWithOffset:
    case eFunc_NearerActorOfFamilyInFOVWithOffsetExtended:
        M_EvalNextParameter(&stParam);
        hFamily = M_GetSetParam_hFamily(&stParam);
    case eFunc_NearerActorInFieldOfVision:
    case eFunc_NearerActorInFieldOfVisionExtended:
    case eFunc_NearerActorInFieldOfVisionWithOffset:
    case eFunc_NearerActorInFieldOfVisionWithOffsetExtended:
        {
            struct MAT_tdstTransformation_* hActorMatrix = HIE_fn_hGetSuperObjectGlobalMatrix(hNewSuperObjPerso);
            POS_fn_vGetTranslationVector(hActorMatrix, &stMyVector);
            MAT_fn_vGetRotationVectorBaseJ(hActorMatrix, &stActorSighting);
            if (eFuncId == eFunc_NearerActorOfFamilyInFOVWithOffset || eFuncId == eFunc_NearerActorOfFamilyInFOVWithOffsetExtended
                || eFuncId == eFunc_NearerActorInFieldOfVisionWithOffset || eFuncId == eFunc_NearerActorInFieldOfVisionWithOffsetExtended)
            {
                struct MTH3D_tdstVector_ stOffSet;
                M_EvalNextParameter(&stParam);
                stOffSet = M_GetSetParam_stVectorValue(&stParam);
                MAT_fn_vApplyOnVector(&stOffSet, hActorMatrix, &stOffSet);
                MTH3D_M_vAddVector(&stMyVector, &stMyVector, &stOffSet);
            }
        }
        break;
    default:
        M_AIFatalError(E_uwAIFatalNotValidFunction);
        return(p_stTree);
    }
    hCurrentSectorPerso = fn_h_SectInfoGetCurrentSector(M_GetMSHandle(hNewSuperObjPerso, SectInfo));
    hCloserSO = fn_hGetClosestPersoInSector(hCloserSO, &xBestDist, &xPrevWeight, hNewSuperObjPerso, &stMyVector, &stActorSighting, &stGlobToPerso, hCurrentSectorPerso, ulCustomBitValue, xXWeight, x2DWeight, x3DWeight, xMask, xCosXoY, xCosYoZ, hFamily, eFuncId);
    for (i = LST2_M_StaticGetNumberOfElements(&hCurrentSectorPerso->hLinkedObject.p_stSector->stListOfSectorsInGraphicInteraction), hGraphicElement = LST2_M_StaticGetFirstElement(&hCurrentSectorPerso->hLinkedObject.p_stSector->stListOfSectorsInGraphicInteraction); i > 0; i--, hGraphicElement = LST2_M_StaticGetNextElement(hGraphicElement))
    {
        hGraphicSectorSO = hGraphicElement->hPointerOfSectorSO;
        hCloserSO = fn_hGetClosestPersoInSector(hCloserSO, &xBestDist, &xPrevWeight, hNewSuperObjPerso, &stMyVector, &stActorSighting, &stGlobToPerso, hGraphicSectorSO, ulCustomBitValue, xXWeight, x2DWeight, x3DWeight, xMask, xCosXoY, xCosYoZ, hFamily, eFuncId);
    }
    M_Full_GetSetParam_Perso(p_stValue, hCloserSO);
    return(p_stTree);
}

struct tdstNodeInterpret_* fn_p_stGraphFunction(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    enum tdeFuncId_ eFuncId;
    struct WP_tdstGraph_* hGraph;
    struct WP_tdstWayPoint_* hWayPoint1;
    struct WP_tdstWayPoint_* hWayPoint2;
    unsigned int ulNewCaps;
    int lWeight;
    int lValue;
    unsigned int ulCaps;
    eFuncId = M_eFuncIdInterpret(p_stTree - 1);
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, p_stValue);
    hGraph = p_stValue->uDummy.uParam.hGraph;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, p_stValue);
    hWayPoint1 = p_stValue->uDummy.uParam.m_hWayPoint;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, p_stValue);
    hWayPoint2 = p_stValue->uDummy.uParam.m_hWayPoint;
    if (hGraph == NULL) {
        if (eFuncId == eFunc_ReseauLitCapaciteLiaisonDansGraph) {
            p_stValue->uDummy.uParam.lValue = 0;
            p_stValue->eType = E_vt_Caps;
        } else {
            p_stValue->uDummy.uParam.lValue = -1;
            p_stValue->eType = E_vt_Integer;
        }
        return p_stTree;
    }
    switch (eFuncId) {
    case eFunc_ReseauLitCapaciteLiaisonDansGraph:
        if (WPG_fn_lGetLinkCapabilities(hGraph, hWayPoint1, hWayPoint2, &ulCaps) == -1) {
            p_stValue->uDummy.uParam.lValue = 0;
            p_stValue->eType = E_vt_Caps;
        } else {
            p_stValue->uDummy.uParam.lValue = ulCaps;
            p_stValue->eType = E_vt_Caps;
        }
        return p_stTree;
    case eFunc_ReseauChangeCapaciteLiaisonDansGraph:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, p_stValue);
        ulCaps = p_stValue->uDummy.uParam.lValue;
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, p_stValue);
        ulNewCaps = p_stValue->uDummy.uParam.lValue;
        p_stValue->uDummy.uParam.lValue = WPG_fn_lChangeLinkCapabilities(hGraph, hWayPoint1, hWayPoint2, ulCaps, ulNewCaps);
        p_stValue->eType = E_vt_Integer;
        return p_stTree;
    case eFunc_ReseauLitPoidsLiaisonDansGraph:
        if (WPG_fn_lGetLinkWeight(hGraph, hWayPoint1, hWayPoint2, &lWeight) == -1) {
            p_stValue->uDummy.uParam.lValue = -1;
            p_stValue->eType = E_vt_Integer;
        } else {
            p_stValue->uDummy.uParam.lValue = lWeight;
            p_stValue->eType = E_vt_Integer;
        }
        return p_stTree;
    case eFunc_ReseauChangePoidsLiaisonDansGraph:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, p_stValue);
        lWeight = p_stValue->uDummy.uParam.lValue;
        p_stValue->uDummy.uParam.lValue = WPG_fn_lChangeLinkWeight(hGraph, hWayPoint1, hWayPoint2, lWeight);
        p_stValue->eType = E_vt_Integer;
        return p_stTree;
    default:
        fn_vOnAIErm_M_UpdateLastError(39, NULL);
        break;
    }
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stGraphToWayFunction(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    enum tdeFuncId_ eFuncId;
    struct tdstMSWay_* h_MSWay;
    struct WP_tdstGraph_* hGraph;
    int lValue;
    char bIsCircular;
    struct WP_tdstGraph_* hPath;
    struct WP_tdstWayPoint_* hWayPoint1;
    struct WP_tdstWayPoint_* hWayPoint2;
    struct WP_tdstGraphNode_* hCurrentNode;
    unsigned int ulPersoCapability;
    struct HIE_tdstSuperObject_* hNewSuperObjPerso;
    eFuncId = M_eFuncIdInterpret(p_stTree - 1);
    fn_vGetUltraOperatorPerso(fn_ucGetFunctionUltraOperator(eFuncId), p_SuperObjPerso, &hNewSuperObjPerso);
    h_MSWay = hNewSuperObjPerso->hLinkedObject.p_stCharacter->h_MSWay;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, p_stValue);
    hGraph = p_stValue->uDummy.uParam.hGraph;
    bIsCircular = 0;
    switch (eFuncId) {
    case eFunc_ReseauCheminLePlusCourt:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, p_stValue);
        hWayPoint1 = p_stValue->uDummy.uParam.m_hWayPoint;
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, p_stValue);
        hWayPoint2 = p_stValue->uDummy.uParam.m_hWayPoint;
        if (h_MSWay == NULL || hGraph == NULL) {
            p_stValue->uDummy.uParam.lValue = 0;
            p_stValue->eType = E_vt_Integer;
            return p_stTree;
        }
        ulPersoCapability = fn_ulGetCapabilities(hNewSuperObjPerso->ulTypeOfLinkedObject != 2 ? NULL : hNewSuperObjPerso->hLinkedObject.p_stCharacter);
        hPath = WPG_fn_lShortestPath(hGraph, hWayPoint1, hWayPoint2, ulPersoCapability);
        if (hPath != NULL) {
            MSWay_fn_vSetPath(h_MSWay, hPath, 0);
            lValue = WPG_fn_lNumberOfWaypointOfGraph(hPath);
        } else {
            MSWay_fn_vDesinitPath(h_MSWay);
            lValue = 0;
        }
        p_stValue->uDummy.uParam.lValue = lValue;
        p_stValue->eType = E_vt_Integer;
        return p_stTree;
    case eFunc_NetworkBuildOrderedPathCircular:
        bIsCircular = 1;
    case eFunc_NetworkBuildOrderedPath:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, p_stValue);
        hWayPoint1 = p_stValue->uDummy.uParam.m_hWayPoint;
        if (h_MSWay == NULL || hGraph == NULL) {
            p_stValue->uDummy.uParam.lValue = 0;
            p_stValue->eType = E_vt_Integer;
            return p_stTree;
        }
        hPath = WPG_fn_lBuildOrderedPath(hGraph, hWayPoint1, bIsCircular, 0);
        if (hPath != NULL) {
            MSWay_fn_vSetPath(h_MSWay, hPath, bIsCircular);
            lValue = WPG_fn_lNumberOfWaypointOfGraph(hPath);
        } else {
            MSWay_fn_vDesinitPath(h_MSWay);
            lValue = 0;
        }
        p_stValue->uDummy.uParam.lValue = lValue;
        p_stValue->eType = E_vt_Integer;
        return p_stTree;
    case eFunc_NetworkBuildRandomCircularPath:
        bIsCircular = 1;
    case eFunc_NetworkBuildRandomPath:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, p_stValue);
        hWayPoint1 = p_stValue->uDummy.uParam.m_hWayPoint;
        if (h_MSWay == NULL || hGraph == NULL) {
            p_stValue->uDummy.uParam.lValue = 0;
            p_stValue->eType = E_vt_Integer;
            return p_stTree;
        }
        hPath = WPG_fn_lBuildRandomPath(hGraph, hWayPoint1, bIsCircular);
        if (hPath != NULL) {
            MSWay_fn_vSetPath(h_MSWay, hPath, bIsCircular);
            lValue = WPG_fn_lNumberOfWaypointOfGraph(hPath);
        } else {
            MSWay_fn_vDesinitPath(h_MSWay);
            lValue = 0;
        }
        p_stValue->uDummy.uParam.lValue = lValue;
        p_stValue->eType = E_vt_Integer;
        return p_stTree;
    case eFunc_NetworkAllocateGraphToMSWayCircular:
        bIsCircular = 1;
    case eFunc_NetworkAllocateGraphToMSWay:
        if (h_MSWay == NULL || hGraph == NULL) {
            p_stValue->uDummy.uParam.lValue = 0;
            p_stValue->eType = E_vt_Integer;
            return p_stTree;
        }
        hCurrentNode = hGraph->m_hListOfNode.hFirstElementDyn;
        hPath = WPG_fn_lBuildOrderedPath(hGraph, hCurrentNode->m_hWayPoint, bIsCircular, 0);
        if (hPath != NULL) {
            MSWay_fn_vSetPath(h_MSWay, hPath, bIsCircular);
            lValue = WPG_fn_lNumberOfWaypointOfGraph(hPath);
        } else {
            MSWay_fn_vDesinitPath(h_MSWay);
            lValue = 0;
        }
        p_stValue->uDummy.uParam.lValue = lValue;
        p_stValue->eType = E_vt_Integer;
        return p_stTree;
    default:
        fn_vOnAIErm_M_UpdateLastError(39, NULL);
        break;
    }
    return p_stTree;
}

struct tdstNodeInterpret_ *__cdecl fn_p_stWayFunction(
struct HIE_tdstSuperObject_ *p_SuperObjPerso, struct tdstNodeInterpret_ *p_stTree, struct tdstGetSetParam_ *p_stValue)
{
    enum tdeFuncId_ eFuncId=M_eFuncIdInterpret(p_stTree-1);
    struct tdstMSWay_* h_MSWay;
    long lValue, lIndex;
    long lWeight;
    unsigned long ulNewCaps;

    struct HIE_tdstSuperObject_* hNewSuperObjPerso;
    fn_vGetUltraOperatorPerso(fn_ucGetFunctionUltraOperator(eFuncId),p_SuperObjPerso,&hNewSuperObjPerso);

    h_MSWay = M_GetMSHandle(hNewSuperObjPerso, MSWay);

    if ( h_MSWay == NULL) {
        switch(eFuncId)
        {
        case eFunc_ReseauLitWPAIndex :
            M_Full_GetSetParam_WayPoint(p_stValue, NULL );
            break;
        case eFunc_ReseauLitCapaciteLiaisonAIndex :
            M_Full_GetSetParam_Caps(p_stValue, (unsigned long)0);
            default : break;
        }
        M_Full_GetSetParam_Integer(p_stValue, -1 );
        return(p_stTree);
    }

    switch(eFuncId)
    {
    case eFunc_ReseauLitIndexCourant:
        {

            lValue = MSWay_fn_lGetCurrentIndexInPath (h_MSWay) ;

            M_Full_GetSetParam_Integer(p_stValue, lValue );
            return(p_stTree);
            break;

        }

    case eFunc_ReseauForceIndexCourant:
        {
            M_EvalNextParameter( p_stValue );
            lValue = MSWay_fn_lSetCurrentIndexInPath(h_MSWay, M_GetSetParam_lValue(p_stValue) );

            M_Full_GetSetParam_Integer(p_stValue, lValue );
            return(p_stTree);
            break;
        }

    case eFunc_ReseauLitPremierIndex:
        {
            lValue = MSWay_fn_lGetFirstIndexInPath ( h_MSWay ) ;

            M_Full_GetSetParam_Integer(p_stValue, lValue );
            return(p_stTree);
            break;
        }

    case eFunc_ReseauLitDernierIndex:
        {
            lValue = MSWay_fn_lGetLastIndexInPath ( h_MSWay ) ;

            M_Full_GetSetParam_Integer(p_stValue, lValue );
            return(p_stTree);
            break;
        }
    case eFunc_ReseauIncrementIndex :
        {

            M_EvalNextParameter( p_stValue );
            lValue=MSWay_fn_lIncrementCurrentIndexInPath(h_MSWay, M_GetSetParam_lValue(p_stValue) );

            M_Full_GetSetParam_Integer(p_stValue, lValue );
            return(p_stTree);
            break;
        }
    case eFunc_ReseauDecrementIndex :
        {

            M_EvalNextParameter( p_stValue );
            lValue=MSWay_fn_lIncrementCurrentIndexInPath(h_MSWay, -(M_GetSetParam_lValue(p_stValue)) );

            M_Full_GetSetParam_Integer(p_stValue, lValue );
            return(p_stTree);
            break;
        }
    case eFunc_ReseauLitWPAIndex :
        {
            struct WP_tdstWayPoint_* hWayPoint ;

            M_EvalNextParameter( p_stValue );
            hWayPoint=MSWay_fn_hGetWayPointOfPath(h_MSWay, M_GetSetParam_lValue(p_stValue) );

            M_Full_GetSetParam_WayPoint(p_stValue, hWayPoint );
            return(p_stTree);
            break;
        }
    case eFunc_ReseauLitCapaciteLiaisonAIndex :
        {

            M_EvalNextParameter( p_stValue );
            lIndex = M_GetSetParam_lValue(p_stValue) ;

            ulNewCaps = MSWay_fn_ulGetCapsForNextWayPointOfPath (h_MSWay, lIndex) ;

            M_Full_GetSetParam_Caps(p_stValue, ulNewCaps);
            return(p_stTree);
            break;
        }

    case eFunc_ReseauChangeCapaciteLiaisonAIndex :
        {

            M_EvalNextParameter( p_stValue );
            lIndex = M_GetSetParam_lValue(p_stValue) ;
            M_EvalNextParameter( p_stValue );
            ulNewCaps = M_GetSetParam_CapsValue( p_stValue);
            M_EvalNextParameter( p_stValue );
            lValue = M_GetSetParam_lValue(p_stValue) ;

            lValue = MSWay_fn_lChangeCapsForNextWayPointOfPath (h_MSWay, lIndex, ulNewCaps, lValue) ;

            M_Full_GetSetParam_Integer(p_stValue, lValue);
            return(p_stTree);
            break;
        }
    case eFunc_ReseauLitPoidsLiaisonAIndex :
        {

            M_EvalNextParameter( p_stValue );
            lIndex = M_GetSetParam_lValue(p_stValue) ;

            lWeight = MSWay_fn_lGetWeightForNextWayPointOfPath (h_MSWay, lIndex) ;

            M_Full_GetSetParam_Integer(p_stValue, lWeight);
            return(p_stTree);
            break;
        }
    case eFunc_ReseauChangePoidsLiaisonAIndex :
        {

            M_EvalNextParameter( p_stValue );
            lIndex = M_GetSetParam_lValue(p_stValue) ;
            M_EvalNextParameter( p_stValue );
            lWeight = M_GetSetParam_lValue(p_stValue) ;

            lValue = MSWay_fn_lChangeWeightForNextWayPointOfPath (h_MSWay, lIndex, lWeight) ;

            M_Full_GetSetParam_Integer(p_stValue, lValue);
            return(p_stTree);
            break;
        }

    case eFunc_NetworkGetIndexOfWPInMSWay:
        {

            struct WP_tdstWayPoint_* hWayPoint;
            M_EvalNextParameter( p_stValue );
            hWayPoint = M_GetSetParam_WayPointValue(p_stValue);

            lValue = MSWay_fn_lLookForWPInMSWay(h_MSWay, hWayPoint);

            M_Full_GetSetParam_Integer(p_stValue, lValue );
            return(p_stTree);
            break;
        }

    case eFunc_NetworkForceWPToCurrent:
        {
            long lIndex;

            struct WP_tdstWayPoint_* hWayPoint;
            M_EvalNextParameter( p_stValue );
            hWayPoint = M_GetSetParam_WayPointValue(p_stValue) ;

            lIndex = MSWay_fn_lLookForWPInMSWay(h_MSWay, hWayPoint);
            if (lIndex != -1)
                lValue = MSWay_fn_lSetCurrentIndexInPath(h_MSWay, lIndex );
            else
                lValue = -1;

            M_Full_GetSetParam_Integer(p_stValue, lValue );
            return(p_stTree);
            break;
        }

    default:
        break;
    }

    M_AIFatalError(E_uwAIFatalNotValidFunction);
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stGetCloserNetwork(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    struct WP_tdstGraph_* hGraph;
    enum tdeFuncId_ eFuncId;
    struct MTH3D_tdstVector_ stPos;
    eFuncId = M_eFuncIdInterpret(p_stTree - 1);
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, p_stValue);
    stPos = p_stValue->uDummy.uParam.stVectorValue;
    switch (eFuncId) {
    case eFunc_GetCloserNetwork:
        hGraph = WPG_fn_hGetNearestGraph(&stPos);
        p_stValue->uDummy.uParam.lValue = hGraph; p_stValue->eType = E_vt_Graph;
        return p_stTree;
    default:
        fn_vOnAIErm_M_UpdateLastError(39, NULL);
        break;
    }
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stCloserAndCollisionWPInGraph(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
	enum tdeFuncId_ eFuncId = M_eFuncIdInterpret(p_stTree-1);
	long lIndex, lNbWPInGraph, lTypeOfWP;
	struct WP_tdstGraph_ *hGraph;
	struct WP_tdstWayPoint_* hBestWP = NULL;
	struct WP_tdstWayPoint_ *hWayPoint;
	struct MTH3D_tdstVector_ stCurrentWPVector, stVectPosition, stTempVector;
	MTH_tdxReal xBestDist = MTH_C_MinusONE;
	MTH_tdxReal xDistMin, xDistMax, xTmp;

	xDistMax = fn_xGetDistanceWaypointMax();
	xDistMin = fn_xGetDistanceWaypointMin();
	M_EvalNextParameter(p_stValue);
	stVectPosition = M_GetSetParam_stVertexValue(p_stValue);
	M_EvalNextParameter(p_stValue);
	hGraph = M_GetSetParam_GraphValue(p_stValue);

	switch (eFuncId)
	{
	case eFunc_NetWorkCloserCollisionWP:
		if (hGraph == NULL)
		{
			M_Full_GetSetParam_WayPoint(p_stValue, (struct WP_tdstWayPoint_*)NULL);
			return p_stTree;
		}
		lNbWPInGraph = WPG_fn_lNumberOfWaypointOfGraph(hGraph);
		for (lIndex = 0; lIndex < lNbWPInGraph; lIndex++)
		{
			hWayPoint = WPG_fn_hGetWaypointOfGraph(hGraph, lIndex, &lTypeOfWP);
			WP_fnv_WayPoint_ComputeLocation(hWayPoint, &stCurrentWPVector);
			MTH3D_M_vSubVector(&stTempVector, &stCurrentWPVector, &stVectPosition);
			xTmp = MTH3D_M_xNormVector(&stTempVector);
			if (MTH_M_bLessEqual(xTmp, WP_fnx_WayPoint_GetRadius(hWayPoint)))
			{
				if (MTH_M_bEqual(xBestDist, MTH_C_MinusONE) || MTH_M_bLess(xTmp, xBestDist))
				{
					if (MTH_M_bEqualZero(xDistMax) || (MTH_M_bLessEqual(xTmp, xDistMax) && MTH_M_bGreaterEqual(xTmp, xDistMin)))
					{
						xBestDist = MTH3D_M_xNormVector(&stTempVector);
						hBestWP = hWayPoint;
					}
				}
			}
		}
		M_Full_GetSetParam_WayPoint(p_stValue, hBestWP);
		return p_stTree;

	default:
		M_AIFatalError(E_uwAIFatalNotValidFunction);
		break;
	}
	return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stCloserWPInGraph(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
	enum tdeFuncId_ eFuncId = M_eFuncIdInterpret(p_stTree-1);
	long lValue = 0, lIndex, lNbWPInGraph, lTypeOfWPToTest = 0, lTypeOfWP;
	struct WP_tdstGraph_ *hGraph;
	struct WP_tdstWayPoint_ *hBestWP = NULL;
	struct WP_tdstWayPoint_ *hWayPoint = NULL, *hWayPoint1 = NULL, *hWayPoint2 = NULL;
	MTH_tdxReal xBestDist = MTH_C_MinusONE;
	MTH_tdxReal xTmp, xDistMin, xDistMax, xAngle, xZWeight;
	struct MTH3D_tdstVector_ stCurrentWPVector, stPosPerso, stTempVector;
	struct MTH3D_tdstVector_ stConeTop, stConeDir;
	struct HIE_tdstSuperObject_ *hCurrentSectorPerso;
	unsigned char bTestCollisionOk;
	struct HIE_tdstSuperObject_ *hNewSuperObjPerso;

	fn_vGetUltraOperatorPerso(fn_ucGetFunctionUltraOperator(eFuncId), p_SuperObjPerso, &hNewSuperObjPerso);

	xDistMax = fn_xGetDistanceWaypointMax();
	xDistMin = fn_xGetDistanceWaypointMin();
	M_EvalNextParameter(p_stValue);
	hGraph = M_GetSetParam_GraphValue(p_stValue);
	if (eFuncId != eFunc_ReseauWPLePlusProcheAvecAngle)
	{
		M_EvalNextParameter(p_stValue);
		lValue = M_GetSetParam_lValue(p_stValue);
	}
	xAngle = 0.0f;
	stConeDir.xX = 0.0f;
	stConeDir.xY = 0.0f;
	stConeDir.xZ = 0.0f;
	if (eFuncId == eFunc_ReseauWPLePlusProcheAvecAngle)
	{
		M_EvalNextParameter(p_stValue);
		stConeTop = M_GetSetParam_stVertexValue(p_stValue);
		M_EvalNextParameter(p_stValue);
		stConeDir = M_GetSetParam_stVertexValue(p_stValue);
		M_EvalNextParameter(p_stValue);
		xAngle = M_ReturnParam_xValue(p_stValue);
		M_EvalNextParameter(p_stValue);
		lTypeOfWPToTest = (long)M_GetSetParam_CapsValue(p_stValue);
		M_EvalNextParameter(p_stValue);
		hWayPoint1 = M_GetSetParam_WayPointValue(p_stValue);
		M_EvalNextParameter(p_stValue);
		hWayPoint2 = M_GetSetParam_WayPointValue(p_stValue);
	}
	if (eFuncId == eFunc_ReseauWPLePlusProcheZPoids)
	{
		M_EvalNextParameter(p_stValue);
		xZWeight = M_GetSetParam_xValue(p_stValue) * M_GetSetParam_xValue(p_stValue);
	}
	else
		xZWeight = 1.0f;

	switch (eFuncId)
	{
	case eFunc_NetworkCloserWPOfType:
	case eFunc_NetworkCloserCollisionWPOfType:
	case eFunc_NetworkCloserWPOfExactType:
		M_EvalNextParameter(p_stValue);
		lTypeOfWPToTest = (long)M_GetSetParam_CapsValue(p_stValue);
		M_EvalNextParameter(p_stValue);
		hWayPoint1 = M_GetSetParam_WayPointValue(p_stValue);
		M_EvalNextParameter(p_stValue);
		hWayPoint2 = M_GetSetParam_WayPointValue(p_stValue);

	case eFunc_ReseauWPLePlusProche:
	case eFunc_ReseauWPLePlusProcheZPoids:
	case eFunc_ReseauWPLePlusProcheAvecAngle:
		if (hGraph == NULL)
		{
			M_Full_GetSetParam_WayPoint(p_stValue, (struct WP_tdstWayPoint_*)NULL);
			return p_stTree;
		}
		POS_fn_vGetTranslationVector(hNewSuperObjPerso->hGlobalMatrix, &stPosPerso);
		hCurrentSectorPerso = fn_h_SectInfoGetCurrentSector(M_GetMSHandle(hNewSuperObjPerso, SectInfo));
		lNbWPInGraph = WPG_fn_lNumberOfWaypointOfGraph(hGraph);
		for (lIndex = 0; lIndex < lNbWPInGraph; lIndex++)
		{
			hWayPoint = WPG_fn_hGetWaypointOfGraph(hGraph, lIndex, &lTypeOfWP);
			if (eFuncId == eFunc_ReseauWPLePlusProche
				|| ((hWayPoint != hWayPoint1) && (hWayPoint != hWayPoint2) && ((lTypeOfWPToTest & lTypeOfWP) == lTypeOfWPToTest) && (eFuncId != eFunc_NetworkCloserWPOfExactType))
				|| ((hWayPoint != hWayPoint1) && (hWayPoint != hWayPoint2) && (lTypeOfWPToTest == lTypeOfWP) && (eFuncId == eFunc_NetworkCloserWPOfExactType)))
			{
				WP_fnv_WayPoint_ComputeLocation(hWayPoint, &stCurrentWPVector);
				MTH3D_M_vSubVector(&stTempVector, &stCurrentWPVector, &stPosPerso);
				xTmp = MTH_M_xSqrt(MTH_M_xAdd(MTH_M_xAdd(MTH_M_xMul(stTempVector.xX, stTempVector.xX), MTH_M_xSqr(stTempVector.xY)), MTH_M_xSqr((stTempVector.xZ * xZWeight))));
				if (eFuncId != eFunc_ReseauWPLePlusProcheAvecAngle)
				{
					if (MTH_M_bEqual(xBestDist, MTH_C_MinusONE) || MTH_M_bLess(xTmp, xBestDist))
					{
						if (eFuncId == eFunc_NetworkCloserCollisionWPOfType)
						{
							bTestCollisionOk = FALSE;
							if (MTH_M_bLessEqual(xTmp, WP_fnx_WayPoint_GetRadius(hWayPoint)))
							{
								if (MTH_M_bEqual(xBestDist, MTH_C_MinusONE) || MTH_M_bLess(xTmp, xBestDist))
								{
									if (MTH_M_bEqualZero(xDistMax) || (MTH_M_bLessEqual(xTmp, xDistMax) && MTH_M_bGreaterEqual(xTmp, xDistMin)))
										bTestCollisionOk = TRUE;
								}
							}
						}
						else
							bTestCollisionOk = TRUE;
						if ((MTH_M_bEqualZero(xDistMax) || (MTH_M_bLessEqual(xTmp, xDistMax) && MTH_M_bGreaterEqual(xTmp, xDistMin))) && bTestCollisionOk)
						{
							if (lValue)
							{
								if (!HIE_bDetectIntersectSegmentWithSuperObject(&stPosPerso, &stTempVector, hCurrentSectorPerso))
								{
									xBestDist = MTH3D_M_xNormVector(&stTempVector);
									hBestWP = hWayPoint;
								}
							}
							else
							{
								xBestDist = MTH3D_M_xNormVector(&stTempVector);
								hBestWP = hWayPoint;
							}
						}
					}
				}
				else
				{
					if (MTH_M_bEqual(xBestDist, MTH_C_MinusONE) || MTH_M_bLess(xTmp, xBestDist))
					{
						if (MTH_M_bEqualZero(xDistMax) || (MTH_M_bLessEqual(xTmp, xDistMax) && MTH_M_bGreaterEqual(xTmp, xDistMin)))
						{
							MTH_tdxReal xNorm;

							MTH3D_M_vSubVector(&stTempVector, &stCurrentWPVector, &stConeTop);
							xNorm = MTH3D_M_xNormVector(&stTempVector);
							if (xNorm > 0.00001f)
							{
								if (MTH3D_M_xDotProductVector(&stTempVector, &stConeDir) > MTH3D_M_xNormVector(&stConeDir) * xNorm * MTH_M_xCos(MTH_M_xDegToRad(xAngle)))
								{
									xBestDist = xTmp;
									hBestWP = hWayPoint;
								}
							}
						}
					}
				}
			}
		}
		M_Full_GetSetParam_WayPoint(p_stValue, hBestWP);
		return p_stTree;

	case eFunc_ReseauWPLePlusDansLAxe2:
		M_EvalNextParameter(p_stValue);
		lTypeOfWPToTest = (long)M_GetSetParam_CapsValue(p_stValue);

	case eFunc_ReseauWPLePlusDansLAxe:
		{
			struct MTH3D_tdstVector_ stAxisVector, stPersoWaypointVector;
			struct tdstGetSetParam_ stParam;

			M_EvalNextParameter(p_stValue);
			hWayPoint1 = M_GetSetParam_WayPointValue(p_stValue);
			M_EvalNextParameter(p_stValue);
			hWayPoint2 = M_GetSetParam_WayPointValue(p_stValue);
			M_EvalNextParameter(&stParam);
			stAxisVector = M_GetSetParam_stVectorValue(&stParam);
			if (hGraph == NULL)
			{
				M_Full_GetSetParam_WayPoint(p_stValue, (struct WP_tdstWayPoint_*)NULL);
				return p_stTree;
			}
			POS_fn_vGetTranslationVector(hNewSuperObjPerso->hGlobalMatrix, &stPosPerso);
			hCurrentSectorPerso = fn_h_SectInfoGetCurrentSector(M_GetMSHandle(hNewSuperObjPerso, SectInfo));
			lNbWPInGraph = WPG_fn_lNumberOfWaypointOfGraph(hGraph);
			hBestWP = NULL;
			for (lIndex = 0; lIndex < lNbWPInGraph; lIndex++)
			{
				hWayPoint = WPG_fn_hGetWaypointOfGraph(hGraph, lIndex, &lTypeOfWP);
				if ((hWayPoint != hWayPoint1) && (hWayPoint != hWayPoint2) && ((eFuncId != eFunc_ReseauWPLePlusDansLAxe2) || ((lTypeOfWPToTest & lTypeOfWP) == lTypeOfWPToTest)))
				{
					WP_fnv_WayPoint_ComputeLocation(hWayPoint, &stCurrentWPVector);
					MTH3D_M_vSubVector(&stPersoWaypointVector, &stCurrentWPVector, &stPosPerso);
					xTmp = MTH3D_M_xNormVector(&stPersoWaypointVector);
					if (MTH_M_bEqualZero(xDistMax) || (MTH_M_bLessEqual(xTmp, xDistMax) && MTH_M_bGreaterEqual(xTmp, xDistMin)))
					{
						xTmp = MTH3D_M_xDotProductVector(&stAxisVector, &stPersoWaypointVector) / xTmp;
						if (MTH_M_bEqual(xBestDist, MTH_C_MinusONE) || MTH_M_bGreater(xTmp, xBestDist))
						{
							if (lValue)
							{
								if (!HIE_bDetectIntersectSegmentWithSuperObject(&stPosPerso, &stPersoWaypointVector, hCurrentSectorPerso))
								{
									xBestDist = xTmp;
									hBestWP = hWayPoint;
								}
							}
							else
							{
								xBestDist = xTmp;
								hBestWP = hWayPoint;
							}
						}
					}
				}
			}
			M_Full_GetSetParam_WayPoint(p_stValue, hBestWP);
			return p_stTree;
		}

	default:
		M_AIFatalError(E_uwAIFatalNotValidFunction);
		break;
	}
	return p_stTree;
}

struct tdstNodeInterpret_ *fn_p_stTravelOnAGraph(
    struct HIE_tdstSuperObject_ *p_SuperObjPerso, struct tdstNodeInterpret_ *p_stTree, struct tdstGetSetParam_ *p_stValue)
{
	enum tdeFuncId_		         eFuncId = M_eFuncIdInterpret(p_stTree-1);
	long                       lIndex;
	unsigned long ulCapaToTest = 0;
	long lTypeOfWPToTest = 0;
	struct WP_tdstListOfArc_*		hListOfArc = NULL;
	long lWeightToTest = 0;
	long lTypeOfWP = 0L;
	long lValue = 0;
	struct WP_tdstGraph_*         hGraph;
	struct WP_tdstWayPoint_*		         hWayPoint, *hWayPoint2;
	struct WP_tdstGraphNode_*				hCurrentNode;
	M_EvalNextParameter(p_stValue);
	hGraph = M_GetSetParam_GraphValue(p_stValue) ;

	if ( (eFuncId == eFunc_NetworkAffectTypeOfConnectedWP) || (eFuncId == eFunc_NetworkAffectTypeOfConnectedWPWithCapa) ) {
		M_EvalNextParameter( p_stValue );
		lTypeOfWP = (long)M_GetSetParam_CapsValue(p_stValue);
	}
	M_EvalNextParameter( p_stValue );
	hWayPoint = M_GetSetParam_WayPointValue(p_stValue) ;

	switch (eFuncId)
	{
	case eFunc_NetworkNextWPWithCapaOptimalWeight:
		M_EvalNextParameter( p_stValue );
		lWeightToTest = M_GetSetParam_lValue(p_stValue);
		M_EvalNextParameter( p_stValue );
		ulCapaToTest = (unsigned long)M_GetSetParam_CapsValue(p_stValue);
		break;
	case eFunc_NetworkNextWPWithCapa:
	case eFunc_NetworkNextWPWithExactCapa:
	case eFunc_NetworkAffectTypeOfConnectedWPWithCapa:
		M_EvalNextParameter( p_stValue );
		ulCapaToTest = (unsigned long)M_GetSetParam_CapsValue(p_stValue);
		break;
	case eFunc_NetworkNextWPOfType:
	case eFunc_NetworkNextWPOfExactType:
		M_EvalNextParameter( p_stValue );
		lTypeOfWPToTest = (long)M_GetSetParam_CapsValue(p_stValue);
		break;
	}

	if ( (eFuncId == eFunc_NetworkAffectTypeOfConnectedWP) || (eFuncId == eFunc_NetworkAffectTypeOfConnectedWPWithCapa) ) {
		M_EvalNextParameter(p_stValue);
		lValue = (unsigned char) M_GetSetParam_lValue(p_stValue);
	}
	lIndex = -1;
	hWayPoint2 = (struct WP_tdstWayPoint_*)NULL;
	LST2_M_DynamicForEachElementOf(&hGraph->m_hListOfNode, hCurrentNode, lIndex) {
		if ( hCurrentNode->m_hWayPoint == hWayPoint ) {
			hWayPoint2 = hWayPoint;
			break ;
		}
	}
	if ( hWayPoint2 ) {
		hListOfArc = WPG_fn_hGetArcList(hCurrentNode);
	}

	switch(eFuncId)
	{
	case eFunc_NetworkNextWPWithCapa:
	case eFunc_NetworkNextWPWithExactCapa:
	case eFunc_NetworkNextWPWithCapaOptimalWeight:
	case eFunc_NetworkNextWPOfType:
	case eFunc_NetworkNextWPOfExactType:
		{
			hWayPoint2 = (struct WP_tdstWayPoint_*) NULL;
			if ( hListOfArc ) {
				long lBestWeight = (long) ( ((unsigned long) (1 << 31)) - 1 );
				long lMaxWeight = 0;
				struct WP_tdstArc_* hElement;
				LST2_M_DynamicForEachElementOf(&hListOfArc->m_hArc, hElement, lIndex) {

					hWayPoint = hElement->m_hNode->m_hWayPoint;
					if ( ( ((eFuncId == eFunc_NetworkNextWPWithCapa) && ((hElement->m_ulCapability & ulCapaToTest) == ulCapaToTest))
						|| ((eFuncId == eFunc_NetworkNextWPWithExactCapa) && (hElement->m_ulCapability == ulCapaToTest))
						|| ((eFuncId == eFunc_NetworkNextWPOfType) && ((hElement->m_hNode->m_lTypeOfWP & lTypeOfWPToTest) == lTypeOfWPToTest))
						|| ((eFuncId == eFunc_NetworkNextWPOfExactType) && (hElement->m_hNode->m_lTypeOfWP == lTypeOfWPToTest)) )
						&& (hElement->m_lWeight < lBestWeight) ) {
						lBestWeight = hElement->m_lWeight;
						hWayPoint2 = hWayPoint;
					}
					else if ( (eFuncId == eFunc_NetworkNextWPWithCapaOptimalWeight) && ((hElement->m_ulCapability & ulCapaToTest) == ulCapaToTest)
						&& (hElement->m_lWeight <= lWeightToTest) && (hElement->m_lWeight >= lMaxWeight) ) {
						lMaxWeight = hElement->m_lWeight;
						hWayPoint2 = hWayPoint;
					}
				}
			}
			M_Full_GetSetParam_WayPoint(p_stValue, hWayPoint2);
		}
		break;

	case eFunc_NetworkAffectTypeOfConnectedWP:
	case eFunc_NetworkAffectTypeOfConnectedWPWithCapa:
		{
			long lNbOfConnectedWP = 0;
			if (lValue == 2)
			{
				LST2_M_DynamicForEachElementOf(&hGraph->m_hListOfNode, hCurrentNode, lIndex) {
					hCurrentNode->m_lTypeOfWP &= ~lTypeOfWP;
				}
			}
			if (lValue == 3)
			{
				LST2_M_DynamicForEachElementOf(&hGraph->m_hListOfNode, hCurrentNode, lIndex) {
					hCurrentNode->m_lTypeOfWP = 0;
				}
			}

			if ( hListOfArc ) {
				struct WP_tdstArc_* hElement;
				LST2_M_DynamicForEachElementOf(&hListOfArc->m_hArc, hElement, lIndex) {

					if ( (eFuncId != eFunc_NetworkAffectTypeOfConnectedWPWithCapa)
						|| ((hElement->m_ulCapability & ulCapaToTest) == ulCapaToTest) ) {
						lNbOfConnectedWP++;
						switch (lValue)
						{
						case 0:
						case 2:
							hElement->m_hNode->m_lTypeOfWP |= lTypeOfWP;
							break;
						case 1:
						case 3:
							hElement->m_hNode->m_lTypeOfWP = lTypeOfWP;
							break;
						case 4:
							hElement->m_hNode->m_lTypeOfWP &= ~lTypeOfWP;;
							break;
						case 5:
							hElement->m_hNode->m_lTypeOfWP = 0;
							break;
						}

					}
				}
			}
			M_Full_GetSetParam_Integer(p_stValue, lNbOfConnectedWP );

		}
		break;

	default:
		M_AIFatalError(E_uwAIFatalNotValidFunction);
		break;
	}
	return(p_stTree);
}

struct tdstNodeInterpret_* fn_p_stMiscFuncOnTypeOfWP(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    struct WP_tdstWayPoint_* param0;
    struct WP_tdstGraphNode_* hCurrentNode;
    struct WP_tdstGraphNode_* hTheNode;
    struct WP_tdstGraph_* hGraph;
    int lTypeOfWP;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, p_stValue);
    hGraph = p_stValue->uDummy.uParam.hGraph;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, p_stValue);
    param0 = p_stValue->uDummy.uParam.m_hWayPoint;
    hTheNode = NULL;
    hCurrentNode = hGraph->m_hListOfNode.hFirstElementDyn;
    if (hCurrentNode != NULL) {
        do {
            if (hCurrentNode->m_hWayPoint == param0) {
                hTheNode = hCurrentNode;
                break;
            }
            hCurrentNode = hCurrentNode->hNextBrotherDyn;
        } while (hCurrentNode != NULL);
    }
    lTypeOfWP = 0;
    if (hTheNode != NULL) lTypeOfWP = hTheNode->m_lTypeOfWP;
    p_stValue->uDummy.uParam.lValue = lTypeOfWP; p_stValue->eType = E_vt_Caps;
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stGetSituationOnRail(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    enum tdeFuncId_				eFuncId=M_eFuncIdInterpret(p_stTree-1);
    struct HIE_tdstSuperObject_	*hNewPerso;
    struct tdstGetSetParam_			stParam;
    MTH_tdxReal					xDist;
    MS_tdxHandleToMSWay			h_MSWay;
    long						lCurrentIndex;
    long						lNbWp;
    struct WP_tdstWayPoint_				*hWayPoint;
    long						lValue=0;
    struct MTH3D_tdstVector_			stWpPosition;
    struct MTH3D_tdstVector_			stPersoPosition;

    fn_vGetUltraOperatorPerso(fn_ucGetFunctionUltraOperator(eFuncId),p_SuperObjPerso,&hNewPerso);

    M_EvalNextParameter(&stParam);
    xDist = M_GetSetParam_xValue(&stParam);

    h_MSWay = M_GetMSHandle(hNewPerso, MSWay);
    if ( h_MSWay == NULL)
    {
        M_Full_GetSetParam_Integer(p_stValue, -1 );
        return (p_stTree);
    }

    lNbWp = MSWay_fn_lGetNumberWayPointInPath(h_MSWay);

    lCurrentIndex = MSWay_fn_lGetCurrentIndexInPath(h_MSWay);

    if (lCurrentIndex == 1)
    {
        lValue = 1;

        hWayPoint = MSWay_fn_hGetWayPointOfPath (h_MSWay,0);
    }
    else
    {
        if (lCurrentIndex == (lNbWp -1))
        {
            lValue = 2;

            hWayPoint = MSWay_fn_hGetWayPointOfPath (h_MSWay,lCurrentIndex);
        }
        else
        {
            M_Full_GetSetParam_Integer(p_stValue, 0 );
            return (p_stTree);
        }

    }

    if (MTH_M_bEqualZero(xDist))
        xDist = WP_fnx_WayPoint_GetRadius(hWayPoint);

    POS_fn_vGetTranslationVector(HIE_fn_hGetSuperObjectMatrix(hNewPerso), &stPersoPosition);

    WP_fnv_WayPoint_GetVertex(hWayPoint, &stWpPosition);

    if (
    (!MTH3D_M_bEqualVector(&stWpPosition, &stPersoPosition))
    &&
    MTH_M_bLess(MTH3D_M_xVectorGap(&stWpPosition, &stPersoPosition), xDist)
    )
    {
        M_Full_GetSetParam_Integer(p_stValue, lValue);
    }
    else
    {
        M_Full_GetSetParam_Integer(p_stValue, 0 );
    }

    return(p_stTree);
}

struct tdstNodeInterpret_ *__cdecl fn_p_stPersoCapabilityFunction(
    struct HIE_tdstSuperObject_ *p_SuperObjPerso, struct tdstNodeInterpret_ *p_stTree, struct tdstGetSetParam_ *p_stValue)
{
	enum tdeFuncId_ eFuncId=M_eFuncIdInterpret(p_stTree-1);
  unsigned long ubf32Capabilities = 0;

  struct tdstEngineObject_ * hEngineObj;

  struct HIE_tdstSuperObject_* hNewSuperObjPerso;
	fn_vGetUltraOperatorPerso(fn_ucGetFunctionUltraOperator(eFuncId),p_SuperObjPerso,&hNewSuperObjPerso);

  hEngineObj = M_GetEngineObject(hNewSuperObjPerso);

  ubf32Capabilities = fn_ulGetCapabilities(hEngineObj);

  M_Full_GetSetParam_Caps(p_stValue, ubf32Capabilities);

	return(p_stTree);
}

struct tdstNodeInterpret_* fn_p_stCapabilityFunction(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, p_stValue);
    p_stValue->uDummy.uParam.lValue = 1 << p_stValue->uDummy.uParam.ucValue;
    p_stValue->eType = E_vt_Caps;
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stGetScrollSpeed(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    struct MTH3D_tdstVector_ stVector;
    struct HIE_tdstSuperObject_* hNewSuperObjPerso;
    struct tdstGetSetParam_ stParam;
    enum tdeFuncId_ eFuncId;
    eFuncId = M_eFuncIdInterpret(p_stTree - 1);
    fn_vGetUltraOperatorPerso(fn_ucGetFunctionUltraOperator(eFuncId), p_SuperObjPerso, &hNewSuperObjPerso);
    if (eFuncId == eFunc_GetScrollSpeed) {
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        fn_vGetScrollSpeedMatCollided(hNewSuperObjPerso, &stVector, stParam.uDummy.uParam.ulValue, -1);
        MTH3D_M_vCopyVector(&p_stValue->uDummy.uParam.stVectorValue, &stVector); p_stValue->eType = E_vt_Vector;
        return p_stTree;
    }
    fn_vOnAIErm_M_UpdateLastError(39, NULL);
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stMTGetScrollSpeed(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    unsigned int ulObstacleType;

    struct MTH3D_tdstVector_ stVector;
    struct tdstGetSetParam_ stParam;
    enum tdeFuncId_ eFuncId;
    eFuncId = M_eFuncIdInterpret(p_stTree - 1);
    if (eFuncId == eFunc_MTGetScrollSpeed) {
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        ulObstacleType = stParam.uDummy.uParam.lValue;
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        fn_vGetScrollSpeedMatCollided(p_SuperObjPerso, &stVector, ulObstacleType, stParam.uDummy.uParam.lValue);
        MTH3D_M_vCopyVector(&p_stValue->uDummy.uParam.stVectorValue, &stVector);
        p_stValue->eType = E_vt_Vector;
        return p_stTree;
    }
    fn_vOnAIErm_M_UpdateLastError(39, NULL);
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stGetNbFrame(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    struct HIE_tdstSuperObject_* hNewSuperObjPerso;
    enum tdeFuncId_ eFuncId;
    eFuncId = M_eFuncIdInterpret(p_stTree - 1);
    fn_vGetUltraOperatorPerso(fn_ucGetFunctionUltraOperator(eFuncId), p_SuperObjPerso, &hNewSuperObjPerso);
    if (eFuncId == eFunc_GetNbFrame) {
        p_stValue->uDummy.uParam.lValue = PLA_fn_uwGetNbFrameInCurrAnim(hNewSuperObjPerso);
        p_stValue->eType = E_vt_Integer;
        return p_stTree;
    }
    fn_vOnAIErm_M_UpdateLastError(39, NULL);
    return p_stTree;
}

struct tdstNodeInterpret_ *__cdecl fn_p_stVectorOperations(struct HIE_tdstSuperObject_ *p_SuperObjPerso, struct tdstNodeInterpret_ *p_stTree, struct tdstGetSetParam_ *p_stValue)
{
	enum tdeFuncId_ eFuncId = M_eFuncIdInterpret(p_stTree-1);
	struct MTH3D_tdstVector_ *p_stV = &M_GetSetParam_stVertexValue(p_stValue);

	M_EvalNextParameter(p_stValue);

	switch ( eFuncId )
	{

	case eFunc_CrossProduct:
		{
			struct MTH3D_tdstVector_ stV1 = *p_stV, stV2;

			M_EvalNextParameter(p_stValue);
			stV2 = M_GetSetParam_stVectorValue(p_stValue);

			MTH3D_M_vCrossProductVectorWithoutBuffer(p_stV,&stV1,&stV2);

		}
		return p_stTree;
		break;

	case eFunc_Normalize:
        if ( !(	MTH_M_bEqualWithEpsilon ( MTH3D_M_xGetXofVector(p_stV), MTH_C_ZERO, AI_FR2_xNormEpsilon )
				&&	MTH_M_bEqualWithEpsilon ( MTH3D_M_xGetYofVector(p_stV), MTH_C_ZERO, AI_FR2_xNormEpsilon )
				&&	MTH_M_bEqualWithEpsilon ( MTH3D_M_xGetZofVector(p_stV), MTH_C_ZERO, AI_FR2_xNormEpsilon )
			  )
		   )
        {

            MTH3D_M_vNormalizeVector(p_stV, p_stV);

        }
		return (p_stTree);
		break;

	default:
		break;
	}

	M_AIFatalError(E_uwAIFatalNotValidFunction);
	return p_stTree;
}

struct tdstNodeInterpret_ *fn_p_stGetSPOCoordinates(struct HIE_tdstSuperObject_ *p_SuperObjPerso, struct tdstNodeInterpret_ *p_stTree, struct tdstGetSetParam_ *p_stValue)
{
	struct tdstGetSetParam_ stParam;
	struct HIE_tdstSuperObject_ *hSpo;
	struct MTH3D_tdstVector_ stResult;
	enum tdeFuncId_ eFuncId = M_eFuncIdInterpret(p_stTree-1);

	M_EvalNextParameter(&stParam);
	hSpo = M_GetSetParam_SuperObjectValue(&stParam);
	MTH3D_M_vNullVector(&stResult);

	if (hSpo != NULL)
	{
		switch (eFuncId)
		{
		case eFunc_GetSPOCoordinates:
			{
				struct MTH3D_tdstVector_ *p_stVector = (struct MTH3D_tdstVector_ *)&hSpo->hLocalMatrix->stTransformMatrix.stCol_3;
				MTH3D_M_vCopyVector(&stResult, p_stVector);
			}
			break;
		case eFunc_GetSPOSighting:
			{
				struct MTH3D_tdstVector_ *p_stVector = (struct MTH3D_tdstVector_ *)&hSpo->hLocalMatrix->stTransformMatrix.stCol_1;
				MTH3D_M_vCopyVector(&stResult, p_stVector);
				MTH3D_M_vNegVector(&stResult, &stResult);
			}
			break;
		case eFunc_GetSPOHorizon:
			{
				struct MTH3D_tdstVector_ *p_stVector = (struct MTH3D_tdstVector_ *)&hSpo->hLocalMatrix->stTransformMatrix.stCol_0;
				MTH3D_M_vCopyVector(&stResult, p_stVector);
			}
			break;
		case eFunc_GetSPOBanking:
			{
				struct MTH3D_tdstVector_ *p_stVector = (struct MTH3D_tdstVector_ *)&hSpo->hLocalMatrix->stTransformMatrix.stCol_2;
				MTH3D_M_vCopyVector(&stResult, p_stVector);
			}
			break;
		default:
			M_AIFatalError(E_uwAIFatalNotValidFunction);
			break;
		}
	}
	M_Full_GetSetParam_p_stVertex(p_stValue, &stResult);
	return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stGetNbActivePerso(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    enum tdeFuncId_ eFuncId;
    eFuncId = M_eFuncIdInterpret(p_stTree - 1);
    if (eFuncId == eFunc_GetNbActivePerso) {
        p_stValue->uDummy.uParam.lValue = GAM_fn_lGetNbPersoActive();
        p_stValue->eType = E_vt_Integer;
        return p_stTree;
    } else {
        fn_vOnAIErm_M_UpdateLastError(39, NULL);
    }
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stCINEGetGenerateEvent(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    enum tdeFuncId_ eFuncId;
    int lLastEvent;
    char* p_szString;
    struct tdstGetSetParam_ stParam;
    struct CINE_tdstCine_* hCine;
    eFuncId = M_eFuncIdInterpret(p_stTree - 1);
    if (eFuncId == eFunc_CINEGetGenerateEvent) {
        M_EvalNextParameter(&stParam);
        p_szString = fn_szGetStringFromTextOrStringParam(&stParam);
        hCine = CINE_fn_pFindCine(p_szString);
        if (hCine != NULL) {
            lLastEvent = hCine->lGenerateEvent;
            hCine->lGenerateEvent = 0;
        } else
            lLastEvent = 0;
        M_Full_GetSetParam_Integer(p_stValue, lLastEvent);
        return p_stTree;
    } else {
        M_AIFatalError(E_uwAIFatalNotValidFunction);
    }
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stTractionFactorFunction(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    unsigned char ucTractionFactor;
    enum tdeFuncId_ eFuncId;
    struct tdstEngineObject_* p_stEngineObj;
    struct HIE_tdstSuperObject_* hNewSuperObjPerso;
    eFuncId = M_eFuncIdInterpret(p_stTree - 1);
    ucTractionFactor = 0;
    fn_vGetUltraOperatorPerso(fn_ucGetFunctionUltraOperator(eFuncId), p_SuperObjPerso, &hNewSuperObjPerso);
    if (hNewSuperObjPerso->ulTypeOfLinkedObject != 2) { p_stEngineObj = NULL; } else { p_stEngineObj = hNewSuperObjPerso->hLinkedObject.p_stCharacter; }
    switch (eFuncId) {
    case eFunc_GetTractionFactor:
        ucTractionFactor = p_stEngineObj->h_StandardGame->ucTractionFactor;
        break;
    }
    p_stValue->uDummy.uParam.ucValue = ucTractionFactor;
    p_stValue->eType = E_vt_0To255;
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stGetZDxCenter(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    enum tdeFuncId_ eFuncId;
    struct HIE_tdstSuperObject_* hCharacter;
    unsigned short xMask;
    unsigned char ucZoneType;
    eFuncId = M_eFuncIdInterpret(p_stTree - 1);
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, p_stValue);
    hCharacter = fn_h_StandardGameGetSuperObject((p_stValue->uDummy.uParam.p_stEngObjValue)->h_StandardGame);
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, p_stValue);
    xMask = (unsigned short)p_stValue->uDummy.uParam.lValue;
    p_stValue->uDummy.uParam.stVectorValue.xX = 0;
    p_stValue->uDummy.uParam.stVectorValue.xY = 0;
    p_stValue->uDummy.uParam.stVectorValue.xZ = 0;
    switch (eFuncId) {
    case eFunc_GetCenterZDEType:
        ucZoneType = 2;
        break;
    case eFunc_GetCenterZDMType:
        ucZoneType = 1;
        break;
    case eFunc_GetCenterZDRType:
        ucZoneType = 3;
        break;
    case eFunc_GetCenterZDDType:
        ucZoneType = 0;
        break;
    default:
        ucZoneType = 255;
        break;
    }
    p_stValue->eType = E_vt_Vector;
    fn_vInternGetZDxCenter(hCharacter, xMask, ucZoneType, 0, &p_stValue->uDummy.uParam.stVectorValue);
    return p_stTree;
}

void fn_vInternGetZDxCenter(
    struct HIE_tdstSuperObject_ *_hCharacter,
    GMT_tdxMask _xMask,
    unsigned char _ucZoneType,
    ACP_tdxBool _bInGlobalCoordinates,
    struct MTH3D_tdstVector_ *_p_stReturnVector
)
{
    long lI, lMax;
    ACP_tdxHandleOfObject hGeoObj;
    ACP_tdxBool bFoundOne = 0;

    lMax = fn_lGetZdxListNumberOfElements(_ucZoneType, _hCharacter);
    for ( lI = 0; lI < lMax; lI ++ )
    {
        hGeoObj = fn_hGetGeometricZdxOfTypeAtIndex(_ucZoneType, (unsigned short)lI, _hCharacter);
        if ( hGeoObj && fn_hIsTypeExistsInGeoObj(hGeoObj, _xMask) && fn_hIsThisZoneActive(_hCharacter, _ucZoneType, (unsigned char) lI) )
        {
            if ( (bFoundOne = fn_vGetZoneCenter(hGeoObj, _p_stReturnVector)) != 0 )
            {
                if ( _bInGlobalCoordinates )
                {
                    MAT_fn_vApplyOnVertex(_p_stReturnVector,HIE_fn_hGetSuperObjectGlobalMatrix(_hCharacter),_p_stReturnVector);
                }
                else
                {
                    struct MTH3D_tdstVector_ stScale;
                    struct MAT_tdstTransformation_ *hGlobalMatrix = HIE_fn_hGetSuperObjectGlobalMatrix(_hCharacter);

                    if ( MAT_M_bTransformHasScale(hGlobalMatrix) )
                    {
                        MAT_fn_vGetScale(hGlobalMatrix, &stScale);
                        MTH3D_M_vMulVectorASM(_p_stReturnVector, &stScale, _p_stReturnVector);
                    }
                }
                break;
            }
        }
    }

    if ( !bFoundOne )
    {
		struct tdstPhysicalCollSet_* hPhysicalCollideSet;
        struct tdstAChannel_* hChannel;

        struct HIE_tdstSuperObject_ *hModule;

        hChannel = fn_h3dDataGetFirstActiveChannel(M_GetMSHandle(_hCharacter,3dData));
        while (hChannel)
        {
            hModule = hChannel->hSupObject;
            if
            (
                hModule
                && ( (HIE_fn_ulGetSuperObjectType(hModule) & (HIE_C_ulPO | HIE_C_ulPO_Mirror)) )

                && ( ! ( HIE_M_xGetSuperObjectMember(hModule, ulFlags) & HIE_C_Flag_ulHidden ) )
            )
            {
				hPhysicalCollideSet = PO_fn_hGetCollideSet( (struct PO_tdstPhysicalObject_*)HIE_fn_hGetSuperObjectObject(hModule) );
                switch ( _ucZoneType )
                {
                case C_ucTypeZde:
                    hGeoObj = PCS_fn_hGetZdeGeoObjOfPhysicalCollSet(hPhysicalCollideSet);
                    break;

                case C_ucTypeZdd:
                    hGeoObj = PCS_fn_hGetZddGeoObjOfPhysicalCollSet(hPhysicalCollideSet);
                    break;

                case C_ucTypeZdr:
                    hGeoObj = PCS_fn_hGetZdrGeoObjOfPhysicalCollSet(hPhysicalCollideSet);
                    break;

                case C_ucTypeZdm:
                    hGeoObj = PCS_fn_hGetZdmGeoObjOfPhysicalCollSet(hPhysicalCollideSet);
                    break;

                default:
                    hGeoObj = NULL;
                    break;
                }
                if ( hGeoObj && fn_hIsTypeExistsInGeoObj(hGeoObj, _xMask) && ( (bFoundOne = fn_vGetZoneCenter(hGeoObj, _p_stReturnVector)) != 0) )
                {
                    struct MAT_tdstTransformation_ stGlobToPerso;

                    MAT_fn_vApplyOnVertex(_p_stReturnVector,HIE_fn_hGetSuperObjectGlobalMatrix(hModule),_p_stReturnVector);
                    if ( !_bInGlobalCoordinates )
                    {
                        MAT_fn_vInvert(&stGlobToPerso,HIE_fn_hGetSuperObjectGlobalMatrix(_hCharacter));
                        MAT_fn_vApplyOnVertex(_p_stReturnVector,&stGlobToPerso,_p_stReturnVector);
                    }

                    break;
                }
            }
            hChannel = hChannel->p_stNextActiveChannel;
        }
    }
}

ACP_tdxBool __cdecl fn_vGetZoneCenter(struct COL_tdstCollideObject_ *_hGeoObj, struct MTH3D_tdstVector_ *_hZoneCenter)
{
    ACP_tdxBool bZoneIsValid;
    ACP_tdxIndex *p_xListOfTypes = _hGeoObj->d_xListOfElementsTypes;

    switch (*p_xListOfTypes)
    {

    case GEO_C_xElementSpheres:
        {
            MTH_tdxReal xRadius;

            COL_fn_vGetInfoFromGeometricSphere(_hZoneCenter, &xRadius, _hGeoObj);
            bZoneIsValid = 1;
        }
        break;

    case GEO_C_xElementAlignedBoxes:
        {
            ACP_tdxIndex xMin, xMax;
            struct MTH3D_tdstVector_ stMin, stMax;

            COL_vGetMinMaxPointOfIndexedAlignedBox(_hGeoObj, 0, 0, &xMin, &xMax);
            COL_vGetPointOfObject(_hGeoObj, &stMin, xMin);
            COL_vGetPointOfObject(_hGeoObj, &stMax, xMax);

            MTH3D_M_vAddVector(_hZoneCenter, &stMin, &stMax);
            MTH3D_M_vMulScalarVector(_hZoneCenter, MTH_C_Inv2, _hZoneCenter);
            bZoneIsValid = 1;
        }
        break;

    default:
        bZoneIsValid = 0;
        break;
    }
    return bZoneIsValid;
}

struct HIE_tdstSuperObject_* fn_hGetNearestActorInSectorWithAnyCustombit(struct HIE_tdstSuperObject_* _hMe, struct HIE_tdstSuperObject_* _hSector, unsigned int _ulFilterCustomBits, enum tdeFuncId_ _lFuncId)
{
	struct SECT_tdstListOfSOCharacters_ *hCharacterElement;
	struct HIE_tdstSuperObject_			*hCharacterSO=NULL;
	struct HIE_tdstSuperObject_			*hCloserSO=NULL;
	MTH_tdxReal							xBestDist= MTH_C_InfinitPlus;
	int									i;
	MTH_tdxReal							xTmp;
	struct MTH3D_tdstVector_					stMyPosition,stActorsPosition;

	POS_fn_vGetTranslationVector( HIE_fn_hGetSuperObjectGlobalMatrix( _hMe), &stMyPosition );

	SECT_M_ForEachCharListInSector(_hSector, hCharacterElement, i)
	{
		hCharacterSO = SECT_GetCharacterInList( hCharacterElement );

		if ( hCharacterSO != _hMe && !FUN_004d2290(hCharacterSO) )
		{
			unsigned long ulCustomBits;

			switch ( _lFuncId )
			{
			case eFunc_PersoLePlusProcheDansSecteurCourantExtended:
				ulCustomBits = fn_ulStandardGameGetAICustomBits(M_GetMSHandle(hCharacterSO,StandardGame));
				break;
			default:
				ulCustomBits = fn_ulStandardGameGetCustomBits(M_GetMSHandle(hCharacterSO,StandardGame));
				break;
			}

			if ( (ulCustomBits & _ulFilterCustomBits) != 0 )
			{

				POS_fn_vGetTranslationVector( HIE_fn_hGetSuperObjectGlobalMatrix( hCharacterSO ), &stActorsPosition );

				xTmp = MTH3D_M_xVectorGapSqr(&stActorsPosition, &stMyPosition);
				if ( MTH_M_bLess(xTmp, xBestDist)
					&& (MTH_M_bGreater(xTmp, FUN_004d1560()) || MTH_M_bLess(MTH_M_xAbs(FUN_004d1560()), MTH_M_xConstFloatToReal(0.001f)))
					&& (MTH_M_bLess(xTmp, FUN_004d1570()) || MTH_M_bLess(MTH_M_xAbs(FUN_004d1570()), MTH_M_xConstFloatToReal(0.001f))) )
				{
					xBestDist = xTmp;
					hCloserSO = hCharacterSO;
				}
			}
		}
	}
  return hCloserSO;
}

struct tdstNodeInterpret_ *__cdecl fn_p_stGetNearestActorInCurrentSector(
    struct HIE_tdstSuperObject_ *p_SuperObjPerso, struct tdstNodeInterpret_ *p_stTree, struct tdstGetSetParam_ *p_stValue)
{
    enum tdeFuncId_       eFuncId = M_eFuncIdInterpret(p_stTree - 1);
    struct HIE_tdstSuperObject_  *hNewSuperObjPerso;
    struct tdstGetSetParam_    stParam;
    unsigned long         ulCustomBitValue;
    struct HIE_tdstSuperObject_  *hCurrentSectorPerso;
    struct HIE_tdstSuperObject_  *hCloserSO = NULL;

    fn_vGetUltraOperatorPerso(
        fn_ucGetFunctionUltraOperator(eFuncId), p_SuperObjPerso, &hNewSuperObjPerso);

    M_EvalNextParameter( &stParam );

    ulCustomBitValue = M_ReturnParam_lValue(&stParam);

    hCurrentSectorPerso = fn_h_SectInfoGetCurrentSector( M_GetMSHandle( hNewSuperObjPerso, SectInfo ) );

    hCloserSO = fn_hGetNearestActorInSectorWithAnyCustombit(
                hNewSuperObjPerso,
                hCurrentSectorPerso,
                ulCustomBitValue,
                eFuncId
                );

    M_Full_GetSetParam_Perso(p_stValue, hCloserSO);
    return(p_stTree);
}

struct tdstNodeInterpret_* fn_p_stDotProduct(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    struct MTH3D_tdstVector_ stV1;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, p_stValue);
    stV1 = p_stValue->uDummy.uParam.stVectorValue;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, p_stValue);
    p_stValue->uDummy.uParam.xValue = MTH3D_M_xDotProductVector(&stV1, &p_stValue->uDummy.uParam.stVectorValue);
    p_stValue->eType = E_vt_Float;
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stGetCPUCounter(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    unsigned long ulValue;

    ulValue = TMR_fn_ulFastGetInternalCounter();
    M_Full_GetSetParam_Integer(p_stValue, ulValue);
    return(p_stTree);
}

struct tdstNodeInterpret_* fn_p_stFunctTurnToPosition(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
	struct tdstGetSetParam_ stParam;
	enum tdeFuncId_ eFuncId = M_eFuncIdInterpret(p_stTree-1);
	struct HIE_tdstSuperObject_* hNewSuperObjPerso;
	struct MAT_tdstTransformation_* hMatrix;
	struct MAT_tdstTransformation_ stInvMatrix;
	struct tdstDynam_ *hDynam;
	struct MTH3D_tdstVector_ stVect, stPosition, stTemp;
	struct MTH3D_tdstVector_ stDir;
	struct MTH3D_tdstVector_ stXvect, stYvect, stZvect;
	MTH_tdxReal xValue, xAngle, xCos, xSin;
	unsigned long ulCurrentBits;

	fn_vGetUltraOperatorPerso(fn_ucGetFunctionUltraOperator(eFuncId), p_SuperObjPerso, &hNewSuperObjPerso);
	hMatrix = hNewSuperObjPerso->hGlobalMatrix;
	MAT_fn_vInvertRotation(&stInvMatrix, hMatrix);
	hDynam = M_GetMSHandle(hNewSuperObjPerso, Dynam);
	M_EvalNextParameter(&stParam);
	stVect = M_GetSetParam_stVectorValue(&stParam);
	M_EvalNextParameter(&stParam);
	xValue = MTH_M_xDegToRad(M_GetSetParam_xValue(&stParam));
	MTH3D_M_vSetBaseKVector(&stZvect);
	MTH3D_M_vSetVectorElements(&stDir, 0.0f, -1.0f, 0.0f);
	POS_fn_vGetTranslationVector(hMatrix, &stPosition);
	MTH3D_M_vSubVector(&stTemp, &stVect, &stPosition);
	MAT_fn_vApplyOnVector(&stTemp, &stInvMatrix, &stTemp);
	stTemp.xZ = 0.0f;
	MTH3D_M_vQuickNormalizeVector(&stTemp, &stTemp);
	xCos = MTH3D_M_xDotProductVector(&stTemp, &stDir);
	if (xCos > 1.0f)
		xCos = 1.0f;
	else if (xCos < -1.0f)
		xCos = -1.0f;
	xAngle = (float)acos(xCos);
	if (MTH_M_bLessZero(MTH_M_xMulSubMul(stDir.xX, stTemp.xY, stDir.xY, stTemp.xX)))
		xAngle = MTH_M_xNeg(xAngle);
	if (xAngle > xValue)
	{
		xAngle = xValue;
		xCos = MTH_M_xCos(xAngle);
	}
	else if (MTH_M_xNeg(xValue) > xAngle)
	{
		xAngle = MTH_M_xNeg(xValue);
		xCos = MTH_M_xCos(xAngle);
	}
	xSin = MTH_M_xSin(xAngle);
	MTH3D_M_vSetVectorElements(&stXvect, xCos, xSin, 0.0f);
	MTH3D_M_vSetVectorElements(&stYvect, -xSin, xCos, 0.0f);
	MAT_fn_vRotateVector(&stXvect, hMatrix, &stXvect);
	MAT_fn_vRotateVector(&stYvect, hMatrix, &stYvect);
	MAT_fn_vRotateVector(&stZvect, hMatrix, &stZvect);
	MAT_fn_vSetRotationVectors(hMatrix, &stXvect, &stYvect, &stZvect);
	HIE_fn_vValidateGlobalMatrix(hNewSuperObjPerso);
	HIE_fn_vComputeNewRelativeMatrix(hNewSuperObjPerso);
	if (hNewSuperObjPerso->ulTypeOfLinkedObject != 2 || (((ulCurrentBits = fn_ulStandardGameGetCustomBitsSO(hNewSuperObjPerso)) & GAM_C_CustBitNeedModuleMatrices) && (!hDynam || (ulCurrentBits & GAM_C_CustBitNoMechanic))))
		HIE_fn_vRefreshHierarchy(hNewSuperObjPerso);
	if (hDynam && fn_p_stDynamGetDynamics(hDynam))
		MEC_vImposeRotationMatrix(fn_p_stDynamGetDynamics(hDynam), hMatrix);
	M_Full_GetSetParam_Float(p_stValue, xAngle * 57.29578f);
	return p_stTree;
}

LONG FUN_004d57b0(HKEY hKey, LPCTSTR szSubKey, LPTSTR szData)
{
    HKEY hSubKey;
    LONG lResult = RegOpenKeyEx(hKey, szSubKey, 0, KEY_QUERY_VALUE, &hSubKey);

    if (lResult == ERROR_SUCCESS)
    {
        long lSize = MAX_PATH;
        TCHAR szValue[MAX_PATH];

        RegQueryValue(hSubKey, NULL, szValue, &lSize);
        lstrcpy(szData, szValue);
        RegCloseKey(hSubKey);
    }
    return lResult;
}

struct tdstNodeInterpret_ *fn_p_stFunctPS2(struct HIE_tdstSuperObject_ *p_SuperObjPerso, struct tdstNodeInterpret_ *p_stTree, struct tdstGetSetParam_ *p_stValue)
{
    enum tdeFuncId_ eFuncId = M_eFuncIdInterpret(p_stTree-1);
    unsigned int Val1;
    unsigned int ulValue;
    static int SAV2_NotInitialized = 1;

    switch (eFuncId)
    {
    case eFunc_GetDefaultLanguage:
        ulValue = 0;
        break;

    case eFunc_FormatMemCard:
        M_EvalNextParameter(p_stValue);
        ulValue = 0;
        break;

    case eFunc_PS2DemoGetParameter:
        M_EvalNextParameter(p_stValue);
        ulValue = 0;
        break;

    case eFunc_PS2_MagicBox:
        M_EvalNextParameter(p_stValue);
        Val1 = M_GetSetParam_lValue(p_stValue);
        M_EvalNextParameter(p_stValue);
        M_EvalNextParameter(p_stValue);
        if (Val1 > 1807000)
        {
            ulValue = 0;
            break;
        }
        ulValue = 0;

        switch (Val1)
        {
        case 1000:
            ulValue = SHW_bDidCharacterHaveAShadowLastFrame((struct HIE_tdstSuperObject_ *)COLANTIBUG_hHandleOfCharacter);
            break;
        case 1530:
            break;
        case 1531:
            ulValue = 1;
            break;
        case 1532:
            if (FUN_004ff000())
            {
                FUN_004ff390();
                if (FUN_004ff4b0() < DAT_00754f2c + 15166600)
                    ulValue = 1;
            }
            break;
        case 1612:
            ulValue = 1;
            break;
        case 1615:
            ulValue = 1;
            break;
        case 2101:
            GotoURL("www.raymanzone.com", SW_SHOW);
            break;
        case 4000:
            ulValue = SAV2_NotInitialized;
            SAV2_NotInitialized = 0;
            break;
        case 4001:
            ulValue = 1;
            break;
        case 6000:
            ulValue = 1;
            break;
        case 6001:
            ulValue = 0;
            M2D_fn_vForbidExitFromMenu();
            break;
        case 6002:
            ulValue = M2D_fn_ulGetRevisitEnvironmentNumber();
            break;
        case 6003:
            ulValue = 0;
            M2D_fn_vDisplayEndOfGameRecapPage();
            break;
        default:
            ulValue = 0;
            break;
        }
        break;

    default:
        return p_stTree;
    }

    M_Full_GetSetParam_Integer(p_stValue, ulValue);
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stSAV2_DoVarsNeedToBeSet(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    static int SAV2_NotInitialized = 1;
    enum tdeFuncId_ eFuncId = M_eFuncIdInterpret(p_stTree - 1);
    int lValue = 0;

    if (eFuncId == eFunc_SAV2_DoVarsNeedToBeSet)
    {
        lValue = SAV2_NotInitialized;
        SAV2_NotInitialized = 0;
    }

    p_stValue->uDummy.uParam.lValue = lValue;
    p_stValue->eType = E_vt_Integer;
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stTextComparison(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    char* szString2;
    char* szString1;
    int lValue;
    enum tdeFuncId_ eFuncId;
    eFuncId = M_eFuncIdInterpret(p_stTree - 1);
    lValue = 0;
    if (eFuncId == eFunc_StringCompare) {
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, p_stValue);
        szString1 = fn_szGetStringFromTextOrStringParam(p_stValue);
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, p_stValue);
        szString2 = fn_szGetStringFromTextOrStringParam(p_stValue);
        lValue = strcasecmp(szString1, szString2);
    }
    p_stValue->uDummy.uParam.lValue = lValue; p_stValue->eType = E_vt_Integer;
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stEmptyText(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    enum tdeFuncId_ eFuncId;
    static char szString[1];

    eFuncId = M_eFuncIdInterpret(p_stTree - 1);
    if (eFuncId == eFunc_EmptyString) {
        p_stValue->uDummy.uParam.lValue = szString;
        p_stValue->eType = E_vt_String;
    }
    return p_stTree;
}
