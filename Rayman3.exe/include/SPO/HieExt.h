#ifndef __SPO_HIEEXT_H__
#define __SPO_HIEEXT_H__

#define HIE_M_ForEachMovingChildOf(_hSprObj,_hChild,_hNextChild,_i) \
for														\
(														\
	(_i)=0,(_hChild)=HIE_fn_hGetSuperObjectFirstChild(_hSprObj),(_hNextChild)=HIE_fn_hForceGetSuperObjectNextBrother(_hChild);		\
	HIE_fn_bIsSuperObjectValid(_hChild);									\
	(_i)++,(_hChild)=(_hNextChild),(_hNextChild)=HIE_fn_hForceGetSuperObjectNextBrother(_hChild)			\
)

#endif
