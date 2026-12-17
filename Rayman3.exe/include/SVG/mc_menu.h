#ifndef __SVG_MC_MENU_H__
#define __SVG_MC_MENU_H__

#include <stdio.h>

extern int MC_ManagmentState;
extern char* MC_BackupStrings[32];
extern char MC_SavedString[765];
extern char MC_Strings[32][768];
extern int MC_g_MemoryCardOperationBackGroundTexture;
extern volatile unsigned int paddata;
extern unsigned char rdata[32];

int sprintf(char* s, const char* format, ...);
extern short INOPS2_fn_wJoyCheckConnection(short _wJoystickNum);
void GLI_vRestoreSavedFrameBuffer(void);
int LoadPartieMenu(int _iPort, int _iSlot, char* _szSonyCompliantName, char* _szTitle, void* _pData, unsigned int _u32DataSize, char* SavingName, int bSavingOptions);
void MC_AddString(int Number, char* String);
void MC_AknowledgeMemoryCard(void);
int MC_AreYouSure(void);
int MC_AskForInsertion(void);
int MC_AskForOverwrite(char* SavingName);
int MC_AskForOverwriteSettings(char* SavingName);
int MC_AskToReconnectPad(int PadNumber);
int MC_Boot(int _iPort, int _iSlot, char* _szSonyCompliantName, char* _szTitle, void* _pData, unsigned int _u32DataSize, char* SavingName, int bSavingOptions);
int MC_Changed(void);
int MC_CheckLanguages();
int MC_CheckNeededSize(char* p_szUnused, int iUnused);
void MC_CheckStrings(void);
void MC_DrawString(char* String, float YPos);
int MC_Format(void);
int MC_Formatted(void);
int MC_HasEnoughtSpace(void);
int MC_Load(int _iPort, int _iSlot, char* _szSonyCompliantName, char* _szTitle, void* _pData, unsigned int _u32DataSize);
int MC_LoadAskForInsertion(void);
int MC_LoadGame(int _iPort, int _iSlot, char* _szSonyCompliantName, char* _szTitle, void* _pData, unsigned int _u32DataSize, char* SavingName, int bSavingOptions);
int MC_LoadSettings(int _iPort, int _iSlot, char* _szSonyCompliantName, char* _szTitle, void* _pData, unsigned int _u32DataSize, char* SavingName, int bSavingOptions);
int MC_ManageFormatting(void);
int MC_MemoryCardChanged(void);
int MC_NewGameLoad(int _iPort, int _iSlot, char* _szSonyCompliantName, char* _szTitle, void* _pData, unsigned int _u32DataSize, char* SavingName, int bSavingOptions);
int MC_NewGameSaveOnEmpty(int _iPort, int _iSlot, char* _szSonyCompliantName, char* _szTitle, void* _pData, unsigned int _u32DataSize, char* SavingName, int bSavingOptions);
int MC_NewGameSaveOnLock(int _iPort, int _iSlot, char* _szSonyCompliantName, char* _szTitle, void* _pData, unsigned int _u32DataSize, char* SavingName, int bSavingOptions);
int MC_NotEnoughtSpace(int iUnused);
int MC_NotEnoughtSpaceBoot(int iUnused);
int MC_Present(void);
void MC_PrintMessage(char* String, float Y_Pos);
int MC_PrintMessageAndWaitForSquareTriangleMC(char* String, float Y_Pos);
int MC_PrintMessageAndWaitForYesNo(char* String, float Y_Pos);
int MC_PrintMessageAndWaitForYesNoFormat(char* String, float Y_Pos);
int MC_PrintMessageAndWaitForYesNoMC(char* String, float Y_Pos);
int MC_Save(int _iPort, int _iSlot, char* _szSonyCompliantName, char* _szTitle, void* _pData, unsigned int _u32DataSize);
int MC_SaveGameAlreadyExist(char* SavingName);
int MC_SaveSettingsOnEmpty(int _iPort, int _iSlot, char* _szSonyCompliantName, char* _szTitle, void* _pData, unsigned int _u32DataSize, char* SavingName, int bSavingOptions);
int MC_SaveSettingsOnLock(int _iPort, int _iSlot, char* _szSonyCompliantName, char* _szTitle, void* _pData, unsigned int _u32DataSize, char* SavingName, int bSavingOptions);
int MC_SaveSettingsPart1(int _iPort, int _iSlot, char* _szSonyCompliantName, char* _szTitle, void* _pData, unsigned int _u32DataSize, char* SavingName, int bSavingOptions);
void MC_SetBackgroundMaterial(void* pMaterial);
int MC_SquareButtonPressed(void);
int MC_SquareOrTriangleButtonsPressed(void);
void MC_SwapBuffers(void);
int MC_TriangleButtonPressed(void);
void MC_WaitForSquareAndTriangleButtonRelease(void);
void MC_WaitForSquareButtonRelease(void);
void MC_WaitForTriangleButtonRelease(void);
void MC_WaitForXAndOButtonRelease(void);
void MC_WaitForXAndTriangleButtonRelease(void);
void MC_WaitForXButtonRelease(void);
int MC_XButtonPressed(void);
int MC_XorOButtonsPressed(void);
int MC_XorTriangleButtonsPressed(void);
int SauvePartieMenu(int _iPort, int _iSlot, char* _szSonyCompliantName, char* _szTitle, void* _pData, unsigned int _u32DataSize, char* SavingName, int bSavingOptions);
int scePadRead(int port, int slot, unsigned char* rdata);

#endif
