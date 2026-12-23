#ifndef __INO_JOYINIT_H__
#define __INO_JOYINIT_H__

struct stDevice;

short INOPS2_fn_wJoyCheckConnectionFast(short _wJoystickNum);
void HMU_fn_vCreateCriticalSection(void);
short INO_fn_wIsJoystickConnectedFast(struct stDevice* _hDev);

#endif
