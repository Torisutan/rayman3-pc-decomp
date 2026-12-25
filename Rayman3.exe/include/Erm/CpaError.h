#ifndef __ERM_CPAERROR_H__
#define __ERM_CPAERROR_H__

#ifdef __ERROR_STRINGS__
void Erm_fn_ClearLastError(unsigned int ulChannelId, char* p_cFileName, unsigned short uwLineNumber);
#else
void Erm_fn_ClearLastError(unsigned int ulChannelId);
#endif
#ifdef __ERROR_STRINGS__
struct tdstErrorMsg_;
unsigned char Erm_fn_ucInitErrMsg(char** a_szModuleName, struct tdstErrorMsg_* a_stTabErr);
#else
unsigned char Erm_fn_ucInitErrMsg(void);
#endif
void Erm_fn_vSetCallBackForExit(void (*_p_fn_ExitAppliCallBack)(void));
#ifdef __ERROR_STRINGS__
void Erm_fn_v_UpdateLastError(unsigned short uwStartOfWarningsId, unsigned char ucModuleId, unsigned int ulChannelId, unsigned short uwErrNum, int lDebugInfo, unsigned char ucOpenInfoWindow, unsigned char ucStopForDebug, char* szPersonalMsg, char* p_cFileName, unsigned short uwLineNumber);
#else
void Erm_fn_v_UpdateLastError(unsigned short uwStartOfWarningsId, unsigned char ucModuleId, unsigned int ulChannelId, unsigned short uwErrNum, int lDebugInfo, unsigned char ucOpenInfoWindow, unsigned char ucStopForDebug, char* szPersonalMsg);
#endif
void Erm_fn_v_PrintErrMsg(char* p_cTxt1, char* p_cTxt2);
void Erm_fn_v_PrintErrMsgWithPersonalMsg(char* param0, char* p_cTxt2, char* p_cTxt3);
int Erm_fn_iMessageBox(char* _szText, char* _szTitle, unsigned int _uiStyle);

enum e_uwErmErrNumber_
{
    E_uwErmFatalErr,
    E_uwErmTooManyModulesErr,
    E_uwErmStringErrTooLittle,
    E_uwErmStartOfWarning,
    E_uwErm_M_InitErrMsgCallAgain,
    E_uwErmErrNumber
};
extern void (*p_fn_ExitAppliCallBack)(void);
#define C_lErmNoDebugData           (0xFFFFFFFF)
#define C_ucAllowStopForDebug       (0xFF)
#define C_ucErmDefaultChannel       (0)
#define C_ucErmNbOfErrorChannel     (3)
#define C_ucErmNoOpenInfoWindow     (0)
#define C_ucErmOpenInfoWindow       (0xFF)
#define C_ucModuleNotInitialized    (0xff)
#define C_ucNbOfMaxModule           (255)
#define C_ucNeverStopForDebug       (0)
#define C_ucSizeOfErrTxt            (512)
#define C_uwErmNoErr                (0)
#define Erm_M_AffectLastErrorInfo(stMyLastErrorInfo, ModuleName, uwErrNum, ulMyChannelId, lMyDebugData, ucModuleId, p_cFileName, uwLineNumber) \
{ \
    stMyLastErrorInfo.uwLastErr = (uwErrNum); \
    stMyLastErrorInfo.ucLastFailedModuleId = (ucModuleId); \
    Erm_M_DebugAffect(stMyLastErrorInfo.lDebugData, (long)lMyDebugData); \
    Erm_M_AffectUlChannelId(stMyLastErrorInfo.ulChannelId, ulMyChannelId); \
}
#define Erm_M_AffectUlChannelId(A, B) ((A) = (B))
#define Erm_M_CheckLenOfTxt(szTxt)
#ifdef __ERROR_STRINGS__
#define Erm_M_ClearLastError(ulMyChannelId) \
    Erm_fn_ClearLastError(ulMyChannelId, __FILE__, __LINE__)
#else
#define Erm_M_ClearLastError(ulMyChannelId) \
    Erm_fn_ClearLastError(ulMyChannelId)
#endif
#define Erm_M_DebugAffect(A, B)
#define Erm_M_GetModuleInformation(szModuleFullName, ucModuleId) \
    *((char *)(szModuleFullName)) = '\0'
#ifdef __ERROR_STRINGS__
#define Erm_M_InitErrMsg(ModuleAbreviation) \
{ \
    if (g_uc##ModuleAbreviation##ModuleId == C_ucModuleNotInitialized) \
        g_uc##ModuleAbreviation##ModuleId = Erm_fn_ucInitErrMsg(g_a_sz##ModuleAbreviation##InformationModule, g_a_st##ModuleAbreviation##TabErr); \
    else \
        Erm_M_UpdateLastError(Erm, C_ucErmDefaultChannel, E_uwErm_M_InitErrMsgCallAgain, C_lErmNoDebugData, C_ucErmOpenInfoWindow, C_ucAllowStopForDebug, NULL); \
}
#else
#define Erm_M_InitErrMsg(ModuleAbreviation) \
{ \
    if (g_uc##ModuleAbreviation##ModuleId == C_ucModuleNotInitialized) \
        g_uc##ModuleAbreviation##ModuleId = Erm_fn_ucInitErrMsg(); \
}
#endif
#define Erm_M_PrintInfoWindowWithPersonalMsg(szTxt1, szTxt2, szTxt3)
#define Erm_M_PrintSeparationBegin()
#define Erm_M_PrintSeparationEnd()
#ifdef __ERROR_STRINGS__
#define Erm_M_UpdateLastError(ModuleName, ulChannelId, uwErrNum, lDebugData, \
                              ucOpenInfoWindow, ucStopForDebug, szPersonalMsg) \
    Erm_fn_v_UpdateLastError((unsigned short)E_uw##ModuleName##StartOfWarning, \
                            (unsigned char)g_uc##ModuleName##ModuleId, \
                            (ulChannelId), (uwErrNum), (lDebugData), \
                            (ucOpenInfoWindow), (ucStopForDebug), (szPersonalMsg), __FILE__, __LINE__)
#else
#define Erm_M_UpdateLastError(ModuleName, ulChannelId, uwErrNum, lDebugData, \
                              ucOpenInfoWindow, ucStopForDebug, szPersonalMsg) \
    Erm_fn_v_UpdateLastError((unsigned short)E_uw##ModuleName##StartOfWarning, \
                            (unsigned char)g_uc##ModuleName##ModuleId, \
                            (ulChannelId), (uwErrNum), (lDebugData), \
                            (ucOpenInfoWindow), (ucStopForDebug), (szPersonalMsg))
#endif
#define Erm_M_p_stFindstMyLastErrorInfo(ulChannelId) Erm_fn_p_stFindstMyLastErrorInfo(ulChannelId)
#define Erm_M_szGetLastErrorString(A) ""
#define Erm_M_uwCheckError(ModuleName, ulChannelId) Erm_fn_uwCheckError(g_uc## ModuleName ##ModuleId, ulChannelId)
#ifdef __ERROR_STRINGS__
struct tdstErrorMsg_
{
    unsigned short uwErrorId;
    char *szErrorText;
};
#endif

#endif
