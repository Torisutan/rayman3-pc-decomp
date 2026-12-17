#ifndef __SAI_SAI_PUB_H__
#define __SAI_SAI_PUB_H__

#include "SAI/SAI_Priv.h"

extern struct SAI_tdstInternalStructure_ SAI_g_stInternalStructure;

unsigned char SAI_fn_bInitAllWhen(int _eUserFlags);
unsigned char SAI_fn_bInsertArrayInTable(void* param0, unsigned int _ulSize, int _eFlags);
unsigned char SAI_fn_bInsertCharInTable(void* _p_vValue, int _eFlags);
unsigned char SAI_fn_bInsertLongInTable(void* _p_vValue, int _eFlags);
unsigned char SAI_fn_bInsertMTHRealInTable(void* _p_vValue, int _eFlags);
unsigned char SAI_fn_bInsertMTHVectorInTable(void* _p_vValue, int _eFlags);
unsigned char SAI_fn_bInsertPointerInTable(void* _p_vValue, int _eFlags);
unsigned char SAI_fn_bRemoveValueFromTable(void* _p_vValue, int _eFlags);
unsigned short SAI_fn_eVerifyFlags(unsigned short eFlags);
void* SAI_fn_p_vGetTableValuePointerOf(void* _p_vValue, unsigned short _eFlags);

#endif
