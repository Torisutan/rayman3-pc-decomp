#include <stddef.h>
#include "AI.h"
#include "GAM.h"
#include "SCT.h"
#include "AI/AIBase/AIMacros.h"

struct tdstNodeInterpret_* CAM_fn_p_stIs(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, int* p_lValue)
{
    struct HIE_tdstSuperObject_* hCamera;
    struct tdstCineinfo_* hCineInfo;
    struct tdstInternalStructurCineinfo_* hIntCineInfo;
    struct tdstGetSetParam_ stValue;
    int lCurrentValue;
    enum tdeCondId_ eCondId;

    eCondId = (p_stTree - 1)->uDummy.uId.eCondId;
    fn_vGetUltraOperatorPerso(fn_ucGetConditionUltraOperator(eCondId), p_SuperObjPerso, &hCamera);
    hCineInfo = hCamera->hLinkedObject.p_stCharacter->h_Cineinfo;

    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
    lCurrentValue = stValue.uDummy.uParam.lValue;
    if (lCurrentValue == 1)
    {
        if (hCineInfo->ucVolIAFlags & 1)
            hIntCineInfo = hCineInfo->hWork;
        else
            hIntCineInfo = hCineInfo->hCurrent;
    }
    else if (lCurrentValue == -1)
    {
        hIntCineInfo = hCineInfo->hInit;
    }
    else
    {
        if (hCineInfo->ucPerIAFlags & 2)
            hIntCineInfo = hCineInfo->hVisibility;
        else
            hIntCineInfo = hCineInfo->hCurrent;
    }

    switch (eCondId)
    {
    case eCond_Cam_IsActive:
        *p_lValue = hIntCineInfo->bIsActive;
        return p_stTree;
    case eCond_Cam_IsViewportOwner:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
        *p_lValue = (stValue.uDummy.uParam.ulValue == hIntCineInfo->eTypeOfViewport);
        return p_stTree;
    case eCond_Cam_IsFlagNoDynamicTarget:
        *p_lValue = hIntCineInfo->uwIAFlags & 0x1;
        return p_stTree;
    case eCond_Cam_IsFlagNoAverageMoveTgtPerso:
        *p_lValue = hIntCineInfo->uwIAFlags & 0x2;
        return p_stTree;
    case eCond_Cam_IsFlagNoParseCutAngle:
        *p_lValue = hIntCineInfo->uwIAFlags & 0x4;
        return p_stTree;
    case eCond_Cam_IsFlagNoVisibility:
        *p_lValue = hIntCineInfo->uwIAFlags & 0x8;
        return p_stTree;
    case eCond_Cam_IsFlagNoVisibilityWithDynHie:
        *p_lValue = hIntCineInfo->uwIAFlags & 0x10;
        return p_stTree;
    case eCond_Cam_IsFlagNoDynChangeTheta:
        *p_lValue = hIntCineInfo->uwIAFlags & 0x20;
        return p_stTree;
    case eCond_Cam_IsFlagNoShiftUntilPosReached:
        *p_lValue = hIntCineInfo->uwIAFlags & 0x40;
        return p_stTree;
    case eCond_Cam_IsFlagNoDynSpeed:
        *p_lValue = hIntCineInfo->uwIAFlags & 0x80;
        return p_stTree;
    case eCond_Cam_IsFlagNoLinearParsing:
        *p_lValue = hIntCineInfo->uwDNMFlags & 0x1;
        return p_stTree;
    case eCond_Cam_IsFlagNoLinearInertia:
        *p_lValue = hIntCineInfo->uwDNMFlags & 0x2;
        return p_stTree;
    case eCond_Cam_IsFlagNoAngularParsing:
        *p_lValue = hIntCineInfo->uwDNMFlags & 0x4;
        return p_stTree;
    case eCond_Cam_IsFlagNoAngularInertia:
        *p_lValue = hIntCineInfo->uwDNMFlags & 0x8;
        return p_stTree;
    case eCond_Cam_IsFlagNoTargetParsing:
        *p_lValue = hIntCineInfo->uwDNMFlags & 0x10;
        return p_stTree;
    case eCond_Cam_IsFlagNoTargetInertia:
        *p_lValue = hIntCineInfo->uwDNMFlags & 0x20;
        return p_stTree;
    case eCond_Cam_IsFlagNoObstacle:
        *p_lValue = hIntCineInfo->uwDNMFlags & 0x40;
        return p_stTree;
    case eCond_Cam_IsFlagFixedOrientation:
        *p_lValue = hIntCineInfo->uwDNMFlags & 0x80;
        return p_stTree;

    case eCond_Cam_IsFlagForcedTarget:
        *p_lValue = hIntCineInfo->uwIAFlags & 0x1000;
        return p_stTree;
    case eCond_Cam_IsFlagForcedAxis:
        *p_lValue = hIntCineInfo->uwIAFlags & 0x4000;
        return p_stTree;
    case eCond_Cam_IsFlagForcedPosition:
        *p_lValue = hIntCineInfo->uwIAFlags & 0x2000;
        return p_stTree;
    }
    fn_vOnAIErm_M_UpdateLastError(43, NULL);
    return p_stTree;
}
