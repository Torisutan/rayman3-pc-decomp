#ifndef __AI_AIBASE_GSPARAM_H__
#define __AI_AIBASE_GSPARAM_H__

#include "AI/AIBase/VarType.h"
#include "MTH/MTH3d.h"

struct AI_tdstAIModel_;
struct CINE_tdstCine_;
struct GLI_tdstLight_;
struct GLI_tdstMaterial_;
struct GMT_tdstGameMaterial_;
struct HIE_tdstSuperObject_;
struct MTH3D_tdstVector_;
struct WP_tdstGraph_;
struct WP_tdstWayPoint_;
struct tdstComport_;
struct tdstEngineObject_;
struct tdstFamilyList_;
struct tdstMacro_;
struct tdstObjectsTablesList_;
struct tdstState_;
struct tdstSuperObjectLinks_;

struct RGBAComponent_ {
    unsigned char Red;
    unsigned char Green;
    unsigned char Blue;
    unsigned char Alpha;
};

union RGBAStruct_ {
    int Color;
    struct RGBAComponent_ Component;
};

union tduGetSetParam_ {
    float xValue;
    int lValue;
    unsigned int ulValue;
    short wValue;
    unsigned short uwValue;
    char cValue;
    unsigned char ucValue;

    struct MTH3D_tdstVector_ vValue;
    unsigned char bf7Value : 7;
    unsigned char bf6Value : 6;
    unsigned char bf5Value : 5;
    unsigned char bf4Value : 4;
    unsigned char bf3Value : 3;
    unsigned char bf2Value : 2;
    unsigned char bf1Value : 1;
    union RGBAStruct_ ColorValue;
    int szString;
    struct tdstEngineObject_* p_stEngObjValue;
    struct tdstState_* tdxstHandleToState;
    struct HIE_tdstSuperObject_* hSuperObject;
    struct tdstSuperObjectLinks_* hSOLinks;
    struct WP_tdstWayPoint_* m_hWayPoint;
    unsigned short xMask;
    struct tdstLipsSynchroTable_* hLipsSynchro;
    struct tdstObjectsTablesList_* hObjectTable;
    struct tdstFamilyList_* hFamily;
    struct _SND_tdstBlockEvent* pSoundEvent;
    struct tdstComport_* pComport;
    int hText;
    struct tdstParticleGenerator_* hParticleGenerator;
    struct GMT_tdstGameMaterial_* hGameMaterial;
    struct GLI_tdstMaterial_* hVisualMaterial;
    struct AI_tdstAIModel_* p_stModel;
    struct MTH3D_tdstVector_ stVectorValue;
    struct GLI_tdstLight_* p_stLight;
    struct WP_tdstGraph_* hGraph;
    struct tdstMacro_* p_stMacro;
    struct CINE_tdstCine_* p_stCine;
};

struct tdstGetSetParam_ {
    union {
        union tduGetSetParam_ uParam;
        float xValue;
        int lValue;
        unsigned int ulValue;
        struct MTH3D_tdstVector_ stVectorValue;
    } uDummy;
    enum tdeVariableType_ eType;
};

union tduGetSetParamForNode_ {
    float xValue;
    int lValue;
    unsigned int ulValue;
    short wValue;
    unsigned short uwValue;
    char cValue;
    unsigned char ucValue;
    union RGBAStruct_ ColorValue;
    int szString;
    struct tdstEngineObject_* p_stEngObjValue;
    struct tdstState_* tdxstHandleToState;
    struct HIE_tdstSuperObject_* hSuperObject;
    struct tdstSuperObjectLinks_* hSOLinks;
    struct WP_tdstWayPoint_* m_hWayPoint;
    unsigned short xMask;
    struct tdstLipsSynchroTable_* hLipsSynchro;
    struct tdstObjectsTablesList_* hObjectTable;
    struct tdstFamilyList_* hFamily;
    struct _SND_tdstBlockEvent* pSoundEvent;
    struct tdstComport_* pComport;
    int hText;
    struct tdstParticleGenerator_* hParticleGenerator;
    struct GMT_tdstGameMaterial_* hGameMaterial;
    struct GLI_tdstMaterial_* hVisualMaterial;
    struct AI_tdstAIModel_* p_stModel;
    struct MTH3D_tdstVector_* p_stVectorValue;
    struct GLI_tdstLight_* p_stLight;
    struct WP_tdstGraph_* hGraph;
    struct tdstMacro_* p_stMacro;
    struct CINE_tdstCine_* p_stCine;
};

#define C_INVALID_GET 0
#define C_INVALID_SET 0
#define C_VALID_GET   1
#define M_Full_GetSetParam_ActionReturn(p_stValue,ucActionReturn) \
   M_GetSetParam_ActionReturnValue(p_stValue)=(ucActionReturn); \
   M_GetSetParam_Type(p_stValue)=E_vt_MetaActionReturn;
#define M_Full_GetSetParam_Caps(p_stValue, CapsValue) \
   M_GetSetParam_CapsValue(p_stValue)=(CapsValue); \
   M_GetSetParam_Type(p_stValue)=E_vt_Caps;
