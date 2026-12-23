#ifndef __IPT_IPT_STR_H__
#define __IPT_IPT_STR_H__

#include "IPT/IPT_Main.h"

struct IPT_tdstCommandElement_ {
    int p_szCommandName;
    int p_szCommand;
    int p_szHelpLine;
    unsigned char ucNumberOfParamMin;
    unsigned char ucNumberOfParamMax;
    unsigned char ucState;
};

struct IPT_tdstEntryElement_ {
    unsigned int ulNumberOfKeyWordElement;
    struct IPT_tdstKeyWordElement_* d_stKeyWordElementArray;
    int p_szActionName;
    int p_szEntryName;
    int lState;
    float xAnalogicValue;
    unsigned char bIsActivate;
};

struct IPT_tdstHistoricElement_ {
    unsigned char bf2State;
    unsigned char bf6DeviceType;
    unsigned char ucCounter;
    short swDeviceValue;
};

struct IPT_tdstInput_ {
    unsigned char ucOnePadActivate;
    struct IPT_tdstDevice_ a_stDevice[IPT_E_NumberOfDeviceEvent];
    unsigned char p_ucKeyboardCounter[256];
    unsigned char ucKeyboardType;
    unsigned char p_ucMouseButtonsCounter[9];
    unsigned int ulNumberOfEntryElement;
    struct IPT_tdstEntryElement_* d_stEntryElementArray;
    unsigned int ulNumberOfCommandElement;
    struct IPT_tdstCommandElement_* d_stCommandElementArray;
    short sEventHistoricSize;
    struct IPT_tdstHistoricElement_* hEventHistoric;
    unsigned char bAtLeastOneActionIsValidated;
    char szLineCommand[78];
    char szInternLineCommand[78];
    char szSearchedLineCommand[78];
    char szLastLineCommand[10][78];
    int lIndexInHistoricCommand;
    struct IPT_tdstCommandElement_* hSearchedCommand;
    struct IPT_tdstEntryElement_* hSwapCommandMode;
    struct IPT_tdstEntryElement_* hClearCommandMode;
};

struct IPT_tdstKeyAndPadDefine_ {
    unsigned short uwBasedKey;
    char* p_szFrenchKey;
    char* p_szAmericanKey;
};

union tdu_KeyWordElementUnion_ {
    short swJoyNumber;
    short swJoyAction;
    short swJoyValueMin;
    short swJoyValueMax;
    short swPadNumber;
    short swPadAction;
    short swKey;
    short swKeyWord;
    short swMouseAction;
    short swMouseValueMin;
    short swMouseValueMax;
    struct IPT_tdstEntryElement_* hEntryElement;
    unsigned int ulNumberOfSequence;
};

struct IPT_tdstKeyWordElement_ {
    union tdu_KeyWordElementUnion_ u_ElementUnion;
    union tdu_KeyWordElementUnion_ u_ElementUnionDefault;
    unsigned char ucResult;
    unsigned char ucMinCounterInput;
    unsigned char ucMaxCounterInput;
};

extern struct IPT_tdstInput_ IPT_g_hInputStructure;
extern struct IPT_tdstKeyAndPadDefine_* IPT_gd_hKeyAndPadDefine;

#endif
