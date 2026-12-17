#ifndef __DPT_DPT_H__
#define __DPT_DPT_H__

struct tdstDataPath_ {
    char szGameData[256];
    char szEngineDLL[256];
    char szSaveGame[256];
    char szWorld[256];
    char szLevels[256];
    char szSound[256];
    char szGraphicsClasses[256];
    char szGraphicsBanks[256];
    char szVignettes[256];
    char szOptions[256];
    char szTemp[256];
    char szMenus[256];
    char szMenusAnims[256];
    char szVideo[256];
};

extern struct tdstDataPath_ g_stDataPath;

struct tdstDataPath_* fn_szGetGameDataPath(void);
void fn_vSetGameDataPath(char* _p_szPath);

#endif
