#ifndef __SAI_SAI_PRIV_H__
#define __SAI_SAI_PRIV_H__

struct SAI_tdstInternalStructure_ {
    struct SAI_tdstListEntry_* p_stFirstEntry;
    struct SAI_tdstListEntry_* p_stLastEntry;
};

struct tdstArrayData_ {
    int p_ucPointer;
    unsigned int ulArraySize;
};

struct tdstBooleanData_ {
    unsigned char ucBitPosition;
    unsigned char ucCharData;
};

struct tdstPointerData_ {
    int p_vPointer;
    unsigned short uwBlocAndModuleID;
};

union SAI_tduData_ {
    unsigned char ucCharData;
    unsigned short uwShortData;
    unsigned int ulLongData;
    long i64Long64Data;
    struct tdstPointerData_ stPointerData;
    struct tdstArrayData_ stArrayData;
    struct tdstBooleanData_ stBooleanData;
};

struct SAI_tdstListEntry_ {
    struct SAI_tdstListEntry_* p_stNextEntry;
    int p_vDataPointer;
    union SAI_tduData_ uData;
    unsigned short eFlags;
    unsigned char ucMemoryLevel;
    unsigned char ucDummy;
};

extern unsigned char g_ucSAIModuleId;

unsigned char SAI_fn_bFreeAnElementFromList(struct SAI_tdstInternalStructure_* p_stInternalStructure, void* p_stData, unsigned short eUserFlags);
unsigned char SAI_fn_bInitAllTableWhen(struct SAI_tdstInternalStructure_* p_stInternalStructure, unsigned short eUserFlags);
unsigned char SAI_fn_bInsertAnElementInList(struct SAI_tdstInternalStructure_* p_stInternalStructure, void* p_stData, unsigned int ulSizeOfData, unsigned short eTypeOfData, unsigned short eUserFlags);
unsigned char SAI_fn_bRestoreAnElementFromList(struct SAI_tdstListEntry_* hListEntry);
void SAI_fn_vFirstInit(void);
struct SAI_tdstListEntry_* fn_hSearchAnElementInList(struct SAI_tdstInternalStructure_* p_stInternalStructure, void* p_vData, unsigned short eUserFlags);

#endif
