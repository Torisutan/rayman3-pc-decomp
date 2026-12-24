#include "MMG.h"
#include "HMU.h"
#include "GAM.h"
#include "ERM.h"

void * fn_p_vStaRealloc (void *p_vMmgBlock, unsigned long ulSize, unsigned char ucChannel);

#define C_FirstFreeValueForBlockWithoutFree ((char *)0XFFFFFFFF)
#define C_uaCleanKey (0XAAAAAAAA)
#define C_uaCleanKeyForBlockWithoutFree (0XAA)
#define C_ucFreeHeaderSize (2)
struct tdstInformationHeaderOfBolckWithoutFree_{
        unsigned char ucBoundededHeaderSize;
        unsigned char ucAlignment;
        unsigned char ucMode;
};

#define C_ucMallocFooterSize (0)

struct tdstGeneralChannelsInfo_{
	unsigned char ucNbchannelUsed;
	unsigned char ucMAxNbChannel;
	struct tdstChannelInfo_ * d_stTabChannelInfo;
};
__CPAMMG_EXTERN struct tdstGeneralChannelsInfo_ g_stGeneralChannelInfo;
struct tdstChannelInfo_{
	unsigned long ulThreadId;
	unsigned char ucGroupId;
};
#define CPA_MALLOC(size)	GlobalAlloc(GMEM_FIXED,size)
CRITICAL_SECTION g_csMmg;
struct tdstCurrentModeInfo_{
        unsigned char ucModuleId;
        unsigned char ucMode;
        void *p_vTdstBlockInfoOrTdstDynInfo;
};

#define CPA_FREE(ptr)		GlobalFree(ptr)
struct tdstBlockInfoPriv_{
        char * p_cBeginBlock;
        char * p_cEndBlock;
        char * p_cFirstFree;
        char * p_cMaxMem;
};

#define C_ucMallocHeaderSize (1)

#define C_TypeOfOverflowCheckKeyForBlockWithoutFree unsigned long
#define C_ulOverflowCheckKey				(0XE123456E)







void __cdecl Mmg_fn_vFirstInitMmgModule(unsigned char ucMaxNbChannel);

void Mmg_fn_vWriteOverflowCheckKey (char * p_cTarget){
		char * p_cScan;
		char * p_cSource;
		unsigned long ulOverflowCheckKey = C_ulOverflowCheckKey;


		for (p_cScan = p_cTarget, p_cSource = (char*) (&ulOverflowCheckKey);
				p_cScan < p_cTarget+sizeof (C_TypeOfOverflowCheckKeyForBlockWithoutFree);
				p_cScan++, p_cSource++){
			*p_cScan = *p_cSource;
		}
}

char Mmg_fn_b_cIsItEqualToOverflowCheckKey (char * p_cTarget){
		char * p_cScan;
		char * p_cSource;
		unsigned long ulOverflowCheckKey = C_ulOverflowCheckKey;


		for (p_cScan = p_cTarget, p_cSource = (char*) (&ulOverflowCheckKey);
				p_cScan < p_cTarget+sizeof (C_TypeOfOverflowCheckKeyForBlockWithoutFree);
				p_cScan++, p_cSource++){
			if (*p_cScan != *p_cSource) break;
		}
		return ((char) (p_cScan == p_cTarget+sizeof (C_TypeOfOverflowCheckKeyForBlockWithoutFree)));
}

