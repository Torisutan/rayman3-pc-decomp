#ifndef __LST_LSTDEF2_H__
#define __LST_LSTDEF2_H__

#define LST2_C_DoubleLinkInvalid 0
#define LST2_M_DoubleLinkAddTail(n, hAnchor, hElement)							\
{																			\
	LST2_M_DoubleLinkIsolate(n, (hElement));										\
	LST2_M_DoubleLinkGetNextElement(n, (hElement)) = LST2_C_DoubleLinkInvalid;			\
	LST2_M_DoubleLinkGetPrevElement(n, (hElement)) = LST2_M_DoubleLinkGetLastElement(n, (hAnchor));		\
	LST2_M_DoubleLinkGetFather(n, (hElement)) = (hAnchor);						\
	if (LST2_M_DoubleLinkGetFirstElement(n, (hAnchor))==LST2_C_DoubleLinkInvalid)		\
		LST2_M_DoubleLinkGetFirstElement(n, (hAnchor)) = (hElement);				\
	else																	\
		LST2_M_DoubleLinkGetNextElement(n, LST2_M_DoubleLinkGetLastElement(n, (hAnchor))) = (hElement);	\
	LST2_M_DoubleLinkGetLastElement(n, (hAnchor)) = (hElement);						\
	LST2_M_DoubleLinkGetNumberOfElements(n, (hAnchor))++;							\
}
#define LST2_M_DoubleLinkGetFather(n, hSO) \
LST2_M_DoubleLinkGetMember(n, (hSO), hFather)
#define LST2_M_DoubleLinkGetFirstElement(n, hAnchor)				\
LST2_M_DoubleLinkGetMember(n, hAnchor, hFirstElement)
#define LST2_M_DoubleLinkGetLastElement(n, hAnchor)				\
LST2_M_DoubleLinkGetMember(n, hAnchor, hLastElement)
#define LST2_M_DoubleLinkGetMember(n, handle, member)			\
((handle)->member##n)
#define LST2_M_DoubleLinkGetNextElement(n, hElement)	\
LST2_M_DoubleLinkGetMember(n, (hElement), hNextBrother)
#define LST2_M_DoubleLinkGetNumberOfElements(n, hAnchor)		\
LST2_M_DoubleLinkGetMember(n, hAnchor, lNumberOfElements)
#define LST2_M_DoubleLinkGetPrevElement(n, hElement)	\
LST2_M_DoubleLinkGetMember(n, (hElement), hPrevBrother)
#define LST2_M_DoubleLinkInitElement(n, hElement)				\
{												\
	LST2_M_DoubleLinkGetNextElement(n, (hElement))= LST2_C_DoubleLinkInvalid;	\
	LST2_M_DoubleLinkGetPrevElement(n, (hElement))= LST2_C_DoubleLinkInvalid;	\
	LST2_M_DoubleLinkGetFather(n, (hElement))   = LST2_C_DoubleLinkInvalid;	\
}
#define LST2_M_DoubleLinkIsolate(n, hElement)											\
{																			\
	if(LST2_M_DoubleLinkGetNextElement(n, (hElement))!=LST2_C_DoubleLinkInvalid)							\
		LST2_M_DoubleLinkGetPrevElement(n, LST2_M_DoubleLinkGetNextElement(n, (hElement)))  = LST2_M_DoubleLinkGetPrevElement(n, (hElement));	\
	if(LST2_M_DoubleLinkGetPrevElement(n, (hElement))!=LST2_C_DoubleLinkInvalid)							\
		LST2_M_DoubleLinkGetNextElement(n, LST2_M_DoubleLinkGetPrevElement(n, (hElement))) = LST2_M_DoubleLinkGetNextElement(n, (hElement));	\
	if(LST2_M_DoubleLinkGetFather(n, (hElement))!=LST2_C_DoubleLinkInvalid)								\
	{																							\
		LST2_M_DoubleLinkGetNumberOfElements(n, LST2_M_DoubleLinkGetFather(n, (hElement)))--;		\
		if(LST2_M_DoubleLinkGetFirstElement(n, LST2_M_DoubleLinkGetFather(n, (hElement)))==(hElement))	\
			LST2_M_DoubleLinkGetFirstElement(n, LST2_M_DoubleLinkGetFather(n, (hElement))) = LST2_M_DoubleLinkGetNextElement(n, (hElement));	\
		if(LST2_M_DoubleLinkGetLastElement(n, LST2_M_DoubleLinkGetFather(n, (hElement)))==(hElement))	\
			LST2_M_DoubleLinkGetLastElement(n, LST2_M_DoubleLinkGetFather(n, (hElement))) = LST2_M_DoubleLinkGetPrevElement(n, (hElement));	\
	}																		\
	LST2_M_DoubleLinkInitElement(n, (hElement));											\
}
#define LST2_M_DynamicAddTail(hAnchor, hElement)			LST2_M_DoubleLinkAddTail(Dyn, hAnchor, hElement)
#define LST2_M_DynamicInitElement(hElement)						LST2_M_DoubleLinkInitElement(Dyn, hElement)
#define LST2_M_DynamicIsolate(hElement)							  LST2_M_DoubleLinkIsolate(Dyn, hElement)
#define LST2_M_DoubleLinkForEachElementOf(n, hAnchor, hElement, i)		\
for														\
(														\
	(i)=0,(hElement)=LST2_M_DoubleLinkGetFirstElement(n, (hAnchor));	\
	(hElement)!=LST2_C_DoubleLinkInvalid;							\
	(i)++,hElement=LST2_M_DoubleLinkGetNextElement(n, (hElement))		\
)
#define LST2_M_DoubleLinkGetElementNumber(n, hAnchor, hElement, k, i)		\
{														\
	for													\
	(													\
		(i)=0,(hElement)=LST2_M_DoubleLinkGetFirstElement(n, (hAnchor));	\
		(i)<(k);											\
		(i)++,(hElement)=LST2_M_DoubleLinkGetNextElement(n, (hElement))		\
	){}														\
}
#define LST2_M_DoubleLinkInitAnchor(n, hAnchor)				\
{													\
	LST2_M_DoubleLinkGetFirstElement(n, (hAnchor))= LST2_C_DoubleLinkInvalid;		\
	LST2_M_DoubleLinkGetLastElement(n, (hAnchor)) = LST2_C_DoubleLinkInvalid;		\
	LST2_M_DoubleLinkGetNumberOfElements(n, (hAnchor))= 0;								\
}
#define LST2_M_DynamicForEachElementOf(hAnchor, hElement, i)		    LST2_M_DoubleLinkForEachElementOf(Dyn, hAnchor, hElement, i)
#define LST2_M_DynamicGetElementNumber(hAnchor, hElement, k, i)     LST2_M_DoubleLinkGetElementNumber(Dyn, hAnchor, hElement, k, i)
#define LST2_M_DynamicInitAnchor(hAnchor)						  LST2_M_DoubleLinkInitAnchor(Dyn, hAnchor)
#define LST2_M_DoubleLinkAddHead(n, hAnchor,hElement)									\
{																			\
	LST2_M_DoubleLinkIsolate(n, (hElement));										\
	LST2_M_DoubleLinkGetPrevElement(n, (hElement)) = LST2_C_DoubleLinkInvalid;								\
	LST2_M_DoubleLinkGetNextElement(n, (hElement)) = LST2_M_DoubleLinkGetFirstElement(n, (hAnchor));	\
	LST2_M_DoubleLinkGetFather(n, (hElement)) = (hAnchor);								\
	if (LST2_M_DoubleLinkGetLastElement(n, (hAnchor))==LST2_C_DoubleLinkInvalid)							\
		LST2_M_DoubleLinkGetLastElement(n, (hAnchor)) = (hElement);						\
	else																	\
		LST2_M_DoubleLinkGetPrevElement(n, LST2_M_DoubleLinkGetFirstElement(n, (hAnchor))) = (hElement);	\
	LST2_M_DoubleLinkGetFirstElement(n, (hAnchor)) = (hElement);							\
	LST2_M_DoubleLinkGetNumberOfElements(n, (hAnchor))++;							\
}
#define LST2_M_DynamicAddHead(hAnchor, hElement)			LST2_M_DoubleLinkAddHead(Dyn, hAnchor, hElement)

#define LST2_C_SingleLinkInvalid 0
#define LST2_C_StaticInvalid                                            LST2_C_DoubleLinkInvalid
#define LST2_M_DoubleLinkForEachMovingElementOf(n, hAnchor, hElement, hNextElement, i)	\
for																		\
(																		\
	(i)=0,(hElement)=LST2_M_DoubleLinkGetFirstElement(n, (hAnchor)),(hNextElement)=(hElement)?LST2_M_DoubleLinkGetNextElement(n,(hElement)):LST2_C_DoubleLinkInvalid;	\
	(hElement)!=LST2_C_DoubleLinkInvalid;													\
	(i)++,(hElement)=(hNextElement),(hNextElement)=(hElement)?LST2_M_DoubleLinkGetNextElement(n, (hElement)):LST2_C_DoubleLinkInvalid			\
)
#define LST2_M_DoubleLinkInsertBetween(n, hElement,hPrevElement,hNextElement)							\
{																										\
	LST2_M_DoubleLinkIsolate(n, (hElement));																\
	LST2_M_DoubleLinkGetNextElement(n, (hElement)) = (hNextElement);										\
	LST2_M_DoubleLinkGetPrevElement(n, (hElement)) = (hPrevElement);										\
	if((hPrevElement)!=LST2_C_DoubleLinkInvalid)															\
	{																									\
		LST2_M_DoubleLinkGetNextElement(n, (hPrevElement)) = (hElement);									\
		LST2_M_DoubleLinkGetFather(n, (hElement)) = LST2_M_DoubleLinkGetFather(n, (hPrevElement));		\
	}																									\
	else																								\
	{																									\
		LST2_M_DoubleLinkGetFirstElement(n, LST2_M_DoubleLinkGetFather(n, (hNextElement))) = (hElement);	\
	}																									\
	if((hNextElement)!=LST2_C_DoubleLinkInvalid)															\
	{																									\
		LST2_M_DoubleLinkGetPrevElement(n, (hNextElement)) = (hElement);									\
		LST2_M_DoubleLinkGetFather(n, (hElement)) = LST2_M_DoubleLinkGetFather(n, (hNextElement));		\
	}																									\
	else																								\
	{																									\
		LST2_M_DoubleLinkGetLastElement(n, LST2_M_DoubleLinkGetFather(n, (hPrevElement))) = (hElement);	\
	}																									\
	LST2_M_DoubleLinkGetNumberOfElements(n, LST2_M_DoubleLinkGetFather(n, (hElement)))++;					\
}
#define LST2_M_DynamicForEachMovingElementOf(hAnchor, hElement, hNextElement, i)	LST2_M_DoubleLinkForEachMovingElementOf(Dyn, hAnchor, hElement, hNextElement, i)
#define LST2_M_DynamicGetFather(hElement)						  LST2_M_DoubleLinkGetFather(Dyn, hElement)
#define LST2_M_DynamicGetFirstElement(hAnchor)				LST2_M_DoubleLinkGetFirstElement(Dyn, hAnchor)
#define LST2_M_DynamicGetNextElement(hElement)				LST2_M_DoubleLinkGetNextElement(Dyn, hElement)
#define LST2_M_DynamicGetNumberOfElements(hAnchor)		LST2_M_DoubleLinkGetNumberOfElements(Dyn, hAnchor)
#define LST2_M_DynamicGetPrevElement(hElement)				LST2_M_DoubleLinkGetPrevElement(Dyn, hElement)
#define LST2_M_DynamicInsertBetween(hElement,hPrevElement,hNextElement)	LST2_M_DoubleLinkInsertBetween(Dyn, hElement,hPrevElement,hNextElement)
#define LST2_M_SingleLinkAddHead(n, hAnchor,hElement)                               \
{                                                                                   \
    LST2_M_SingleLinkGetNextElement(n, (hElement)) = LST2_M_SingleLinkGetFirstElement(n, (hAnchor)); \
    if (LST2_M_SingleLinkGetFirstElement(n, (hAnchor))==LST2_C_SingleLinkInvalid)   \
    {                                                                               \
        LST2_M_SingleLinkGetLastElement(n, (hAnchor)) = (hElement);                 \
    }                                                                               \
    LST2_M_SingleLinkGetFirstElement(n, (hAnchor)) = (hElement);                    \
	LST2_M_SingleLinkGetNumberOfElements(n, (hAnchor))++;							\
}
#define LST2_M_SingleLinkAddTail(n, hAnchor, hElement)                              \
{                                                                                   \
    LST2_M_SingleLinkGetNextElement(n, (hElement)) = LST2_C_SingleLinkInvalid;      \
    if (LST2_M_SingleLinkGetFirstElement(n, (hAnchor))==LST2_C_SingleLinkInvalid)   \
    {                                                                               \
        LST2_M_SingleLinkGetFirstElement(n, (hAnchor)) = (hElement);                \
    }                                                                               \
    else                                                                            \
    {                                                                               \
        LST2_M_SingleLinkGetNextElement(n, LST2_M_SingleLinkGetLastElement(n, (hAnchor))) = (hElement);                 \
    }                                                                               \
    LST2_M_SingleLinkGetLastElement(n, (hAnchor)) = (hElement);                     \
    LST2_M_SingleLinkGetNumberOfElements(n, (hAnchor))++;                           \
}
#define LST2_M_SingleLinkElementDeclaration(n, TypeElement) \
TypeElement hNextBrother##n;
#define LST2_M_SingleLinkForEachElementOf(n, hAnchor, hElement, i)      \
for                                                                     \
(                                                                       \
    (i)=0,(hElement)=LST2_M_SingleLinkGetFirstElement(n, (hAnchor));    \
    (hElement)!=LST2_C_SingleLinkInvalid;                               \
    (i)++,hElement=LST2_M_SingleLinkGetNextElement(n, (hElement))       \
)
#define LST2_M_SingleLinkGetElementNumber(n, hAnchor, hElement, k, i)       \
{														\
	for													\
	(													\
        (i)=0,(hElement)=LST2_M_SingleLinkGetFirstElement(n, (hAnchor));    \
		(i)<(k);											\
        (i)++,(hElement)=LST2_M_SingleLinkGetNextElement(n, (hElement))     \
	);														\
}
#define LST2_M_SingleLinkGetFirstElement(n, hAnchor)                \
LST2_M_SingleLinkGetMember(n, hAnchor, hFirstElement)
#define LST2_M_SingleLinkGetLastElement(n, hAnchor)             \
LST2_M_SingleLinkGetMember(n, hAnchor, hLastElement)
#define LST2_M_SingleLinkGetMember(n, handle, member)           \
((handle)->member##n)
#define LST2_M_SingleLinkGetNextElement(n, hElement)    \
LST2_M_SingleLinkGetMember(n, (hElement), hNextBrother)
#define LST2_M_SingleLinkGetNumberOfElements(n, hAnchor)        \
LST2_M_SingleLinkGetMember(n, hAnchor, lNumberOfElements)
#define LST2_M_SingleLinkInitAnchor(n, hAnchor)             \
{													\
    LST2_M_SingleLinkGetFirstElement(n, (hAnchor))= LST2_C_SingleLinkInvalid;       \
    LST2_M_SingleLinkGetLastElement(n, (hAnchor)) = LST2_C_SingleLinkInvalid;       \
    LST2_M_SingleLinkGetNumberOfElements(n, (hAnchor))= 0;                              \
}
#define LST2_M_StaticAddHead(hAnchor, hElement)                         LST2_M_SingleLinkAddHead(SLk, hAnchor, hElement)
#define LST2_M_StaticAddTail(hAnchor, hElement)                         LST2_M_SingleLinkAddTail(SLk, hAnchor, hElement)
#define LST2_M_StaticElementDeclaration(TypeElement)                    LST2_M_SingleLinkElementDeclaration(SLk, TypeElement)
#define LST2_M_StaticForEachElementOf(_hAnchor, _hElement, _i)          LST2_M_SingleLinkForEachElementOf(SLk, _hAnchor, _hElement, _i)
#define LST2_M_StaticGetElementNumber(_hAnchor, _hElement, _k, _i)      LST2_M_SingleLinkGetElementNumber(SLk, _hAnchor, _hElement, _k, _i)
#define LST2_M_StaticGetFirstElement(hAnchor)                           LST2_M_SingleLinkGetFirstElement(SLk, hAnchor)
#define LST2_M_StaticGetLastElement(hAnchor)                            LST2_M_SingleLinkGetLastElement(SLk, hAnchor)
#define LST2_M_StaticGetNextElement(_hElement)                          LST2_M_SingleLinkGetNextElement(SLk, _hElement)
#define LST2_M_StaticGetNumberOfElements(hAnchor)                       LST2_M_SingleLinkGetNumberOfElements(SLk, hAnchor)
#define LST2_M_StaticInitAnchor(hAnchor)                                LST2_M_SingleLinkInitAnchor(SLk, hAnchor)
#define LST3_M_SingleLinkInsertBetween(n, hAnchor, hElement,hPrevElement,hNextElement)  \
{                                                                                       \
    LST2_M_SingleLinkGetNextElement(n, (hElement)) = (hNextElement);                    \
    if ((hNextElement)==LST2_C_SingleLinkInvalid)                                       \
        LST2_M_SingleLinkGetLastElement(n, (hAnchor)) = (hElement);                     \
    if ((hPrevElement)==LST2_C_SingleLinkInvalid)                                       \
        LST2_M_SingleLinkGetFirstElement(n, (hAnchor)) = (hElement);                    \
    else                                                                                \
        LST2_M_SingleLinkGetNextElement(n, (hPrevElement)) = (hElement);                \
    LST2_M_SingleLinkGetNumberOfElements(n, (hAnchor))++;                               \
}
#define LST3_M_SingleLinkWhatElementNumber(n, hElement0,hAnchor, hElement, i)   \
{for                                                                            \
(                                                                               \
    (hElement)=LST2_M_SingleLinkGetFirstElement(n, (hAnchor)),(i)=0;            \
    (hElement)!=(hElement0) && hElement!=LST2_C_SingleLinkInvalid;              \
    (i)++,(hElement)=LST2_M_SingleLinkGetNextElement(n,(hElement))              \
);}
#define LST3_M_StaticInsertBetween(hAnchor,hElement,hPrevElement,hNextElement)  LST3_M_SingleLinkInsertBetween(SLk, hAnchor,hElement,hPrevElement,hNextElement)
#define LST3_M_StaticWhatElementNumber(_hElement0,_hAnchor, _hIterator, _i)     LST3_M_SingleLinkWhatElementNumber(SLk, _hElement0,_hAnchor, _hIterator, _i)

#endif
