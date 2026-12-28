#include <stddef.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include "AI.h"
#include "MTH.h"
#include "MAT.h"
#include "COL.h"
#include "FMN.h"
#include "GAM.h"
#include "GEO.h"
#include "IPT.h"
#include "MEC.h"
#include "GLI/Specif/light_st.h"
#include "GLI/Specif/mater_st.h"
#include "SCT.h"
#include "GLI.h"
#include "SPO.h"
#include "SVG.h"
#include "ago.h"
#include "AI/AIBase/AIMacros.h"
#include "DataRay2.h"
#include "AI/AIGame/Specif/AITools.h"
#include "LDR/Specif/u_script.h"
#include "LDR/Specif/u_string.h"
#include "POS.h"

tdstExtendDatas4Ray stExtendDatas4Ray;

#define M_EvalNextTwoParameter() \
	    M_EvalNextParameter(&stParam1); \
		M_EvalNextParameter(&stParam2);

struct COL_tdstCollideObject_ *fn_hGetGeometricZdxOfTypeAtIndex(unsigned char ucZoneType,unsigned short uwIndex,struct HIE_tdstSuperObject_ * hSuperObj);

__inline float SPO_xCross(float _xA, float _xB, float _xC, float _xD)
{
    float _xResult;
    _xResult = _xA * _xB - _xC * _xD;
    return _xResult;
}

__inline float AI_xSqr2(float _xA, float _xB)
{
    float _xResult;
    _xResult = _xA * _xA + _xB * _xB;
    return _xResult;
}

__inline float AI_xNorm3(float _xX, float _xY, float _xZ)
{
    float _xResult;
    MTH_SQR3_TO(_xResult, _xX, _xY, _xZ);
    MTH_SQRT_TO(_xResult, _xResult);
    return _xResult;
}

__inline float AI_xDot3(float _xAX, float _xBX, float _xAY, float _xBY, float _xAZ, float _xBZ)
{
    float _xResult;
    _xResult = _xAX * _xBX + _xAY * _xBY + _xAZ * _xBZ;
    return _xResult;
}

