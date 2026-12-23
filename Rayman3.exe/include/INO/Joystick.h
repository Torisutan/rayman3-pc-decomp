#ifndef __INO_JOYSTICK_H__
#define __INO_JOYSTICK_H__

struct stDevice;

short INO_fn_wIsJoystickConnected(struct stDevice* _hDev);
extern short INOPS2_fn_wInit(void);
unsigned int INO_fn_ulJoyPreviousButtons(struct stDevice* _hDev);
short INO_fn_wInit(void);

#define C_ulJoyDown             1 << 3
#define C_ulJoyLeft             1
#define C_ulJoyRight            1 << 1
#define C_ulJoyUp               1 << 2
#define C_ulJoyZDown            1 << 5
#define C_ulJoyZUp              1 << 4

#endif
