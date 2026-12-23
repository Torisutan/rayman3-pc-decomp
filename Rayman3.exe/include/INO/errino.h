#ifndef __INO_ERRINO_H__
#define __INO_ERRINO_H__

#define __FATAL_ERR_INO__
#define __WARNING1_ERR_INO__
#define __WARNING2_ERR_INO__
#define __WARNING3_ERR_INO__
typedef enum e_uwINOErrNumber_{
	E_uwINOFatalErr,
#ifdef __FATAL_ERR_INO__
    E_uwINO_FatalFailedAllocationMem,
    E_uwINO_FatalDirectInpuNotFound,
    E_uwINO_DirectInputError,
    E_uwINO_NotInitialized,
    E_uwINO_TooManyDevice,
#endif
	E_uwINOStartOfWarning,
#ifdef __WARNING1_ERR_INO__
    E_uwINO_WarningInvalidDevice,
    E_uwINO_DeviceInitFailed,
    E_uwINO_Mouse_InvalidGLDDeviceHandle,
    E_uwINO_Mouse_FailedGettingDeviceAttributes,
    E_uwINO_Mouse_NoGLDDeviceLinked,
#endif
#ifdef __WARNING2_ERR_INO__
#endif
#ifdef __WARNING3_ERR_INO__
#endif
	E_uwINOErrNumber
} e_uwINOErrNumber;
#ifdef __DeclareGlobalVariableErrINO_h__

#define C_szINOVersion  "INO V5.1.0"
#define C_szINOFullName "Module InOut"
#define C_szINODate     "Nov 21 1997"

char *g_a_szINOInformationModule[] = {C_szINOVersion, C_szINOFullName, C_szINODate};
char *g_szINOModuleName = "Module INO";
struct tdstErrorMsg_ g_a_stINOTabErr[] =
{
    E_uwINO_FatalFailedAllocationMem, "Memory allocation failed.",
    E_uwINO_FatalDirectInpuNotFound, "Direct Input init failed.",
    E_uwINO_DirectInputError, "Direct input error.",
    E_uwINO_NotInitialized, "Module INO is not initialized.",
    E_uwINO_TooManyDevice, "Too many devices.",
    E_uwINO_WarningInvalidDevice, "The specified device doesn't exist.",
    E_uwINO_DeviceInitFailed, "Device init failure.",
    E_uwINO_Mouse_InvalidGLDDeviceHandle, "Invalid GLD device handle.",
    E_uwINO_Mouse_FailedGettingDeviceAttributes, "Failed to get GLD device attributes.",
    E_uwINO_Mouse_NoGLDDeviceLinked, "No GLD device linked with the mouse",
    0xFFFF, "\0"
};
#endif

#endif
