#ifndef SND_SMAP_HPP
#define SND_SMAP_HPP

#include <new.h>
#include <yvals.h>
#include "SND/slock.hpp"

extern "C" void *usnd_malloc(unsigned int uiSize);
extern "C" void usnd_free(void *pvPtr);
extern "C" void *usnd_memcpy(void *pv_Dest, const void *pv_Src, unsigned int uiSize);
extern "C" void *usnd_memset(void *pv_Dest, int iValue, unsigned int uiSize);
extern "C" int usnd_memcmp(const void *pv_A, const void *pv_B, unsigned int uiSize);

namespace usnd
{
struct salloc
{
    static void *allocate(unsigned int uiSize) { return usnd_malloc(uiSize); }
    static void _S_dealloc(void *pvPtr, unsigned int uiSize) { usnd_free(pvPtr); }
    static void deallocate(void *pvPtr, unsigned int uiSize) { _S_dealloc(pvPtr, uiSize); }
};

template <class T1, class T2> inline void _Construct(T1 *_P, const T2 &_V) { new ((void *)_P) T1(_V); }
template <class T> inline void _Destroy(T *_P) { _P->~T(); }

template <class T> struct sallocator
{
    sallocator(void) {}
    static T *allocate(unsigned int uiCount) { return (T *)salloc::allocate(uiCount * sizeof(T)); }
    static void *_Charalloc(unsigned int uiSize) { return usnd_malloc(uiSize); }
    void deallocate(void *pvPtr, unsigned int uiCount) { salloc::_S_dealloc(pvPtr, uiCount); }
    static void construct(T *poPtr, const T &roValue) { _Construct(poPtr, roValue); }
    static void destroy(T *poPtr) { _Destroy(poPtr); }
};

template <class T> struct less
{
    bool operator()(const T &ro_Left, const T &ro_Right) const { return ro_Left < ro_Right; }
};

template <class T1, class T2> struct spair
{
    spair(void) {}
    spair(const T1 &ro_First, const T2 &ro_Second) : first(ro_First), second(ro_Second) {}
    T1 first;
    T2 second;
};

struct streebase
{
    enum _Redbl
    {
        _Red = 0,
        _Black = 1
    };

    struct sTreeLink
    {
        sTreeLink *m_poLeft;
        sTreeLink *m_poParent;
        sTreeLink *m_poRight;
        _Redbl     m_eColor;
    };

    struct iterator_base
    {
        iterator_base(void) {}
        iterator_base(sTreeLink *_pLink) : _Ptr(_pLink) {}
        iterator_base(const iterator_base &_roIt) : _Ptr(_roIt._Ptr) {}
        bool operator==(const iterator_base &_roIt) const { return _Ptr == _roIt._Ptr; }
        bool operator!=(const iterator_base &_roIt) const { return !(*this == _roIt); }
        void _Dec(void)
        {
            if (_Color(_Ptr) == _Red && _Parent(_Parent(_Ptr)) == _Ptr)
                _Ptr = _Ptr->m_poRight;
            else if (_Ptr->m_poLeft != &_NilElmt)
                _Ptr = _Max(_Ptr->m_poLeft);
            else
            {
                sTreeLink *_pLink;

                while (_Ptr == (_pLink = _Parent(_Ptr))->m_poLeft)
                    _Ptr = _pLink;
                _Ptr = _pLink;
            }
        }
        void _Inc(void)
        {
            if (_Ptr->m_poRight != &_NilElmt)
                _Ptr = _Min(_Ptr->m_poRight);
            else
            {
                sTreeLink *_pLink;

                while (_Ptr == (_pLink = _Parent(_Ptr))->m_poRight)
                    _Ptr = _pLink;
                if (_Ptr->m_poRight != _pLink)
                    _Ptr = _pLink;
            }
        }
        sTreeLink *_Ptr;
    };