void Mmg_fn_vInitSpecificBlock (unsigned char _ucBlockId, unsigned char _ucModuleId,
                                struct tdstBlockInfoPriv_ *_p_stMyBlocksInfo, unsigned long _ulSize,
                                unsigned long _ulMaxNbStaticMalloc, unsigned char _ucAlignment,
                                unsigned char _ucMode)
{
#if defined(NITRO) && defined(NITRO_USE_SINGLE_HEAP)
#pragma message("TBD")



	return;
#else

        char * p_cBegin;
        unsigned long ulI;
        unitAlloc * p_uaPtr;
		struct tdstBlockInfoPriv_ *p_stMyBlockInfo = _p_stMyBlocksInfo+_ucBlockId;
		unsigned char ucAlignment;
#ifdef __FATAL_ERR_MMG__
#ifdef __ERROR_STRINGS__
		char szErrTxt[C_ucSizeOfErrTxt];
#else
		char * szErrTxt = NULL;
#endif
#endif

		if (!(_ucMode & C_BlockWithoutFreeFlag)){
			ucAlignment = C_uwAllocSize;
		}
		else {
#if defined(U64) || defined(NITRO)
			M_PrintfN64(("initBlock align = %d\n", _ucAlignment));
#endif
			ucAlignment = _ucAlignment;
#ifdef D_CheckSystemForBlockWithoutFree
			Mmg_M_BigBoundSize (_ulSize, ucAlignment);
			_ulSize+=sizeof(struct tdstInformationHeaderOfBolckWithoutFree_);
#endif
		}

#ifdef __DEBUG_MALLOC_MODE__
#ifdef __FATAL_ERR_MMG__
		if (p_stMyBlockInfo == NULL){
#ifdef __ERROR_STRINGS__
			sprintf (szErrTxt, "You have called 'Mmg_fn_vInitBlock' function\nfor the block #%d in [", _ucBlockId);
			Erm_M_GetModuleInformation(szErrTxt+strlen(szErrTxt), _ucModuleId);
			sprintf (szErrTxt+strlen(szErrTxt), "].\nAre you sure to have well call 'Mmg_M_InitMmg' for it ?\n");
			Mmg_M_UpdateLastError(E_uwMmgPbInvalidBlock, szErrTxt);
#else
			Mmg_M_UpdateLastError(E_uwMmgPbInvalidBlock, NULL);
#endif
		}
		if (p_stMyBlockInfo->p_cBeginBlock != C_p_cBlockNotValidKey){
#ifdef __ERROR_STRINGS__
			sprintf (szErrTxt, "You have called 'Mmg_fn_vInitBlock' function\nfor the block #%d in [", _ucBlockId);
			Erm_M_GetModuleInformation(szErrTxt+strlen(szErrTxt), _ucModuleId);
			sprintf (szErrTxt+strlen(szErrTxt), "].\nBut the 'p_cBeginBlock' field is equal to 0X%X (and not 0X%X like expected)\n",
				p_stMyBlockInfo->p_cBeginBlock, C_p_cBlockNotValidKey);
			sprintf (szErrTxt+strlen(szErrTxt), "Do you try to initialized again a block for the second time ?!\n");
#endif
			Mmg_M_UpdateLastError(E_uwMmgPbInvalidBlock, szErrTxt);
		}
#endif
		p_stMyBlockInfo->ulMaxNbStaticMalloc = _ulMaxNbStaticMalloc;
		p_stMyBlockInfo->d_stMallocInfo = (struct tdstMallocInfo_ *) CPA_MALLOC (sizeof (struct tdstMallocInfo_)*_ulMaxNbStaticMalloc);
		if (p_stMyBlockInfo->d_stMallocInfo == NULL){
#ifdef __ERROR_STRINGS__
			sprintf (szErrTxt, "The d_stMallocInfo of the BlockInfo for the block #%d of the module #%d [", _ucBlockId, _ucModuleId);
			Erm_M_GetModuleInformation(szErrTxt+strlen(szErrTxt), _ucModuleId);
			sprintf (szErrTxt+strlen(szErrTxt), "] is not allocated");
			Mmg_M_UpdateLastError(E_uwMmgPbInInitBlock, szErrTxt);
#else
			Mmg_M_UpdateLastError(E_uwMmgPbInInitBlock, NULL);
#endif
		}

#endif

		Mmg_M_BigBoundSize (_ulSize, ucAlignment);

#ifdef __ADD_PLACE_FOR_DEBUG_INFORMATION__
		if (!(_ucMode & C_BlockWithFreeFlag)){
			ulI = (_ulMaxNbStaticMalloc*(C_ucDebugInformationLoss<<C_uwShiftAllocSize));
			Mmg_M_BigBoundSize(ulI, C_uwAllocSize);
			_ulSize += ulI;
		}
#endif



        p_cBegin = (char *)CPA_MALLOC(_ulSize);


#ifdef __FATAL_ERR_MMG__
        ulI = (unsigned long) p_cBegin;


        Mmg_M_BigBoundSize (ulI, ucAlignment);

        if (p_cBegin != (char *) ulI){
#ifdef __ERROR_STRINGS__
			sprintf (szErrTxt, "Because 0X%X it's not multiple of %d", p_cBegin, ucAlignment);
#endif

#ifdef __DEBUG_MALLOC_MODE__
			Mmg_M_UpdateLastErrorWithModuleIdAnducModeReference(_ucModuleId, _ucBlockId, E_uwMmgPbAlignmentBlock, szErrTxt);
#else
			Mmg_M_UpdateLastError (E_uwMmgPbAlignmentBlock, szErrTxt);
#endif
        }
#endif

#ifdef __WARNING3_ERR_MMG__
        if (p_cBegin  == NULL){

#ifdef __DEBUG_MALLOC_MODE__
				Mmg_M_UpdateLastErrorWithModuleIdAnducModeReference(_ucModuleId, _ucBlockId, E_uwMmgPbAllocateBlock, NULL);
#else
				Mmg_M_UpdateLastError (E_uwMmgPbAllocateBlock, NULL);
#endif

        }
		else{
#endif


			p_stMyBlockInfo->p_cBeginBlock = p_cBegin;


			p_stMyBlockInfo->p_cEndBlock = p_cBegin + _ulSize - 1;
			if (!(_ucMode & C_BlockWithoutFreeFlag)){
				p_stMyBlockInfo->p_cFirstFree = p_cBegin;
				p_stMyBlockInfo->p_cMaxMem = p_cBegin;



				p_uaPtr = (unitAlloc *) p_cBegin ;
				*p_uaPtr = (unitAlloc) (_ulSize >> C_uwShiftAllocSize );
				*(p_uaPtr+1) = (unitAlloc) 0;

#ifdef __DEBUG_MALLOC_MODE__
				p_stMyBlockInfo->ulCountMallocBeforeMaxMem = 0;
				p_stMyBlockInfo->ulCountFreeBeforeMaxMem = 0;
				p_stMyBlockInfo->ulNbMalloc = 0;
				p_stMyBlockInfo->ulNbTotalMalloc = 0;
				p_stMyBlockInfo->uwNbFree = 0;
				p_stMyBlockInfo->ulNbTotalFree = 0;
				p_stMyBlockInfo->ulNbTotalRealloc = 0;




				for (p_uaPtr = ((unitAlloc*) (p_cBegin)) +C_ucFreeHeaderSize , _ulSize -= (ucAlignment<<1); _ulSize > 0; _ulSize= _ulSize - ucAlignment,p_uaPtr++) {
						*p_uaPtr = C_uaCleanKey;
				}
#else
				if (_ucMode & C_FillTheBlockWithCleanKeyFlag){
					for (p_uaPtr = ((unitAlloc*) (p_cBegin)) +C_ucFreeHeaderSize , _ulSize -= (ucAlignment<<1); _ulSize > 0; _ulSize= _ulSize - ucAlignment,p_uaPtr++) {
							*p_uaPtr = C_uaCleanKey;
					}
				}

#endif
			}

			else{
#ifdef D_CheckSystemForBlockWithoutFree

				unsigned long lTemporaryValue;

				struct tdstInformationHeaderOfBolckWithoutFree_ *p_stInfoBlockHeader;
				p_stMyBlockInfo->p_cMaxMem = p_cBegin+sizeof(struct tdstInformationHeaderOfBolckWithoutFree_);
				lTemporaryValue = (unsigned long)p_stMyBlockInfo->p_cMaxMem;
				Mmg_M_BigBoundSize (lTemporaryValue, ucAlignment);
				p_stMyBlockInfo->p_cMaxMem = (char*)lTemporaryValue;


				p_stMyBlockInfo->p_cMaxMem-=1;
#else D_CheckSystemForBlockWithoutFree
				p_stMyBlockInfo->p_cMaxMem = p_cBegin-1;
#endif

				p_stMyBlockInfo->p_cFirstFree = C_FirstFreeValueForBlockWithoutFree;

				if (_ucMode & C_FillTheBlockWithCleanKeyFlag){
					for (p_cBegin = p_stMyBlockInfo->p_cMaxMem+1; p_cBegin <= p_stMyBlockInfo->p_cEndBlock; p_cBegin++){
							*p_cBegin = (char)C_uaCleanKeyForBlockWithoutFree;
					}
				}

#ifdef D_CheckSystemForBlockWithoutFree
				p_stInfoBlockHeader = (struct tdstInformationHeaderOfBolckWithoutFree_*) p_stMyBlockInfo->p_cBeginBlock;

				ulI = sizeof(struct tdstInformationHeaderOfBolckWithoutFree_);
				Mmg_M_BigBoundSize (ulI, ucAlignment);
				p_stInfoBlockHeader->ucBoundededHeaderSize = (unsigned char) ulI;

				p_stInfoBlockHeader->ucAlignment = ucAlignment;
				p_stInfoBlockHeader->ucMode = _ucMode;


				if ((p_stMyBlockInfo->p_cEndBlock - p_stMyBlockInfo->p_cMaxMem)>= sizeof (C_TypeOfOverflowCheckKeyForBlockWithoutFree)){
					Mmg_fn_vWriteOverflowCheckKey(p_stMyBlockInfo->p_cMaxMem+1);
				}

#endif
			}

#ifdef __WARNING3_ERR_MMG__
		}
#endif

#endif

}

