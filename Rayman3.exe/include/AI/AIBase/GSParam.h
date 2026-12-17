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

#endif
