#ifndef __SAI_SAI_PRIV_H__
#define __SAI_SAI_PRIV_H__

struct SAI_tdstInternalStructure_;
struct SAI_tdstListEntry_;

extern unsigned char g_ucSAIModuleId;

unsigned char SAI_fn_bFreeAnElementFromList(struct SAI_tdstInternalStructure_* p_stInternalStructure, void* p_stData, unsigned short eUserFlags);
unsigned char SAI_fn_bInitAllTableWhen(struct SAI_tdstInternalStructure_* p_stInternalStructure, unsigned short eUserFlags);
unsigned char SAI_fn_bInsertAnElementInList(struct SAI_tdstInternalStructure_* p_stInternalStructure, void* p_stData, unsigned int ulSizeOfData, unsigned short eTypeOfData, unsigned short eUserFlags);
unsigned char SAI_fn_bRestoreAnElementFromList(struct SAI_tdstListEntry_* hListEntry);
struct SAI_tdstListEntry_* fn_hSearchAnElementInList(struct SAI_tdstInternalStructure_* p_stInternalStructure, void* p_vData, unsigned short eUserFlags);
unsigned short SAI_fn_eVerifyFlags(unsigned short eFlags);

#endif
