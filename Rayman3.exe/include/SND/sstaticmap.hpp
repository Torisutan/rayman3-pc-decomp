#ifndef SND_SSTATICMAP_HPP
#define SND_SSTATICMAP_HPP

#include "SND/smap.hpp"

namespace usnd
{
template <class K, class T, class CMP> class CStaticMap : public streebase
{
public:
    struct sTreeNode : public streebase::sTreeLink
    {
        sTreeNode(void) {}
        sTreeNode(const K &_roKey, const T &_roValue) : m_oKey(_roKey), m_oValue(_roValue) {}
        K m_oKey;
        T m_oValue;
    };

    struct const_iterator : public streebase::iterator_base
    {
        const_iterator(void) {}
        const_iterator(streebase::sTreeLink *_pLink) : streebase::iterator_base(_pLink) {}
        const T &operator*(void) const { return _Mynode()->m_oValue; }
        const_iterator &operator--(void) { _Dec(); return *this; }
        sTreeNode *_Mynode(void) const { return (sTreeNode *)_Ptr; }
    };

    CStaticMap(void) : streebase(false) { _Init(); }
    const_iterator begin(void) const { return const_iterator(_Left(_HeadLink)); }
    const_iterator end(void) const { return const_iterator(_HeadLink); }
    void insert(sTreeNode &_roNode)
    {
        sTreeNode *_X = (sTreeNode *)_Root();
        sTreeNode *_Y = _GetHead();
        bool       _Ans = true;

        while (_X != &_NilElmt)
        {
            _Y = _X;
            _Ans = CMP()(_Key(&_roNode), _Key(_X));
            _X = _Ans ? (sTreeNode *)_Left(_X) : (sTreeNode *)_Right(_X);
        }

        const_iterator _oIt = const_iterator(_Y);

        if (!_Ans)
            ;
        else if (_oIt == begin())
        {
            _InsertDirect(_X, _Y, &_roNode);
            return;
        }
        else
            --_oIt;
        if (CMP()(_Key(_oIt._Mynode()), _Key(&_roNode)))
            _InsertDirect(_X, _Y, &_roNode);
    }
    const_iterator find(const K &_roKey) const
    {
        const_iterator _oIt = lower_bound(_roKey);

        return (_oIt == end() || CMP()(_roKey, _Key(_oIt._Mynode()))) ? end() : _oIt;
    }
    const_iterator lower_bound(const K &_roKey) const { return const_iterator(_Lbound(_roKey)); }

protected:
    void _Init(void)
    {
        sTreeNode *_pNode = &m_oHead;

        m_oHead.m_oKey = 0;
        m_oHead.m_oValue = 0;
        _Parent(_pNode) = &_NilElmt;
        _Color(_pNode) = _Red;
        _HeadLink = _pNode;
        _Size = 0;
        _Lmost() = _GetHead(), _Rmost() = _GetHead();
    }
    const_iterator _InsertDirect(sTreeNode *_X, sTreeNode *_Y, sTreeNode *_Z)
    {
        _Color(_Z) = _Red;
        _Parent(_Z) = _Y;
        _Left(_Z) = &_NilElmt, _Right(_Z) = &_NilElmt;
        ++_Size;
        if (_Y == _HeadLink || _X != &_NilElmt || CMP()(_Key(_Z), _Key(_Y)))
        {
            _Left(_Y) = _Z;
            if (_Y == _HeadLink)
            {
                _Root() = _Z;
                _Rmost() = _Z;
            }
            else if (_Y == _Lmost())
                _Lmost() = _Z;
        }
        else
        {
            _Right(_Y) = _Z;
            if (_Y == _Rmost())
                _Rmost() = _Z;
        }
        base_insert(_X, _Y, _Z);
        return const_iterator(_Z);
    }
    sTreeNode *_Lbound(const K &_roKey) const
    {
        sTreeNode *_X = (sTreeNode *)_Parent(_HeadLink);
        sTreeNode *_Y = _GetHead();

        while (_X != &_NilElmt)
            if (CMP()(_Key(_X), _roKey))
                _X = (sTreeNode *)_Right(_X);
            else
                _Y = _X, _X = (sTreeNode *)_Left(_X);
        return _Y;
    }
    sTreeNode *_GetHead(void) const { return (sTreeNode *)_HeadLink; }
    static const K &_Key(sTreeNode *_pNode) { return _pNode->m_oKey; }

    sTreeNode m_oHead;
};
}

#endif