#define M_Full_GetSetParam_ColorValue(p_stValue,ColorValue) \
   M_GetSetParam_ColorValue(p_stValue)=(long) (ColorValue); \
   M_GetSetParam_Type(p_stValue)=E_vt_Color;
#define M_Full_GetSetParam_Float(p_stValue,xValue) \
   M_GetSetParam_xValue(p_stValue)=(xValue); \
   M_GetSetParam_Type(p_stValue)=E_vt_Float;
#define M_Full_GetSetParam_Integer(p_stValue,lValue) \
   M_GetSetParam_lValue(p_stValue)=(long) (lValue); \
   M_GetSetParam_Type(p_stValue)=E_vt_Integer;
#define M_Full_GetSetParam_Perso(p_stValue,pPerso) \
   M_GetSetParam_p_stEngineObjValue(p_stValue) = ((pPerso==NULL)?NULL:M_GetEngineObject(pPerso)); \
   M_GetSetParam_Type(p_stValue)=E_vt_Perso;
#define M_Full_GetSetParam_String(p_stValue, szString) \
	M_GetSetParam_szString(p_stValue) = (szString);	\
	M_GetSetParam_Type(p_stValue) = E_vt_String;
#define M_Full_GetSetParam_WayPoint(p_stValue,lWP)\
  M_GetSetParam_WayPointValue(p_stValue) = (lWP);\
  M_GetSetParam_Type(p_stValue) = E_vt_WayPoint;
#define M_Full_GetSetParam_p_stVertex(p_stValue,p_stVertex) \
	MTH3D_M_vCopyVector(&M_GetSetParam_stVertexValue(p_stValue),p_stVertex);	\
    M_GetSetParam_Type(p_stValue)=E_vt_Vector;
#define M_GetSetParam_ActionReturnValue(n)  M_GetSetParam_lValue(n)
#define M_GetSetParam_ActionValue(n)        M_tduGetSetParam_HandleToState(M_GetSetParam_Param(n))
#define M_GetSetParam_AlphaValue(n)         M_tduGetSetParam_AlphaValue(M_GetSetParam_Param(n))
#define M_GetSetParam_BlueValue(n)          M_tduGetSetParam_BlueValue(M_GetSetParam_Param(n))
#define M_GetSetParam_CapsValue(n)          M_tduGetSetParam_ubf32Caps(M_GetSetParam_Param(n))
#define M_GetSetParam_Clear(n)    M_tduGetSetParam_Clear(M_GetSetParam_Param(n));M_GetSetParam_Type(n)=E_vt_None;
#define M_GetSetParam_ColorValue(n)         M_tduGetSetParam_ColorValue(M_GetSetParam_Param(n))
#define M_GetSetParam_Dsg_List(n)              M_GetSetParam_lValue(n)
#define M_GetSetParam_GraphValue(n)         M_tduGetSetParam_hGraph(M_GetSetParam_Param(n))
#define M_GetSetParam_GreenValue(n)         M_tduGetSetParam_GreenValue(M_GetSetParam_Param(n))
#define M_GetSetParam_Param(n)    (&((n)->uDummy.uParam))
#define M_GetSetParam_RedValue(n)           M_tduGetSetParam_RedValue(M_GetSetParam_Param(n))
#define M_GetSetParam_SuperObjectValue(n)   M_tduGetSetParam_hSuperObject(M_GetSetParam_Param(n))
#define M_GetSetParam_Type(n)     ((n)->eType)
#define M_GetSetParam_WayPointValue(n)      M_tduGetSetParam_hWayPoint(M_GetSetParam_Param(n))
#define M_GetSetParam_cValue(n)             M_tduGetSetParam_cValue(M_GetSetParam_Param(n))
#define M_GetSetParam_hFamily(n)            M_tduGetSetParam_hFamily(M_GetSetParam_Param(n))
#define M_GetSetParam_hGameMaterial(n)      M_tduGetSetParam_hGameMaterial(M_GetSetParam_Param(n))
#define M_GetSetParam_hObjectTable(n)       M_tduGetSetParam_hObjectTable(M_GetSetParam_Param(n))
#define M_GetSetParam_hText(n)	            M_tduGetSetParam_hText(M_GetSetParam_Param(n))
#define M_GetSetParam_lModuleValue(n)       M_GetSetParam_lValue(n)
#define M_GetSetParam_lValue(n)             M_tduGetSetParam_lValue(M_GetSetParam_Param(n))
#define M_GetSetParam_lZDMIdValue(n)			     M_GetSetParam_lValue(n)
#define M_GetSetParam_pComport(n)           M_tduGetSetParam_pComport(M_GetSetParam_Param(n))
#define M_GetSetParam_p_stEngineObjValue(n)	M_tduGetSetParam_p_stEngObjValue(M_GetSetParam_Param(n))
#define M_GetSetParam_p_stModel(n)          M_tduGetSetParam_p_stModel(M_GetSetParam_Param(n))
#define M_GetSetParam_p_stSupObjValue(n)    M_GetSuperObject(M_tduGetSetParam_p_stEngObjValue(M_GetSetParam_Param(n)))
#define M_GetSetParam_stVectorValue(n)      M_tduGetSetParam_stVectorValue(M_GetSetParam_Param(n))
#define M_GetSetParam_stVertexValue(n)      M_GetSetParam_stVectorValue(n)
#define M_GetSetParam_szString(n)           M_tduGetSetParam_szString(M_GetSetParam_Param(n))
#define M_GetSetParam_ucValue(n)            M_tduGetSetParam_ucValue(M_GetSetParam_Param(n))
#define M_GetSetParam_ulValue(n)            M_tduGetSetParam_ulValue(M_GetSetParam_Param(n))
#define M_GetSetParam_uwValue(n)            M_tduGetSetParam_uwValue(M_GetSetParam_Param(n))
#define M_GetSetParam_wValue(n)             M_tduGetSetParam_wValue(M_GetSetParam_Param(n))
#define M_GetSetParam_xMaskValue(n)         M_tduGetSetParam_xMaskValue(M_GetSetParam_Param(n))
#define M_GetSetParam_xValue(n)             M_tduGetSetParam_xValue(M_GetSetParam_Param(n))
#define M_IsVectorType(p_stParam)                   (M_GetSetParam_Type((p_stParam))==E_vt_Vector)
#define M_ReturnParam_lValue(n) \
  (  \
    (M_GetSetParam_Type(n)==E_vt_Float) \
    ? ( MTH_M_xRealToLong(M_GetSetParam_xValue(n)) ) \
	: ( M_GetSetParam_lValue(n) ) \
  )
