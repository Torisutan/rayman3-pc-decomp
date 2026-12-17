#ifndef __ERM_CPAERROR_H__
#define __ERM_CPAERROR_H__

extern int p_fn_ExitAppliCallBack;

void Erm_fn_ClearLastError(unsigned int ulChannelId);
unsigned char Erm_fn_ucInitErrMsg(void);
void Erm_fn_vSetCallBackForExit(void (*_p_fn_ExitAppliCallBack)(void));
void Erm_fn_v_UpdateLastError(unsigned short uwStartOfWarningsId, unsigned char ucModuleId, unsigned int ulChannelId, unsigned short uwErrNum, int lDebugInfo, unsigned char ucOpenInfoWindow, unsigned char ucStopForDebug, char* szPersonalMsg);

#endif
