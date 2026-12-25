#ifndef __SPO_HIEDEF_H__
#define __SPO_HIEDEF_H__

#define HIE_C_InvalidSuperObject ((struct HIE_tdstSuperObject_ *)0)
#define HIE_C_lCounterNotValid -1
#define HIE_M_ForEachChildOf(_hSprObj,_hChild,_i) LST2_M_DynamicForEachElementOf(_hSprObj,_hChild,_i)
#define HIE_M_hFirstChild(_hParent) LST2_M_DynamicGetFirstElement(_hParent)
#define HIE_M_hGetSuperObjectFather(_hSprObj) LST2_M_DynamicGetFather(_hSprObj)
#define HIE_M_hNextChild(_hBrother) LST2_M_DynamicGetNextElement(_hBrother)
#define HIE_M_lGetNumberOfChildren(_hSprObj) LST2_M_DynamicGetNumberOfElements(_hSprObj)
#define HIE_M_vAddHead(_hNewFather, _hSprObj) LST2_M_DynamicAddHead(_hNewFather, _hSprObj)
#define HIE_M_vAddTail(_hNewFather, _hSprObj) LST2_M_DynamicAddTail(_hNewFather, _hSprObj)
#define HIE_M_vIsolate(_hSprObj) LST2_M_DynamicIsolate(_hSprObj)
#define HIE_M_vSetSuperObjectMember(_hSprObj,_member,_value) {(_hSprObj)->_member=(_value);}
#define HIE_M_xGetSuperObjectMember(_hSprObj,_member) ((_hSprObj)->_member)

#endif
