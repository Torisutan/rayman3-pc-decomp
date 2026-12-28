#include "AI.h"

typedef struct tdstNodeInterpret_ *(*tdp_fn_p_stKeyWordFunctionPtr)(struct HIE_tdstSuperObject_ *, struct tdstNodeInterpret_ *, struct tdstGetSetParam_ *);

struct tdstKeyWordEntry_ {
    tdp_fn_p_stKeyWordFunctionPtr p_fn_p_stKeyWordFunction;
};

struct tdstKeyWordEntry_ a_stKeyWordTable[eNbKeyWord] =
{
    { fn_p_stIfKeyWord },
    { fn_p_stIfKeyWord },
    { fn_p_stIfKeyWord },
    { fn_p_stIfKeyWord },
    { fn_p_stIfKeyWord },
    { fn_p_stIfKeyWord },
    { fn_p_stIfKeyWord },
    { fn_p_stIfKeyWord },
    { fn_p_stIfKeyWord },
    { fn_p_stIfKeyWord },
    { fn_p_stIfKeyWord },
    { fn_p_stIfKeyWord },
    { fn_p_stIfKeyWord },
    { fn_p_stIfKeyWord },
    { fn_p_stIfDebug },
    { fn_p_stIfNotU64 },
    { fn_p_stThenKeyWord },
    { fn_p_stElseKeyWord },
    { fn_p_stEngineGotoKeyWord },
    { fn_p_stMeKeyWord },
    { fn_p_stMainActorKeyWord },
    { fn_p_stNobodyKeyWord },
    { fn_p_stNoInputKeyWord },
    { fn_p_stNoSoundEventKeyWord },
    { fn_p_stNoSoundEventKeyWord },
    { fn_p_stNoSuperObjectKeyWord },
    { fn_p_stNowhereKeyWord },
    { fn_p_stNoSOLinksWord },
    { fn_p_stEmptyTextKeyWord },
    { fn_p_stCapsNullKeyWord },
    { fn_p_stNoGraphKeyWord },
    { fn_p_stNoActionKeyWord },
    { fn_p_stNoGMTKeyWord },
    { fn_p_stNoVMTKeyWord },
    { fn_p_stWhileKeyWord },
    { fn_p_stBeginWhileKeyWord },
    { fn_p_stEndWhileKeyWord },
};

tdp_fn_p_stKeyWordFunctionPtr fn_p_fn_pGetKeyWordFunctionPtr(enum tdeKeyWordId_ eKeyWordId)
{
    return a_stKeyWordTable[eKeyWordId].p_fn_p_stKeyWordFunction;
}