void Mmg_fn_vDeleteBlock (unsigned char ucBlockId, unsigned char ucModuleId, struct tdstBlockInfoPriv_ *p_stMyBlocksInfo){

#if defined(NITRO) && defined(NITRO_USE_SINGLE_HEAP)
#pragma message("TBD")



	return;
#else

		struct tdstBlockInfoPriv_ *p_stMyBlockInfo = p_stMyBlocksInfo+ucBlockId;

#ifdef __DEBUG_MALLOC_MODE__
#ifdef __FATAL_ERR_MMG__
		if (p_stMyBlockInfo->p_cBeginBlock == C_p_cBlockNotValidKey){
#ifdef __ERROR_STRINGS__
			char szErrTxt[C_ucSizeOfErrTxt];
			sprintf (szErrTxt, "You have called 'Mmg_fn_vDeleteBlock' function\nfor the block #%d in [", ucBlockId);
			Erm_M_GetModuleInformation(szErrTxt+strlen(szErrTxt), ucModuleId);
			sprintf (szErrTxt+strlen(szErrTxt), "].\nAre you sure to have well call 'Mmg_fn_vInitblock' for it ?\n");
			Mmg_M_UpdateLastError(E_uwMmgPbInvalidBlock, szErrTxt);
#else
			Mmg_M_UpdateLastError(E_uwMmgPbInvalidBlock, NULL);
#endif
		}
#endif
#endif

		CPA_FREE (p_stMyBlockInfo->p_cBeginBlock);
#ifdef __DEBUG_MALLOC_MODE__
		CPA_FREE (p_stMyBlockInfo->d_stMallocInfo);
		p_stMyBlockInfo->d_stMallocInfo = NULL;
#endif

		p_stMyBlockInfo->p_cBeginBlock = C_p_cBlockNotValidKey;

#endif

}

