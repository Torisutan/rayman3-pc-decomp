#ifndef __IPT_IPT_KWAN_H__
#define __IPT_IPT_KWAN_H__

struct IPT_tdstEntryElement_;
struct IPT_tdstKeyWordElement_;
struct stDevCaps;
struct stDevState;

struct stDevice {
    unsigned short m_uwType;
    unsigned short m_uwSubType;
    struct stDevCaps *m_p_stCaps;
    struct stDevState *m_p_stState;
    unsigned long m_ulLastTimeCount;
    short m_wHistoricSize;
    short m_wHistoricHead;
    short m_wRecordNumber;
    void *m_pvHistoric;
    short (*m_pfnRead)(struct stDevice*);
};

extern struct IPT_tdstKeyWordElement_* IPT_g_hNextParameter;
extern unsigned int IPT_g_ulPadAndJoyButtonFlag[16];
extern struct IPT_tdstEntryElement_* g_h_ActualEntryInput;
extern float IPT_g_fNormCorrectionTable[46];
extern unsigned int IPT_g_ulSequenceAnalyseNumber;
extern unsigned char (*IPT_p_fn_bIsKeyWordValid[IPT_E_NumberOfKeyWord & 0x00ff])(struct IPT_tdstKeyWordElement_*);

float PS2SQRTF(float x);
unsigned long INO_PC_ulGetHistoricRecordFirstDword(struct stDevice* pDevice, short wHistoryNum);
unsigned short INO_PC_uwGetHistoricRecordSecondWord(struct stDevice* pDevice, short wHistoryNum);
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

unsigned char IPT_fn_bIsKeyWordValid(struct IPT_tdstKeyWordElement_* _hKeyWordElement);
unsigned char IPT_fn_bIsKeyWordValid_And(struct IPT_tdstKeyWordElement_* _hKeyWordElement);
unsigned char IPT_fn_bIsKeyWordValid_Or(struct IPT_tdstKeyWordElement_* _hKeyWordElement);
unsigned char IPT_fn_bIsKeyWordValid_Not(struct IPT_tdstKeyWordElement_* _hKeyWordElement);
unsigned char IPT_fn_bIsKeyWordValid_KeyJustPressed(struct IPT_tdstKeyWordElement_* _hKeyWordElement);
unsigned char IPT_fn_bIsKeyWordValid_KeyJustReleased(struct IPT_tdstKeyWordElement_* _hKeyWordElement);
unsigned char IPT_fn_bIsKeyWordValid_KeyPressed(struct IPT_tdstKeyWordElement_* _hKeyWordElement);
unsigned char IPT_fn_bIsKeyWordValid_KeyReleased(struct IPT_tdstKeyWordElement_* _hKeyWordElement);
unsigned char IPT_fn_bIsKeyWordValid_PadJustPressed(struct IPT_tdstKeyWordElement_* _hKeyWordElement);
unsigned char IPT_fn_bIsKeyWordValid_PadJustReleased(struct IPT_tdstKeyWordElement_* _hKeyWordElement);
unsigned char IPT_fn_bIsKeyWordValid_PadPressed(struct IPT_tdstKeyWordElement_* _hKeyWordElement);
unsigned char IPT_fn_bIsKeyWordValid_PadReleased(struct IPT_tdstKeyWordElement_* _hKeyWordElement);
unsigned char IPT_fn_bIsKeyWordValid_JoystickAxeValue(struct IPT_tdstKeyWordElement_* _hKeyWordElement);
unsigned char IPT_fn_bIsKeyWordValid_JoystickAngularValue(struct IPT_tdstKeyWordElement_* _hKeyWordElement);
unsigned char IPT_fn_bIsKeyWordValid_JoystickTrueNormValue(struct IPT_tdstKeyWordElement_* _hKeyWordElement);
unsigned char IPT_fn_bIsKeyWordValid_JoystickCorrectedNormValue(struct IPT_tdstKeyWordElement_* _hKeyWordElement);
unsigned char IPT_fn_bIsKeyWordValid_JoystickJustPressed(struct IPT_tdstKeyWordElement_* _hKeyWordElement);
unsigned char IPT_fn_bIsKeyWordValid_JoystickJustReleased(struct IPT_tdstKeyWordElement_* _hKeyWordElement);
unsigned char IPT_fn_bIsKeyWordValid_JoystickPressed(struct IPT_tdstKeyWordElement_* _hKeyWordElement);
unsigned char IPT_fn_bIsKeyWordValid_JoystickReleased(struct IPT_tdstKeyWordElement_* _hKeyWordElement);
unsigned char IPT_fn_bIsKeyWordValid_JoystickOrPadJustPressed(struct IPT_tdstKeyWordElement_* _hKeyWordElement);
unsigned char IPT_fn_bIsKeyWordValid_JoystickOrPadJustReleased(struct IPT_tdstKeyWordElement_* _hKeyWordElement);
unsigned char IPT_fn_bIsKeyWordValid_JoystickOrPadPressed(struct IPT_tdstKeyWordElement_* _hKeyWordElement);
unsigned char IPT_fn_bIsKeyWordValid_JoystickOrPadReleased(struct IPT_tdstKeyWordElement_* _hKeyWordElement);
unsigned char IPT_fn_bIsKeyWordValid_ActionJustValidated(struct IPT_tdstKeyWordElement_* _hKeyWordElement);
unsigned char IPT_fn_bIsKeyWordValid_ActionValidated(struct IPT_tdstKeyWordElement_* _hKeyWordElement);
unsigned char IPT_fn_bIsKeyWordValid_ActionJustInvalidated(struct IPT_tdstKeyWordElement_* _hKeyWordElement);
unsigned char IPT_fn_bIsKeyWordValid_ActionInvalidated(struct IPT_tdstKeyWordElement_* _hKeyWordElement);
unsigned char IPT_fn_bIsKeyWordValid_Sequence(struct IPT_tdstKeyWordElement_* _hKeyWordElement);
unsigned char IPT_fn_bIsKeyWordValid_SequenceKey(struct IPT_tdstKeyWordElement_* _hKeyWordElement);
unsigned char IPT_fn_bIsKeyWordValid_SequenceKeyEnd(struct IPT_tdstKeyWordElement_* _hKeyWordElement);
unsigned char IPT_fn_bIsKeyWordValid_SequencePad(struct IPT_tdstKeyWordElement_* _hKeyWordElement);
unsigned char IPT_fn_bIsKeyWordValid_SequencePadEnd(struct IPT_tdstKeyWordElement_* _hKeyWordElement);
unsigned char IPT_fn_bIsKeyWordValid_MouseAxeValue(struct IPT_tdstKeyWordElement_* _hKeyWordElement);
unsigned char IPT_fn_bIsKeyWordValid_MouseAxePosition(struct IPT_tdstKeyWordElement_* _hKeyWordElement);
unsigned char IPT_fn_bIsKeyWordValid_MouseJustPressed(struct IPT_tdstKeyWordElement_* _hKeyWordElement);
unsigned char IPT_fn_bIsKeyWordValid_MouseJustReleased(struct IPT_tdstKeyWordElement_* _hKeyWordElement);
unsigned char IPT_fn_bIsKeyWordValid_MousePressed(struct IPT_tdstKeyWordElement_* _hKeyWordElement);

#endif
