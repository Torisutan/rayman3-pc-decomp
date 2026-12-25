#ifndef __SAI_ERMSAI_H__
#define __SAI_ERMSAI_H__

#include "Erm/CpaError.h"
#include "SAI/SAI_Priv.h"

#define M_SAIFatalError(ErrorNum) \
{ \
    if (ErrorNum>E_uwSAIFatalErr&&ErrorNum<E_uwSAIStartOfWarning) \
    { \
        Erm_M_ClearLastError(C_ucErmDefaultChannel); \
        Erm_M_UpdateLastError(SAI,C_ucErmDefaultChannel,ErrorNum,C_lErmNoDebugData,C_ucErmOpenInfoWindow,C_ucAllowStopForDebug, NULL); \
    } \
    else \
    { \
        Erm_M_ClearLastError(C_ucErmDefaultChannel); \
        Erm_M_UpdateLastError(SAI,C_ucErmDefaultChannel,E_uwSAIFatalErrorNotAFatalError,C_lErmNoDebugData,C_ucErmOpenInfoWindow,C_ucAllowStopForDebug, NULL); \
    } \
}

enum e_uwSAIErrNumber
{
    E_uwSAIFatalErr,
    E_uwSAIFatalErrorNotAFatalError,
    E_uwSAIInformationErrorIsNotAInformationError,
    E_uwSAIWarningErrorIsNotAWarningError,
    E_uwSAI_CreateAListEntry,
    E_uwSAI_SaveTableAndCurrentValue,
    E_uwSAI_ArrayCantChangeSize,
    E_uwSAI_InvalidSaveMode,

    E_uwSAIStartOfWarning,

    E_uwSAI_SaveCurrentAndInitOther,
    E_uwSAI_SaveDynamicPointer,
    E_uwSAI_LoadDynamicPointer,

    E_uwSAIStartOfInformationWarning,

    E_uwSAIErrNumber
};

#endif
