#ifndef __IPT_IPT_PAD_H__
#define __IPT_IPT_PAD_H__

struct IPT_tdstEntryElement_;
struct MTH3D_tdstVector_;

unsigned char IPT_fn_bGetKeyboardCancelInertiaForPadNumber(unsigned char ucPadNumber);
unsigned char IPT_fn_bIsInvalidatedPadButton(unsigned char ucPadNumber, unsigned char ucButtonNumber);
unsigned char IPT_fn_bIsJustInvalidatedPadButton(unsigned char ucPadNumber, unsigned char ucButtonNumber);
unsigned char IPT_fn_bIsJustValidatedPadButton(unsigned char ucPadNumber, unsigned char ucButtonNumber);
unsigned char IPT_fn_bIsValidatedPadButton(unsigned char ucPadNumber, unsigned char ucButtonNumber);
void IPT_fn_vGetCenterForPadNumber(unsigned char ucPadNumber, signed char* p_cJoystickXCenter, signed char* p_cJoystickYCenter);
void IPT_fn_vGetGlobalVectorForPadNumber(unsigned char ucPadNumber, struct MTH3D_tdstVector_* p_stGlobalVector);
short IPT_fn_vGetHAxisForPadNumber(unsigned char ucPadNumber);
void IPT_fn_vGetJoystickAxesForPadNumber(unsigned char ucPadNumber, struct IPT_tdstEntryElement_** p_hJoyAxeX, struct IPT_tdstEntryElement_** p_hJoyAxeY);
void IPT_fn_vGetJoystickAxesForPadNumber2(unsigned char ucPadNumber, struct IPT_tdstEntryElement_** p_hJoyAxeX, struct IPT_tdstEntryElement_** p_hJoyAxeY);
void IPT_fn_vGetKeyboardAxesForPadNumber(unsigned char ucPadNumber, struct IPT_tdstEntryElement_** p_hLeft, struct IPT_tdstEntryElement_** p_hRight, struct IPT_tdstEntryElement_** p_hUp, struct IPT_tdstEntryElement_** p_hDown, struct IPT_tdstEntryElement_** p_hSpeedUp);
void IPT_fn_vGetMinMaxAxeXForPadNumber(unsigned char ucPadNumber, signed char* p_cJoystickXmin, signed char* p_cJoystickXmax);
void IPT_fn_vGetMinMaxAxeYForPadNumber(unsigned char ucPadNumber, signed char* p_cJoystickYmin, signed char* p_cJoystickYmax);
void IPT_fn_vSetAllOutputValueForPadNumber(unsigned char ucPadNumber, struct MTH3D_tdstVector_* p_stGlobalVector, short wHorizontalAxis, short wVerticalAxis, float xAnalogForce, float xTrueAnalogForce, float xRotationAngle, int lSector);
void IPT_fn_vSetAnalogForceForPadNumber(unsigned char ucPadNumber, float xAnalogForce);
void IPT_fn_vSetCenterForPadNumber(unsigned char ucPadNumber, signed char cJoystickXCenter, signed char cJoystickYCenter);
void IPT_fn_vSetGlobalVectorForPadNumber(unsigned char ucPadNumber, struct MTH3D_tdstVector_* p_stGlobalVector);
void IPT_fn_vSetHAxisForPadNumber(unsigned char ucPadNumber, short wHorizontalAxis);
void IPT_fn_vSetJoystickAxesForPadNumber(unsigned char ucPadNumber, struct IPT_tdstEntryElement_* hJoyAxeX, struct IPT_tdstEntryElement_* hJoyAxeY);
void IPT_fn_vSetJoystickAxesForPadNumber2(unsigned char ucPadNumber, struct IPT_tdstEntryElement_* hJoyAxeX, struct IPT_tdstEntryElement_* hJoyAxeY, struct IPT_tdstEntryElement_* hJoyAxeX1, struct IPT_tdstEntryElement_* hJoyAxeY1);
void IPT_fn_vSetKeyAndPadButtonForPadNumber(unsigned char ucPadNumber, unsigned char ucButtonNumber, struct IPT_tdstEntryElement_* hPadButton, struct IPT_tdstEntryElement_* hKeyButton);
void IPT_fn_vSetKeyboardAxesForPadNumber(unsigned char ucPadNumber, struct IPT_tdstEntryElement_* hLeft, struct IPT_tdstEntryElement_* hRight, struct IPT_tdstEntryElement_* hUp, struct IPT_tdstEntryElement_* hDown, struct IPT_tdstEntryElement_* hSpeedUp);
void IPT_fn_vSetKeyboardCancelInertiaForPadNumber(unsigned char ucPadNumber, unsigned char bCancelInertia);
void IPT_fn_vSetMinMaxAxeXForPadNumber(unsigned char ucPadNumber, signed char cJoystickXmin, signed char cJoystickXmax);
void IPT_fn_vSetMinMaxAxeYForPadNumber(unsigned char ucPadNumber, signed char cJoystickYmin, signed char cJoystickYmax);
void IPT_fn_vSetRotationAngleForPadNumber(unsigned char ucPadNumber, float xRotationAngle);
void IPT_fn_vSetSectorForPadNumber(unsigned char ucPadNumber, int lSector);
void IPT_fn_vSetTrueAnalogForceForPadNumber(unsigned char ucPadNumber, float xTrueAnalogForce);
void IPT_fn_vSetVAxisForPadNumber(unsigned char ucPadNumber, short wVerticalAxis);
short IPT_fn_wGetVAxisForPadNumber(unsigned char ucPadNumber);
float IPT_fn_xGetAnalogForceForPadNumber(unsigned char ucPadNumber);
float IPT_fn_xGetRotationAngleForPadNumber(unsigned char ucPadNumber);
int IPT_fn_xGetSectorForPadNumber(unsigned char ucPadNumber);
float IPT_fn_xGetTrueAnalogForceForPadNumber(unsigned char ucPadNumber);

#endif
