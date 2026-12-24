#ifndef __DPT_DPT_H__
#define __DPT_DPT_H__

struct tdstDataPath_ {
    char szGameData[260];
    char szEngineDLL[260];
    char szSaveGame[260];
    char szWorld[260];
    char szLevels[260];
    char szSound[260];
    char szGraphicsClasses[260];
    char szGraphicsBanks[260];
    char szVignettes[260];
    char szOptions[260];
    char szTemp[260];
    char szMenus[260];
    char szMenusAnims[260];
    char szVideo[260];
};

extern struct tdstDataPath_ g_stDataPath;

char* fn_szGetGameDataPath(void);
void fn_vSetGameDataPath(char* _p_szPath);

#endif