    static _Redbl &_Color(sTreeLink *_pLink) { return _pLink->m_eColor; }
    static sTreeLink *&_Left(sTreeLink *_pLink) { return _pLink->m_poLeft; }
    static sTreeLink *&_Parent(sTreeLink *_pLink) { return _pLink->m_poParent; }
    static sTreeLink *&_Right(sTreeLink *_pLink) { return _pLink->m_poRight; }
    static sTreeLink *_Min(sTreeLink *_pLink)
    {
        while (_pLink->m_poLeft != &_NilElmt)
            _pLink = _pLink->m_poLeft;
        return _pLink;
    }
    static sTreeLink *_Max(sTreeLink *_pLink)
    {
        while (_pLink->m_poRight != &_NilElmt)
            _pLink = _pLink->m_poRight;
        return _pLink;
    }

    streebase(bool _bMulti) : _Multi(_bMulti) {}

    void _Lrotate(sTreeLink *_X)
    {
        sTreeLink *_Y = _X->m_poRight;

        _X->m_poRight = _Y->m_poLeft;
        if (_Y->m_poLeft != &_NilElmt)
            _Parent(_Y->m_poLeft) = _X;
        _Parent(_Y) = _Parent(_X);
        if (_X == _Root())
            _Root() = _Y;
        else if (_X == _Parent(_X)->m_poLeft)
            _Parent(_X)->m_poLeft = _Y;
        else
            _Parent(_X)->m_poRight = _Y;
        _Y->m_poLeft = _X;
        _Parent(_X) = _Y;
    }
    void _Rrotate(sTreeLink *_X)
    {
        sTreeLink *_Y = _X->m_poLeft;

        _X->m_poLeft = _Y->m_poRight;
        if (_Y->m_poRight != &_NilElmt)
            _Parent(_Y->m_poRight) = _X;
        _Parent(_Y) = _Parent(_X);
        if (_X == _Root())
            _Root() = _Y;
        else if (_X == _Parent(_X)->m_poRight)
            _Parent(_X)->m_poRight = _Y;
        else
            _Parent(_X)->m_poLeft = _Y;
        _Y->m_poRight = _X;
        _Parent(_X) = _Y;
    }

    void _Clear(void) { _HeadLink = 0, _Size = 0; }
    void base_insert(sTreeLink *_X, sTreeLink *_Y, sTreeLink *_Z);
    sTreeLink *base_erase(sTreeLink *_pLink);

    sTreeLink *&_Lmost(void) { return _HeadLink->m_poLeft; }
    sTreeLink *&_Root(void) { return _Parent(_HeadLink); }
    sTreeLink *&_Rmost(void) { return _HeadLink->m_poRight; }

    static sTreeLink _NilElmt;

