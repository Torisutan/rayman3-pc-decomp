#ifndef __INO_JOYSTICK_H__
#define __INO_JOYSTICK_H__

short INO_fn_wIsJoystickConnected(struct stDevice* _hDev);
extern short INOPS2_fn_wInit(void);
unsigned int INO_fn_ulJoyPreviousButtons(struct stDevice* _hDev);
short INO_fn_wInit(void);

#endif
