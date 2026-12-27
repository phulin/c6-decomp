#pragma once

#include "Libraries.hpp"

#include "Types/ArrayWrapper.hpp"
#include "Types/LinearAlloc/InlinedLinearBlock.hpp"
#include "Types/LinearAlloc/LinearBlock.hpp"
#include "uint.hpp"

namespace GameCore::Pathfinder {

template<class T, unsigned int BUFFER_ELEMENTS, class LINEAR_ALLOCATOR>
class NodeVector : public LINEAR_ALLOCATOR {
    using INLINE_LINEAR_BLOCK = ::Types::LinearAlloc::InlinedLinearBlock<T, BUFFER_ELEMENTS>;
    using LINEAR_BLOCK = ::Types::LinearAlloc::LinearBlock<T>;
    using THIS_TYPE = NodeVector;
    using iterator = T *;
protected:
    NodeVector::INLINE_LINEAR_BLOCK m_kBlock;
public:
    // XP2 declaration 0x2a527a0
    NodeVector();
    NodeVector(const LINEAR_ALLOCATOR &);
    NodeVector(unsigned int);
    NodeVector(unsigned int, const LINEAR_ALLOCATOR &);
    NodeVector(unsigned int, const T &);
    NodeVector(unsigned int, const T &, const LINEAR_ALLOCATOR &);
    NodeVector(const NodeVector::THIS_TYPE &);
    NodeVector(NodeVector::THIS_TYPE &&);
    NodeVector(const NodeVector::THIS_TYPE &, const LINEAR_ALLOCATOR &);
    // XP2 declaration 0x2a54610
    ~NodeVector();
    NodeVector::THIS_TYPE & operator=(const NodeVector::THIS_TYPE &);
    NodeVector::THIS_TYPE & operator=(NodeVector::THIS_TYPE &&);
    ::Types::ArrayWrapper<T> to_array();
    ::Types::ArrayWrapper<const T> to_array() const;
    ::Types::ArrayWrapper<const T> to_carray() const;
    ::Types::ArrayWrapper<const T> to_carray(uint) const;
    ::Types::ArrayWrapper<const T> to_carray(uint, uint) const;
    void reserve(size_t);
    void resize(size_t);
    void resize(unsigned int, const T &);
    void assign(unsigned int, const T &);
    void assign_impl(unsigned int, const T &, std::true_type);
    void assign_impl(unsigned int, const T &, std::false_type);
    unsigned int push_back();
    unsigned int push_back(const T &);
    // XP2 declaration 0x2a52ac0
    unsigned int push_back(T && kVal);
    void push_back(const T *, unsigned int);
    void push_back_copy(const T &, unsigned int);
    void pop_back();
    // XP2 declaration 0x2a52930
    void clear();
    void deallocate();
    T & emplace_back();
    NodeVector::iterator erase(NodeVector::iterator);
    NodeVector::iterator erase(NodeVector::iterator, NodeVector::iterator);
    const T & operator[](size_t) const;
    // XP2 declaration 0x2a52590
    T & operator[](size_t i);
    const T & at(size_t) const;
    T & at(size_t);
    T & front();
    T & back();
    const T & front() const;
    const T & back() const;
    bool empty() const;
    // XP2 declaration 0x2a52580
    unsigned int size() const;
    unsigned int capacity() const;
    T * get_iterator(unsigned int) const;
    const T * get_iterator_const(unsigned int) const;
    T * begin();
    T * end();
    const T * begin() const;
    const T * end() const;
    const T * cbegin() const;
    const T * cend() const;
    const T * data() const;
    T * data();
protected:
    // XP2 declaration 0x2a52b50
    void RequestLinearBlock(unsigned int nRequested, bool bExactAmount);
    void RequestAndAppendLinearBlock(unsigned int, const T &, bool);
    // XP2 declaration 0x2a52810
    void Destroy(T * pElements, unsigned int nElements);
    void push_back_rvalue(T *, unsigned int);
};

} // namespace GameCore::Pathfinder