void * fn_p_vDynAlloc (unsigned long ulSize, unsigned char ucChannel){

        unitAlloc *p_uaMalloc;

        unsigned long ulMalloc;

        if (ulSize == 0){
                return NULL;
        }

		Mmg_MEnterCriticalSection();

        Mmg_M_BigBoundSize (ulSize, C_uwAllocSize);
        ulSize >>= C_uwShiftAllocSize;
        ulSize += (C_ucMallocHeaderSize + C_ucMallocFooterSize);



        p_uaMalloc = (unitAlloc *) CPA_MALLOC (ulSize<<C_uwShiftAllocSize);
        ulMalloc = (unsigned long) p_uaMalloc;


        Mmg_M_BigBoundSize (ulMalloc, C_uwAllocSize);
        if (p_uaMalloc != (unitAlloc *) ulMalloc){
			Mmg_M_UpdateLastErrorWithCurrentModeInfo (E_uwMmgPbDynAllacationAlignment, NULL, ucChannel);
        }

        if (p_uaMalloc == NULL){
			Mmg_M_UpdateLastErrorWithCurrentModeInfo (E_uwMmgPbDynAllacateMemory, NULL, ucChannel);
				Mmg_MLeaveCriticalSection();
                return (NULL);
        }



        *p_uaMalloc = (unitAlloc)ulSize;



		Mmg_MLeaveCriticalSection();
        return ( (void *) (p_uaMalloc + C_ucMallocHeaderSize) );

}

