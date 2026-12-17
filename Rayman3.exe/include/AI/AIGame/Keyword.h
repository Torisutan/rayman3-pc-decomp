#ifndef __AI_AIGAME_KEYWORD_H__
#define __AI_AIGAME_KEYWORD_H__

struct HIE_tdstSuperObject_;
struct tdstGetSetParam_;
struct tdstNodeInterpret_;

extern char gcSimulateNotU64;
extern char gcSimulateRelease;
extern int iNumWhile;

struct tdstNodeInterpret_* fn_p_stBeginWhileKeyWord(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue);
struct tdstNodeInterpret_* fn_p_stCapsNullKeyWord(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue);
struct tdstNodeInterpret_* fn_p_stElseKeyWord(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue);
struct tdstNodeInterpret_* fn_p_stEmptyTextKeyWord(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue);
struct tdstNodeInterpret_* fn_p_stEndWhileKeyWord(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stEngineGotoKeyWord(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue);
struct tdstNodeInterpret_* fn_p_stIfDebug(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue);
struct tdstNodeInterpret_* fn_p_stIfKeyWord(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue);
struct tdstNodeInterpret_* fn_p_stIfNotU64(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue);
struct tdstNodeInterpret_* fn_p_stMainActorKeyWord(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue);
struct tdstNodeInterpret_* fn_p_stMeKeyWord(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue);
struct tdstNodeInterpret_* fn_p_stNoActionKeyWord(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue);
struct tdstNodeInterpret_* fn_p_stNoGMTKeyWord(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue);
struct tdstNodeInterpret_* fn_p_stNoGraphKeyWord(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue);
struct tdstNodeInterpret_* fn_p_stNoInputKeyWord(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue);
struct tdstNodeInterpret_* fn_p_stNoSOLinksWord(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue);
struct tdstNodeInterpret_* fn_p_stNoSoundEventKeyWord(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue);
struct tdstNodeInterpret_* fn_p_stNoSuperObjectKeyWord(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue);
struct tdstNodeInterpret_* fn_p_stNoVMTKeyWord(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue);
struct tdstNodeInterpret_* fn_p_stNobodyKeyWord(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue);
struct tdstNodeInterpret_* fn_p_stNowhereKeyWord(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue);
struct tdstNodeInterpret_* fn_p_stSkipWhile(struct tdstNodeInterpret_* p_stTreeInit);
struct tdstNodeInterpret_* fn_p_stThenKeyWord(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue);
struct tdstNodeInterpret_* fn_p_stWhileKeyWord(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue);

#endif
