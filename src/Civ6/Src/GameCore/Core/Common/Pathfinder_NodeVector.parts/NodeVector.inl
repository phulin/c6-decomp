#pragma once

#include "Civ6/Src/GameCore/Core/Common/Pathfinder_NodeVector.h"
#include "CivTech/Libs/Types/Types_Vector.parts/Default.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_NodeVector.parts/InlinedLinearBlock.inl"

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