void fn_vDynFree (void *p_vMemBlock, unsigned char ucChannel)
{
	Mmg_MEnterCriticalSection();
	CPA_FREE (((unitAlloc *)p_vMemBlock) - C_ucMallocHeaderSize);
	Mmg_MLeaveCriticalSection();
}

void *__cdecl fn_p_vDynRealloc(void *p_vMemBlock, unsigned long ulSize, unsigned char ucChannel)
{
        unitAlloc *p_uaTmp, *p_uaSizeMalloc;
        long lDiffSize;

		Mmg_MEnterCriticalSection();

		{
			if (ulSize == 0){

					fn_vDynFree (p_vMemBlock, ucChannel);
					Mmg_MLeaveCriticalSection();
					return ((void * )0);
			}


			Mmg_M_BigBoundSize (ulSize, C_uwAllocSize);
			ulSize >>= C_uwShiftAllocSize;
			ulSize += (C_ucMallocHeaderSize + C_ucMallocFooterSize);

			p_uaSizeMalloc = ((unitAlloc *) p_vMemBlock) - C_ucMallocHeaderSize;
			lDiffSize = (long)(*p_uaSizeMalloc - ulSize);

			if (lDiffSize == 0){


					Mmg_MLeaveCriticalSection();
					return (p_vMemBlock);
			}
			else if (lDiffSize >0){



					ulSize -= (C_ucMallocHeaderSize + C_ucMallocFooterSize);
					ulSize <<= C_uwShiftAllocSize;

					p_uaTmp = (unitAlloc *) fn_p_vDynAlloc ((ulSize -(C_ucMallocHeaderSize + C_ucMallocFooterSize))<<C_uwShiftAllocSize, ucChannel);

					memcpy ((void *) p_uaTmp, p_vMemBlock, ((unsigned long)((*p_uaSizeMalloc - (unsigned long)lDiffSize - C_ucMallocFooterSize - C_ucMallocHeaderSize)))<< C_uwShiftAllocSize);

					fn_vDynFree (p_vMemBlock, ucChannel);

					Mmg_MLeaveCriticalSection();
					return ((void *) p_uaTmp);
			}
			else {


					lDiffSize = -lDiffSize;

					p_uaTmp = (unitAlloc *) fn_p_vDynAlloc ((ulSize -(C_ucMallocHeaderSize + C_ucMallocFooterSize))<<C_uwShiftAllocSize, ucChannel);

					memcpy ((void *) p_uaTmp, p_vMemBlock, (*p_uaSizeMalloc - C_ucMallocFooterSize - C_ucMallocHeaderSize)<< C_uwShiftAllocSize);

					fn_vDynFree (p_vMemBlock, ucChannel);

					Mmg_MLeaveCriticalSection();
					return ((void *) p_uaTmp);
			}
		}
}

void *__cdecl Mmg_fn_p_vGiveTheBeginingAddress(unsigned short uwModuleBlockId)
{
	unsigned char ucModuleId = uwModuleBlockId>>8;
	unsigned char ucBlockId = uwModuleBlockId & 0xFF;

	return (((struct tdstBlockInfo_ *)g_a_p_stMmgModuleBlocksInfo[ucModuleId])[ucBlockId].p_cBeginBlock);
}

