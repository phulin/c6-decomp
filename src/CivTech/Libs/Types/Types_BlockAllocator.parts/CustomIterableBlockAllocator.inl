#pragma once

#include "CivTech/Libs/Types/Types_BlockAllocator.h"
#include "CivTech/Libs/Types/Types_BlockAllocator.parts/CustomBlockAllocator.inl"
#include <new>
#include <utility>

namespace Types {

// Linux XP2 RVA 0x2707110
template<class T, int Bytes, class Hook, int Align>
CustomIterableBlockAllocator<T, Bytes, Hook, Align>::CustomIterableBlockAllocator(Hook hook)
    : CustomBlockAllocator<T, Bytes, Hook, Align>(hook) {}

// The cache destructor at 0x2706d60 goes directly to base teardown.
template<class T, int Bytes, class Hook, int Align>
CustomIterableBlockAllocator<T, Bytes, Hook, Align>::~CustomIterableBlockAllocator() = default;

// Linux XP2 RVA 0x2707200
template<class T, int Bytes, class Hook, int Align>
uint CustomIterableBlockAllocator<T, Bytes, Hook, Align>::size() const {
    return CustomBlockAllocator<T, Bytes, Hook, Align>::size();
}

// Linux XP2 RVA 0x2707240
template<class T, int Bytes, class Hook, int Align>
T* CustomIterableBlockAllocator<T, Bytes, Hook, Align>::Alloc() {
    return ::new (AllocRaw()) T();
}

// Linux XP2 RVA 0x2726900
template<class T, int Bytes, class Hook, int Align>
T* CustomIterableBlockAllocator<T, Bytes, Hook, Align>::Alloc(T&& value) {
    return ::new (AllocRaw()) T(std::move(value));
}

// Linux XP2 RVA 0x27072c0
template<class T, int Bytes, class Hook, int Align>
T* CustomIterableBlockAllocator<T, Bytes, Hook, Align>::AllocRaw() {
    const bool newBlock = !this->m_pEmptyListHead;
    T* slot = CustomBlockAllocator<T, Bytes, Hook, Align>::AllocRaw();
    if (newBlock) {
        constexpr auto count = (Bytes - sizeof(typename CustomBlockAllocator<T, Bytes, Hook, Align>::Node*)) / sizeof(T);
        for (int i = int(count) - 1; i >= 0; --i)
            this->m_pHead->at(i).ALLOC_InitializeBlockElement();
    }
    slot->ALLOC_SetDeleted(false);
    return slot;
}

// Linux XP2 RVA 0x2707ce0
template<class T, int Bytes, class Hook, int Align>
void CustomIterableBlockAllocator<T, Bytes, Hook, Align>::Free(T* slot) {
    CustomBlockAllocator<T, Bytes, Hook, Align>::Free(slot);
    slot->ALLOC_SetDeleted(true);
}

// Linux XP2 RVA 0x2707e30
template<class T, int Bytes, class Hook, int Align>
void CustomIterableBlockAllocator<T, Bytes, Hook, Align>::Clear() {
    if (this->m_nElements) FreeAll();
    CustomBlockAllocator<T, Bytes, Hook, Align>::Clear();
}

// Linux XP2 RVA 0x2707eb0
template<class T, int Bytes, class Hook, int Align>
void CustomIterableBlockAllocator<T, Bytes, Hook, Align>::FreeAll() {
    if (!this->m_nElements) return;
    this->m_pEmptyListHead = nullptr;
    constexpr auto count = (Bytes - sizeof(typename CustomBlockAllocator<T, Bytes, Hook, Align>::Node*)) / sizeof(T);
    Node* block = this->m_pHead;
    do {
        for (int i = int(count) - 1; i >= 0; --i) {
            T* slot = &block->at(i);
            if (!slot->ALLOC_GetDeleted()) {
                slot->~T();
                slot->ALLOC_SetDeleted(true);
            }
            slot->ALLOC_SetNext(nullptr);
            slot->ALLOC_SetNext(this->m_pEmptyListHead);
            this->m_pEmptyListHead = slot;
        }
        block = block->pNextNode;
    } while (block);
    this->m_nElements = 0;
}

} // namespace Types
