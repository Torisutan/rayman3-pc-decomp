#ifndef __GAM_FAMILY_H__
#define __GAM_FAMILY_H__

#include "acp_base.h"

struct COL_tdstBoundingSphere_;
struct tdstObjectsTablesList_;
struct tdstState_;
struct tdstSubAnim_;

struct LST2_tdstAnchorTotdxHandleToFamilyListDyn {
    struct tdstFamilyList_* hFirstElementDyn;
    struct tdstFamilyList_* hLastElementDyn;
    int lNumberOfElementsDyn;
};

struct LST2_tdstAnchorTotdxHandleToObjectsTablesListOpt {
    struct tdstObjectsTablesList_* hFirstElementSLk;
    struct tdstObjectsTablesList_* hLastElementSLk;
    int lNumberOfElementsSLk;
};

struct LST2_tdstAnchorTotdxHandleToStateOpt {
    struct tdstState_* hFirstElementSLk;
    struct tdstState_* hLastElementSLk;
    int lNumberOfElementsSLk;
};

struct LST2_tdstAnchorTotdxHandleToSubAnimOpt {
    struct tdstSubAnim_* hFirstElementSLk;
    struct tdstSubAnim_* hLastElementSLk;
    int lNumberOfElementsSLk;
};

struct tdstFamilyList_ {
    struct tdstFamilyList_* hNextBrotherDyn;
    struct tdstFamilyList_* hPrevBrotherDyn;
    struct LST2_tdstAnchorTotdxHandleToFamilyListDyn* hFatherDyn;
    int otObjectFamilyType;
    struct LST2_tdstAnchorTotdxHandleToStateOpt hForStateArray;
    struct LST2_tdstAnchorTotdxHandleToSubAnimOpt hForSubAnimArray;
    struct tdstObjectsTablesList_* h_DefaultObjectsTable;
    struct LST2_tdstAnchorTotdxHandleToObjectsTablesListOpt hForObjectsTablesList;
    struct COL_tdstBoundingSphere_* hBoundingSphere;
    struct tdstLipsSynchValue_* ax_stLipsSynchValues;
    unsigned int ulNumberLipSynchValues;
    unsigned int ulLipsChannel;
    unsigned int ulNumberOfChannels;
    unsigned char ucPriority;
    unsigned char ucOptimized;
    unsigned char ucStorageBank;
    unsigned char ucProperties;
};

struct tdstLipsSynchValue_ {
    char cCode;
    float xX;
    float xY;
    float xZ;
};

unsigned char fn_bGetFamilyProperty(struct tdstFamilyList_* h_Family, unsigned char ucPropertyMask);
struct tdstObjectsTablesList_* fn_hGetObjectsTableOfFamilyByIndex(struct tdstFamilyList_* _hFamily, ACP_tdxIndex _xIndex);
void fn_vDesinitFamilyStructureForPriority(unsigned char ucPriority);
void fn_vEmptyFunction2(void);
struct COL_tdstBoundingSphere_* fn_vGetBoundingVolumeOfFamily(struct tdstFamilyList_* h_Family);
void fn_vLastDesinitFamilyStructure(void);

#endif
