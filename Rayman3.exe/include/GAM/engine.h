#ifndef __GAM_ENGINE_H__
#define __GAM_ENGINE_H__

extern int bChangedGamedataDirectory;
extern unsigned char g_a4_ucSectorDisplayPriority[4];
extern unsigned char g_bSectorDisplayPriorityFixed;
extern char GLI_g_AfterEffect;
extern char GLI_g_StereoVisionMode;

void DEMO_fn_vCloseFirstInit(void);
void ENG_vClearCop0Register24(void);
void GAM_fn_vLoadTextures(void);
void GLI_fn_vEndOfDisplay(void);
void GLI_vEndOfAI(void);
void TakeCareOfCinemascopePS2(void);
unsigned char fn_bEndOfGame(void);
unsigned char fn_bEndOfOneStep(void);
void fn_vChooseTheGoodDesInit(void);
void fn_vChooseTheGoodInit(void);
void fn_vOneTrame(void);

extern void (*p_fn_vDisplayAll)(unsigned char);
extern void (*p_fn_vEngine)(int);
extern void (*p_fn_vReadInput)(void);

#endif
