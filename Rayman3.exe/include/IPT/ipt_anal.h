#ifndef __IPT_IPT_ANAL_H__
#define __IPT_IPT_ANAL_H__

#include "acp_base.h"

struct IPT_tdstEntryElement_;

#define IPT_E_PadLastButton 43

ACP_tdxBool IPT_fn_bAButtonPadJustPressed(void);
ACP_tdxBool IPT_fn_bAKeyJustPressed(void);
unsigned char IPT_fn_bIsEntryActionValid(struct IPT_tdstEntryElement_* _hEntryElement);
unsigned char IPT_fn_bIsInvalidated(struct IPT_tdstEntryElement_* _hEntryElement);
unsigned char IPT_fn_bIsJustInvalidated(struct IPT_tdstEntryElement_* _hEntryElement);
unsigned char IPT_fn_bIsJustValidated(struct IPT_tdstEntryElement_* _hEntryElement);
unsigned char IPT_fn_bIsValidated(struct IPT_tdstEntryElement_* _hEntryElement);
float IPT_fn_xGetAnalogicValue(struct IPT_tdstEntryElement_* _hEntryElement);

#endif
