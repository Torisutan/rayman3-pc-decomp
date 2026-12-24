#include "AI.h"

#include "FMN.h"

void __cdecl fn_vSetActionParamStateValue(unsigned char ucN, struct HIE_tdstSuperObject_ *p_SuperObjPerso, struct tdstState_ *hState);
void __cdecl fn_vSetActionParamlValue(unsigned char ucN, struct HIE_tdstSuperObject_ *p_SuperObjPerso, long lValue);
void __cdecl fn_vSetActionParamp_stVertex(unsigned char ucN, struct HIE_tdstSuperObject_ *p_SuperObjPerso, struct MTH3D_tdstVector_ *p_stVertex);
void __cdecl fn_vSetActionParamxValue(unsigned char ucN, struct HIE_tdstSuperObject_ *p_SuperObjPerso, float xValue);

struct tdstNodeInterpret_ *__cdecl fn_p_stDefaultActionInit(struct HIE_tdstSuperObject_* p_SuperObjPerso,
                                                       struct tdstNodeInterpret_ *p_stTree)
{
  char *szTypeParam=NULL;
  unsigned char ucNbParam=0;
  enum tdeMetaActionId_ eMetaActionId=M_eMetaActionIdInterpret(p_stTree-1);
  szTypeParam=szGetMetaActionTypeInParamFromId(eMetaActionId);
  ucNbParam= (unsigned char) strlen(szTypeParam);

  if (ucNbParam!=0)
  {
    struct tdstGetSetParam_ stParam;
    char cType;
    unsigned char ucParam=0;

    for (ucParam=0;ucParam<ucNbParam;ucParam++)
    {
      M_EvalNextParameter(&stParam);

      cType=(char) toupper(szTypeParam[ucParam]);

      if (cType==STRING1_TO_CHAR(C_LONG_PARAM))
      {
        M_Verify2TypesOfParamAction(&stParam, E_vt_Integer,E_vt_Float);
        fn_vSetActionParamlValue(ucParam, p_SuperObjPerso, M_ReturnParam_lValue(&stParam));
      }

      else if (cType==STRING1_TO_CHAR(C_REAL_PARAM))
      {
        M_Verify2TypesOfParamAction(&stParam, E_vt_Integer,E_vt_Float);
        fn_vSetActionParamxValue(ucParam, p_SuperObjPerso, M_ReturnParam_xValue(&stParam));
      }

      else if (cType==STRING1_TO_CHAR(C_VECTOR_PARAM))
      {
        M_VerifyTypeOfParamAction(&stParam, E_vt_Vector);
        fn_vSetActionParamp_stVertex(ucParam, p_SuperObjPerso, &M_GetSetParam_stVertexValue(&stParam));
      }

      else if (cType==STRING1_TO_CHAR(C_ACTION_PARAM))
      {
        M_VerifyTypeOfParamAction(&stParam, E_vt_Action);
        fn_vSetActionParamStateValue(ucParam, p_SuperObjPerso, M_GetSetParam_ActionValue(&stParam));
      }
    }
  }
  return p_stTree;
}
