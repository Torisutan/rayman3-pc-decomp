#ifndef __AI_AIBASE_AI_STRUC_H__
#define __AI_AIBASE_AI_STRUC_H__

struct tdstDsgMem_;
struct tdstDsgVar_;
struct tdstIntelligence_;
struct tdstListOfMacro_;
struct tdstScriptAI_;

struct AI_tdstAIModel_ {
    struct tdstScriptAI_* p_stScriptAIIntell;
    struct tdstScriptAI_* p_stScriptAIReflex;
    struct tdstDsgVar_* p_stDsgVar;
    struct tdstListOfMacro_* p_stListOfMacro;
    unsigned char ucSecondPassDone;
};

struct AI_tdstMind_ {
    struct AI_tdstAIModel_* p_stAIModel;
    struct tdstIntelligence_* p_stIntelligence;
    struct tdstIntelligence_* p_stReflex;
    struct tdstDsgMem_* p_stDsgMem;
    unsigned char bDoingIntel;
};

#define AI_M_SetAIModel(p_stMind, p_stModel)			((p_stMind)->p_stAIModel = (p_stModel))
#define AI_M_p_stGetAIModel(p_stMind)					((p_stMind)->p_stAIModel)
#define AI_M_p_stGetDsgMem(p_stMind)                    ((p_stMind)->p_stDsgMem)
#define AI_M_p_stGetDsgVar(p_stMind)                    (AI_M_p_stGetAIModel(p_stMind)->p_stDsgVar)
#define AI_M_p_stGetIntelligence(p_stMind)              ((p_stMind)->p_stIntelligence)
#define AI_M_p_stGetIntelligenceScriptAIModel(p_stModel)		    ((p_stModel)->p_stScriptAIIntell)
#define AI_M_p_stGetReflex(p_stMind)                    ((p_stMind)->p_stReflex)
#define AI_M_p_stGetReflexScriptAIModel(p_stModel)			        ((p_stModel)->p_stScriptAIReflex)
#if defined(__DEBUG_AI__)
#define AI_M_szGetPersoName(p_stMind)                   ((p_stMind)->szPersoName)
#else
#define AI_M_szGetPersoName(p_stMind)                   ""
#endif
#define AI_M_szGetSuperObjectName(p_stSupObj) (fn_szFindPersonalTypeNameOfPersonalType(M_ObjectGetPersonalType(M_GetEngineObject(p_stSupObj))))

#endif