#define M_ReturnParam_xValue(n) \
  (  \
    (M_GetSetParam_Type(n)==E_vt_Float) \
    ? ( M_GetSetParam_xValue(n) ) \
	: ( MTH_M_xLongToReal(M_GetSetParam_lValue(n)) ) \
  )
#define M_tduGetSetParam_AlphaValue(n)    RGBA_Alpha(M_tduGetSetParam_Color(n))
#define M_tduGetSetParam_BlueValue(n)			RGBA_Blue(M_tduGetSetParam_Color(n))
#define M_tduGetSetParam_Clear(n)              memset((void*)(n),0,sizeof(*(n)));
#define M_tduGetSetParam_Color(n)         ((n)->ColorValue)
#define M_tduGetSetParam_ColorValue(n)    RGBA_Color(M_tduGetSetParam_Color(n))
#define M_tduGetSetParam_GreenValue(n)    RGBA_Green(M_tduGetSetParam_Color(n))
#define M_tduGetSetParam_HandleToState(n)      ((n)->tdxstHandleToState)
#define M_tduGetSetParam_RedValue(n)			RGBA_Red(M_tduGetSetParam_Color(n))
#define M_tduGetSetParam_cValue(n)				((n)->cValue)
#define M_tduGetSetParam_hFamily(n)				     ((n)->hFamily)
#define M_tduGetSetParam_hGameMaterial(n)      ((n)->hGameMaterial)
#define M_tduGetSetParam_hGraph(n)				((n)->hGraph)
#define M_tduGetSetParam_hObjectTable(n)		   ((n)->hObjectTable)
#define M_tduGetSetParam_hSuperObject(n)		   ((n)->hSuperObject)
#define M_tduGetSetParam_hText(n)              ((n)->hText)
#define M_tduGetSetParam_hWayPoint(n)			     ((n)->m_hWayPoint)
#define M_tduGetSetParam_lValue(n)				     ((n)->lValue)
#define M_tduGetSetParam_pComport(n)           ((n)->pComport)
#define M_tduGetSetParam_p_stEngObjValue(n)		 ((n)->p_stEngObjValue)
#define M_tduGetSetParam_p_stModel(n)			     ((n)->p_stModel)
#define M_tduGetSetParam_stVectorValue(n)		   ((n)->stVectorValue)
#define M_tduGetSetParam_szString(n)			     ((n)->szString)
#define M_tduGetSetParam_ubf32Caps(n)			((n)->ulValue)
#define M_tduGetSetParam_ucValue(n)				((n)->ucValue)
#define M_tduGetSetParam_ulValue(n)				     ((n)->ulValue)
#define M_tduGetSetParam_uwValue(n)				((n)->uwValue)
#define M_tduGetSetParam_wValue(n)				((n)->wValue)
#define M_tduGetSetParam_xMaskValue(n)    ((n)->xMask)
#define M_tduGetSetParam_xValue(n)				     ((n)->xValue)
#define RGBA_Alpha(n) (RGBA_Component(n).Alpha)
#define RGBA_Blue(n)  (RGBA_Component(n).Blue)
#define RGBA_Color(n) ((n).Color)
#define RGBA_Component(n) ((n).Component)
#define RGBA_Green(n) (RGBA_Component(n).Green)
#define RGBA_Red(n)   (RGBA_Component(n).Red)

#endif
