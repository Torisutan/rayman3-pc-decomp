#ifndef __PLD_PLD_PATH_H__
#define __PLD_PLD_PATH_H__

#include "PLD/pld_call.h"

extern char PLD_g_szAreaFileName[256];
extern char* (*a_p_fn_szNameFunction[217])(char*);
extern unsigned char bUseMultiPath;

char* MNC_fn_pcGetCurrentDirectory(void);
char* PLD_szAnimationName(char* szName);
char* PLD_szFixKeyFramesName(void);
char* PLD_szFixName(void);
char* PLD_szKeyFramesName(char* szName);
char* PLD_szLanguageName(char* szName);
char* PLD_szLevelName(char* szName);
char* PLD_szLocationFromAreaId(enum _tdeAreaName eAreaId, char* szName);
char* PLD_szLvlKeyFramesName(char* szName);
char* PLD_szPrependGamedataName(char* szName);
char* PLD_szTransitionName(char* szName);
char* PLD_szVertexBufferName(char* szName);

#endif