unsigned char __cdecl Mmg_fn_ucGiveChannelId(unsigned long ulThreadId,
                                             unsigned char ucGroupId)
{
	unsigned char ucI= 1;
	unsigned char b_ucFound = C_ucFalse;
	struct tdstChannelInfo_ * p_stChannelInfo = g_stGeneralChannelInfo.d_stTabChannelInfo+1;

#ifdef __DEBUG_MALLOC_MODE__

	if (ucGroupId != C_ucMmgDefaultGroup) {
#ifdef __ERROR_STRINGS__
		char szErrTxt[C_ucSizeOfErrTxt];
		sprintf (szErrTxt, "You choose the group %d to obtain a channel",ucGroupId);
		Mmg_M_UpdateLastError(E_uwMmgInvalidGroup, szErrTxt);
#else
		Mmg_M_UpdateLastError(E_uwMmgInvalidGroup, NULL);
#endif
	}
#endif

	Mmg_MEnterCriticalSection();


	while((ucI < g_stGeneralChannelInfo.ucNbchannelUsed) &&
		  (!b_ucFound) &&
		  (p_stChannelInfo->ucGroupId == C_ucMmgDefaultGroup)) {
		if ((p_stChannelInfo->ulThreadId == ulThreadId) && (p_stChannelInfo->ucGroupId == ucGroupId)) {
			b_ucFound = C_ucTrue;
		}
		else {
			 ucI++;
			 p_stChannelInfo++;
		}
	}

	if (b_ucFound) {
		Mmg_MLeaveCriticalSection();
		return ucI;
	}
	else {
#ifdef __DEBUG_MALLOC_MODE__
		if (ucI >= g_stGeneralChannelInfo.ucMAxNbChannel){
#ifdef __ERROR_STRINGS__
			char szErrTxt[C_ucSizeOfErrTxt];
			sprintf (szErrTxt, "You can only use %d channel(s) available\nPlease check the ucMaxNbChannel parameter when you call  Mmg_fn_vFirstInitMmgModule() function", g_stGeneralChannelInfo.ucMAxNbChannel);
			Mmg_M_UpdateLastError(E_uwMmgPbTooManyChannel, szErrTxt);
#else
			Mmg_M_UpdateLastError(E_uwMmgPbTooManyChannel, NULL);
#endif
		}
#endif

		p_stChannelInfo->ulThreadId = ulThreadId;
		p_stChannelInfo->ucGroupId = ucGroupId;


		if (ucI == g_stGeneralChannelInfo.ucNbchannelUsed)
			g_stGeneralChannelInfo.ucNbchannelUsed++;
		Mmg_MLeaveCriticalSection();
		return (ucI);
	}
}

void __cdecl Mmg_fn_vFirstInitMmgModule(unsigned char ucMaxNbChannel)
{
    unsigned char ucI;

    g_d_stCurrentModeInfo = (struct tdstCurrentModeInfo_ *) CPA_MALLOC (ucMaxNbChannel * sizeof (struct tdstCurrentModeInfo_));

    g_stGeneralChannelInfo.d_stTabChannelInfo =
        (struct tdstChannelInfo_ *)CPA_MALLOC(ucMaxNbChannel * sizeof (struct tdstChannelInfo_ ));

    for (ucI = 0; ucI < C_ucNbOfMaxModule; ucI++) {
        g_a_p_stMmgModuleBlocksInfo[ucI] = NULL;
    }

    g_stGeneralChannelInfo.ucMAxNbChannel = ucMaxNbChannel;
    g_stGeneralChannelInfo.ucNbchannelUsed = 1;

    Mmg_MCreateCriticalSection();
}

void Mmg_fn_vDisableAllocationError(void)
{
    Mmg_g_bAllocationError = 0;
}

void* fn_p_vGenAlloc(unsigned int ulSize, unsigned char ucChannel)
{
        if (Mmg_M_ucIsStaticMode(ucChannel))
                return (fn_p_vStaAlloc (ulSize, ucChannel));
        else
                return (fn_p_vDynAlloc (ulSize, ucChannel));
}

void fn_vGenFree(void* p_vMemBlock, unsigned char ucChannel)
{
        if (Mmg_M_ucIsStaticMode(ucChannel))
                fn_vStaFree (p_vMemBlock, ucChannel);
        else
                fn_vDynFree (p_vMemBlock, ucChannel);
}

void* fn_p_vGenRealloc(void* p_vMemBlock, unsigned long ulSize, unsigned char ucChannel)
{
        if (Mmg_M_ucIsStaticMode(ucChannel))
                return (fn_p_vStaRealloc (p_vMemBlock, ulSize, ucChannel));
        else
                return (fn_p_vDynRealloc (p_vMemBlock, ulSize, ucChannel));
}

void __cdecl Mmg_fn_v_SetModeAlloc(unsigned char ucModuleId,
                              unsigned char ucNewMode,
                              unsigned char ucChannel)
{
    (g_d_stCurrentModeInfo[ucChannel]).ucMode = (ucNewMode);
    (g_d_stCurrentModeInfo[ucChannel]).ucModuleId = ucModuleId;
    if ((ucNewMode) != E_ucDynamic){
        (g_d_stCurrentModeInfo[ucChannel]).p_vTdstBlockInfoOrTdstDynInfo = (void *) (g_a_p_stMmgModuleBlocksInfo[ucModuleId]+ucNewMode);
    }
}
