#ifndef __GAM_GAMSAVE2_H__
#define __GAM_GAMSAVE2_H__

#include "AI/AIBase/VarType.h"

struct FIL_tdstFileNameList_;
struct MTH3D_tdstVector_;

enum SAV2_tdeDataType_ {
    SAV2_eU8 = 1,
    SAV2_eU16 = 2,
    SAV2_eU32 = 3,
    SAV2_eFloat = 4,
    SAV2_eVector = 5,
    SAV2_eString = 6,
    SAV2_eNbType = 7,
};

struct LST2_tdstAnchorToSAV2_tdxHandleToElementDyn {
    struct SAV2_tdstElement_* hFirstElementDyn;
    struct SAV2_tdstElement_* hLastElementDyn;
    int lNumberOfElementsDyn;
};

struct SAV2_MenuOptionHeader_ {
    float fCenteringX;
    float fCenteringY;
    char bWideScreen;
    char bVibration;
    char bInversionHor;
    char bInversionVert;
    short a13_wUnknown0C[13];
    short a13_wUnknown26[13];
};

union SAV2_tduData_ {
    unsigned char u8Data;
    unsigned short u16Data;
    unsigned int u32Data;
    float fFloat;
    struct MTH3D_tdstVector_* p_stVector;
    int p_szString;
    int p_vArray;
};

struct SAV2_tdstElement_ {
    struct SAV2_tdstElement_* hNextBrotherDyn;
    struct SAV2_tdstElement_* hPrevBrotherDyn;
    struct LST2_tdstAnchorToSAV2_tdxHandleToElementDyn* hFatherDyn;
    int p_szElementName;
    unsigned char ucDataInformation;
    unsigned char ucNumberOfData;
    union SAV2_tduData_ uData;
};

struct SAV2_tdstHeader_ {
    struct {
        unsigned int ulNbCage;
        unsigned int ulScore;
    } aEnvValue[10];
    unsigned int aForKeyAlgo[4];
    int EndOfGameIsDone;
    int MaxIndCurrentEnv;
    struct SAV2_MenuOptionHeader_ stMenuOptions;
    unsigned int ulWarnedUserAboutAutoSave;
    int RevisitMode;
    int RevisitEnvScore;
    int RevisitGlobalScore;
    int RevisitEnvironment;
    int RevisitOriginEnvironment;
    char szLevelName[20];
    char szLevelNameAfterRevisit[20];
};

struct SAV2_tdstList_ {
    struct SAV2_tdstHeader_ stListHeader;
    struct LST2_tdstAnchorToSAV2_tdxHandleToElementDyn SAV2_ListAnchor;
};

extern unsigned char SAV2_g_ulSizeByType[7];
extern unsigned char g_ucSAV2ModuleId;
extern float GLI_g_ScreenPos_DX;
extern float GLI_g_ScreenPos_DY;
extern int PS2_g_SaveBloc;
extern unsigned char SAV2_ExitCode;
extern char SAV2_g_LevelNameAfterReinitToSave[20];
extern struct FIL_tdstFileNameList_* SAV2_g_hExistSaveOnDisk;
extern struct SAV2_tdstList_ SAV2_g_stList;
extern int g_RevisitIndEnvironementFromWhereWeCome;
extern unsigned int g_UserWarnedAboutAutoSave;
extern unsigned int g_aForKeyAlgo[4];

int strcasecmp(const char*, const char*);
char* Strchr(char* p_cString, int cChar);
void GAM_vAllocateSaveBloc(void);
void* PS2MC_fn_pGetLoadGameBuffer(void);
extern void PS2MC_fn_vLoadGame(char* _pFileName);
void PS2MC_fn_vSaveGame(char* _pData, char* _pFileName, unsigned int SaveGameSizeInBytes);
int SAV2_CheckMCStatus(int _id);
int SAV2_LastError(void);
unsigned char SAV2_fn_bIsExist(char* p_szElementName);
unsigned char SAV2_fn_bReadAllFromDisk(char* p_szSaveName);
unsigned char SAV2_fn_bSaveAllOnDisk(char* p_szSaveName);
unsigned char SAV2_fn_bUpdateAllDataFromLoadedFile(void);
enum SAV2_tdeDataType_ SAV2_fn_eGiveElementTypeFromAIType(enum tdeVariableType_ _eIAType);
struct SAV2_tdstElement_* SAV2_fn_p_stFindElementByName(char* p_szElementName);
struct SAV2_tdstElement_* SAV2_fn_p_stFindElementByNameExpanded(char* p_szElementName);
unsigned char SAV2_fn_ucGetNumberOfExistingSave(void);
void SAV2_fn_vActualizeMenuOptionsAfterLoad(void);
void SAV2_fn_vDeclareAField(char* p_szElementName, int ucType, unsigned int ulNumberOfElement, unsigned char bStatic, unsigned char bSave);
void SAV2_fn_vDeleteAField(char* p_szElementName);
void SAV2_fn_vDeleteAllList(void);
void SAV2_fn_vDeleteAllPipeline(void);
void SAV2_fn_vDeletePipelineElement(char* p_szElementName);
void SAV2_fn_vFindGoodTypeAndOptionsFromString(char* p_szElementOptions, enum SAV2_tdeDataType_* p_ucType, unsigned char* p_bStatic, unsigned char* p_bSave);
void SAV2_fn_vFreeAnElement(struct SAV2_tdstElement_* p_stElement);
void SAV2_fn_vSetASingleValue(char* p_szElementName, void* p_stParam);
void SAV2_fn_vSetAValueAtIndex(char* p_szElementName, unsigned int ulElementNumber, void* p_stParam);
void SAV2_fn_vSetValueForSave(char* p_szElementName, void* p_stParam);
void SAV2_fn_vSetValueInPipeline(char* p_szElementName, void* p_stParam);
void SAV2_fn_vUpdateVibrations(void);
void SAV2_fn_xGetASingleValue(char* p_szElementName, void* p_stParam);
void SAV2_fn_xGetAValueAtIndex(char* p_szElementName, unsigned int ulElementNumber, void* p_stParam);

void FUN_0044b440(char *p_szName);

#endif
