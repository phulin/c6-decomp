#pragma once

#include "Reconstruction/inc/Libraries.hpp"

using capacity_type = unsigned short;

#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_ptr64.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/byte.hpp"

#include "CivTech/SDKSources/EASTL/EASTL/string.h"

namespace Types::LinearAlloc {

template<class T, unsigned int BUFFER_ELEMENTS>
struct InlinedLinearBlock {
    using ALLOCATOR_BLOCK = ::Types::LinearAlloc::LinearBlock<T>;
protected:
    union {
        ::Types::ptr64<T> pBlock;
        byte aInlineBuffer[sizeof(T) * BUFFER_ELEMENTS];
    };
    capacity_type nElements;
    size_type nCurrSize;
public:
    // XP2 declaration 0x2a527c0
    InlinedLinearBlock();
    // XP2 declaration 0x2a52820
    T * data();
    // XP2 declaration 0x2a52b40
    unsigned int capacity() const;
    // XP2 declaration 0x2a53800
    unsigned int size() const;
    // XP2 declaration 0x2a52970
    void set_size(unsigned int nNewSize);
    // XP2 declaration 0x2a528b0
    void * release();
    // XP2 declaration 0x2a52df0
    bool needs_external_allocation(size_t nForNumElements) const;
    // XP2 declaration 0x2a52910
    bool has_external_allocation() const;
    // XP2 declaration 0x2a52e80
    void set_external_allocation(ALLOCATOR_BLOCK kExternalBlock);
    // XP2 declaration 0x2a52840
    ALLOCATOR_BLOCK get_external_allocation_block();
    // XP2 declaration 0x2a52e90
    ALLOCATOR_BLOCK get_internal_allocation_block();
};

} // namespace Types::LinearAlloc

#include "CivTech/Libs/Types/Types_Array.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Pathfinder {

template<class T, unsigned int BUFFER_ELEMENTS, class LINEAR_ALLOCATOR>
class NodeVector : public LINEAR_ALLOCATOR {
    using INLINE_LINEAR_BLOCK = ::Types::LinearAlloc::InlinedLinearBlock<T, BUFFER_ELEMENTS>;
    using LINEAR_BLOCK = ::Types::LinearAlloc::LinearBlock<T>;
    using THIS_TYPE = NodeVector;
    using iterator = T *;
protected:
    INLINE_LINEAR_BLOCK m_kBlock;
public:
    // XP2 declaration 0x2a527a0
    NodeVector();
    NodeVector(const LINEAR_ALLOCATOR &);
    NodeVector(unsigned int);
    NodeVector(unsigned int, const LINEAR_ALLOCATOR &);
    NodeVector(unsigned int, const T &);
    NodeVector(unsigned int, const T &, const LINEAR_ALLOCATOR &);
    NodeVector(const THIS_TYPE &);
    NodeVector(THIS_TYPE &&);
    NodeVector(const THIS_TYPE &, const LINEAR_ALLOCATOR &);
    // XP2 declaration 0x2a54610
    ~NodeVector();
    THIS_TYPE & operator=(const THIS_TYPE &);
    THIS_TYPE & operator=(THIS_TYPE &&);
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
    iterator erase(iterator);
    iterator erase(iterator, iterator);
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
