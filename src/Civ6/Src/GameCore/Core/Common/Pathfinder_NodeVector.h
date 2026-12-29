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

#include <new>

namespace Types::LinearAlloc {

// Linux XP2 RVA 0x2a527c0
template<class T, unsigned N>
InlinedLinearBlock<T, N>::InlinedLinearBlock()
    : pBlock(nullptr), nElements(N), nCurrSize(0) {}

// Linux XP2 RVA 0x2a52820
template<class T, unsigned N>
T* InlinedLinearBlock<T, N>::data() {
    return nElements <= N ? reinterpret_cast<T*>(aInlineBuffer) : static_cast<T*>(pBlock);
}

// Linux XP2 RVA 0x2a52b40
template<class T, unsigned N>
unsigned InlinedLinearBlock<T, N>::capacity() const { return nElements; }

// Linux XP2 RVA 0x2a53800
template<class T, unsigned N>
unsigned InlinedLinearBlock<T, N>::size() const { return nCurrSize; }

// Linux XP2 RVA 0x2a52970
template<class T, unsigned N>
void InlinedLinearBlock<T, N>::set_size(unsigned nNewSize) {
    nCurrSize = static_cast<size_type>(nNewSize);
}

// Linux XP2 RVA 0x2a528b0
template<class T, unsigned N>
void* InlinedLinearBlock<T, N>::release() {
    nCurrSize = 0;
    const auto oldCapacity = nElements;
    nElements = N;
    if (oldCapacity <= N) return nullptr;
    return pBlock;
}

// Linux XP2 RVA 0x2a52df0
template<class T, unsigned N>
bool InlinedLinearBlock<T, N>::needs_external_allocation(size_t count) const {
    return count > N;
}

// Linux XP2 RVA 0x2a52910
template<class T, unsigned N>
bool InlinedLinearBlock<T, N>::has_external_allocation() const {
    return nElements > N;
}

// Linux XP2 RVA 0x2a52e80
template<class T, unsigned N>
void InlinedLinearBlock<T, N>::set_external_allocation(ALLOCATOR_BLOCK block) {
    if (block.nElements > N) {
        nElements = static_cast<capacity_type>(block.nElements);
        ::new (&pBlock) ::Types::ptr64<T>(block.pBlock);
    }
}

// Linux XP2 RVA 0x2a52840
template<class T, unsigned N>
auto InlinedLinearBlock<T, N>::get_external_allocation_block() -> ALLOCATOR_BLOCK {
    ALLOCATOR_BLOCK block;
    if (has_external_allocation()) {
        block.nElements = nElements;
        block.pBlock = data();
    }
    return block;
}

// Linux XP2 RVA 0x2a52e90
template<class T, unsigned N>
auto InlinedLinearBlock<T, N>::get_internal_allocation_block() -> ALLOCATOR_BLOCK {
    ALLOCATOR_BLOCK block;
    if (!has_external_allocation()) {
        block.nElements = nElements;
        block.pBlock = data();
    }
    return block;
}

} // namespace Types::LinearAlloc

#include <new>
#include <utility>

namespace GameCore::Pathfinder {

// Linux XP2 RVA 0x2a527a0
template<class T, unsigned N, class A>
NodeVector<T, N, A>::NodeVector() = default;

// Linux XP2 RVA 0x2a54610
template<class T, unsigned N, class A>
NodeVector<T, N, A>::~NodeVector() {
    Destroy(m_kBlock.data(), size());
    const auto block = m_kBlock.get_external_allocation_block();
    this->FreeLinearBlock(block);
    m_kBlock.release();
}

// Linux XP2 RVA 0x2a52580
template<class T, unsigned N, class A>
unsigned NodeVector<T, N, A>::size() const { return m_kBlock.size(); }

// Linux XP2 RVA 0x2a52590
template<class T, unsigned N, class A>
T& NodeVector<T, N, A>::operator[](size_t i) { return m_kBlock.data()[i]; }

// Linux XP2 RVA 0x2a52810
template<class T, unsigned N, class A>
void NodeVector<T, N, A>::Destroy(T* elements, unsigned count) {
    for (unsigned i = 0; i < count; ++i) elements[i].~T();
}

// Linux XP2 RVA 0x2a52930
template<class T, unsigned N, class A>
void NodeVector<T, N, A>::clear() {
    Destroy(m_kBlock.data(), size());
    m_kBlock.set_size(0);
}

// Linux XP2 RVA 0x2a52ac0
template<class T, unsigned N, class A>
unsigned NodeVector<T, N, A>::push_back(T&& value) {
    if (size() == m_kBlock.capacity())
        RequestLinearBlock(m_kBlock.capacity() + 1, false);
    ::new (m_kBlock.data() + size()) T(std::move(value));
    m_kBlock.set_size(size() + 1);
    return size();
}

// Linux XP2 RVA 0x2a52b50
template<class T, unsigned N, class A>
void NodeVector<T, N, A>::RequestLinearBlock(unsigned requested, bool exact) {
    if (m_kBlock.needs_external_allocation(requested)) {
        if (m_kBlock.has_external_allocation()) {
            auto old = m_kBlock.get_external_allocation_block();
            auto next = this->AllocLinearBlock(old, requested, exact);
            if (old.pBlock != next.pBlock) {
                for (unsigned i = 0; i < size(); ++i)
                    ::new (next.pBlock + i) T(std::move(old.pBlock[i]));
                Destroy(old.pBlock, size());
                this->FreeLinearBlock(old);
                m_kBlock.set_external_allocation(next);
            }
        } else {
            LINEAR_BLOCK old;
            auto next = this->AllocLinearBlock(old, requested, exact);
            if (old.pBlock != next.pBlock) {
                for (unsigned i = 0; i < size(); ++i)
                    ::new (next.pBlock + i) T(std::move(m_kBlock.data()[i]));
                Destroy(m_kBlock.data(), size());
                m_kBlock.set_external_allocation(next);
            }
        }
    } else if (m_kBlock.has_external_allocation()) {
        auto old = m_kBlock.get_external_allocation_block();
        m_kBlock.release();
        auto next = m_kBlock.get_internal_allocation_block();
        if (old.pBlock != next.pBlock) {
            for (unsigned i = 0; i < size(); ++i)
                ::new (next.pBlock + i) T(std::move(old.pBlock[i]));
            Destroy(old.pBlock, size());
            this->FreeLinearBlock(old);
        }
    }
}

} // namespace GameCore::Pathfinder
