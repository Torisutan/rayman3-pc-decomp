#ifndef __SAI_SAI_STR_H__
#define __SAI_SAI_STR_H__

typedef __int64 tdLong64;

struct SAI_tdstInternalStructure_ {
    struct SAI_tdstListEntry_* p_stFirstEntry;
    struct SAI_tdstListEntry_* p_stLastEntry;
};

struct tdstArrayData_ {
    unsigned char* p_ucPointer;
    unsigned int ulArraySize;
};

struct tdstBooleanData_ {
    unsigned char ucBitPosition;
    unsigned char ucCharData;
};

struct tdstPointerData_ {
    void* p_vPointer;
    unsigned short uwBlocAndModuleID;
};

union SAI_tduData_ {
    unsigned char ucCharData;
    unsigned short uwShortData;
    unsigned int ulLongData;
    tdLong64 i64Long64Data;
    struct tdstPointerData_ stPointerData;
    struct tdstArrayData_ stArrayData;
    struct tdstBooleanData_ stBooleanData;
};

struct SAI_tdstListEntry_ {
    struct SAI_tdstListEntry_* p_stNextEntry;
    void* p_vDataPointer;
    union SAI_tduData_ uData;
    unsigned short eFlags;
    unsigned char ucMemoryLevel;
    unsigned char ucDummy;
};

extern struct SAI_tdstInternalStructure_ SAI_g_stInternalStructure;

#endif
