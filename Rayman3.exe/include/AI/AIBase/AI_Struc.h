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

#endif
