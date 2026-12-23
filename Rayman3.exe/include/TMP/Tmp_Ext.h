#ifndef __TMP_TMP_EXT_H__
#define __TMP_TMP_EXT_H__

#define TMP_M_Free(p_vPointer) HMU_fn_vFree((void**)&p_vPointer, 1)
#define TMP_M_p_Malloc(ulSize) HMU_fn_p_vMalloc(ulSize, 1)

#endif
