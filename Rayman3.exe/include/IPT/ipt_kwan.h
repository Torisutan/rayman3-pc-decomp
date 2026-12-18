#ifndef __IPT_IPT_KWAN_H__
#define __IPT_IPT_KWAN_H__

struct IPT_tdstEntryElement_;
struct IPT_tdstKeyWordElement_;

struct IPT_tdstJoystickState_ {
    short sStatus;
    short sDirections;
    unsigned int ulButtons;
    float xAxe[6];
};

extern struct IPT_tdstKeyWordElement_* IPT_g_hNextParameter;
extern unsigned int IPT_g_ulPadAndJoyButtonFlag[16];
extern unsigned char (*IPT_p_fn_bIsKeyWordValid[28])(void);
extern struct IPT_tdstEntryElement_* g_h_ActualEntryInput;
extern float IPT_g_fNormCorrectionTable[46];
extern unsigned int IPT_g_ulSequenceAnalyseNumber;

float PS2SQRTF(float x);
unsigned long INO_PC_ulGetHistoricRecordFirstDword(struct stDevice* pDevice, short wHistoryNum);
unsigned short INO_fn_uwJoyPreviousDirections(struct stDevice* _hDev);
unsigned char IPT_fn_bIsKeyWordValid_ActionInvalidated(struct IPT_tdstKeyWordElement_* _hKeyWordElement);
unsigned char IPT_fn_bIsKeyWordValid_ActionJustInvalidated(struct IPT_tdstKeyWordElement_* _hKeyWordElement);
unsigned char IPT_fn_bIsKeyWordValid_ActionJustValidated(struct IPT_tdstKeyWordElement_* _hKeyWordElement);
unsigned char IPT_fn_bIsKeyWordValid_ActionValidated(struct IPT_tdstKeyWordElement_* _hKeyWordElement);
unsigned char IPT_fn_bIsKeyWordValid_And(struct IPT_tdstKeyWordElement_* _hKeyWordElement);
unsigned char IPT_fn_bIsKeyWordValid_JoystickAngularValue(struct IPT_tdstKeyWordElement_* _hKeyWordElement);
unsigned char IPT_fn_bIsKeyWordValid_JoystickAxeValue(struct IPT_tdstKeyWordElement_* _hKeyWordElement);
unsigned char IPT_fn_bIsKeyWordValid_JoystickCorrectedNormValue(struct IPT_tdstKeyWordElement_* _hKeyWordElement);
unsigned char IPT_fn_bIsKeyWordValid_JoystickJustPressed(struct IPT_tdstKeyWordElement_* _hKeyWordElement);
unsigned char IPT_fn_bIsKeyWordValid_JoystickJustReleased(struct IPT_tdstKeyWordElement_* _hKeyWordElement);
unsigned char IPT_fn_bIsKeyWordValid_JoystickOrPadJustPressed(struct IPT_tdstKeyWordElement_* _hKeyWordElement);
unsigned char IPT_fn_bIsKeyWordValid_JoystickOrPadJustReleased(struct IPT_tdstKeyWordElement_* _hKeyWordElement);
unsigned char IPT_fn_bIsKeyWordValid_JoystickOrPadPressed(struct IPT_tdstKeyWordElement_* _hKeyWordElement);
unsigned char IPT_fn_bIsKeyWordValid_JoystickOrPadReleased(struct IPT_tdstKeyWordElement_* _hKeyWordElement);
unsigned char IPT_fn_bIsKeyWordValid_JoystickPressed(struct IPT_tdstKeyWordElement_* _hKeyWordElement);
unsigned char IPT_fn_bIsKeyWordValid_JoystickReleased(struct IPT_tdstKeyWordElement_* _hKeyWordElement);
unsigned char IPT_fn_bIsKeyWordValid_JoystickTrueNormValue(struct IPT_tdstKeyWordElement_* _hKeyWordElement);
unsigned char IPT_fn_bIsKeyWordValid_Not(struct IPT_tdstKeyWordElement_* _hKeyWordElement);
unsigned char IPT_fn_bIsKeyWordValid_Or(struct IPT_tdstKeyWordElement_* _hKeyWordElement);
unsigned char IPT_fn_bIsKeyWordValid_PadJustPressed(struct IPT_tdstKeyWordElement_* _hKeyWordElement);
unsigned char IPT_fn_bIsKeyWordValid_PadJustReleased(struct IPT_tdstKeyWordElement_* _hKeyWordElement);
unsigned char IPT_fn_bIsKeyWordValid_PadPressed(struct IPT_tdstKeyWordElement_* _hKeyWordElement);
unsigned char IPT_fn_bIsKeyWordValid_PadReleased(struct IPT_tdstKeyWordElement_* _hKeyWordElement);
unsigned char IPT_fn_bIsKeyWordValid_Sequence(struct IPT_tdstKeyWordElement_* _hKeyWordElement);
unsigned char IPT_fn_bIsKeyWordValid_SequencePad(struct IPT_tdstKeyWordElement_* _hKeyWordElement);
unsigned char IPT_fn_bIsKeyWordValid_SequencePadEnd(struct IPT_tdstKeyWordElement_* _hKeyWordElement);
float atan2f(float y, float x);

#endif
