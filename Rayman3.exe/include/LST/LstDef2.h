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

#endif
