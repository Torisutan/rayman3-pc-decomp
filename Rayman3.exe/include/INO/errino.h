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

#endif
