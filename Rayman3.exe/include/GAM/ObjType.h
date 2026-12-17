#ifndef __GAM_OBJTYPE_H__
#define __GAM_OBJTYPE_H__

struct HIE_tdstSuperObject_;

struct LST2_tdstAnchorTotdhHandleToObjectTypeElementDyn {
    struct tdstObjectTypeElement_* hFirstElementDyn;
    struct tdstObjectTypeElement_* hLastElementDyn;
    int lNumberOfElementsDyn;
};

struct tdstObjectTypeElement_ {
    struct tdstObjectTypeElement_* hNextBrotherDyn;
    struct tdstObjectTypeElement_* hPrevBrotherDyn;
    struct LST2_tdstAnchorTotdhHandleToObjectTypeElementDyn* hFatherDyn;
    int szName;
    unsigned char ucElementPriority;
    unsigned char ucPermanentId;
};

struct tdstObjectType_ {
    struct LST2_tdstAnchorTotdhHandleToObjectTypeElementDyn hFamilyType;
    struct LST2_tdstAnchorTotdhHandleToObjectTypeElementDyn hModelType;
    struct LST2_tdstAnchorTotdhHandleToObjectTypeElementDyn hPersonalType;
};

extern struct tdstObjectType_ g_stObjectTypes;

int fn_otFindFamilyTypeOfFamilyTypeName(char* szType);
char* fn_szFindModelTypeNameOfModelType(int otType);
char* fn_szFindPersonalTypeNameOfPersonalType(int otType);
unsigned char fn_ucFindFamilyIdOfFamilyType(int otType);
unsigned char fn_ucFindPersonalIdOfPersonalType(int otType);
void fn_vExchangeTwoObjectsInCurrentObjectsTable(struct HIE_tdstSuperObject_* p_stSuperObject, unsigned short w_ObjectA, unsigned short w_ObjectB);

#endif