    sTreeLink   *_HeadLink;
    bool         _Multi;
    unsigned int _Size;
};

#ifndef _MT
inline void streebase::base_insert(sTreeLink *_X, sTreeLink *_Y, sTreeLink *_Z)
{
    std::_Lockit _Lk;

    for (_X = _Z; _X != _Root() && _Color(_Parent(_X)) == _Red;)
        if (_Parent(_X) == _Parent(_Parent(_X))->m_poLeft)
        {
            _Y = _Parent(_Parent(_X))->m_poRight;
            if (_Color(_Y) == _Red)
            {
                _Color(_Parent(_X)) = _Black;
                _Color(_Y) = _Black;
                _Color(_Parent(_Parent(_X))) = _Red;
                _X = _Parent(_Parent(_X));
            }
            else
            {
                if (_X == _Parent(_X)->m_poRight)
                {
                    _X = _Parent(_X);
                    _Lrotate(_X);
                }
                _Color(_Parent(_X)) = _Black;
                _Color(_Parent(_Parent(_X))) = _Red;
                _Rrotate(_Parent(_Parent(_X)));
            }
        }
        else
        {
            _Y = _Parent(_Parent(_X))->m_poLeft;
            if (_Color(_Y) == _Red)
            {
                _Color(_Parent(_X)) = _Black;
                _Color(_Y) = _Black;
                _Color(_Parent(_Parent(_X))) = _Red;
                _X = _Parent(_Parent(_X));
            }
            else
            {
                if (_X == _Parent(_X)->m_poLeft)
                {
                    _X = _Parent(_X);
                    _Rrotate(_X);
                }
                _Color(_Parent(_X)) = _Black;
                _Color(_Parent(_Parent(_X))) = _Red;
                _Lrotate(_Parent(_Parent(_X)));
            }
        }
    _Color(_Root()) = _Black;
}

inline streebase::sTreeLink *streebase::base_erase(sTreeLink *_Y)
{
    sTreeLink *_X;
    sTreeLink *_Z = _Y;

    if (_Y->m_poLeft == &_NilElmt)
        _X = _Y->m_poRight;
    else if (_Y->m_poRight == &_NilElmt)
        _X = _Y->m_poLeft;
    else
        _Y = _Min(_Y->m_poRight), _X = _Y->m_poRight;
    {
        _Lockit _Lk;

        if (_Y != _Z)
        {
            _Parent(_Z->m_poLeft) = _Y;
            _Y->m_poLeft = _Z->m_poLeft;
            if (_Y == _Z->m_poRight)
                _Parent(_X) = _Y;
            else
            {
                _Parent(_X) = _Parent(_Y);
                _Parent(_Y)->m_poLeft = _X;
                _Y->m_poRight = _Z->m_poRight;
                _Parent(_Z->m_poRight) = _Y;
            }
            if (_Root() == _Z)
                _Root() = _Y;
            else if (_Parent(_Z)->m_poLeft == _Z)
                _Parent(_Z)->m_poLeft = _Y;
            else
                _Parent(_Z)->m_poRight = _Y;
            _Parent(_Y) = _Parent(_Z);
            _Redbl _Tmp = _Color(_Y);
            _Color(_Y) = _Color(_Z);
            _Color(_Z) = _Tmp;
            _Y = _Z;
        }
        else
        {
            _Parent(_X) = _Parent(_Y);
            if (_Root() == _Z)
                _Root() = _X;
            else if (_Parent(_Z)->m_poLeft == _Z)
                _Parent(_Z)->m_poLeft = _X;
            else
                _Parent(_Z)->m_poRight = _X;
            if (_Lmost() != _Z)
                ;
            else if (_Z->m_poRight == &_NilElmt)
                _Lmost() = _Parent(_Z);
            else
                _Lmost() = _Min(_X);
            if (_Rmost() != _Z)
                ;
            else if (_Z->m_poLeft == &_NilElmt)
                _Rmost() = _Parent(_Z);
            else
                _Rmost() = _Max(_X);
        }
        if (_Color(_Y) == _Black)
        {
            while (_X != _Root() && _Color(_X) == _Black)
                if (_X == _Parent(_X)->m_poLeft)
                {
                    sTreeLink *_W = _Parent(_X)->m_poRight;

                    if (_Color(_W) == _Red)
                    {
                        _Color(_W) = _Black;
                        _Color(_Parent(_X)) = _Red;
                        _Lrotate(_Parent(_X));
                        _W = _Parent(_X)->m_poRight;
                    }
                    if (_Color(_W->m_poLeft) == _Black && _Color(_W->m_poRight) == _Black)
                    {
                        _Color(_W) = _Red;
                        _X = _Parent(_X);
                    }
                    else
                    {
                        if (_Color(_W->m_poRight) == _Black)
                        {
                            _Color(_W->m_poLeft) = _Black;
                            _Color(_W) = _Red;
                            _Rrotate(_W);
                            _W = _Parent(_X)->m_poRight;
                        }
                        _Color(_W) = _Color(_Parent(_X));
                        _Color(_Parent(_X)) = _Black;
                        _Color(_W->m_poRight) = _Black;
                        _Lrotate(_Parent(_X));
                        break;
                    }
                }
                else
                {
                    sTreeLink *_W = _Parent(_X)->m_poLeft;

                    if (_Color(_W) == _Red)
                    {
                        _Color(_W) = _Black;
                        _Color(_Parent(_X)) = _Red;
                        _Rrotate(_Parent(_X));
                        _W = _Parent(_X)->m_poLeft;
                    }
                    if (_Color(_W->m_poRight) == _Black && _Color(_W->m_poLeft) == _Black)
                    {
                        _Color(_W) = _Red;
                        _X = _Parent(_X);
                    }
                    else
                    {
                        if (_Color(_W->m_poLeft) == _Black)
                        {
                            _Color(_W->m_poRight) = _Black;
                            _Color(_W) = _Red;
                            _Lrotate(_W);
                            _W = _Parent(_X)->m_poLeft;
                        }
                        _Color(_W) = _Color(_Parent(_X));
                        _Color(_Parent(_X)) = _Black;
                        _Color(_W->m_poLeft) = _Black;
                        _Rrotate(_Parent(_X));
                        break;
                    }
                }
            _Color(_X) = _Black;
        }
    }
    --_Size;
    return _Y;
}

#endif

template <class IT> inline void _Distance(IT o_First, IT o_Last, unsigned int &ro_uiCount)
{
    ro_uiCount = 0;
    for (; o_First != o_Last; ++o_First)
        ++ro_uiCount;
}

template <class K, class V, class KFN, class CMP, class A> struct stree : public streebase
{
    struct sTreeNode : public streebase::sTreeLink
    {
        V m_oValue;
    };

    struct iterator : public streebase::iterator_base
    {
        iterator(void) {}
        iterator(sTreeNode *_pLink) : streebase::iterator_base(_pLink) {}
        V &operator*(void) const { return ((sTreeNode *)_Ptr)->m_oValue; }
        iterator &operator++(void) { _Inc(); return *this; }
        iterator operator++(int) { iterator _oIt = *this; ++*this; return _oIt; }
        iterator &operator--(void) { _Dec(); return *this; }
        iterator operator--(int) { iterator _oIt = *this; --*this; return _oIt; }
        sTreeNode *_Mynode(void) const { return (sTreeNode *)_Ptr; }
    };

    explicit stree(const CMP &_roPred, bool _bMulti, const A &_roAlloc)
        : streebase(_bMulti), allocator(_roAlloc), key_compare(_roPred)
    {
        _Init();
    }
    stree(const stree<K, V, KFN, CMP, A> &_roTree)
        : streebase(_roTree._Multi), allocator(_roTree.allocator), key_compare(_roTree.key_compare)
    {
        _Init();
        _Copy(_roTree);
    }
    ~stree()
    {
        erase(begin(), end());
        _Freenode(_GetHead());
        _Clear();
    }
    iterator begin(void) { return iterator(_Lmost()); }
    iterator end(void) { return iterator(_GetHead()); }
    unsigned int size(void) const { return _Size; }
    spair<iterator, bool> insert(const V &_roValue)
    {
        sTreeNode *_pNode = _Root();
        sTreeNode *_pNode2 = _GetHead();
        bool       _Ans = true;

        while (_pNode != &_NilElmt)
        {
            _pNode2 = _pNode;
            _Ans = key_compare(KFN::_Get(_roValue), _Key(_pNode));
            _pNode = (sTreeNode *)(_Ans ? _pNode->m_poLeft : _pNode->m_poRight);
        }
        if (_Multi)
            return spair<iterator, bool>(_Insert(_pNode, _pNode2, _roValue), true);

        iterator _oIt = iterator(_pNode2);

        if (!_Ans)
            ;
        else if (_oIt == begin())
            return spair<iterator, bool>(_Insert(_pNode, _pNode2, _roValue), true);
        else
            --_oIt;
        if (key_compare(_Key(_oIt._Mynode()), KFN::_Get(_roValue)))
            return spair<iterator, bool>(_Insert(_pNode, _pNode2, _roValue), true);
        return spair<iterator, bool>(_oIt, false);
    }
    iterator insert(iterator _oPos, const V &_roValue)
    {
        if (size() == 0)
            ;
        else if (_oPos == begin())
        {
            if (key_compare(KFN::_Get(_roValue), _Key(_oPos._Mynode())))
                return _Insert(_oPos._Mynode(), _oPos._Mynode(), _roValue);
        }
        else if (_oPos == end())
        {
            if (key_compare(_Key(_Rmost()), KFN::_Get(_roValue)))
                return _Insert((sTreeNode *)&_NilElmt, _Rmost(), _roValue);
        }
        else
        {
            iterator _oIt = _oPos;

            if (key_compare(_Key((--_oIt)._Mynode()), KFN::_Get(_roValue)) && key_compare(KFN::_Get(_roValue), _Key(_oPos._Mynode())))
                if (_oIt._Right(_Mynode()) == &_NilElmt)
                    return _Insert((sTreeNode *)&_NilElmt, _oIt._Mynode(), _roValue);
                else
                    return _Insert(_oPos._Mynode(), _oPos._Mynode(), _roValue);
        }
        return insert(_roValue).first;
    }
    iterator erase(iterator _oPos)
    {
        sTreeNode *_pNode = (sTreeNode *)base_erase((_oPos++)._Mynode());

        _Destval(&_pNode->m_oValue);
        _Freenode(_pNode);
        return _oPos;
    }
    iterator erase(iterator _oFirst, iterator _oLast)
    {
        if (size() == 0 || _oFirst != begin() || _oLast != end())
        {
            while (_oFirst != _oLast)
                erase(_oFirst++);
            return _oFirst;
        }
        else
        {
            _Erase(_Root());
            _Root() = (sTreeNode *)&_NilElmt, _Size = 0;
            _Lmost() = _GetHead(), _Rmost() = _GetHead();
            return begin();
        }
    }
    unsigned int erase(const K &_roKey)
    {
        spair<iterator, iterator> _oRange = equal_range(_roKey);
        unsigned int              _uiCount = 0;

        _Distance(_oRange.first, _oRange.second, _uiCount);
        erase(_oRange.first, _oRange.second);
        return _uiCount;
    }
    void clear(void) { erase(begin(), end()); }
    iterator find(const K &_roKey)
    {
        iterator _oIt = lower_bound(_roKey);

        return (_oIt == end() || key_compare(_roKey, _Key(_oIt._Mynode()))) ? end() : _oIt;
    }
    iterator lower_bound(const K &_roKey) { return iterator(_Lbound(_roKey)); }
    iterator upper_bound(const K &_roKey) { return iterator(_Ubound(_roKey)); }
    spair<iterator, iterator> equal_range(const K &_roKey) { return spair<iterator, iterator>(lower_bound(_roKey), upper_bound(_roKey)); }

    void _Copy(const stree<K, V, KFN, CMP, A> &_roTree)
    {
        _Root() = _Copy(_roTree._Root(), _GetHead());
        _Size = _roTree._Size;
        if (_Root() != &_NilElmt)
        {
            _Lmost() = (sTreeNode *)_Min(_Root());
            _Rmost() = (sTreeNode *)_Max(_Root());
        }
        else
            _Lmost() = _GetHead(), _Rmost() = _GetHead();
    }
    sTreeNode *_Copy(sTreeNode *_X, sTreeNode *_P)
    {
        sTreeNode *_R = _X;

        for (; _X != &_NilElmt; _X = (sTreeNode *)_X->m_poLeft)
        {
            sTreeNode *_Y = _Buynode(_P, _Color(_X));

            if (_R == _X)
                _R = _Y;
            _Y->m_poRight = _Copy((sTreeNode *)_X->m_poRight, _Y);
            _Consval(&_Y->m_oValue, _X->m_oValue);
            _P->m_poLeft = _Y;
            _P = _Y;
        }
        _P->m_poLeft = &_NilElmt;
        return _R;
    }
    void _Erase(sTreeNode *_pNode)
    {
        for (sTreeNode *_pNode2 = _pNode; _pNode2 != &_NilElmt; _pNode = _pNode2)
        {
            _Erase((sTreeNode *)_pNode2->m_poRight);
            _pNode2 = (sTreeNode *)_pNode2->m_poLeft;
            _Destval(&_pNode->m_oValue);
            _Freenode(_pNode);
        }
    }
    void _Init(void)
    {
        _HeadLink = _Buynode((sTreeNode *)&_NilElmt, _Red);
        _Size = 0;
        _Lmost() = _GetHead(), _Rmost() = _GetHead();
    }
    iterator _Insert(sTreeNode *_X, sTreeNode *_Y, const V &_roValue)
    {
        sTreeNode *_Z = _Buynode(_Y, _Red);

        _Z->m_poLeft = &_NilElmt, _Z->m_poRight = &_NilElmt;
        _Consval(&_Z->m_oValue, _roValue);
        ++_Size;
        if (_Y == _GetHead() || _X != &_NilElmt || key_compare(KFN::_Get(_roValue), _Key(_Y)))
        {
            _Y->m_poLeft = _Z;
            if (_Y == _GetHead())
            {
                _Root() = _Z;
                _GetHead()->m_poRight = _Z;
            }
            else if (_Y == _Lmost())
                _Lmost() = _Z;
        }
        else
        {
            _Y->m_poRight = _Z;
            if (_Y == _GetHead()->m_poRight)
                _GetHead()->m_poRight = _Z;
        }
        base_insert(_X, _Y, _Z);
        return iterator(_Z);
    }
    sTreeNode *_Lbound(const K &_roKey) const
    {
        sTreeNode *_pNode = _Root();
        sTreeNode *_pNode2 = _GetHead();

        while (_pNode != &_NilElmt)
            if (key_compare(_Key(_pNode), _roKey))
                _pNode = (sTreeNode *)_pNode->m_poRight;
            else
                _pNode2 = _pNode, _pNode = (sTreeNode *)_pNode->m_poLeft;
        return _pNode2;
    }
    sTreeNode *_Ubound(const K &_roKey) const
    {
        sTreeNode *_pNode = _Root();
        sTreeNode *_pNode2 = _GetHead();

        while (_pNode != &_NilElmt)
            if (key_compare(_roKey, _Key(_pNode)))
                _pNode2 = _pNode, _pNode = (sTreeNode *)_pNode->m_poLeft;
            else
                _pNode = (sTreeNode *)_pNode->m_poRight;
        return _pNode2;
    }
    static const K &_Key(sTreeNode *_pNode) { return KFN::_Get(_pNode->m_oValue); }
    sTreeNode *&_Lmost(void) { return (sTreeNode *&)_HeadLink->m_poLeft; }
    sTreeNode *&_Lmost(void) const { return (sTreeNode *&)_HeadLink->m_poLeft; }
    sTreeNode *&_Root(void) { return (sTreeNode *&)_Parent(_HeadLink); }
    sTreeNode *&_Root(void) const { return (sTreeNode *&)_Parent(_HeadLink); }
    sTreeNode *&_Rmost(void) { return (sTreeNode *&)_HeadLink->m_poRight; }
    sTreeNode *&_Rmost(void) const { return (sTreeNode *&)_HeadLink->m_poRight; }
    sTreeNode *_Buynode(sTreeNode *_pParent, _Redbl _eColor)
    {
        sTreeNode *_pNode = (sTreeNode *)allocator._Charalloc(sizeof(sTreeNode));

        _Parent(_pNode) = _pParent;
        _Color(_pNode) = _eColor;
        return _pNode;
    }
    static void _Consval(V *_pValue, const V &_roValue) { _Construct(_pValue, _roValue); }
    void _Destval(V *_pValue) { _Destroy(_pValue); }
    void _Freenode(sTreeNode *_pNode) { allocator.deallocate(_pNode, 1); }
    sTreeNode *_GetHead(void) const { return (sTreeNode *)_HeadLink; }

    A   allocator;
    CMP key_compare;
};
template <class K, class T, class CMP = less<K>, class A = sallocator<T> > struct smap
{
    typedef spair<const K, T> V;
    struct _Kfn
    {
        static const K &_Get(const V &ro_Value) { return ro_Value.first; }
    };
    typedef stree<K, V, _Kfn, CMP, A> _Imp;
    typedef typename _Imp::iterator iterator;
    smap(void) : _Tr(CMP(), false, A()) {}
    iterator begin(void) { return _Tr.begin(); }
    iterator end(void) { return _Tr.end(); }
    unsigned int size(void) const { return _Tr.size(); }
    A &get_allocator(void) { return _Tr.allocator; }
    void clear(void) { _Tr.clear(); }
    iterator find(const K &ro_Key) { return _Tr.find(ro_Key); }
    iterator lower_bound(const K &ro_Key) { return _Tr.lower_bound(ro_Key); }
    T &operator[](const K &ro_Key)
    {
        iterator o_It = insert(V(ro_Key, T())).first;

        return (*o_It).second;
    }
    iterator insert(iterator o_It, const V &ro_Value) { return _Tr.insert(o_It, ro_Value); }
    iterator erase(iterator o_It) { return _Tr.erase(o_It); }
    unsigned int erase(const K &ro_Key) { return _Tr.erase(ro_Key); }
    spair<iterator, bool> insert(const V &ro_Value)
    {
        spair<iterator, bool> o_Pair = _Tr.insert(ro_Value);

        return spair<iterator, bool>(o_Pair.first, o_Pair.second);
    }
    _Imp _Tr;
};

template <class K, class T, class CMP = less<K>, class A = sallocator<T> > struct smultimap
{
    typedef spair<const K, T> V;
    struct _Kfn
    {
        static const K &_Get(const V &ro_Value) { return ro_Value.first; }
    };
    typedef stree<K, V, _Kfn, CMP, A> _Imp;
    typedef typename _Imp::iterator iterator;
    explicit smultimap(const CMP &ro_Pred = CMP(), const A &ro_Alloc = A()) : _Tr(ro_Pred, true, ro_Alloc) {}
    iterator begin(void) { return _Tr.begin(); }
    iterator end(void) { return _Tr.end(); }
    unsigned int size(void) const { return _Tr.size(); }
    iterator lower_bound(const K &ro_Key) { return _Tr.lower_bound(ro_Key); }
    iterator upper_bound(const K &ro_Key) { return _Tr.upper_bound(ro_Key); }
    void clear(void) { _Tr.clear(); }
    iterator insert(const V &ro_Value) { return _Tr.insert(ro_Value).first; }
    iterator erase(iterator o_It) { return _Tr.erase(o_It); }
    iterator erase(iterator o_First, iterator o_Last) { return _Tr.erase(o_First, o_Last); }
    unsigned int erase(const K &ro_Key) { return _Tr.erase(ro_Key); }
    _Imp _Tr;
};

template <class K, class CMP = less<K>, class A = sallocator<K> > struct sset
{
    struct _Kfn
    {
        static const K &_Get(const K &ro_Value) { return ro_Value; }
    };
    typedef stree<K, K, _Kfn, CMP, A> _Imp;
    typedef typename _Imp::iterator iterator;
    explicit sset(const CMP &ro_Pred = CMP(), const A &ro_Alloc = A()) : _Tr(ro_Pred, false, ro_Alloc) {}
    iterator begin(void) { return _Tr.begin(); }
    iterator end(void) { return _Tr.end(); }
    unsigned int size(void) const { return _Tr.size(); }
    spair<iterator, bool> insert(const K &ro_Value)
    {
        spair<iterator, bool> o_Pair = _Tr.insert(ro_Value);

        return spair<iterator, bool>(o_Pair.first, o_Pair.second);
    }
    iterator find(const K &ro_Key) { return _Tr.find(ro_Key); }
    bool f_bContains(const K &ro_Key) { return find(ro_Key) != end(); }
    iterator erase(iterator o_It) { return _Tr.erase(o_It); }
    unsigned int erase(const K &ro_Key) { return _Tr.erase(ro_Key); }
    void clear(void) { _Tr.clear(); }
    _Imp _Tr;
};
}

#endif
