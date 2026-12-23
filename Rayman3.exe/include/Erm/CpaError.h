#ifndef __ERM_CPAERROR_H__
#define __ERM_CPAERROR_H__

extern int p_fn_ExitAppliCallBack;

void Erm_fn_ClearLastError(unsigned int ulChannelId);
unsigned char Erm_fn_ucInitErrMsg(void);
void Erm_fn_vSetCallBackForExit(void (*_p_fn_ExitAppliCallBack)(void));
void Erm_fn_v_UpdateLastError(unsigned short uwStartOfWarningsId, unsigned char ucModuleId, unsigned int ulChannelId, unsigned short uwErrNum, int lDebugInfo, unsigned char ucOpenInfoWindow, unsigned char ucStopForDebug, char* szPersonalMsg);

#define C_lErmNoDebugData           (0xFFFFFFFF)
#define C_ucAllowStopForDebug       (0xFF)
#define C_ucErmDefaultChannel       (0)
#define C_ucErmNbOfErrorChannel     (3)
#define C_ucErmNoOpenInfoWindow     (0)
#define C_ucErmOpenInfoWindow       (0xFF)
#define C_ucModuleNotInitialized    (0xff)
#define C_ucNeverStopForDebug       (0)
#define C_ucSizeOfErrTxt            (512)
#define C_uwErmNoErr                (0)
#define Erm_M_CheckLenOfTxt(szTxt)
#define Erm_M_ClearLastError(ulMyChannelId) \
    Erm_fn_ClearLastError(ulMyChannelId)
#define Erm_M_GetModuleInformation(szModuleFullName, ucModuleId) \
    *((char *)(szModuleFullName)) = '\0'
#define Erm_M_InitErrMsg(ModuleAbreviation) \
{ \
    if (g_uc##ModuleAbreviation##ModuleId == C_ucModuleNotInitialized) \
        g_uc##ModuleAbreviation##ModuleId = Erm_fn_ucInitErrMsg(); \
}
#define Erm_M_UpdateLastError(ModuleName, ulChannelId, uwErrNum, lDebugData, \
                              ucOpenInfoWindow, ucStopForDebug, szPersonalMsg) \
    Erm_fn_v_UpdateLastError((unsigned short)E_uw##ModuleName##StartOfWarning, \
                            (unsigned char)g_uc##ModuleName##ModuleId, \
                            (ulChannelId), (uwErrNum), (lDebugData), \
                            (ucOpenInfoWindow), (ucStopForDebug), (szPersonalMsg))

#endif
