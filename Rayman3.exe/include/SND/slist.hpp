#ifndef SND_SLIST_HPP
#define SND_SLIST_HPP

#include "SND/smap.hpp"

namespace usnd
{
template <class T, class A = sallocator<T> > struct slist
{
    struct _Node
    {
        _Node *_Next;
        _Node *_Prev;
        T      _Value;
    };

    struct const_iterator
    {
        const_iterator(void) {}
        const_iterator(_Node *_P) : _Ptr(_P) {}
        const T &operator*(void) const { return _Ptr->_Value; }
        const_iterator &operator++(void) { _Ptr = _Ptr->_Next; return *this; }
        const_iterator operator++(int) { const_iterator _Tmp = *this; ++*this; return _Tmp; }
        bool operator==(const const_iterator &_X) const { return _Ptr == _X._Ptr; }
        bool operator!=(const const_iterator &_X) const { return !(*this == _X); }
        _Node *_Mynode(void) const { return _Ptr; }
        _Node *_Ptr;
    };

    struct iterator : public const_iterator
    {
        iterator(void) {}
        iterator(_Node *_P) : const_iterator(_P) {}
        T &operator*(void) const { return _Ptr->_Value; }
        iterator &operator++(void) { _Ptr = _Ptr->_Next; return *this; }
        iterator operator++(int) { iterator _Tmp = *this; ++*this; return _Tmp; }
        iterator &operator--(void) { _Ptr = _Ptr->_Prev; return *this; }
        iterator operator--(int) { iterator _Tmp = *this; --*this; return _Tmp; }
        bool operator==(const iterator &_X) const { return _Ptr == _X._Ptr; }
        bool operator!=(const iterator &_X) const { return !(*this == _X); }
    };

    explicit slist(const A &_Al = A()) : allocator(_Al), _Head(_Buynode()), _Size(0) {}
    ~slist()
    {
        erase(begin(), end());
        _Freenode(_Head);
        _Head = 0, _Size = 0;
    }
    iterator begin(void) { return iterator(_Head->_Next); }
    const_iterator begin(void) const { return const_iterator(_Head->_Next); }
    iterator end(void) { return iterator(_Head); }
    const_iterator end(void) const { return const_iterator(_Head); }
    unsigned int size(void) const { return _Size; }
    bool empty(void) const { return size() == 0; }
    T &front(void) { return *begin(); }
    T &back(void) { return *(--end()); }
    void push_front(const T &_X) { insert(begin(), _X); }
    void pop_front(void) { erase(begin()); }
    void push_back(const T &_X) { insert(end(), _X); }
    void pop_back(void) { erase(--end()); }
    iterator insert(iterator _P, const T &_X)
    {
        _Node *_S = _P._Mynode();

        _S->_Prev = _Buynode(_S, _S->_Prev);
        _S = _S->_Prev;
        _S->_Prev->_Next = _S;
        allocator.construct(&_S->_Value, _X);
        ++_Size;
        return iterator(_S);
    }
    iterator erase(iterator _P)
    {
        _Node *_S = (_P++)._Mynode();

        _S->_Prev->_Next = _S->_Next;
        _S->_Next->_Prev = _S->_Prev;
        allocator.destroy(&_S->_Value);
        _Freenode(_S);
        --_Size;
        return _P;
    }
    iterator erase(iterator _F, iterator _L)
    {
        while (_F != _L)
            erase(_F++);
        return _F;
    }
    void clear(void) { erase(begin(), end()); }

    _Node *_Buynode(_Node *_Narg = 0, _Node *_Parg = 0)
    {
        _Node *_S = (_Node *)salloc::allocate(sizeof(_Node));

        _S->_Prev = _Parg != 0 ? _Parg : _S;
        _S->_Next = _Narg != 0 ? _Narg : _S;
        return _S;
    }
    void _Freenode(_Node *_S) { salloc::deallocate(_S, 1); }

    A            allocator;
    _Node       *_Head;
    unsigned int _Size;
};
}

#endif
