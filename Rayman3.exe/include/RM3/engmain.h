#ifndef __RM3_ENGMAIN_H__
#define __RM3_ENGMAIN_H__

extern unsigned char g_ucErmModuleId;
extern int p_fn_v_EngMain_Display;
extern int p_fn_v_EngMain_Engine;
extern int p_fn_v_EngMain_Net;
extern int p_fn_v_EngMain_ReadInput;

void fn_v_EngMain_GlobalInitAfterCreateFrame(void);
void fn_v_EngMain_GlobalInitBeforeCreateFrame(void);
void fn_v_EngMain_MainLoop(void);
void fn_v_EngMain_ModuleInit(void);
void fn_v_EngMain_VBLCallback(void);

#endif