struct tdstNodeInterpret_* fn_p_stTextIntegerParameter(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    int l_ValInt;
    int l_NumInt;
    struct tdstGetSetParam_ stParam;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    l_NumInt = stParam.uDummy.uParam.lValue;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    l_ValInt = stParam.uDummy.uParam.lValue;
    if (l_NumInt >= 10)
        l_NumInt = 9;
    TEXT_gai_IntParameters[l_NumInt] = l_ValInt;
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stTextRealParameter(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    float x_ValInt;
    int l_NumInt;
    struct tdstGetSetParam_ stParam;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    l_NumInt = stParam.uDummy.uParam.lValue;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    x_ValInt = stParam.uDummy.uParam.xValue;
    if (l_NumInt >= 10)
        l_NumInt = 9;
    TEXT_gaf_FloatParameters[l_NumInt] = x_ValInt;
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stCode4FormateTexte(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
	struct tdstGetSetParam_ stParam;
	char *p_szStringFormat;
	char *p_szStringDestination;
	char *p_szStringModif;
	char szTempString[5];
	unsigned long ulTimeInMilli;
	unsigned long ulTimeInSec;
	unsigned long ulHour;
	unsigned long ulMinute;
	unsigned long ulSecond;
	unsigned long ulMilliSecond;
	unsigned long ulComplexDate;
	unsigned long ulYear;
	unsigned long ulMounth;
	unsigned long ulDay;
	char *pszStringFormat;
	char *pszStringSource;
	char *pszStringDestination;
	char szTmpString[255];

	switch (M_eProcedureIdInterpret(p_stTree-1))
	{
	case eProc_FormateTexteTime:
		M_EvalNextParameter(&stParam);
		p_szStringFormat = fn_szGetStringFromTextOrStringParam(&stParam);
		M_EvalNextParameter(&stParam);
		ulTimeInMilli = M_GetSetParam_ulValue(&stParam);
		ulComplexDate = ulTimeInMilli;
		ulTimeInSec = ulTimeInMilli / 1000;
		M_EvalNextParameter(&stParam);
		p_szStringDestination = fn_szGetStringFromTextOrStringParam(&stParam);
		strcpy(p_szStringDestination, p_szStringFormat);
		ulHour = ulTimeInSec / 3600;
		ulMinute = (ulTimeInSec % 3600) / 60;
		ulSecond = ulTimeInSec % 60;
		ulMilliSecond = ulTimeInMilli % 1000;
		ulYear = ulComplexDate / 372;
		ulMounth = (ulComplexDate / 31) % 12;
		ulDay = ulComplexDate % 31;
		p_szStringModif = p_szStringDestination;
		while (*p_szStringModif != 0)
		{
			if (*p_szStringModif == '%')
			{
				if (((p_szStringModif[1] == 'y') || (p_szStringModif[1] == 'Y')) && ((p_szStringModif[2] == 'y') || (p_szStringModif[2] == 'Y')) && ((p_szStringModif[3] == 'y') || (p_szStringModif[3] == 'Y')))
				{
					sprintf(szTempString, "%04d", ulYear);
					p_szStringModif[0] = szTempString[0];
					p_szStringModif[1] = szTempString[1];
					p_szStringModif[2] = szTempString[2];
					p_szStringModif[3] = szTempString[3];
				}
				if ((p_szStringModif[1] == 'y') || (p_szStringModif[1] == 'Y'))
				{
					sprintf(szTempString, "%04d", ulYear);
					p_szStringModif[0] = szTempString[2];
					p_szStringModif[1] = szTempString[3];
				}
				else if ((p_szStringModif[1] == 'n') || (p_szStringModif[1] == 'N'))
				{
					sprintf(szTempString, "%02d", ulMounth);
					p_szStringModif[0] = szTempString[0];
					p_szStringModif[1] = szTempString[1];
				}
				else if ((p_szStringModif[1] == 'd') || (p_szStringModif[1] == 'D'))
				{
					sprintf(szTempString, "%02d", ulDay);
					p_szStringModif[0] = szTempString[0];
					p_szStringModif[1] = szTempString[1];
				}
				else if ((p_szStringModif[1] == 'h') || (p_szStringModif[1] == 'H'))
				{
					sprintf(szTempString, "%02d", ulHour);
					p_szStringModif[0] = szTempString[0];
					p_szStringModif[1] = szTempString[1];
				}
				else if ((p_szStringModif[1] == 'm') || (p_szStringModif[1] == 'M'))
				{
					sprintf(szTempString, "%02d", ulMinute);
					p_szStringModif[0] = szTempString[0];
					p_szStringModif[1] = szTempString[1];
				}
				else if ((p_szStringModif[1] == 's') || (p_szStringModif[1] == 'S'))
				{
					sprintf(szTempString, "%02d", ulSecond);
					p_szStringModif[0] = szTempString[0];
					p_szStringModif[1] = szTempString[1];
				}
				else
				{
					if (((p_szStringModif[1] == 'i') || (p_szStringModif[1] == 'I')) && ((p_szStringModif[2] == 'i') || (p_szStringModif[2] == 'I')))
					{
						sprintf(szTempString, "%03d", ulMilliSecond);
						p_szStringModif[0] = szTempString[0];
						p_szStringModif[1] = szTempString[1];
						p_szStringModif[2] = szTempString[2];
					}
					else if ((p_szStringModif[1] == 'i') || (p_szStringModif[1] == 'I'))
					{
						sprintf(szTempString, "%02d", ulMilliSecond);
						p_szStringModif[0] = szTempString[0];
						p_szStringModif[1] = szTempString[1];
					}
				}
			}
			p_szStringModif++;
		}
		break;
	case eProc_FormateTexte:
		M_EvalNextParameter(&stParam);
		pszStringSource = fn_szGetStringFromTextOrStringParam(&stParam);
		M_EvalNextParameter(&stParam);
		pszStringFormat = fn_szGetStringFromTextOrStringParam(&stParam);
		M_EvalNextParameter(&stParam);
		pszStringDestination = fn_szGetStringFromTextOrStringParam(&stParam);
		strcpy(szTmpString, pszStringSource);
		if (_stricmp(pszStringFormat, "\\0") != 0)
			strcat(szTmpString, pszStringFormat);
		strcpy(pszStringDestination, szTmpString);
		break;
	}
	return p_stTree;
}

struct tdstNodeInterpret_ *__cdecl fn_p_stCode4ChangeCaractere(
    struct HIE_tdstSuperObject_ *p_SuperObjPerso, struct tdstNodeInterpret_ *p_stTree)
{
  struct tdstGetSetParam_ stParam;
  struct tdstEngineObject_ *p_stEngineObject = NULL;

  enum tdeProcedureId_ eProcedureId = M_eProcedureIdInterpret(p_stTree - 1);

  unsigned char ucPosLetter = 0 , ucLetter = 0 ;
  char          *pszString = NULL ;

  M_EvalNextParameter(&stParam);
  p_stEngineObject = M_GetSetParam_p_stEngineObjValue(&stParam);

  M_EvalNextParameter(&stParam);
  pszString = (char *)fn_szGetStringFromTextOrStringParam(&stParam);

  M_EvalNextParameter(&stParam);
  ucPosLetter = M_GetSetParam_ucValue(&stParam);

  M_EvalNextParameter(&stParam);
  ucLetter = M_GetSetParam_ucValue(&stParam);

  switch ( eProcedureId )
  {
    case eProc_ChangeCaractere:
        {
					if  ( pszString )
					{
            register int iCpt = 0;
						int iStrLen = strlen(pszString), iTrueLetterPos;

            while( pszString[iCpt++] == '/')
            {
                while( pszString[iCpt++] != ':' )
				{}
            }
						iTrueLetterPos = ucPosLetter + iCpt - 1;

            if ( iTrueLetterPos > iStrLen )
            {
                pszString[iStrLen - 1] = ucLetter;
            }
            else
            {
                pszString[iTrueLetterPos] = ucLetter;
            }

            TFMT_vChangeLetter( M_GetSuperObject(p_stEngineObject), ucPosLetter, ucLetter );
        }
        }
        break;

	default:
		break;
  }

  return p_stTree;
}

struct tdstNodeInterpret_ *fn_p_stCode4AirPointsProcedures(struct HIE_tdstSuperObject_ *p_SuperObjPerso, struct tdstNodeInterpret_ *p_stTree)
{
	struct tdstGetSetParam_ stParam;
	enum tdeProcedureId_ eProcedureId = M_eProcedureIdInterpret(p_stTree-1);

	{
	float xSign = 1.0f;
	M_EvalNextParameter(&stParam);
	switch (eProcedureId)
	{
	case eProc_FixePointsDair:
	case eProc_InitPointsDair:
		stExtendDatas4Ray.xAirPoints4Ray = M_GetSetParam_xValue(&stParam);
		break;
	case eProc_FixePointsDairMax:
	case eProc_InitPointsDairMax:
		stExtendDatas4Ray.xAirPointsMax4Ray = M_GetSetParam_xValue(&stParam);
		break;
	case eProc_EnlevePointsDair:
		xSign = -1.0f;
	case eProc_AjoutePointsDair:
		stExtendDatas4Ray.xAirPoints4Ray += xSign * M_GetSetParam_xValue(&stParam);
		if (stExtendDatas4Ray.xAirPoints4Ray > stExtendDatas4Ray.xAirPointsMax4Ray)
			stExtendDatas4Ray.xAirPoints4Ray = stExtendDatas4Ray.xAirPointsMax4Ray;
		else if (stExtendDatas4Ray.xAirPoints4Ray < 0.0f)
			stExtendDatas4Ray.xAirPoints4Ray = 0.0f;
		break;
	case eProc_EnlevePointsDairMax:
		xSign = -1.0f;
	case eProc_AjoutePointsDairMax:
		stExtendDatas4Ray.xAirPointsMax4Ray += xSign * M_GetSetParam_xValue(&stParam);
		if (stExtendDatas4Ray.xAirPointsMax4Ray < 0.0f)
			stExtendDatas4Ray.xAirPointsMax4Ray = 0.0f;
		if (stExtendDatas4Ray.xAirPoints4Ray > stExtendDatas4Ray.xAirPointsMax4Ray)
			stExtendDatas4Ray.xAirPoints4Ray = stExtendDatas4Ray.xAirPointsMax4Ray;
		break;
	}
	}
	return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stCode4MagicPointsProcedures(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct tdstGetSetParam_ stParam;
    enum tdeProcedureId_ eProcedureId;
    unsigned char iMagicPoints;
    eProcedureId = (p_stTree - 1)->uDummy.uId.eProcedureId;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    iMagicPoints = (unsigned char)stParam.uDummy.uParam.ulValue;
    switch (eProcedureId) {
    case eProc_FixePointsDeMagie:
    case eProc_InitPointsDeMagie:
        stExtendDatas4Ray.iMagicPoints4Ray = iMagicPoints;
        return p_stTree;
    case eProc_FixePointsDeMagieMax:
    case eProc_InitPointsDeMagieMax:
        stExtendDatas4Ray.iMagicPointsMax4Ray = iMagicPoints;
        return p_stTree;
    case eProc_AjoutePointsDeMagie:
        stExtendDatas4Ray.iMagicPoints4Ray += iMagicPoints;
        if (stExtendDatas4Ray.iMagicPoints4Ray > stExtendDatas4Ray.iMagicPointsMax4Ray)
            stExtendDatas4Ray.iMagicPoints4Ray = stExtendDatas4Ray.iMagicPointsMax4Ray;
        return p_stTree;
    case eProc_EnlevePointsDeMagie:
        stExtendDatas4Ray.iMagicPoints4Ray -= iMagicPoints;
        if (stExtendDatas4Ray.iMagicPoints4Ray < 0)
            stExtendDatas4Ray.iMagicPoints4Ray = 0;
        return p_stTree;
    case eProc_AjoutePointsDeMagieMax:
        stExtendDatas4Ray.iMagicPointsMax4Ray += iMagicPoints;
        return p_stTree;
    case eProc_EnlevePointsDeMagieMax:
        stExtendDatas4Ray.iMagicPointsMax4Ray -= iMagicPoints;
        if (stExtendDatas4Ray.iMagicPointsMax4Ray < 0)
            stExtendDatas4Ray.iMagicPointsMax4Ray = 0;
        return p_stTree;
    }
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stSetLocalLight(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct tdstGetSetParam_ stParam;
    enum tdeProcedureId_ eProcedureId;
    struct tdstMSLight_* hMSLight;
    struct HIE_tdstSuperObject_* p_SuperObjPersoTreated;
    unsigned char bLocalLight;
    unsigned char bOnlyLocalLight;
    struct HIE_tdstSuperObject_* hSector;
    eProcedureId = (p_stTree - 1)->uDummy.uId.eProcedureId;
    if (eProcedureId == eProc_FixeLumierePersoLocal) {
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        p_SuperObjPersoTreated = fn_h_StandardGameGetSuperObject((stParam.uDummy.uParam.p_stEngObjValue)->h_StandardGame);
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        bLocalLight = (unsigned char)stParam.uDummy.uParam.lValue;
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        bOnlyLocalLight = (unsigned char)stParam.uDummy.uParam.lValue;
        hMSLight = p_SuperObjPersoTreated->hLinkedObject.p_stCharacter->h_MSLight;
        if (!hMSLight)
            return p_stTree;
        if (bLocalLight) {
            SECT_fn_vIsolateDNMLightsListNode(fn_hMSLightGetLightNodeInSector(hMSLight));
            if (bOnlyLocalLight)
                p_SuperObjPersoTreated->ulFlags |= 0x20000;
            else
                p_SuperObjPersoTreated->ulFlags &= ~0x20000;
            fn_vMSLightSetLocalLight(hMSLight, 1);
            fn_vMSLightSetOnlyLocalLight(hMSLight, bOnlyLocalLight);
        } else {
        hSector = GAM_fn_hGetCurrentSector(p_SuperObjPersoTreated);
        if (bOnlyLocalLight)
            p_SuperObjPersoTreated->ulFlags |= 0x20000;
        else
            p_SuperObjPersoTreated->ulFlags &= ~0x20000;
        if (hSector) {
            SECT_fn_vIsolateDNMLightsListNode(fn_hMSLightGetLightNodeInSector(hMSLight));
            SECT_fn_vAddTailDNMLightsListNode(hSector, fn_hMSLightGetLightNodeInSector(hMSLight));
        }
        fn_vMSLightSetLocalLight(hMSLight, 0);
        fn_vMSLightSetOnlyLocalLight(hMSLight, bOnlyLocalLight);
        }
        return p_stTree;
    }
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stSetLocalLightOnOff(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    unsigned char bOnOff;
    struct HIE_tdstSuperObject_* p_SuperObjPersoTreated;
    struct tdstMSLight_* hMSLight;
    enum tdeProcedureId_ eProcedureId;
    struct tdstGetSetParam_ stParam;
    eProcedureId = (p_stTree - 1)->uDummy.uId.eProcedureId;
    if (eProcedureId == eProc_FixeLumierePersoOnOff) {
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        p_SuperObjPersoTreated = fn_h_StandardGameGetSuperObject((stParam.uDummy.uParam.p_stEngObjValue)->h_StandardGame);
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        bOnOff = (unsigned char)stParam.uDummy.uParam.lValue;
        hMSLight = p_SuperObjPersoTreated->hLinkedObject.p_stCharacter->h_MSLight;
        if (!hMSLight)
            return p_stTree;
        fn_vMSLightSetOnOff(hMSLight, bOnOff);
        return p_stTree;
    }
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stSetLight(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
	struct tdstGetSetParam_ stParam;
	GLI_tdxHandleToLight hLight = NULL;
	float xNear, xFar;
	struct GEO_tdstColor_ stColor;
	enum tdeProcedureId_ eProcedureId = M_eProcedureIdInterpret(p_stTree-1);

	if (eProcedureId != eProc_CalculeLumiere && eProcedureId != eProc_CalculeLumiereAvecOmbres)
	{
		M_EvalNextParameter(&stParam);
		hLight = (GLI_tdxHandleToLight)M_GetSetParam_lValue(&stParam);
	}
	switch (eProcedureId)
	{
	case eProc_FixeLumiereStaticOnOff:
		M_EvalNextParameter(&stParam);
		GLI_xSetLightState(hLight, M_GetSetParam_ucValue(&stParam));
		return p_stTree;
	case eProc_FixeLumiereStaticNearFar:
		M_EvalNextParameter(&stParam);
		xNear = M_GetSetParam_xValue(&stParam);
		M_EvalNextParameter(&stParam);
		xFar = M_GetSetParam_xValue(&stParam);
		GLI_vSetLightNearFar(hLight, xNear, xFar);
		return p_stTree;
	case eProc_FixeLumiereStaticColor:
		M_EvalNextParameter(&stParam);
		stColor.xR = M_GetSetParam_xValue(&stParam);
		M_EvalNextParameter(&stParam);
		stColor.xG = M_GetSetParam_xValue(&stParam);
		M_EvalNextParameter(&stParam);
		stColor.xB = M_GetSetParam_xValue(&stParam);
		M_EvalNextParameter(&stParam);
		stColor.xA = M_GetSetParam_xValue(&stParam);
		GLI_xSetLightColor(hLight, &stColor);
		return p_stTree;
	case eProc_CalculeLumiere:
		RAY_vComputeAllSector(SECT_hFatherSector, 0);
		return p_stTree;
	case eProc_CalculeLumiereAvecOmbres:
		RAY_vComputeAllSector(SECT_hFatherSector, 1);
		return p_stTree;
	}
	return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stCapabilityProcedure(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct tdstGetSetParam_ stParam;
    enum tdeProcedureId_ eProcedureId;
    unsigned int ubf32Capabilities;
    struct HIE_tdstSuperObject_* hNewSuperObjPerso;
    struct tdstEngineObject_* hCharacter;
    eProcedureId = (p_stTree - 1)->uDummy.uId.eProcedureId;
    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId), p_SuperObjPerso, &hNewSuperObjPerso);
    hCharacter = hNewSuperObjPerso->ulTypeOfLinkedObject != 2 ? 0 : hNewSuperObjPerso->hLinkedObject.p_stCharacter;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    ubf32Capabilities = stParam.uDummy.uParam.ulValue;
    switch (eProcedureId) {
    case eProc_SetCapabilities:
        fn_vSetCapabilities(hCharacter, ubf32Capabilities);
        return p_stTree;
    case eProc_AddCapabilities:
        fn_vAddCapabilities(hCharacter, ubf32Capabilities);
        return p_stTree;
    case eProc_SubCapabilities:
        fn_vSubCapabilities(hCharacter, ubf32Capabilities);
        return p_stTree;
    case eProc_ChangeCapabilities:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        fn_vChangeCapabilities(hCharacter, ubf32Capabilities, stParam.uDummy.uParam.lValue);
        return p_stTree;
    }
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stReinitGraphProcedure(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct tdstGetSetParam_ stParam;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    WPG_fn_vReinitGraph(stParam.uDummy.uParam.hGraph);
    return p_stTree;
}

struct tdstNodeInterpret_ *fn_p_stSetScrollSpeed(struct HIE_tdstSuperObject_ *p_SuperObjPerso, struct tdstNodeInterpret_ *p_stTree)
{
	enum tdeProcedureId_ eProcedureId = M_eProcedureIdInterpret(p_stTree-1);
	struct tdstGetSetParam_ stParam;
	ACP_tdxHandleOfMaterial hMaterial;

	M_EvalNextParameter(&stParam);
	hMaterial = (ACP_tdxHandleOfMaterial)M_GetSetParam_lValue(&stParam);
	if (eProcedureId == eProc_FixeVitesseTexture)
	{
		MTH_tdxReal xU, xV;

		M_EvalNextParameter(&stParam);
		xU = M_GetSetParam_xValue(&stParam);
		xU = MTH_M_xMul(xU, 0.01f);
		M_EvalNextParameter(&stParam);
		xV = M_GetSetParam_xValue(&stParam);
		xV = MTH_M_xMul(xV, 0.01f);
		GLI_xSetMaterialTextureScrollingCoef(hMaterial, 0, 1, xU, xV);
		return p_stTree;
	}
	else if (eProcedureId == eProc_ScrollingOnOff)
	{
		unsigned char bOn;

		M_EvalNextParameter(&stParam);
		bOn = M_GetSetParam_ucValue(&stParam);
		GLI_xSetMaterialTextureScrollingOnOff(hMaterial, bOn);
		return p_stTree;
	}
	else if (eProcedureId == eProc_FixeDecalageTexture)
	{
		MTH_tdxReal xU, xV;

		M_EvalNextParameter(&stParam);
		xU = M_GetSetParam_xValue(&stParam);
		xU = MTH_M_xMul(xU, 0.01f);
		M_EvalNextParameter(&stParam);
		xV = M_GetSetParam_xValue(&stParam);
		xV = MTH_M_xMul(xV, 0.01f);
		GLI_xSetMaterialTextureDecalage(hMaterial, 0, 2, xU, xV);
		return p_stTree;
	}
	else if (eProcedureId == eProc_ScrollingPause)
	{
		unsigned char bOn;

		M_EvalNextParameter(&stParam);
		bOn = M_GetSetParam_ucValue(&stParam);
		GLI_xSetMaterialTextureScrollingOnOff(hMaterial, bOn ? 3 : 1);
		return p_stTree;
	}
	M_AIFatalError(E_uwAIFatalNotValidFunction);
	return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stRLIProcedure(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    enum tdeProcedureId_ eProcedureId;
    struct tdstMSLight_* hMSLight;
    struct tdstGetSetParam_ stParam;
    int lIndex1;
    int lIndex2;
    int lNbRLI;
    int lPercent;
    struct HIE_tdstSuperObject_* hNewSuperObjPerso;
    eProcedureId = (p_stTree - 1)->uDummy.uId.eProcedureId;
    lIndex1 = -1;
    lIndex2 = lIndex1;
    lNbRLI = lIndex1;
    lPercent = lIndex1;
    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId), p_SuperObjPerso, &hNewSuperObjPerso);
    hMSLight = hNewSuperObjPerso->hLinkedObject.p_stCharacter->h_MSLight;
    switch (eProcedureId) {
    case eProc_NoRLI:
        lNbRLI = 0;
        lIndex1 = 0;
        lIndex2 = 0;
        lPercent = 0;
        break;
    case eProc_FixeRLI:
        lNbRLI = 1;
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        lIndex1 = stParam.uDummy.uParam.lValue;
        lIndex2 = 0;
        lPercent = 0;
        break;
    case eProc_BlendRLI:
        lNbRLI = 2;
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        lIndex1 = stParam.uDummy.uParam.lValue;
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        lIndex2 = stParam.uDummy.uParam.lValue;
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        lPercent = stParam.uDummy.uParam.lValue;
        break;
    }
    fn_vMSLightSetRLIParameter(hMSLight, lNbRLI, lIndex1, lIndex2, lPercent);
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stManageFrame(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
	enum tdeProcedureId_ eProcedureId = M_eProcedureIdInterpret(p_stTree-1);
    struct tdstGetSetParam_ stParam		;

	struct HIE_tdstSuperObject_ *hNewSuperObjPerso;
	fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId),p_SuperObjPerso,&hNewSuperObjPerso);

	switch(eProcedureId) {

	case eProc_ChangeCurrFrame :
		{
			short wFrame;

			M_EvalNextParameter(&stParam);
			wFrame = M_GetSetParam_wValue(&stParam);
			;

			PLA_fn_vSetCurrFrame(hNewSuperObjPerso, (short) ((wFrame == PLA_C_wRandomFrame) ? -1 : wFrame));
		}
		return(p_stTree);
		break;

	case eProc_ChangeRandomFrame :
		PLA_fn_vSetCurrFrame(hNewSuperObjPerso,PLA_C_wRandomFrame);
		return(p_stTree);
		break;

	default:
		break;
	}
	M_AIFatalError(E_uwAIFatalNotValidFunction);
	return(p_stTree);
}

struct tdstNodeInterpret_ *fn_p_stSPOSuperimpoed(struct HIE_tdstSuperObject_ *p_SuperObjPerso, struct tdstNodeInterpret_ *p_stTree)
{
	enum tdeProcedureId_ eProcedureId = M_eProcedureIdInterpret(p_stTree-1);
	struct tdstGetSetParam_ stParam;
	unsigned char DestinationViewport = 0xff;
	unsigned char ViewportIndex = 4;
	struct HIE_tdstSuperObject_ *hNewSuperObjPerso;

	fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId), p_SuperObjPerso, &hNewSuperObjPerso);

	switch (eProcedureId)
	{
	case eProc_ReleaseSuperimposed:
		HIE_fn_SO_vClearSuperimposedFlag(hNewSuperObjPerso);
		fn_vSectInfoSetCurrentSector(M_GetMSHandle(hNewSuperObjPerso, SectInfo), fn_h_SectInfoGetCurrentSector(M_GetMSHandle(MC_fn_hGetCharacterInMainCharacterNode(MC_fn_hGetFirstMainCharNode()), SectInfo)));
		fn_vInsertObjectInSectorList(fn_h_SectInfoGetCurrentSector(M_GetMSHandle(hNewSuperObjPerso, SectInfo)), hNewSuperObjPerso);
		return p_stTree;

	case eProc_MJ_SetSuperimposed:
		M_EvalNextParameter(&stParam);
		DestinationViewport = M_GetSetParam_ucValue(&stParam);
		if (DestinationViewport == 0)
		{
			DestinationViewport = 0xff;
			ViewportIndex = 4;
		}
		else
		{
			DestinationViewport--;
			if (DestinationViewport >= 4)
				DestinationViewport = 0;
			ViewportIndex = DestinationViewport;
		}
	case eProc_SetSuperimposed:
		{
			struct MAT_tdstTransformation_ *hPersoGlobalMatrix;
			int lX, lY, lZ;
			float xX, xY, xZ;
			struct MTH3D_tdstVector_ stVertex;
			struct tdstDynam_ *h_Dynam = M_GetMSHandle(hNewSuperObjPerso, Dynam);

			HIE_fn_SO_vSetSuperimposedFlag(hNewSuperObjPerso);
			p_SuperObjPerso->ucSuperImposedOnWhichViewport = DestinationViewport;
			hNewSuperObjPerso->ucSuperImposedOnWhichViewport = DestinationViewport;
			fn_vRemoveObjectInSectorList(hNewSuperObjPerso);
			hPersoGlobalMatrix = HIE_fn_hGetSuperObjectGlobalMatrix(hNewSuperObjPerso);
			M_EvalNextParameter(&stParam);
			lX = M_GetSetParam_lValue(&stParam);
			M_EvalNextParameter(&stParam);
			lY = M_GetSetParam_lValue(&stParam);
			M_EvalNextParameter(&stParam);
			lZ = M_GetSetParam_lValue(&stParam);
			xX = (float)lX / 1000.0f;
			xY = (float)lY / 1000.0f;
			xZ = (float)lZ / 1000.0f;
			GLI_vGet3DVertexFromScreenPos(&g_stEngineStructure.a_stFixViewportAttr[ViewportIndex], &stVertex, xX, xY, xZ);
			POS_fn_vSetTranslationVectorInlined(hPersoGlobalMatrix, &stVertex);
			if (h_Dynam)
			{
				struct DNM_stDynamics *p_stDynamics = fn_p_stDynamGetDynamics(h_Dynam);

				if (p_stDynamics)
					MEC_vInitTranslation(p_stDynamics, hNewSuperObjPerso, &stVertex);
			}
			HIE_fn_vComputeNewRelativeMatrix(hNewSuperObjPerso);
		}
		return p_stTree;

	case eProc_SetSuperimposed2:
		{
			struct MAT_tdstTransformation_ *hPersoGlobalMatrix;
			struct MTH3D_tdstVector_ stVertex;
			struct tdstDynam_ *h_Dynam = M_GetMSHandle(hNewSuperObjPerso, Dynam);

			HIE_fn_SO_vSetSuperimposedFlag(hNewSuperObjPerso);
			fn_vRemoveObjectInSectorList(hNewSuperObjPerso);
			hPersoGlobalMatrix = HIE_fn_hGetSuperObjectGlobalMatrix(hNewSuperObjPerso);
			M_EvalNextParameter(&stParam);
			stVertex.xX = M_GetSetParam_xValue(&stParam);
			M_EvalNextParameter(&stParam);
			stVertex.xY = M_GetSetParam_xValue(&stParam);
			M_EvalNextParameter(&stParam);
			stVertex.xZ = M_GetSetParam_xValue(&stParam);
			POS_fn_vSetTranslationVectorInlined(hPersoGlobalMatrix, &stVertex);
			if (h_Dynam)
			{
				struct DNM_stDynamics *p_stDynamics = fn_p_stDynamGetDynamics(h_Dynam);

				if (p_stDynamics)
					MEC_vInitTranslation(p_stDynamics, hNewSuperObjPerso, &stVertex);
			}
			HIE_fn_vComputeNewRelativeMatrix(hNewSuperObjPerso);
		}
		return p_stTree;

	case eProc_SwitchSuperimposedTab:
		M_EvalNextParameter(&stParam);
		HIE_fn_SO_SwitchSuperImposedTab(M_GetSetParam_lValue(&stParam));
		return p_stTree;

	case eProc_SetSuperimposedClipping:
		{
			int lTop, lLeft, lBottom, lRight;
			float fSize, fPos, fRate;

			M_EvalNextParameter(&stParam);
			lTop = M_GetSetParam_lValue(&stParam);
			M_EvalNextParameter(&stParam);
			lLeft = M_GetSetParam_lValue(&stParam);
			M_EvalNextParameter(&stParam);
			lBottom = M_GetSetParam_lValue(&stParam);
			M_EvalNextParameter(&stParam);
			lRight = M_GetSetParam_lValue(&stParam);
			fSize = (float)g_stEngineStructure.a_stFixViewportAttr[4].dwHeight;
			fPos = (float)g_stEngineStructure.a_stFixViewportAttr[4].dwTopInPix;
			fRate = (float)lTop / 1000.0f;
			lTop = (int)(fRate * fSize + fPos);
			fRate = (float)lBottom / 1000.0f;
			lBottom = (int)(fRate * fSize + fPos);
			fSize = (float)g_stEngineStructure.a_stFixViewportAttr[4].dwWidth;
			fPos = (float)g_stEngineStructure.a_stFixViewportAttr[4].dwLeftInPix;
			fRate = (float)lLeft / 1000.0f;
			lLeft = (int)(fRate * fSize + fPos);
			fRate = (float)lRight / 1000.0f;
			lRight = (int)(fRate * fSize + fPos);
			HIE_fn_SO_SetSuperImposedClipping(hNewSuperObjPerso, lTop, lLeft, lBottom, lRight);
		}
		return p_stTree;

	case eProc_ResetSuperimposedClipping:
		HIE_fn_SO_UnsetSuperImposedClipping(hNewSuperObjPerso);
		return p_stTree;
	}
	M_AIFatalError(E_uwAIFatalNotValidFunction);
	return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stSetRadiusWP(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct tdstGetSetParam_ stParam1;
    struct tdstGetSetParam_ stParam2;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam1);
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam2);
    WP_fnv_WayPoint_SetRadius(stParam1.uDummy.uParam.m_hWayPoint, stParam2.uDummy.uParam.xValue);
    return p_stTree;
}

struct tdstNodeInterpret_ *fn_p_stSetCoordWP(struct HIE_tdstSuperObject_ *p_SuperObjPerso, struct tdstNodeInterpret_ *p_stTree)
{
	struct tdstGetSetParam_ stParam1, stParam2;
	struct WP_tdstWayPoint_* hWP;
	struct MTH3D_tdstVector_ stVertex;

	M_EvalNextTwoParameter();
	hWP = M_GetSetParam_WayPointValue(&stParam1);
	MTH3D_M_vCopyVector(&stVertex, &M_GetSetParam_stVertexValue(&stParam2));

	if (WP_fnb_WayPoint_IsDynamic(hWP))
	{
		switch (M_eProcedureIdInterpret(p_stTree-1))
		{
		case eProc_SetPositionRelWP:
			WP_fnv_WayPoint_SetVertex(hWP, &stVertex);
			break;
		case eProc_SetPositionAbsWP:
			{
				struct MAT_tdstTransformation_ *hMatrix = hWP->m_hSuperObject->hGlobalMatrix;

				MAT_fn_vInvert(hMatrix, hMatrix);
				MAT_fn_vApplyOnVertex(&stVertex, hMatrix, &stVertex);
				MTH3D_M_vCopyVector(&hWP->m_stVertex, &stVertex);
			}
			break;
		}
	}
	else
		WP_fnv_WayPoint_SetVertex(hWP, &stVertex);
	return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stACTSetRangeValue(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct tdstGetSetParam_ stParam;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    fn_vSetDistanceActMin(stParam.uDummy.uParam.xValue);
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    fn_vSetDistanceActMax(stParam.uDummy.uParam.xValue);
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stWPSetRangeValue(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct tdstGetSetParam_ stParam;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    fn_vSetDistanceWaypointMin(stParam.uDummy.uParam.xValue);
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    fn_vSetDistanceWaypointMax(stParam.uDummy.uParam.xValue);
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stMiscProcOnTypeOfWP(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct tdstGetSetParam_ stParam;
    int lTypeOfWP;
    struct WP_tdstGraph_* hGraph;
    struct WP_tdstWayPoint_* hWayPoint;
    struct WP_tdstGraphNode_* param0;
    struct WP_tdstGraphNode_* hTheNode;
    int lValue;

    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    hGraph = stParam.uDummy.uParam.hGraph;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    hWayPoint = stParam.uDummy.uParam.m_hWayPoint;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    lTypeOfWP = stParam.uDummy.uParam.lValue;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    lValue = stParam.uDummy.uParam.ucValue;

    hTheNode = NULL;
    for (param0 = hGraph->m_hListOfNode.hFirstElementDyn; param0 != NULL; param0 = param0->hNextBrotherDyn)
    {
        if (param0->m_hWayPoint == hWayPoint)
        {
            hTheNode = param0;
            break;
        }
    }
    if (lValue == 2)
    {
        for (param0 = hGraph->m_hListOfNode.hFirstElementDyn; param0 != NULL; param0 = param0->hNextBrotherDyn)
            param0->m_lTypeOfWP &= ~lTypeOfWP;
    }
    if (lValue == 3)
    {
        for (param0 = hGraph->m_hListOfNode.hFirstElementDyn; param0 != NULL; param0 = param0->hNextBrotherDyn)
            param0->m_lTypeOfWP = 0;
    }
    if (hTheNode == NULL)
        return p_stTree;
    switch (lValue)
    {
        case 0:
        case 2:
            hTheNode->m_lTypeOfWP |= lTypeOfWP;
            break;
        case 1:
        case 3:
            hTheNode->m_lTypeOfWP = lTypeOfWP;
            break;
        case 4:
            hTheNode->m_lTypeOfWP &= ~lTypeOfWP;
            break;
        case 5:
            hTheNode->m_lTypeOfWP = 0;
            break;
    }
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stTractionFactorProcedure(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct tdstGetSetParam_ stParam;
    unsigned char ucTractionFactor;
    struct HIE_tdstSuperObject_* hNewSuperObjPerso;
    struct tdstEngineObject_* hCharacter;
    enum tdeProcedureId_ eProcedureId = p_stTree[-1].uDummy.uId.eProcedureId;
    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId), p_SuperObjPerso, &hNewSuperObjPerso);

    if (!hNewSuperObjPerso->ulTypeOfLinkedObject && !hNewSuperObjPerso->ulTypeOfLinkedObject && !hNewSuperObjPerso->ulTypeOfLinkedObject)
    {
    }
    hCharacter = hNewSuperObjPerso->ulTypeOfLinkedObject != 2 ? 0 : hNewSuperObjPerso->hLinkedObject.p_stCharacter;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    ucTractionFactor = (unsigned char)stParam.uDummy.uParam.ulValue;
    switch (eProcedureId) {
    case eProc_SetTractionFactor:
        hCharacter->h_StandardGame->ucTractionFactor = ucTractionFactor;
        return p_stTree;
    }
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stTurnToPosition(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    enum tdeProcedureId_  eProcId = M_eProcedureIdInterpret(p_stTree-1);
    struct tdstGetSetParam_    stParam;
    struct MTH3D_tdstVector_      stPosition, stLocalPosition, stPersoDirection, stCrossProd;
    MTH_tdxReal           xMaxAngle, xAngle;
    struct MAT_tdstTransformation_ mGlobalToPerso;
    struct HIE_tdstSuperObject_  *hNewSuperObjPerso;

    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcId), p_SuperObjPerso, &hNewSuperObjPerso);

    M_EvalNextParameter(&stParam);
    stPosition = M_GetSetParam_stVectorValue(&stParam);

    M_EvalNextParameter(&stParam);
    xMaxAngle = M_ReturnParam_xValue(&stParam);
    xMaxAngle = MTH_M_xDegToRad(MTH_M_xAbs(xMaxAngle));

    POS_fn_vInvertMatrix(&mGlobalToPerso, HIE_fn_hGetSuperObjectGlobalMatrix(hNewSuperObjPerso));

    POS_fn_vMulMatrixVertex(&stLocalPosition, &mGlobalToPerso, &stPosition);

    if (MTH3D_M_bIsNullVector(&stLocalPosition))
        return p_stTree;
    MTH3D_M_vSetVectorElements(&stPersoDirection, MTH_C_ZERO, MTH_C_MinusONE, MTH_C_ZERO);
    MTH3D_M_vSetZofVector(&stLocalPosition, MTH_C_ZERO);

    xAngle = MTH3D_M_xDotProductVector(&stPersoDirection, &stLocalPosition);
    xAngle = MTH_M_xDiv(xAngle, MTH3D_M_xNormVector(&stLocalPosition));
    xAngle = MTH_M_xACos(xAngle);

    if (eProcId == eProc_TurnToPositionSpeed)
        xMaxAngle = MTH_M_xMul(xMaxAngle, MTH_M_xMul(MTH_M_xLongToReal(g_stEngineStructure.stEngineTimer.ulUsefulDeltaTime), MTH_M_xConstFloatToReal(0.001f)));

    xAngle = MTH_M_xMin(xAngle, xMaxAngle);

    MTH3D_M_vCrossProductVectorWithoutBuffer(&stCrossProd, &stPersoDirection, &stLocalPosition);
    if (MTH_M_bLess(MTH3D_M_xGetZofVector(&stCrossProd), MTH_C_ZERO))
        xAngle = MTH_M_xNeg(xAngle);

    if (!fn_ucInternalTurn(hNewSuperObjPerso, xAngle))
        fn_vSetProcedureActionReturn(1);

    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stFreezeAnim(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct HIE_tdstSuperObject_* hNewSuperObjPerso;
    enum tdeProcedureId_ eProcId;
    eProcId = (p_stTree - 1)->uDummy.uId.eProcedureId;
    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcId), p_SuperObjPerso, &hNewSuperObjPerso);
    switch (eProcId) {
    case eProc_FreezeAnim:
        ANI_fn_vFreeze(hNewSuperObjPerso);
        return p_stTree;
    case eProc_UnFreezeAnim:
        ANI_fn_vUnFreeze(hNewSuperObjPerso);
        return p_stTree;
    default:
        fn_vOnAIErm_M_UpdateLastError(39, 0);
        return p_stTree;
    }
}

struct tdstNodeInterpret_* fn_p_stFixePositionFade(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    int lX;
    int lY;
    float xX;
    float xY;
    struct MTH3D_tdstVector_ stVertex;
    struct MTH3D_tdstVector_ stScale;
    struct HIE_tdstSuperObject_* hSpo;
    struct tdstGetSetParam_ stParam;
    struct MAT_tdstTransformation_* hMatrix;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    hSpo = stParam.uDummy.uParam.hSuperObject;

    HIE_fn_SO_vSetSuperimposedFlag(stParam.uDummy.uParam.hSuperObject);
    fn_vRemoveObjectInSectorList(hSpo);
    hMatrix = hSpo->hLocalMatrix;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    lX = stParam.uDummy.uParam.lValue;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    lY = stParam.uDummy.uParam.lValue;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    xX = (float)lX / 100.0f;
    xY = (float)lY / 100.0f;
    GLI_vGet3DVertexFromScreenPos(&g_stEngineStructure.a_stFixViewportAttr[0], &stVertex, xX, xY, (float)stParam.uDummy.uParam.lValue / 1000.0f);
    if (hMatrix->eType == MAT_eTransform_Identity)
        hMatrix->eType = MAT_eTransform_Translation;

    MTH3D_M_vCopyVector(&hMatrix->stTransformMatrix.stCol_3, &stVertex);
    hMatrix->stTransformMatrix.stCol_3.xW = 1.0f;
    xX = (float)g_stEngineStructure.a_stFixViewportAttr[0].dwWidth / 640.0f;
    stScale.xX = xX;
    stScale.xY = 1.0f;
    stScale.xZ = xX;
    MAT_fn_vScale(hMatrix, &stScale);
    return p_stTree;
}

int fni_CompareIntegerLess(void* _pv_Elem1, void* _pv_Elem2)
{
    return *(int*)_pv_Elem2 < *(int*)_pv_Elem1 ? -1 : (*(int*)_pv_Elem2 == *(int*)_pv_Elem1 ? 0 : 1);
}

int fni_CompareIntegerGreater(void* _pv_Elem1, void* _pv_Elem2)
{
    return *(int*)_pv_Elem2 > *(int*)_pv_Elem1 ? -1 : (*(int*)_pv_Elem2 == *(int*)_pv_Elem1 ? 0 : 1);
}

int fni_CompareFloatGreater(void* _pv_Elem1, void* _pv_Elem2)
{
    return *(float*)_pv_Elem2 > *(float*)_pv_Elem1 ? -1 : (*(float*)_pv_Elem2 == *(float*)_pv_Elem1 ? 0 : 1);
}

int fni_CompareFloatLess(void* _pv_Elem1, void* _pv_Elem2)
{
    return *(float*)_pv_Elem2 < *(float*)_pv_Elem1 ? -1 : (*(float*)_pv_Elem2 == *(float*)_pv_Elem1 ? 0 : 1);
}

struct tdstNodeInterpret_* fn_p_stSortArray(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct tdstGetSetParam_ stParam;
    struct tdstArray_* p_stArray;
    int lNbElements;
    int lType;
    struct tdstDsgMem_* p_stDsgMem;
    int (*p_fnCompare)(void*, void*);
    p_stDsgMem = p_SuperObjPerso->hLinkedObject.p_stCharacter->h_Brain->p_stMind->p_stDsgMem;
    p_stArray = (struct tdstArray_*)((char*)p_stDsgMem->p_cDsgMemBuffer + (*p_stDsgMem->p_p_stDsgVar)->p_stDsgVarInfo[p_stTree->uDummy.uParam.ucValue].ulOffsetInDsgMem);
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree + 1, &stParam);
    lNbElements = stParam.uDummy.uParam.lValue;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    lType = stParam.uDummy.uParam.lValue;
    if (lNbElements > p_stArray->ucMaxSize)
        lNbElements = p_stArray->ucMaxSize;
    switch (p_stArray->eType) {
    case 5:
        if (lType)
            p_fnCompare = fni_CompareIntegerGreater;
        else
            p_fnCompare = fni_CompareIntegerLess;
        break;
    case 7:
        if (lType)
            p_fnCompare = fni_CompareFloatGreater;
        else
            p_fnCompare = fni_CompareFloatLess;
        break;
    default:
        return p_stTree;
    }
    qsort(p_stArray->d_ArrayElement, lNbElements, sizeof(union tduGetSetParamForNode_), p_fnCompare);
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stActiveJoystickAnal(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    enum tdeProcedureId_ eProcId;
    eProcId = (p_stTree - 1)->uDummy.uId.eProcedureId;
    switch (eProcId) {
    case eProc_ActiveJoystickAnal:
        IPT_fn_vDesactiveJoystickAndPadControl();
        IPT_fn_vActiveJoystickControl();
        break;
    case eProc_UnActiveJoystickAnal:
        IPT_fn_vDesactiveJoystickAndPadControl();
        return p_stTree;
    default:
        fn_vOnAIErm_M_UpdateLastError(39, 0);
        break;
    }
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stSetZDxSize(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct tdstGetSetParam_ stParam;
    int lZoneNumber;
    float xRadius;
    struct COL_tdstCollideObject_* hGeoObj;
    enum tdeProcedureId_ eProcedureId;
    struct HIE_tdstSuperObject_* hNewSuperObjPerso;
    eProcedureId = M_eProcedureIdInterpret(p_stTree - 1);
    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId), p_SuperObjPerso, &hNewSuperObjPerso);
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    lZoneNumber = M_GetSetParam_lValue(&stParam);
    switch (eProcedureId) {
    case eProc_SetZDMSizeSphere:
        hGeoObj = fn_hGetGeometricZdxOfTypeAtIndex(1, (unsigned short)(lZoneNumber - 1), hNewSuperObjPerso);
        break;
    case eProc_SetZDDSizeCone:
        hGeoObj = fn_hGetGeometricZdxOfTypeAtIndex(0, (unsigned short)(lZoneNumber - 1), hNewSuperObjPerso);
        break;
    default:
        M_AIFatalError(E_uwAIFatalNotValidProcedure);
        return p_stTree;
    }
    if (hGeoObj) {
        switch (eProcedureId) {
        case eProc_SetZDMSizeSphere:
            if (*hGeoObj->d_xListOfElementsTypes == 7) {
                p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
                xRadius = M_GetSetParam_xValue(&stParam);
                COL_vSetRadiusOfIndexedSphere(hGeoObj, 0, 0, xRadius);
            }
            return p_stTree;
        case eProc_SetZDDSizeCone:
            M_AIFatalError(E_uwAIFatalNotValidFunction);
            return p_stTree;
        default:
            break;
        }
    }
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stPlayAutoDemo(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct tdstGetSetParam_ stParam;
    char* p_cMapName;
    char* p_cDemoName;
    char* p_cNextMapName;
    p_cDemoName = p_cMapName = 0;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    DEMO_fn_vSetTestInputDuringDemo((unsigned char)stParam.uDummy.uParam.ulValue);
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    p_cNextMapName = fn_szGetStringFromTextOrStringParam(&stParam);
    if (*p_cNextMapName == '*') {
        DEMO_fn_vSetMapToLoadWhenDemoFinished(fn_p_szGetLevelName());
    } else {
        DEMO_fn_vSetMapToLoadWhenDemoFinished(p_cNextMapName);
    }
    GAM_fn_vGetRandomMapAndDemoName(&p_cMapName, &p_cDemoName);
    if (!p_cMapName)
        return p_stTree;
    GAM_fn_vAskToChangeLevel(p_cMapName, 1);
    DEMO_fn_vAskToLoadDemo(p_cDemoName);
    DEMO_fn_vPrepareForRead(2);
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stPlayDemo(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct tdstGetSetParam_ stParam;
    char szMapName[40];
    char* szDemoFileName;
    int bTestInput;
    char szNextMapName[40];
    char szDemoCompleteFileName[40];
    char* p_cDelimiter;
    char* p_cNextMapName;
    int lSubMapNumber;
    char* p_cMapName;
    int lCurrentSubMapNumber;
    char szName[40];

    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    p_cMapName = fn_szGetStringFromTextOrStringParam(&stParam);
    lCurrentSubMapNumber = fn_lGetSubMapNumber();
    if (*p_cMapName == '*')
    {
        strcpy(szMapName, fn_p_szGetLevelName());
        p_cDelimiter = Strchr(p_cMapName, '$');
        if ((p_cDelimiter == NULL) || (p_cDelimiter[1] == '*'))
            lSubMapNumber = lCurrentSubMapNumber;
        else
            lSubMapNumber = (int)atol(p_cDelimiter + 1);
    }
    else
    {
        strcpy(szMapName, p_cMapName);
        p_cDelimiter = Strchr(szMapName, '$');
        if (p_cDelimiter == NULL)
            lSubMapNumber = 0;
        else
        {
            *p_cDelimiter = 0;
            if (p_cDelimiter[1] == '*')
                lSubMapNumber = lCurrentSubMapNumber;
            else
                lSubMapNumber = (int)atol(p_cDelimiter + 1);
        }
    }
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    szDemoFileName = fn_szGetStringFromTextOrStringParam(&stParam);
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    bTestInput = stParam.uDummy.uParam.ucValue;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    p_cNextMapName = fn_szGetStringFromTextOrStringParam(&stParam);
    if (*p_cNextMapName == '*')
    {
        p_cDelimiter = Strchr(p_cNextMapName, '$');
        if ((p_cDelimiter == NULL) || (p_cDelimiter[1] == '*'))
        {
            if (lCurrentSubMapNumber != 0)
                sprintf(szNextMapName, "%s$%02d", fn_p_szGetLevelName(), lCurrentSubMapNumber);
            else
                strcpy(szNextMapName, fn_p_szGetLevelName());
        }
        else
            sprintf(szNextMapName, "%s%s", fn_p_szGetLevelName(), p_cDelimiter);
    }
    else
    {
        strcpy(szNextMapName, p_cNextMapName);
        p_cDelimiter = Strchr(szNextMapName, '$');
        if ((p_cDelimiter != NULL) && (p_cDelimiter[1] == '*'))
        {
            if (lCurrentSubMapNumber != 0)
                sprintf(p_cDelimiter + 1, "%02d", lCurrentSubMapNumber);
            else
                *p_cDelimiter = 0;
        }
    }
    if ((strcasecmp(szMapName, fn_p_szGetLevelName()) != 0) || (lSubMapNumber != lCurrentSubMapNumber))
    {
        if (lSubMapNumber != 0)
            sprintf(szName, "%s$%02d", szMapName, lSubMapNumber);
        else
            strcpy(szName, szMapName);
        GAM_fn_vAskToChangeLevel(szName, 1);
    }
    if (lSubMapNumber == 0)
        sprintf(szDemoCompleteFileName, "Demos\\%s\\%s", szMapName, szDemoFileName);
    else
        sprintf(szDemoCompleteFileName, "Demos\\%s\\%02d\\%s", szMapName, lSubMapNumber, szDemoFileName);
    DEMO_fn_vAllocateMemory();
    DEMO_fn_vLoadFromFile(szDemoCompleteFileName);
    DEMO_fn_vSetTestInputDuringDemo(bTestInput);
    DEMO_fn_vSetMapToLoadWhenDemoFinished(szNextMapName);
    DEMO_fn_vPrepareForRead(2);
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stSetTooFarLimit(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct HIE_tdstSuperObject_* hNewSuperObjPerso;
    int lValue;
    struct tdstGetSetParam_ stParam;
    struct tdstEngineObject_* hCharacter;
    enum tdeProcedureId_ eProcedureId = (p_stTree - 1)->uDummy.uId.eProcedureId;
    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId), p_SuperObjPerso, &hNewSuperObjPerso);
    hCharacter = hNewSuperObjPerso->ulTypeOfLinkedObject != 2 ? 0 : hNewSuperObjPerso->hLinkedObject.p_stCharacter;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    lValue = stParam.uDummy.uParam.lValue;
    if (hCharacter && hCharacter->h_StandardGame)
        hCharacter->h_StandardGame->ucTooFarLimit = (unsigned char)lValue;
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stSetTransparencyZone(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct HIE_tdstSuperObject_* hNewSuperObjPerso;
    int lValueMax;
    int lValueMin;
    struct tdstGetSetParam_ stParam;
    struct tdstEngineObject_* hCharacter;
    enum tdeProcedureId_ eProcedureId = (p_stTree - 1)->uDummy.uId.eProcedureId;
    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId), p_SuperObjPerso, &hNewSuperObjPerso);
    hCharacter = hNewSuperObjPerso->ulTypeOfLinkedObject != 2 ? 0 : hNewSuperObjPerso->hLinkedObject.p_stCharacter;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    lValueMin = stParam.uDummy.uParam.lValue;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    lValueMax = stParam.uDummy.uParam.lValue;
    if (hCharacter && hCharacter->h_StandardGame) {
        hCharacter->h_StandardGame->ucTransparencyZoneMin = (unsigned char)lValueMin;
        hCharacter->h_StandardGame->ucTransparencyZoneMax = (unsigned char)lValueMax;
    }
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stBaseFrequenceForMenu(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct tdstGetSetParam_ stParam;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    GLI_vSetSinEffetBase(stParam.uDummy.uParam.xValue);
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stSaveSinusEffectContext(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    enum tdeProcedureId_ eProcedureId;
    eProcedureId = (p_stTree - 1)->uDummy.uId.eProcedureId;
    if (eProcedureId == eProc_SaveSinusContext) {
        GLI_vSaveSinusContext();
    } else {
        GLI_vRestoreSinusContext();
    }
    return p_stTree;
}

struct tdstNodeInterpret_* fn_v_TranslateObjectsLinkedToSpos(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stParam, struct MTH3D_tdstVector_* _p_stTranslation, struct HIE_tdstSuperObject_* _hSpo, unsigned char _ucNbArrays)
{
    int TreatedObjects[1020];
    int NbOfTreatedObjects;
    struct tdstArray_* p_stArray;
    unsigned char ucVarId;
    unsigned int ulMyVarSize;
    unsigned int ul;
    unsigned char uc;
    enum tdeDsgVarTypeId_ eDsgVarTypeId;
    struct HIE_tdstSuperObject_* hLinkedSpo;
    struct WP_tdstGraph_* hGraph;
    int ulNumberOfWP;
    int nb;
    int TypeOfWP;
    struct WP_tdstWayPoint_* hWP;
    struct HIE_tdstSuperObject_* hPerso;

    NbOfTreatedObjects = 0;
    TreatedObjects[NbOfTreatedObjects] = (int)_hSpo;
    NbOfTreatedObjects++;
    for (uc = 0; uc < _ucNbArrays; uc++)
    {
        ucVarId = M_ucVarIdInterpret(p_stTree);
        p_stTree++;
        p_stArray = (struct tdstArray_*)M_GetDsgVarAddr(AI_M_stGetMindOfSuperObj(p_SuperObjPerso), ucVarId);
        ulMyVarSize = M_ARRAY_SIZE(p_stArray);
        eDsgVarTypeId = M_ARRAY_TYPE(p_stArray);
        for (ul = 0; ul < ulMyVarSize; ul++)
        {
            if (fn_ucGetDsgVar(ucVarId, (unsigned char)ul, AI_M_stGetMindOfSuperObj(p_SuperObjPerso), p_stParam) == 1)
            {
                switch (eDsgVarTypeId)
                {
                case eDsgVarType_SuperObject:
                    hLinkedSpo = M_GetSetParam_SuperObjectValue(p_stParam);
                    if ((hLinkedSpo != NULL) && !fn_b_ObjectAlreadyTreatedWithSPO(NbOfTreatedObjects, TreatedObjects, hLinkedSpo))
                    {
                        TreatedObjects[NbOfTreatedObjects] = (int)hLinkedSpo;
                        NbOfTreatedObjects++;
                        fn_v_TranslateOneSpoImmediateTeleportation(hLinkedSpo, _p_stTranslation);
                    }
                    break;
                case eDsgVarType_WayPoint:
                    hWP = M_GetSetParam_WayPointValue(p_stParam);
                    if ((hWP != NULL) && !fn_b_ObjectAlreadyTreatedWithSPO(NbOfTreatedObjects, TreatedObjects, hWP))
                    {
                        TreatedObjects[NbOfTreatedObjects] = (int)hWP;
                        NbOfTreatedObjects++;
                        fn_v_TranslateOneWaypointImmediateTeleportation(hWP, _p_stTranslation);
                    }
                    break;
                case eDsgVarType_Graph:
                    hGraph = M_GetSetParam_GraphValue(p_stParam);
                    if ((hGraph != NULL) && !fn_b_ObjectAlreadyTreatedWithSPO(NbOfTreatedObjects, TreatedObjects, hGraph))
                    {
                        TreatedObjects[NbOfTreatedObjects] = (int)hGraph;
                        NbOfTreatedObjects++;
                        ulNumberOfWP = WPG_fn_lNumberOfWaypointOfGraph(hGraph);
                        for (nb = 0; nb < ulNumberOfWP; nb++)
                        {
                            hWP = WPG_fn_hGetWaypointOfGraph(hGraph, nb, &TypeOfWP);
                            if (hWP != NULL)
                                fn_v_TranslateOneWaypointImmediateTeleportation(hWP, _p_stTranslation);
                        }
                    }
                    break;
                case eDsgVarType_Perso:
                    hPerso = fn_h_StandardGameGetSuperObject((M_GetSetParam_p_stEngineObjValue(p_stParam))->h_StandardGame);
                    if ((hPerso != NULL) && !fn_b_ObjectAlreadyTreatedWithSPO(NbOfTreatedObjects, TreatedObjects, hPerso))
                    {
                        TreatedObjects[NbOfTreatedObjects] = (int)hPerso;
                        NbOfTreatedObjects++;
                        fn_v_TranslateOneCharacterImmediateTeleportation(hPerso, _p_stTranslation);
                    }
                    break;
                }
            }
        }
    }
    return p_stTree;
}

struct tdstNodeInterpret_* fn_v_RotateObjectsLinkedToSpos(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stParam, struct MAT_tdstTransformation_* p_stLocalSPORotation, struct HIE_tdstSuperObject_* _hSpo, unsigned char _ucNbArrays)
{
    int TreatedObjects[1020];
    int NbOfTreatedObjects;
    struct tdstArray_* p_stArray;
    unsigned char ucVarId;
    unsigned int ulMyVarSize;
    unsigned int ul;
    unsigned char uc;
    enum tdeDsgVarTypeId_ eDsgVarTypeId;
    struct MAT_tdstTransformation_ Transformation;
    struct HIE_tdstSuperObject_* hLinkedSpo;
    struct WP_tdstGraph_* hGraph;
    int ulNumberOfWP;
    int nb;
    int TypeOfWP;
    struct WP_tdstWayPoint_* hWP;
    struct HIE_tdstSuperObject_* hPerso;

    {
        struct MAT_tdstTransformation_* hGlobal = HIE_fn_hGetSuperObjectGlobalMatrix(_hSpo);
        MAT_fn_vNormalize(hGlobal);
        MAT_fn_vInvert(&Transformation, hGlobal);
        MAT_fn_vCompose(&Transformation, p_stLocalSPORotation, &Transformation);
        MAT_fn_vCompose(&Transformation, hGlobal, &Transformation);
        MAT_fn_vNormalize(&Transformation);
    }
    NbOfTreatedObjects = 0;
    TreatedObjects[NbOfTreatedObjects] = (int)_hSpo;
    NbOfTreatedObjects++;
    for (uc = 0; uc < _ucNbArrays; uc++)
    {
        ucVarId = M_ucVarIdInterpret(p_stTree);
        p_stTree++;
        p_stArray = (struct tdstArray_*)M_GetDsgVarAddr(AI_M_stGetMindOfSuperObj(p_SuperObjPerso), ucVarId);
        ulMyVarSize = M_ARRAY_SIZE(p_stArray);
        eDsgVarTypeId = M_ARRAY_TYPE(p_stArray);
        for (ul = 0; ul < ulMyVarSize; ul++)
        {
            if (fn_ucGetDsgVar(ucVarId, (unsigned char)ul, AI_M_stGetMindOfSuperObj(p_SuperObjPerso), p_stParam) == 1)
            {
                switch (eDsgVarTypeId)
                {
                case eDsgVarType_SuperObject:
                    hLinkedSpo = M_GetSetParam_SuperObjectValue(p_stParam);
                    if ((hLinkedSpo != NULL) && !fn_b_ObjectAlreadyTreatedWithSPO(NbOfTreatedObjects, TreatedObjects, hLinkedSpo))
                    {
                        TreatedObjects[NbOfTreatedObjects] = (int)hLinkedSpo;
                        NbOfTreatedObjects++;
                        fn_v_RotateOneSpoLinkedToOneSPO(hLinkedSpo, &Transformation);
                    }
                    break;
                case eDsgVarType_WayPoint:
                    hWP = M_GetSetParam_WayPointValue(p_stParam);
                    if ((hWP != NULL) && !fn_b_ObjectAlreadyTreatedWithSPO(NbOfTreatedObjects, TreatedObjects, hWP))
                    {
                        TreatedObjects[NbOfTreatedObjects] = (int)hWP;
                        NbOfTreatedObjects++;
                        fn_v_RotateOneWayPointLinkedToOneSPO(hWP, &Transformation);
                    }
                    break;
                case eDsgVarType_Graph:
                    hGraph = M_GetSetParam_GraphValue(p_stParam);
                    if ((hGraph != NULL) && !fn_b_ObjectAlreadyTreatedWithSPO(NbOfTreatedObjects, TreatedObjects, hGraph))
                    {
                        TreatedObjects[NbOfTreatedObjects] = (int)hGraph;
                        NbOfTreatedObjects++;
                        ulNumberOfWP = WPG_fn_lNumberOfWaypointOfGraph(hGraph);
                        for (nb = 0; nb < ulNumberOfWP; nb++)
                        {
                            hWP = WPG_fn_hGetWaypointOfGraph(hGraph, nb, &TypeOfWP);
                            if (hWP != NULL)
                                fn_v_RotateOneWayPointLinkedToOneSPO(hWP, &Transformation);
                        }
                    }
                    break;
                case eDsgVarType_Perso:
                    hPerso = fn_h_StandardGameGetSuperObject((M_GetSetParam_p_stEngineObjValue(p_stParam))->h_StandardGame);
                    if ((hPerso != NULL) && !fn_b_ObjectAlreadyTreatedWithSPO(NbOfTreatedObjects, TreatedObjects, hPerso))
                    {
                        TreatedObjects[NbOfTreatedObjects] = (int)hPerso;
                        NbOfTreatedObjects++;
                        fn_v_RotateOneCharacterLinkedToOneSPO(hPerso, &Transformation);
                    }
                    break;
                }
            }
        }
    }
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stSetSPOCoordinates(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
	struct tdstGetSetParam_ stParam;
	struct HIE_tdstSuperObject_ *hSpo;
	struct MTH3D_tdstVector_ *p_stCoordinates;
	struct MTH3D_tdstVector_ stBefore, stMove;
	unsigned char ucNbArrays;
	enum tdeProcedureId_ eProcedureId = M_eProcedureIdInterpret(p_stTree-1);

	M_EvalNextParameter(&stParam);
	hSpo = M_GetSetParam_SuperObjectValue(&stParam);
	M_EvalNextParameter(&stParam);
	p_stCoordinates = &M_GetSetParam_stVertexValue(&stParam);
	{
		struct MTH3D_tdstVector_ *p_stVector = (struct MTH3D_tdstVector_ *)&hSpo->hGlobalMatrix->stTransformMatrix.stCol_3;
		MTH3D_M_vCopyVector(&stBefore, p_stVector);
	}
	MTH3D_M_vSubVectorASM(&stMove, p_stCoordinates, &stBefore);
	POS_fn_vSetTranslationVectorInlined(hSpo->hGlobalMatrix, &M_GetSetParam_stVertexValue(&stParam));
	hSpo->lLastComputeFrame = HIE_gs_lCurrentFrame;
	HIE_fn_vComputeNewRelativeMatrix(hSpo);
	GAM_fn_vAddMovedOneToTable(hSpo, &stMove);

	switch (eProcedureId)
	{
	case eProc_SetSPOCoordinates:
	case eProc_SetSPOCoordsNoInt:
		return p_stTree;
	case eProc_SetSPOCoordinatesAndMoveType1:
	case eProc_SetSPOCoordsAndMoveType1NoInt:
		ucNbArrays = 1;
		break;
	case eProc_SetSPOCoordinatesAndMoveType2:
	case eProc_SetSPOCoordsAndMoveType2NoInt:
		ucNbArrays = 2;
		break;
	case eProc_SetSPOCoordinatesAndMoveType3:
	case eProc_SetSPOCoordsAndMoveType3NoInt:
		ucNbArrays = 3;
		break;
	case eProc_SetSPOCoordinatesAndMoveType4:
	case eProc_SetSPOCoordsAndMoveType4NoInt:
		ucNbArrays = 4;
		break;
	default:
		M_AIFatalError(E_uwAIFatalNotValidFunction);
		return p_stTree;
	}
	p_stTree = fn_v_TranslateObjectsLinkedToSpos(p_SuperObjPerso, p_stTree, &stParam, &stMove, hSpo, ucNbArrays);
	g_bNoInterpolationForThisSPOMove = FALSE;
	return p_stTree;
}

void fn_vComputeRotationMatrix(int iProcId, float xRelativeAngle, struct MTH3D_tdstVector_* pstAxis, struct MAT_tdstTransformation_* hRotationMatrix)
{
    float xCos;
    float xSin;
    struct MTH3D_tdstVector_ stV1;
    struct MTH3D_tdstVector_ stV2;
    struct MTH3D_tdstVector_ stV3;
    float a;
    float b;
    float c;
    struct MTH3D_tdstVector_ stAxis2;
    struct MTH3D_tdstVector_ stAxis3;
    struct MAT_tdstTransformation_ stLocalToAxisMatrix;
    struct MAT_tdstTransformation_ stAxisToLocalMatrix;
    struct MAT_tdstTransformation_ stAxisRotationMatrix;

    xCos = MTH_M_xCos(xRelativeAngle);
    xSin = MTH_M_xSin(xRelativeAngle);
    switch (iProcId)
    {
    case eProc_RotateSPOAroundX:
    case eProc_RotateSPOAroundXType1:
    case eProc_RotateSPOAroundXType2:
    case eProc_RotateSPOAroundXType3:
    case eProc_RotateSPOAroundXType4:
        MTH3D_M_vSetVectorElements(&stV1, MTH_C_ONE, MTH_C_ZERO, MTH_C_ZERO);
        MTH3D_M_vSetVectorElements(&stV2, MTH_C_ZERO, xCos, xSin);
        MTH3D_M_vSetVectorElements(&stV3, MTH_C_ZERO, MTH_M_xNeg(xSin), xCos);
        MAT_fn_vSetIdentity(hRotationMatrix);
        MAT_fn_vSetRotationVectors(hRotationMatrix, &stV1, &stV2, &stV3);
        break;
    case eProc_RotateSPOAroundY:
    case eProc_RotateSPOAroundYType1:
    case eProc_RotateSPOAroundYType2:
    case eProc_RotateSPOAroundYType3:
    case eProc_RotateSPOAroundYType4:
        MTH3D_M_vSetVectorElements(&stV1, xCos, MTH_C_ZERO, MTH_M_xNeg(xSin));
        MTH3D_M_vSetVectorElements(&stV2, MTH_C_ZERO, MTH_C_ONE, MTH_C_ZERO);
        MTH3D_M_vSetVectorElements(&stV3, xSin, MTH_C_ZERO, xCos);
        MAT_fn_vSetIdentity(hRotationMatrix);
        MAT_fn_vSetRotationVectors(hRotationMatrix, &stV1, &stV2, &stV3);
        break;
    case eProc_RotateSPOAroundZ:
    case eProc_RotateSPOAroundZType1:
    case eProc_RotateSPOAroundZType2:
    case eProc_RotateSPOAroundZType3:
    case eProc_RotateSPOAroundZType4:
        MTH3D_M_vSetVectorElements(&stV1, xCos, xSin, MTH_C_ZERO);
        MTH3D_M_vSetVectorElements(&stV2, MTH_M_xNeg(xSin), xCos, MTH_C_ZERO);
        MTH3D_M_vSetVectorElements(&stV3, MTH_C_ZERO, MTH_C_ZERO, MTH_C_ONE);
        MAT_fn_vSetIdentity(hRotationMatrix);
        MAT_fn_vSetRotationVectors(hRotationMatrix, &stV1, &stV2, &stV3);
        break;
    case eProc_RotateSPOAroundAxis:
    case eProc_RotateSPOAroundAxisType1:
    case eProc_RotateSPOAroundAxisType2:
    case eProc_RotateSPOAroundAxisType3:
    case eProc_RotateSPOAroundAxisType4:
        a = pstAxis->xX;
        b = pstAxis->xY;
        c = pstAxis->xZ;
        if (MTH_M_bIsNullWithEpsilon(a, 0.001f) && MTH_M_bIsNullWithEpsilon(b, 0.001f))
        {
            if (c > MTH_C_ZERO)
            {
                MTH3D_M_vSetVectorElements(&stV1, xCos, xSin, MTH_C_ZERO);
                MTH3D_M_vSetVectorElements(&stV2, MTH_M_xNeg(xSin), xCos, MTH_C_ZERO);
                MTH3D_M_vSetVectorElements(&stV3, MTH_C_ZERO, MTH_C_ZERO, MTH_C_ONE);
            }
            else
            {
                MTH3D_M_vSetVectorElements(&stV1, xCos, MTH_M_xNeg(xSin), MTH_C_ZERO);
                MTH3D_M_vSetVectorElements(&stV2, xSin, xCos, MTH_C_ZERO);
                MTH3D_M_vSetVectorElements(&stV3, MTH_C_ZERO, MTH_C_ZERO, MTH_C_ONE);
            }
            MAT_fn_vSetIdentity(hRotationMatrix);
            MAT_fn_vSetRotationVectors(hRotationMatrix, &stV1, &stV2, &stV3);
        }
        else
        {
            MTH3D_M_vSetVectorElements(&stAxis2, b, MTH_M_xNeg(a), MTH_C_ZERO);
            MTH3D_M_vSetVectorElements(&stAxis3, MTH_M_xMul(a, c), MTH_M_xMul(b, c), MTH_M_xNeg(MTH_M_xAdd(MTH_M_xMul(a, a), MTH_M_xMul(b, b))));
            MAT_fn_vSetIdentity(&stAxisToLocalMatrix);
            MAT_fn_vSetRotationVectors(&stAxisToLocalMatrix, &stAxis2, &stAxis3, pstAxis);
            MAT_fn_vNormalize(&stAxisToLocalMatrix);
            MAT_fn_vSetIdentity(&stLocalToAxisMatrix);
            MAT_fn_vInvert(&stLocalToAxisMatrix, &stAxisToLocalMatrix);
            MTH3D_M_vSetVectorElements(&stV1, xCos, xSin, MTH_C_ZERO);
            MTH3D_M_vSetVectorElements(&stV2, MTH_M_xNeg(xSin), xCos, MTH_C_ZERO);
            MTH3D_M_vSetVectorElements(&stV3, MTH_C_ZERO, MTH_C_ZERO, MTH_C_ONE);
            MAT_fn_vSetIdentity(&stAxisRotationMatrix);
            MAT_fn_vSetRotationVectors(&stAxisRotationMatrix, &stV1, &stV2, &stV3);
            MAT_fn_vSetIdentity(hRotationMatrix);
            MAT_fn_vCompose(hRotationMatrix, &stAxisRotationMatrix, &stLocalToAxisMatrix);
            MAT_fn_vCompose(hRotationMatrix, &stAxisToLocalMatrix, hRotationMatrix);
            MAT_fn_vNormalize(hRotationMatrix);
        }
        break;
    }
}

struct tdstNodeInterpret_ *fn_p_stSPORotate(struct HIE_tdstSuperObject_ *p_SuperObjPerso, struct tdstNodeInterpret_ *p_stTree)
{
	enum tdeProcedureId_ eProcedureId = M_eProcedureIdInterpret(p_stTree-1);
	struct tdstGetSetParam_ stParam;
	struct HIE_tdstSuperObject_ *hSpo;
	struct MAT_tdstTransformation_ *hMatrix;
	struct MAT_tdstTransformation_ stRotation;
	unsigned char ucNbArrays;
	float xAngle;
	struct MTH3D_tdstVector_ stAxis;
	M_EvalNextParameter(&stParam);
	hSpo = M_GetSetParam_SuperObjectValue(&stParam);
	M_EvalNextParameter(&stParam);
	xAngle = M_ReturnParam_xValue(&stParam) * 0.017453292f;
	HIE_fn_vUpdateGlobalMatrix(hSpo);
	hMatrix = hSpo->hGlobalMatrix;
	switch (eProcedureId)
	{
	case eProc_RotateSPOAroundAxis:
	case eProc_RotateSPOAroundAxisType1:
	case eProc_RotateSPOAroundAxisType2:
	case eProc_RotateSPOAroundAxisType3:
	case eProc_RotateSPOAroundAxisType4:
		M_EvalNextParameter(&stParam);
		stAxis = M_GetSetParam_stVectorValue(&stParam);
		MTH3D_M_vQuickNormalizeVector(&stAxis, &stAxis);
		break;
	}
	fn_vComputeRotationMatrix(eProcedureId, xAngle, &stAxis, &stRotation);
	MAT_fn_vCompose(hMatrix, hMatrix, &stRotation);
	MAT_fn_vNormalize(hMatrix);
	hSpo->lLastComputeFrame = HIE_gs_lCurrentFrame;
	HIE_fn_vComputeNewRelativeMatrix(hSpo);
	switch (eProcedureId)
	{
	case eProc_RotateSPOAroundX:
	case eProc_RotateSPOAroundY:
	case eProc_RotateSPOAroundZ:
	case eProc_RotateSPOAroundAxis:
		return p_stTree;
	case eProc_RotateSPOAroundXType1:
	case eProc_RotateSPOAroundYType1:
	case eProc_RotateSPOAroundZType1:
	case eProc_RotateSPOAroundAxisType1:
		ucNbArrays = 1;
		break;
	case eProc_RotateSPOAroundXType2:
	case eProc_RotateSPOAroundYType2:
	case eProc_RotateSPOAroundZType2:
	case eProc_RotateSPOAroundAxisType2:
		ucNbArrays = 2;
		break;
	case eProc_RotateSPOAroundXType3:
	case eProc_RotateSPOAroundYType3:
	case eProc_RotateSPOAroundZType3:
	case eProc_RotateSPOAroundAxisType3:
		ucNbArrays = 3;
		break;
	case eProc_RotateSPOAroundXType4:
	case eProc_RotateSPOAroundYType4:
	case eProc_RotateSPOAroundZType4:
	case eProc_RotateSPOAroundAxisType4:
		ucNbArrays = 4;
		break;
	default:
		M_AIFatalError(E_uwAIFatalNotValidFunction);
		return p_stTree;
	}
	return fn_v_RotateObjectsLinkedToSpos(p_SuperObjPerso, p_stTree, &stParam, &stRotation, hSpo, ucNbArrays);
}

struct tdstNodeInterpret_* fn_p_stSPORotateToIdentity(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
	struct tdstGetSetParam_ stParam;
	struct HIE_tdstSuperObject_ *hSpo;

	M_EvalNextParameter(&stParam);
	hSpo = M_GetSetParam_SuperObjectValue(&stParam);
	if (hSpo)
	{
		struct MTH3D_tdstVector_ stV1, stV2, stV3;

		MTH3D_M_vSetVectorElements(&stV1, 1.0f, 0.0f, 0.0f);
		MTH3D_M_vSetVectorElements(&stV2, 0.0f, 1.0f, 0.0f);
		MTH3D_M_vSetVectorElements(&stV3, 0.0f, 0.0f, 1.0f);
		MAT_fn_vSetRotationVectors(hSpo->hGlobalMatrix, &stV1, &stV2, &stV3);
		hSpo->lLastComputeFrame = HIE_gs_lCurrentFrame;
		HIE_fn_vComputeNewRelativeMatrix(hSpo);
	}
	return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stSPOChangeSighting(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
	enum tdeProcedureId_ eProcedureId = M_eProcedureIdInterpret(p_stTree-1);
	struct tdstGetSetParam_ stParam;
	struct HIE_tdstSuperObject_ *hSpo;
	struct MTH3D_tdstVector_ stSightVector;
	struct MTH3D_tdstVector_ stV1, stV2, stV3;
	struct MAT_tdstTransformation_ stRotation;
	struct MAT_tdstTransformation_ stMatrixBefore;
	struct MAT_tdstTransformation_ *hMatrix;
	unsigned char ucNbArrays;

	M_EvalNextParameter(&stParam);
	hSpo = M_GetSetParam_SuperObjectValue(&stParam);
	M_EvalNextParameter(&stParam);
	stSightVector = M_GetSetParam_stVectorValue(&stParam);
	hMatrix = hSpo->hGlobalMatrix;
	MAT_fn_vGetRotationVectorBaseI(hMatrix, &stV1);
	MAT_fn_vGetRotationVectorBaseJ(hMatrix, &stV2);
	MAT_fn_vGetRotationVectorBaseK(hMatrix, &stV3);
	stMatrixBefore = *hMatrix;
	switch (eProcedureId)
	{
	case eProc_ChangeSPOSighting:
	case eProc_ChangeSPOSightingType1:
	case eProc_ChangeSPOSightingType2:
	case eProc_ChangeSPOSightingType3:
	case eProc_ChangeSPOSightingType4:
		stSightVector.xZ = 0.0f;
		if (MTH_M_bEqualZero(stSightVector.xX) && MTH_M_bEqualZero(stSightVector.xY) && MTH_M_bEqualZero(stSightVector.xZ))
		{
			MTH3D_M_vNegVector(&stSightVector, &stV2);
			stSightVector.xZ = 0.0f;
			if (MTH_M_bEqualZero(stSightVector.xX) && MTH_M_bEqualZero(stSightVector.xY) && MTH_M_bEqualZero(stSightVector.xZ))
				stSightVector = stV3;
		}
		MTH3D_M_vQuickNormalizeVector(&stSightVector, &stSightVector);
		MTH3D_M_vSetVectorElements(&stV1, MTH_M_xNeg(stSightVector.xY), stSightVector.xX, 0.0f);
		MTH3D_M_vSetVectorElements(&stV2, MTH_M_xNeg(stSightVector.xX), MTH_M_xNeg(stSightVector.xY), 0.0f);
		MTH3D_M_vSetVectorElements(&stV3, 0.0f, 0.0f, 1.0f);
		MAT_fn_vSetRotationVectors(hMatrix, &stV1, &stV2, &stV3);
		hSpo->lLastComputeFrame = HIE_gs_lCurrentFrame;
		HIE_fn_vComputeNewRelativeMatrix(hSpo);
		break;
	case eProc_ChangeSPOAnySighting:
	case eProc_ChangeSPOAnySightingType1:
	case eProc_ChangeSPOAnySightingType2:
	case eProc_ChangeSPOAnySightingType3:
	case eProc_ChangeSPOAnySightingType4:
		{
		struct MTH3D_tdstVector_ stTmpVector1, stTmpVector2, stTmpVector3;

		if (MTH_M_bEqualZero(stSightVector.xX) && MTH_M_bEqualZero(stSightVector.xY) && MTH_M_bEqualZero(stSightVector.xZ))
		{
			MTH3D_M_vNegVector(&stSightVector, &stV2);
		}
		MTH3D_M_vQuickNormalizeVector(&stSightVector, &stSightVector);
		if (MTH_M_bLess(MTH_M_xAbs(stSightVector.xX), 0.001f) && MTH_M_bLess(MTH_M_xAbs(stSightVector.xY), 0.001f))
		{
			MTH3D_M_vNegVector(&stTmpVector1, &stV2);
			if (MTH_M_bLess(MTH_M_xAbs(stTmpVector1.xX), 0.001f) && MTH_M_bLess(MTH_M_xAbs(stTmpVector1.xY), 0.001f))
				stTmpVector1 = stV3;
		}
		else
		{
			MTH3D_M_vSetVectorElements(&stTmpVector1, 0.0f, 0.0f, 1.0f);
		}
		MTH3D_M_vCrossProductVector(&stTmpVector2, &stTmpVector1, &stSightVector);
		stTmpVector2.xZ = 0.0f;
		MTH3D_M_vCrossProductVector(&stTmpVector3, &stSightVector, &stTmpVector2);
		if (stV3.xX * stTmpVector3.xX + stV3.xY * stTmpVector3.xY + stV3.xZ * stTmpVector3.xZ < 0.0f)
		{
			MTH3D_M_vNegVector(&stV1, &stTmpVector2);
			MTH3D_M_vNegVector(&stV2, &stSightVector);
			MTH3D_M_vNegVector(&stV3, &stTmpVector3);
		}
		else
		{
			stV1 = stTmpVector2;
			MTH3D_M_vNegVector(&stV2, &stSightVector);
			stV3 = stTmpVector3;
		}
		MTH3D_M_vQuickNormalizeVector(&stV1, &stV1);
		MTH3D_M_vQuickNormalizeVector(&stV2, &stV2);
		MTH3D_M_vQuickNormalizeVector(&stV3, &stV3);
		MAT_fn_vSetRotationVectors(hMatrix, &stV1, &stV2, &stV3);
		MAT_fn_vNormalize(hMatrix);
		hSpo->lLastComputeFrame = HIE_gs_lCurrentFrame;
		HIE_fn_vComputeNewRelativeMatrix(hSpo);
		}
		break;
	}
	MAT_fn_vInvert(&stMatrixBefore, &stMatrixBefore);
	MAT_fn_vCompose(&stMatrixBefore, &stMatrixBefore, hMatrix);
	MAT_fn_vNormalize(&stMatrixBefore);
	MAT_fn_vGetRotationVectorBaseI(&stMatrixBefore, &stV1);
	MAT_fn_vGetRotationVectorBaseJ(&stMatrixBefore, &stV2);
	MAT_fn_vGetRotationVectorBaseK(&stMatrixBefore, &stV3);
	MAT_fn_vSetIdentity(&stRotation);
	MAT_fn_vSetRotationVectors(&stRotation, &stV1, &stV2, &stV3);
	ucNbArrays = 0;
	switch (eProcedureId)
	{
	case eProc_ChangeSPOSighting:
	case eProc_ChangeSPOAnySighting:
		return p_stTree;
	case eProc_ChangeSPOSightingType1:
	case eProc_ChangeSPOAnySightingType1:
		ucNbArrays = 1;
		break;
	case eProc_ChangeSPOSightingType2:
	case eProc_ChangeSPOAnySightingType2:
		ucNbArrays = 2;
		break;
	case eProc_ChangeSPOSightingType3:
	case eProc_ChangeSPOAnySightingType3:
		ucNbArrays = 3;
		break;
	case eProc_ChangeSPOSightingType4:
	case eProc_ChangeSPOAnySightingType4:
		ucNbArrays = 4;
		break;
	}
	return fn_v_RotateObjectsLinkedToSpos(p_SuperObjPerso, p_stTree, &stParam, &stRotation, hSpo, ucNbArrays);
}

void fn_v_TranslateSOL_FromWhere(struct tdstSuperObjectLinks_ *_hSOL, struct MTH3D_tdstVector_ *_p_stCoordinatesAfter, enum tdeProcedureId_ _eProcId)
{
	struct MTH3D_tdstVector_ stRealTranslation;
	struct MTH3D_tdstVector_ stPosition;

	POS_fn_vGetTranslationVector(_hSOL->h_SPORef->hGlobalMatrix, &stPosition);
	switch (_eProcId)
	{
	case eProc_SetSOLFromWorldOrigin_SPOParam:
	case eProc_SetSOLFromWorldOrigin_SOLParam:
		MTH3D_M_vSubVector(&stRealTranslation, _p_stCoordinatesAfter, &stPosition);
		break;
	case eProc_SetSOLFromInit_SPOParam:
	case eProc_SetSOLFromInit_SOLParam:
		POS_fn_vGetTranslationVector(&_hSOL->POS_SPO_Init, &stRealTranslation);
		MTH3D_M_vAddVector(&stRealTranslation, &stRealTranslation, _p_stCoordinatesAfter);
		MTH3D_M_vSubVector(&stRealTranslation, &stRealTranslation, &stPosition);
		break;
	case eProc_SetSOLFromHere_SPOParam:
	case eProc_SetSOLFromHere_SOLParam:
		MTH3D_M_vCopyVector(&stRealTranslation, _p_stCoordinatesAfter);
		break;
	case eProc_SetSOLToInit_SPOParam:
	case eProc_SetSOLToInit_SOLParam:
		POS_fn_vGetTranslationVector(&_hSOL->POS_SPO_Init, &stRealTranslation);
		MTH3D_M_vSubVector(&stRealTranslation, &stRealTranslation, &stPosition);
		break;
	case eProc_ReinitSOL_SPOParam:
	case eProc_ReinitSOL_SOLParam:
		fn_vReinitSOL(_hSOL);
		return;
	default:
		return;
	}
	fn_v_TranslateSOL(_hSOL, &stRealTranslation);
}

struct tdstNodeInterpret_* fn_p_stSetSOLCoordinates_SPOParam(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    enum tdeProcedureId_ eProcId;
    struct tdstGetSetParam_ stParam;
    struct HIE_tdstSuperObject_* hSpo;
    struct tdstSuperObjectLinks_* hSOL;
    struct MTH3D_tdstVector_* p_stCoordinatesAfter;
    eProcId = (p_stTree - 1)->uDummy.uId.eProcedureId;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    hSpo = stParam.uDummy.uParam.hSuperObject;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    p_stCoordinatesAfter = &stParam.uDummy.uParam.stVectorValue;
    hSOL = SOL_SearchSOLFromSPO(hSpo);
    if (!hSOL)
        return p_stTree;
    fn_v_TranslateSOL_FromWhere(hSOL, p_stCoordinatesAfter, eProcId);
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stSetSOLCoordinates_SOLParam(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    enum tdeProcedureId_ eProcId;
    struct tdstGetSetParam_ stParam;
    struct tdstSuperObjectLinks_* hSOL;
    struct MTH3D_tdstVector_* p_stCoordinatesAfter;
    eProcId = (p_stTree - 1)->uDummy.uId.eProcedureId;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    hSOL = stParam.uDummy.uParam.hSOLinks;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    p_stCoordinatesAfter = &stParam.uDummy.uParam.stVectorValue;
    if (!hSOL)
        return p_stTree;
    fn_v_TranslateSOL_FromWhere(hSOL, p_stCoordinatesAfter, eProcId);
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stSubAnimProc(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
	struct HIE_tdstSuperObject_ *hNewSuperObjPerso;
	struct tdstGetSetParam_ stParam;
	unsigned long ulSubAnimNumber;
	enum tdeProcedureId_ eProcedureId = M_eProcedureIdInterpret(p_stTree-1);

	fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId), p_SuperObjPerso, &hNewSuperObjPerso);

	M_EvalNextParameter(&stParam);
	ulSubAnimNumber = M_GetSetParam_ulValue(&stParam);

	switch (eProcedureId)
	{
	case eProc_StartSubAnim:
		{
			unsigned char bStop;

			M_EvalNextParameter(&stParam);
			bStop = (unsigned char)(M_GetSetParam_lValue(&stParam) != 0);
			M_EvalNextParameter(&stParam);
			fn_vAddSubAnimation(hNewSuperObjPerso, ulSubAnimNumber, bStop, M_GetSetParam_ulValue(&stParam), 0, 0.0f);
			return p_stTree;
		}
	case eProc_StartSubAnimSmooth:
		{
			unsigned char bStop;
			unsigned long ulLoop;
			M_EvalNextParameter(&stParam);
			bStop = (unsigned char)(M_GetSetParam_lValue(&stParam) != 0);
			M_EvalNextParameter(&stParam);
			ulLoop = M_GetSetParam_ulValue(&stParam);
			M_EvalNextParameter(&stParam);
			fn_vAddSubAnimation(hNewSuperObjPerso, ulSubAnimNumber, bStop, ulLoop, M_GetSetParam_ucValue(&stParam), 0.0f);
			return p_stTree;
		}
	case eProc_StartSubAnimWithFrame:
		{
			unsigned char bStop;
			unsigned long ulLoop;
			MTH_tdxReal xFrame;
			M_EvalNextParameter(&stParam);
			bStop = (unsigned char)(M_GetSetParam_lValue(&stParam) != 0);
			M_EvalNextParameter(&stParam);
			ulLoop = M_GetSetParam_ulValue(&stParam);
			M_EvalNextParameter(&stParam);
			xFrame = M_GetSetParam_xValue(&stParam);
			fn_vAddSubAnimation(hNewSuperObjPerso, ulSubAnimNumber, bStop, ulLoop, 0, xFrame);
			return p_stTree;
		}
	case eProc_StartSubAnimSmoothWithFrame:
		{
			unsigned char bStop;
			unsigned long ulLoop;
			MTH_tdxReal xFrame;
			M_EvalNextParameter(&stParam);
			bStop = (unsigned char)(M_GetSetParam_lValue(&stParam) != 0);
			M_EvalNextParameter(&stParam);
			ulLoop = M_GetSetParam_ulValue(&stParam);
			M_EvalNextParameter(&stParam);
			xFrame = M_GetSetParam_xValue(&stParam);
			fn_vAddSubAnimation(hNewSuperObjPerso, ulSubAnimNumber, bStop, ulLoop, 3, xFrame);
			return p_stTree;
		}
	case eProc_StopSubAnim:
		fn_vRemoveSubAnimation(hNewSuperObjPerso, ulSubAnimNumber);
		break;
	case eProc_EndSubAnim:
		fn_vStopSubAnimationAtEnd(hNewSuperObjPerso, ulSubAnimNumber);
		break;
	case eProc_WriteCBSubAnim:
		{
			unsigned long ulBitNumber;

			M_EvalNextParameter(&stParam);
			ulBitNumber = M_GetSetParam_ulValue(&stParam);
			M_EvalNextParameter(&stParam);
			fn_vSetCustombitSubAnim(hNewSuperObjPerso, ulSubAnimNumber, ulBitNumber, M_GetSetParam_lValue(&stParam));
			break;
		}
	default:
		M_AIFatalError(E_uwAIFatalNotValidFunction);
		return p_stTree;
	}
	return p_stTree;
}

struct tdstNodeInterpret_ *fn_p_stSOLEdit(struct HIE_tdstSuperObject_ *p_SuperObjPerso, struct tdstNodeInterpret_ *p_stTree)
{
	enum tdeProcedureId_ eProcedureId = M_eProcedureIdInterpret(p_stTree-1);
	struct tdstGetSetParam_ stParam;
	struct tdstSuperObjectLinks_ *hSOL;
	struct MAT_tdstTransformation_ stMatrixInit;
	unsigned int ulRef;
	struct HIE_tdstSuperObject_ *hPerso;
	void *p_vObject;

	M_EvalNextParameter(&stParam);
	hSOL = (struct tdstSuperObjectLinks_ *)M_GetSetParam_lValue(&stParam);
	switch (eProcedureId)
	{
	case eProc_SOLAddCharacter:
		{
			M_EvalNextParameter(&stParam);
			hPerso = fn_h_StandardGameGetSuperObject(M_GetSetParam_p_stEngineObjValue(&stParam)->h_StandardGame);
			stMatrixInit = *hPerso->hLocalMatrix;
			GAM_fn_vAddObjetToSOLinks(hSOL, hPerso->hLinkedObject.p_stCharacter, eSOL_Character, &stMatrixInit, eSOL_NonPersistent);
		}
		break;
	case eProc_SOLAddWaypoint:
		{
			struct WP_tdstWayPoint_ *hWP;
			struct MTH3D_tdstVector_ stVertex;

			M_EvalNextParameter(&stParam);
			hWP = M_GetSetParam_WayPointValue(&stParam);
			MTH3D_M_vCopyVector(&stVertex, &hWP->m_stVertex);
			MAT_fn_vSetIdentity(&stMatrixInit);
			POS_fn_vSetTranslationVectorInlined(&stMatrixInit, &stVertex);
			GAM_fn_vAddObjetToSOLinks(hSOL, hWP, eSOL_Waypoint, &stMatrixInit, eSOL_NonPersistent);
		}
		break;
	case eProc_SOLAddObject:
		{
			struct HIE_tdstSuperObject_ *hSpo;

			M_EvalNextParameter(&stParam);
			hSpo = M_GetSetParam_SuperObjectValue(&stParam);
			stMatrixInit = *hSpo->hLocalMatrix;
			GAM_fn_vAddObjetToSOLinks(hSOL, hSpo, eSOL_SPO, &stMatrixInit, eSOL_NonPersistent);
		}
		break;
	case eProc_SOLDeleteCharacter:
		M_EvalNextParameter(&stParam);
		hPerso = fn_h_StandardGameGetSuperObject(M_GetSetParam_p_stEngineObjValue(&stParam)->h_StandardGame);
		p_vObject = hPerso->hLinkedObject.p_stCharacter;
		ulRef = GAM_AlreadyReferencedInSOLinks(hSOL, p_vObject);
		if (ulRef && hSOL->ePersistenceOfLinkedObj[ulRef - 1] == eSOL_NonPersistent)
			GAM_fn_vDeleteObjetFromSOLinks(hSOL, ulRef);
		break;
	case eProc_SOLDeleteWaypoint:
		M_EvalNextParameter(&stParam);
		ulRef = GAM_AlreadyReferencedInSOLinks(hSOL, (void *)M_GetSetParam_lValue(&stParam));
		if (ulRef && hSOL->ePersistenceOfLinkedObj[ulRef - 1] == eSOL_NonPersistent)
			GAM_fn_vDeleteObjetFromSOLinks(hSOL, ulRef);
		break;
	case eProc_SOLDeleteObject:
		M_EvalNextParameter(&stParam);
		ulRef = GAM_AlreadyReferencedInSOLinks(hSOL, M_GetSetParam_SuperObjectValue(&stParam));
		if (ulRef && hSOL->ePersistenceOfLinkedObj[ulRef - 1] == eSOL_NonPersistent)
			GAM_fn_vDeleteObjetFromSOLinks(hSOL, ulRef);
		break;
	}
	return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stSetCharacterMaskedForResearch(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct HIE_tdstSuperObject_* hCharacter;
    struct tdstGetSetParam_ stParam;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    hCharacter = fn_h_StandardGameGetSuperObject((stParam.uDummy.uParam.p_stEngObjValue)->h_StandardGame);
    fn_vSetCharacterMaskedForResearch(hCharacter);
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stSetOutlineMode(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    enum tdeProcedureId_ eProcedureId;
    struct tdstGetSetParam_ stParam;
    struct HIE_tdstSuperObject_* hSuperObj;
    unsigned int ulRed;
    unsigned int ulGreen;
    unsigned char bMode;
    eProcedureId = (p_stTree - 1)->uDummy.uId.eProcedureId;
    switch (eProcedureId) {
    case eProc_SetOutlineMode:
        fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId), p_SuperObjPerso, &hSuperObj);
        break;
    case eProc_SetOutlineModeSPO:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        hSuperObj = stParam.uDummy.uParam.hSuperObject;
        break;
    default:
        fn_vOnAIErm_M_UpdateLastError(39, 0);
        return p_stTree;
    }
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    bMode = (unsigned char)stParam.uDummy.uParam.ulValue;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    ulRed = stParam.uDummy.uParam.ulValue;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    ulGreen = stParam.uDummy.uParam.ulValue;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    HIE_fn_SO_vSetOutLineMode(hSuperObj, bMode, stParam.uDummy.uParam.ulValue | ((ulRed << 16) | (ulGreen << 8)));
    return p_stTree;
}

struct tdstNodeInterpret_ *fn_p_stSHWSetDynShadow(struct HIE_tdstSuperObject_ *p_SuperObjPerso, struct tdstNodeInterpret_ *p_stTree)
{
	struct HIE_tdstSuperObject_ *hNewSuperObjPerso;
	struct tdstGetSetParam_ stParam;
	struct tdst3dData_* h_3dData;
	unsigned char ucLevel;
	enum tdeProcedureId_ eProcedureId = M_eProcedureIdInterpret(p_stTree-1);

	fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId), p_SuperObjPerso, &hNewSuperObjPerso);

	h_3dData = hNewSuperObjPerso->hLinkedObject.p_stCharacter->h_3dData;

	switch (eProcedureId)
	{
	case eProc_SetDynShadowLevel:
		M_EvalNextParameter(&stParam);
		ucLevel = M_GetSetParam_ucValue(&stParam);
		if (ucLevel >= 1)
			h_3dData->ucShadowRecLevel = ucLevel;
		else
			h_3dData->ucShadowRecLevel = 1;
		break;
	case eProc_SetDynShadowClosed:
		M_EvalNextParameter(&stParam);
		h_3dData->ucIsShadowClosed = M_GetSetParam_ucValue(&stParam);
		break;
	case eProc_SetDynShadowSensitive:
		M_EvalNextParameter(&stParam);
		if (M_GetSetParam_ucValue(&stParam))
			hNewSuperObjPerso->lDrawModeMask |= 0x200;
		else
			hNewSuperObjPerso->lDrawModeMask &= ~0x200;
		break;
	default:
		M_AIFatalError(E_uwAIFatalNotValidFunction);
		return p_stTree;
	}
	return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stPS2SetLanguageProc(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct tdstGetSetParam_ stParam;
    enum tdeProcedureId_ eProcedureId;
    eProcedureId = (p_stTree - 1)->uDummy.uId.eProcedureId;
    switch (eProcedureId) {
    case eProc_SetCurrentLanguage:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        break;
    default:
        fn_vOnAIErm_M_UpdateLastError(39, 0);
        return p_stTree;
    }
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stSetDiscreetSpeed(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    enum tdeProcedureId_ eProcedureId;
    struct tdstGetSetParam_ stParam;
    struct HIE_tdstSuperObject_* hSuperObj;
    struct tdst3dData_* h_3dData;
    eProcedureId = (p_stTree - 1)->uDummy.uId.eProcedureId;
    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId), p_SuperObjPerso, &hSuperObj);
    h_3dData = hSuperObj->hLinkedObject.p_stCharacter->h_3dData;
    switch (eProcedureId) {
    case eProc_SetDiscreetSpeed:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        h_3dData->bDiscreetSpeed = (unsigned char)stParam.uDummy.uParam.ulValue;
        break;
    default:
        fn_vOnAIErm_M_UpdateLastError(39, 0);
        break;
    }
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stCallSubRoutine(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    if (M_GetTypeInterpret(p_stTree) == E_ti_DsgVarRef)
    {
        struct AI_tdstMind_* p_stMind;
        unsigned char ucVarId1;

        M_vEvalNextVarId(p_stMind, ucVarId1);
        if (M_GetDsgVarType(p_stMind, ucVarId1) == eDsgVarType_Comport)
        {
            struct tdstGetSetParam_ stGetSetParam;
            void* pMyVarAddr = (void*)M_GetDsgVarAddr(p_stMind, ucVarId1);
            void* p_stComportOrSubRoutine;
            struct tdstListOfMacro_* p_stListOfMacro;
            unsigned char i;

            fn_ucGetDsgVarComport(pMyVarAddr, ucVarId1, &stGetSetParam);
            p_stComportOrSubRoutine = *(void**)pMyVarAddr;
            p_stListOfMacro = p_stMind->p_stAIModel->p_stListOfMacro;
            for (i = 0; i < p_stListOfMacro->ucNbMacro; i++)
            {
                if (&p_stListOfMacro->p_stMacro[i] == p_stComportOrSubRoutine)
                    return fn_p_stEvalSubRoutine(p_SuperObjPerso, p_stTree - 1, &stGetSetParam, (struct tdstMacro_*)p_stComportOrSubRoutine);
            }
        }
        return p_stTree + 1;
    }
    return p_stTree + 1;
}

struct tdstNodeInterpret_* fn_p_stCode4InternalLights(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    enum tdeProcedureId_ eProcedureId;
    struct tdstGetSetParam_ stParam;
    struct HIE_tdstSuperObject_* hSuperObj;
    eProcedureId = (p_stTree - 1)->uDummy.uId.eProcedureId;
    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId), p_SuperObjPerso, &hSuperObj);
    switch (eProcedureId) {
    case eProc_ActivateInternalLight:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        hSuperObj->lIL_Status = (unsigned char)stParam.uDummy.uParam.ulValue;
        break;
    case eProc_SetInternalLightParams:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        hSuperObj->stIL_AmbientColor.xX = stParam.uDummy.uParam.stVectorValue.xX;
        hSuperObj->stIL_AmbientColor.xY = stParam.uDummy.uParam.stVectorValue.xY;
        hSuperObj->stIL_AmbientColor.xZ = stParam.uDummy.uParam.stVectorValue.xZ;
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        hSuperObj->stIL_ParallelDirection.xX = stParam.uDummy.uParam.stVectorValue.xX;
        hSuperObj->stIL_ParallelDirection.xY = stParam.uDummy.uParam.stVectorValue.xY;
        hSuperObj->stIL_ParallelDirection.xZ = stParam.uDummy.uParam.stVectorValue.xZ;
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        hSuperObj->stIL_ParallelColor.xX = stParam.uDummy.uParam.stVectorValue.xX;
        hSuperObj->stIL_ParallelColor.xY = stParam.uDummy.uParam.stVectorValue.xY;
        hSuperObj->stIL_ParallelColor.xZ = stParam.uDummy.uParam.stVectorValue.xZ;
        break;
    default:
        fn_vOnAIErm_M_UpdateLastError(39, 0);
        break;
    }
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stToggleCinemascope(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    enum tdeProcedureId_ eProcedureId;
    eProcedureId = (p_stTree - 1)->uDummy.uId.eProcedureId;
    switch (eProcedureId) {
    case eProc_ToggleCinemascopeOn:
        fn_vToggleCinemascope(1);
        break;
    case eProc_ToggleCinemascopeOff:
        fn_vToggleCinemascope(0);
        break;
    default:
        fn_vOnAIErm_M_UpdateLastError(39, 0);
        break;
    }
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stSetCinemascopeRatio(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct tdstGetSetParam_ stParam;
    enum tdeProcedureId_ eProcedureId;
    eProcedureId = (p_stTree - 1)->uDummy.uId.eProcedureId;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    switch (eProcedureId) {
    case eProc_SetCinemascopeRatio:
        fn_vSetCinemascopeRatio(stParam.uDummy.uParam.lValue);
    default:
        fn_vOnAIErm_M_UpdateLastError(39, 0);
    }
    return p_stTree;
}
